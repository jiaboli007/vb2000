// Copyright (C) 2018 Jiabo Li, Brian Duke, and Roy McWeeny
//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License
// along with this program.  If not, see <https://www.gnu.org/licenses/>.

// Algebrant algorithm: map files, Laplace expansion, VB matrices
// Translated from vb2000.f by tools/f2cpp (direct translation, Fortran names and
// semantics preserved).  Routines: MAPADD, LOADMAP, LAPLACE, VBMATR, VBHESS, INTEQU, SETABL, IBINOM, SETINXN, SHELL2, RVB, STRWEIT, IJ00, IJ01, SETIAA, SETIND
#include "vb2000_decl.hpp"
#include "vb/node_plan.hpp"
#include "vb/parallel_runtime.hpp"

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstring>
#include <memory>
#include <new>
#include <vector>

namespace {

using vb2000::NodePlan;
using vb2000::NodeTask;
using vb2000::ParallelSettings;
using vb2000::PlanNode;
using vb2000::parallelPool;
using vb2000::parallelSettings;
using vb2000::physicalMemoryBytes;
using vb2000::planNodeTasks;

class AlgebrantScratch {
public:
    explicit AlgebrantScratch(i64 capacity) : capacity_(capacity) {}

    void ensure(i64 last) {
        if (last < 1 || last > capacity_) ABORT0(lit("ALGWORK01 "));
        const auto size = static_cast<size_t>(last);
        if (size > data_.size()) data_.resize(size);
    }

    double& operator()(i64 index) {
        if (index < 1 || static_cast<size_t>(index) > data_.size()) ensure(index);
        return data_[static_cast<size_t>(index - 1)];
    }

private:
    i64 capacity_;
    std::vector<double> data_;
};

// ------------------------------------------------------------------------------------------------
// Parallel evaluation of a node list (see vb/node_plan.hpp).
//
// The node loops of VBMATR and VBHESS read the MAP, the overlaps and the integrals, and write only
// the level workspace AG with its offsets NAG1, and the accumulators. NodeWork holds exactly these,
// so every thread can run the same loop body on private copies. The accumulators of the extra
// threads are added to the real ones after the last node list. A list that is too small to pay for
// the threads, or a MAP that is read from disk, is evaluated by the calling thread alone.

// Extra threads the memory allows if each needs `bytes_per_thread` for a private workspace.
unsigned extraThreadsFor(double bytes_per_thread) {
    const ParallelSettings& settings = parallelSettings();
    double budget = static_cast<double>(settings.memory_mb) * 1048576.0;
    if (settings.memory_mb == 0) {
        const double physical = static_cast<double>(physicalMemoryBytes());
        const double map_bytes = 12.0 * static_cast<double>(vb2000::mapStore().capacity());
        budget = physical > 0.0 ? std::max(0.0, 0.8 * physical - map_bytes - bytes_per_thread)
                                : bytes_per_thread * settings.threads;
    }
    return static_cast<unsigned>(std::min<double>(settings.threads - 1, budget / std::max(1.0, bytes_per_thread)));
}

constexpr double kLaplaceNsPerRecord = 0.7;
constexpr double kTerminalNsPerRecord = 40.0;

struct NodeWork {
    AlgebrantScratch* AG = nullptr;
    i64* NAG1 = nullptr;          // NAG1(1..100)
    double* DENSTY = nullptr;     // 1-based accumulators, element I at [I-1]
    double* SRVB = nullptr;
    double* HRVB = nullptr;
    double* DM1 = nullptr;
    double* DM2 = nullptr;
};

struct WorkSizes {
    size_t densty = 0, srvb = 0, dm1 = 0, dm2 = 0;
};

class WorkerWorkspace {
public:
    WorkerWorkspace(i64 capacity, const WorkSizes& sizes)
        : AG_(capacity), nag1_(100, 0), densty_(sizes.densty, 0.0), srvb_(sizes.srvb, 0.0),
          hrvb_(sizes.srvb, 0.0), dm1_(sizes.dm1, 0.0), dm2_(sizes.dm2, 0.0) {
        work.AG = &AG_;
        work.NAG1 = nag1_.data();
        work.DENSTY = densty_.data();
        work.SRVB = srvb_.data();
        work.HRVB = hrvb_.data();
        work.DM1 = dm1_.data();
        work.DM2 = dm2_.data();
    }
    WorkerWorkspace(const WorkerWorkspace&) = delete;
    WorkerWorkspace& operator=(const WorkerWorkspace&) = delete;

    NodeWork work;

    void addTo(double* densty, double* srvb, double* hrvb, double* dm1, double* dm2) const {
        add(densty, densty_);
        add(srvb, srvb_);
        add(hrvb, hrvb_);
        add(dm1, dm1_);
        add(dm2, dm2_);
    }

private:
    static void add(double* target, const std::vector<double>& source) {
        if (target)
            for (size_t i = 0; i < source.size(); ++i) target[i] += source[i];
    }

    AlgebrantScratch AG_;
    std::vector<i64> nag1_;
    std::vector<double> densty_, srvb_, hrvb_, dm1_, dm2_;
};

class ParallelNodes {
public:
    // max_terminal_rank: the largest number of electrons a terminal node of the caller handles.
    ParallelNodes(i64 msize, i64 max_terminal_rank)
        : msize_(msize), max_terminal_rank_(max_terminal_rank),
          workspaces_(parallelSettings().threads) {}

    void setSizes(const WorkSizes& sizes) { sizes_ = sizes; }

    // Evaluates nodes 1..nodes. ktnode: KTNODE(5, nodes), looktb: LOOKTB(6, 100), ngrecd: NGRECD(4, 100).
    template <class RunNodes>
    void run(const char* label, const i64* ktnode, i64 nodes, const i64* looktb, const i64* ngrecd,
             bool in_core, NodeWork& main_work, RunNodes& run_nodes) {
        NodePlan plan;
        unsigned participants = 1;
        if (!in_core || !prepare(ktnode, nodes, looktb, ngrecd, plan, participants)) {
            run_nodes(i64(1), nodes, main_work);
            return;
        }
        const bool debug = parallelSettings().debug;
        std::vector<double> busy(debug ? participants : 0, 0.0);
        const auto region_start = std::chrono::steady_clock::now();
        try {
            // One pool task per slot: a slot always runs the same node tasks, in the same order, into
            // the same accumulators, so the result does not depend on how the threads are scheduled.
            parallelPool().run(static_cast<int64_t>(participants), participants,
                               [&](int64_t slot, unsigned) {
                NodeWork& work = slot == 0 ? main_work : workspace(static_cast<unsigned>(slot)).work;
                const auto slot_start = std::chrono::steady_clock::now();
                for (size_t index : plan.slots[static_cast<size_t>(slot)]) {
                    const NodeTask& task = plan.tasks[index];
                    for (int64_t node : task.prerequisites) run_nodes(i64(node + 1), i64(node + 1), work);
                    run_nodes(i64(task.first + 1), i64(task.last), work);
                }
                if (debug)
                    busy[static_cast<size_t>(slot)] =
                        std::chrono::duration<double>(std::chrono::steady_clock::now() - slot_start).count();
            });
        } catch (const std::bad_alloc&) {
            ABORT0(lit("ALGWORK02 "));
        }
        if (debug) {
            const double wall = std::chrono::duration<double>(std::chrono::steady_clock::now() - region_start).count();
            double sum = 0.0, longest = 0.0;
            for (double b : busy) { sum += b; longest = std::max(longest, b); }
            std::fprintf(stderr, "parallel nodes (%s): %lld nodes, %zu tasks on %u slots, wall %.3f s, slot busy max %.3f mean %.3f (balance %.0f%%), "
                         "model: serial %.3f s, busiest slot %.3f s, recompute +%.1f%%\n",
                         label, static_cast<long long>(nodes), plan.tasks.size(), participants, wall, longest, sum / participants,
                         100.0 * sum / participants / longest, plan.serial_cost * 1e-9, plan.busiest_slot_cost * 1e-9,
                         100.0 * (plan.planned_cost / plan.serial_cost - 1.0));
        }
    }

    // Adds the accumulators of the extra threads to the real ones.
    void reduce(double* densty, double* srvb, double* hrvb, double* dm1, double* dm2) {
        for (auto& workspace : workspaces_)
            if (workspace) workspace->addTo(densty, srvb, hrvb, dm1, dm2);
        for (auto& workspace : workspaces_) workspace.reset();
    }

private:
    WorkerWorkspace& workspace(unsigned worker) {
        auto& slot = workspaces_[worker];
        if (!slot) slot.reset(new WorkerWorkspace(msize_, sizes_));
        return *slot;
    }

    // Plans the tasks; false if the list should be evaluated serially.
    bool prepare(const i64* ktnode, i64 nodes, const i64* looktb, const i64* ngrecd,
                 NodePlan& plan, unsigned& participants) {
        const ParallelSettings& settings = parallelSettings();
        if (settings.threads < 2 || nodes < 2) return false;

        std::vector<PlanNode> list(static_cast<size_t>(nodes));
        std::vector<i64> nag1(102, 0);
        nag1[1] = 1;
        i64 footprint = 0;
        for (i64 k = 0; k < nodes; ++k) {
            const i64 type = ktnode[5 * k + 1];
            if (type < 1 || type > 100) return false;
            const i64* look = looktb + 6 * (type - 1);
            const i64* group = ngrecd + 4 * (type - 1);
            const i64 rank_in = look[0], rank_out = look[3];
            const bool terminal = ktnode[5 * k + 4] == 1;
            if (rank_in < 0 || rank_out < 0 || rank_out > 97 || group[2] < 0) return false;
            if (terminal) {
                const i64 electrons = rank_out - rank_in;
                if (electrons < 1 || electrons > max_terminal_rank_) return false;
            } else {
                // The serial loop reports an exhausted workspace itself.
                nag1[rank_out + 1] = nag1[rank_in + 1] + group[1];
                if (nag1[rank_out + 1] + group[0] > msize_) return false;
                footprint = std::max(footprint, nag1[rank_out + 1] + group[0]);
                nag1[rank_out + 2] = nag1[rank_out + 1] + group[0];
            }
            list[static_cast<size_t>(k)] = {static_cast<int>(rank_in), static_cast<int>(rank_out), terminal,
                                           static_cast<double>(group[2]) *
                                               (terminal ? kTerminalNsPerRecord : kLaplaceNsPerRecord)};
        }

        double serial_cost = 0.0;
        for (const PlanNode& node : list) serial_cost += node.cost;
        if (serial_cost < settings.min_cost_ms * 1e6) return false;

        // Each extra thread needs a private workspace.
        const double per_thread = 8.0 * (static_cast<double>(footprint) + static_cast<double>(sizes_.densty) +
                                         2.0 * static_cast<double>(sizes_.srvb) + static_cast<double>(sizes_.dm1) +
                                         static_cast<double>(sizes_.dm2));
        participants = 1 + extraThreadsFor(per_thread);
        if (participants < 2) return false;

        plan = planNodeTasks(list, participants * settings.tasks_per_thread, participants);
        return plan.tasks.size() >= 2;
    }

    i64 msize_;
    i64 max_terminal_rank_;
    WorkSizes sizes_;
    std::vector<std::unique_ptr<WorkerWorkspace>> workspaces_;
};

// Rows of a loop whose iterations only add into one shared array (the Hessian). Each extra thread adds
// into a private zeroed copy of the array; the copies are added to the real array in slot order.
// Rows are dealt to the slots by estimated cost, so the result is reproducible.
constexpr double kHessianInnerNs = 13.0;   // one innermost iteration of the three-index Hessian block

class ParallelRows {
public:
    ParallelRows() : workspaces_(parallelSettings().threads) {}
    void setSize(size_t accumulator_size) { size_ = accumulator_size; }

    // Rows 1..rows. cost_of_row(row): estimated nanoseconds. run_rows(first, last, accumulator) must
    // add the contributions of the rows first..last to the 1-based accumulator.
    template <class CostOfRow, class RunRows>
    void run(const char* label, i64 rows, CostOfRow cost_of_row, double* main_accumulator, RunRows& run_rows) {
        std::vector<std::vector<size_t>> dealt;
        if (!prepare(rows, cost_of_row, dealt)) {
            run_rows(i64(1), rows, main_accumulator);
            return;
        }
        const unsigned participants = static_cast<unsigned>(dealt.size());
        const bool debug = parallelSettings().debug;
        const auto start = std::chrono::steady_clock::now();
        std::vector<double> busy(debug ? participants : 0, 0.0);
        try {
            parallelPool().run(static_cast<int64_t>(participants), participants, [&](int64_t slot, unsigned) {
                const auto slot_start = std::chrono::steady_clock::now();
                double* accumulator = slot == 0 ? main_accumulator : workspace(static_cast<unsigned>(slot)).data();
                for (size_t row : dealt[static_cast<size_t>(slot)]) run_rows(i64(row + 1), i64(row + 1), accumulator);
                if (debug)
                    busy[static_cast<size_t>(slot)] =
                        std::chrono::duration<double>(std::chrono::steady_clock::now() - slot_start).count();
            });
        } catch (const std::bad_alloc&) {
            ABORT0(lit("ALGWORK03 "));
        }
        if (debug) {
            const double wall = std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
            double sum = 0.0, longest = 0.0;
            for (double b : busy) { sum += b; longest = std::max(longest, b); }
            std::fprintf(stderr, "parallel rows (%s): %lld rows on %u slots, wall %.3f s, slot busy max %.3f mean %.3f (balance %.0f%%)\n",
                         label, static_cast<long long>(rows), participants, wall, longest, sum / participants,
                         100.0 * sum / participants / longest);
        }
    }

    // Adds the private copies to the real array.
    void reduce(double* target) {
        for (auto& workspace : workspaces_) {
            if (!workspace) continue;
            for (size_t i = 0; i < workspace->size(); ++i) target[i] += (*workspace)[i];
            workspace.reset();
        }
    }

private:
    std::vector<double>& workspace(unsigned slot) {
        auto& entry = workspaces_[slot];
        if (!entry) entry.reset(new std::vector<double>(size_, 0.0));
        return *entry;
    }

    template <class CostOfRow>
    bool prepare(i64 rows, CostOfRow cost_of_row, std::vector<std::vector<size_t>>& dealt) {
        const ParallelSettings& settings = parallelSettings();
        if (settings.threads < 2 || rows < 2) return false;
        std::vector<double> cost(static_cast<size_t>(rows));
        double total = 0.0;
        for (i64 row = 1; row <= rows; ++row) {
            cost[static_cast<size_t>(row - 1)] = cost_of_row(row);
            total += cost[static_cast<size_t>(row - 1)];
        }
        if (total < settings.min_cost_ms * 1e6) return false;
        const unsigned participants =
            std::min<unsigned>(1 + extraThreadsFor(8.0 * static_cast<double>(size_)), static_cast<unsigned>(rows));
        if (participants < 2) return false;
        dealt = vb2000::dealByCost(cost, participants);
        return true;
    }

    size_t size_ = 0;
    std::vector<std::unique_ptr<std::vector<double>>> workspaces_;
};

}  // namespace

void MAPADD(i64& __restrict__ IOMAP, i64& __restrict__ ITYPE, i64& __restrict__ NADSTA, i64& __restrict__ MSIZE) {
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    i64& MAPINCORE = cb_LTAB.MAPINCORE;
    FArr<i64, 2> LOOKTB(cb_LTAB.LOOKTB, 6, 100);
    FArr<i64, 2> NGRECD(cb_LTAB.NGRECD, 4, 100);
    i64 K{};
    i64 I_{};
    i64 J{};
    if (MAPINCORE == 1) {
        NADSTA = NGRECD(4, ITYPE) + 1;
        return;
    } else {
        // The MAP file stays on disk: read the records of this type into the front of the store.
        f_rewind(IOMAP);
        {
            In ior_(IOMAP, nullptr, nullptr);
            ior_ >> K;
            ior_ >> I_;
            ior_ >> J;
        }
        // Step over the earlier types: their header gives the number of values to skip. (Counting values
        // rather than lines also works for the older MAP files, which wrap a type over many lines.)
        for (I_ = 1; I_ <= ITYPE - 1; ++I_) {
            i64 header[10];
            {
                In ior_(IOMAP, nullptr, nullptr);
                for (K = 1; K <= 10; ++K) {
                    ior_ >> header[K - 1];
                }
            }
            f_read_ints32(IOMAP, nullptr, 3 * header[2]);
        }
        {
            In ior_(IOMAP, nullptr, nullptr);
            { i64 hi198_ = 4;
            for (K = 1; K <= hi198_; ++K) {
                ior_ >> NGRECD(K, ITYPE);
            }
            }
            { i64 hi199_ = 6;
            for (K = 1; K <= hi199_; ++K) {
                ior_ >> LOOKTB(K, ITYPE);
            }
            }
        }
        if (NGRECD(3, ITYPE) > MSIZE) {
            {
                Out iow_(IOUTVB, nullptr, nullptr);
                iow_ << lit("MSIZE IS TOO SMALL, STOP. TYPE, RECORDS, MM =");
                iow_ << ITYPE;
                iow_ << NGRECD(3, ITYPE);
                iow_ << MSIZE;
            }
            ABRTVB();
        }
        // LOADMAP reserved room for the largest type, so the store does not move here.
        if (NGRECD(3, ITYPE) > vb2000::mapStore().capacity()) ABORT0(lit("MAPADD0001"));
        f_read_ints32(IOMAP, vb2000::mapStore().data(), 3 * NGRECD(3, ITYPE));
        NADSTA = 1;
    }
    return;
}

void LOADMAP(i64& __restrict__ IOMAP, i64& __restrict__ N, i64& __restrict__ NSPIN, i64& __restrict__ NTYPE, i64& __restrict__ MAPINCORE, i64& __restrict__ MVBM, i64* __restrict__ LOOKTB_p, i64* __restrict__ NGRECD_p, i64& __restrict__ MSIZE) {
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FArr<i64, 2> LOOKTB(LOOKTB_p, 6, 100);
    FArr<i64, 2> NGRECD(NGRECD_p, 4, 100);
    vb2000::MapStore& store = vb2000::mapStore();
    i64 NTREC{};
    i64 MAXAG{};
    i64 MAXREC{};
    i64 NX{};
    i64 NSX{};
    i64 K{};
    i64 NT1{};
    f_rewind(IOMAP);
    NTYPE = 0;
    NTREC = 0;
    MAPINCORE = 1;
    MAXAG = 0;
    MAXREC = 0;
    {
        In ior_(IOMAP, nullptr, nullptr);
        ior_ >> NX;
        ior_ >> NSX;
        ior_ >> K;
        ior_ >> MVBM;
    }
    if (NX != N || NSX != NSPIN) {
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit("LOADMAP READ WRONG FILE, STOP");
        }
        ABRTVB();
    }
    for (;;) {
        NT1 = NTYPE + 1;
        {
            In ior_(IOMAP, nullptr, nullptr);
            { i64 hi202_ = 4;
            for (K = 1; K <= hi202_; ++K) {
                ior_ >> NGRECD(K, NT1);
            }
            }
            { i64 hi203_ = 6;
            for (K = 1; K <= hi203_; ++K) {
                ior_ >> LOOKTB(K, NT1);
            }
            }
        }
        if (MAXAG < NGRECD(1, NT1) + NGRECD(2, NT1)) {
            MAXAG = NGRECD(1, NT1) + NGRECD(2, NT1);
        }
        if (NGRECD(1, NT1) <= 0) break;
        NTYPE = NTYPE + 1;
        // The records of this type must fit in MAP after the types already loaded, otherwise
        // keep the MAP file on disk (see MAPADD), which needs room for the largest single type.
        if (MAPINCORE == 1) {
            if (NTREC + NGRECD(3, NTYPE) > MSIZE) {
                {
                    Out iow_(IOUTVB, nullptr, nullptr);
                    iow_ << lit("NTEMP, MSIZE =");
                    iow_ << NTREC + NGRECD(3, NTYPE);
                    iow_ << MSIZE;
                }
                {
                    Out iow_(IOUTVB, nullptr, nullptr);
                    iow_ << lit("MAP_IN_CORE FAILED,SET MAP_IN_CCORE=FALSE");
                }
                MAPINCORE = 0;
            }
        }
        if (NGRECD(3, NTYPE) > MSIZE) {
            {
                Out iow_(IOUTVB, nullptr, nullptr);
                iow_ << lit("MAP TYPE");
                iow_ << NTYPE;
                iow_ << lit("HAS");
                iow_ << NGRECD(3, NTYPE);
                iow_ << lit("RECORDS BUT MM =");
                iow_ << MSIZE;
            }
            {
                Out iow_(IOUTVB, nullptr, nullptr);
                iow_ << lit("INCREASE PARAMETER MM IN VB2000.SRC, STOP");
            }
            ABRTVB();
        }
        MAXREC = std::max(MAXREC, NGRECD(3, NTYPE));
        if (MAPINCORE == 1 && !store.reserve(NTREC + NGRECD(3, NTYPE))) {
            // Not enough memory for all records: keep the MAP file on disk instead.
            {
                Out iow_(IOUTVB, nullptr, nullptr);
                iow_ << lit("NOT ENOUGH MEMORY FOR THE MAP RECORDS, NTREC =");
                iow_ << NTREC + NGRECD(3, NTYPE);
            }
            {
                Out iow_(IOUTVB, nullptr, nullptr);
                iow_ << lit("MAP_IN_CORE FAILED,SET MAP_IN_CCORE=FALSE");
            }
            MAPINCORE = 0;
        }
        if (MAPINCORE == 1) {
            f_read_ints32(IOMAP, store.data() + 3 * NTREC, 3 * NGRECD(3, NTYPE));
            NGRECD(4, NTYPE) = NTREC;
            NTREC = NTREC + NGRECD(3, NTYPE);
        } else {
            f_read_ints32(IOMAP, nullptr, 3 * NGRECD(3, NTYPE));
        }
    }
    f_finish_map(IOMAP);
    // MAPADD reads one type at a time into the front of the store when the file stays on disk.
    if (MAPINCORE != 1 && !store.reserve(MAXREC)) {
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit("MEMORY ALLOCATION FAILED FOR THE MAP RECORDS. YOU MAY TRY ANOTHER SYSTEM");
        }
        ABORT0(lit("LOADMAP001"));
    }
}

void LAPLACE(double* __restrict__ AG1_p, double* __restrict__ AG2_p, i64& __restrict__ NAGH, i64& __restrict__ IRANK, int32_t* __restrict__ MAP_p, double* __restrict__ S_p) {
    FArr<double, 1> OVM(cb_INVERS.OVM, 129);
    FArr<double, 1> AG1(AG1_p, Dim(1, 0));
    FArr<double, 1> AG2(AG2_p, Dim(1, 0));
    FArr<int32_t, 2> MAP(MAP_p, 3, Dim(1, 0));
    FArr<double, 1> S(S_p, Dim(1, 0));
    i64 IJ{};
    i64 I_{};
    i64 J{};
    IJ = 0;
    for (I_ = 1; I_ <= NAGH; ++I_) {
        AG2(I_) = 0.0e0;
        for (J = 1; J <= IRANK; ++J) {
            IJ = IJ + 1;
            AG2(I_) = AG2(I_) + S(MAP(1, IJ)) * OVM(65 + MAP(2, IJ)) * AG1(MAP(3, IJ));
        }
    }
    return;
}

void VBMATR(i64& __restrict__ N, i64& __restrict__ NS, i64& __restrict__ NORB, i64& __restrict__ NSTR, i64* __restrict__ NASTR_p, double* __restrict__ CSTR_p, double* __restrict__ SIJ_p, double* __restrict__ HIJ_p, double* __restrict__ GIJKL_p, double* __restrict__ SRVB_p, double* __restrict__ HRVB_p, double* __restrict__ DM1_p, double* __restrict__ DM2_p, double* __restrict__ SS_p, double& __restrict__ E0, i64& __restrict__ MSIZE) {
    const i64 MM = vb2000::mapRecordLimit();
    constexpr i64 MAXBFN = 1350;
    constexpr i64 NEXTRA = 20;
    constexpr i64 MAXEXT = MAXBFN + NEXTRA;
    constexpr i64 MAXGRP = 49;
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    i64& NTYPE = cb_LTAB.NTYPE;
    i64& MAPINCORE = cb_LTAB.MAPINCORE;
    i64& MEL = cb_LTAB.MEL;
    i64& MSP = cb_LTAB.MSP;
    FArr<i64, 2> LOOKTB(cb_LTAB.LOOKTB, 6, 100);
    FArr<i64, 2> NGRECD(cb_LTAB.NGRECD, 4, 100);
    FArr<int32_t, 2> MAP(vb2000::mapStore().data(), 3, MM);
    FArr<i64, 1> NALG(cb_MAP.NALG, 100);
    FArr<i64, 1> NRE(cb_MAP.NRE, 100);
    FArr<i64, 1> NAG1(cb_MAP.NAG1, 100);
    i64& MVBM = cb_MAP.MVBM;
    i64& NPK1 = cb_AGCODE.NPK1;
    i64& NPK2 = cb_AGCODE.NPK2;
    i64& NPK3 = cb_AGCODE.NPK3;
    FArr<double, 1> OVM(cb_INVERS.OVM, 129);
    FArr<i64, 1> IAA(cb_IAA.IA, 100000L);
    i64& NSUB = cb_GENCTL.NSUB;
    i64& IMACRO = cb_GENCTL.IMACRO;
    i64& IPNT = cb_GENCTL.IPNT;
    i64& MROT = cb_GENCTL.MROT;
    i64& ICON = cb_GENCTL.ICON;
    i64& LFROZN = cb_GENCTL.LFROZN;
    i64& LCIONLY = cb_GENCTL.LCIONLY;
    i64& IMOLDEN = cb_GENCTL.IMOLDEN;
    i64& LPTALL = cb_GENCTL.LPTALL;
    i64& LHYBRD = cb_GENCTL.LHYBRD;
    FArr<i64, 1> MELE(cb_GENCTL.MELE, MAXGRP);
    FArr<i64, 1> MSPIN(cb_GENCTL.MSPIN, MAXGRP);
    FArr<i64, 1> MNORBIT(cb_GENCTL.MNORBIT, MAXGRP);
    FArr<i64, 1> MLORBIT(cb_GENCTL.MLORBIT, MAXGRP);
    FArr<i64, 1> MWIN(cb_GENCTL.MWIN, MAXGRP);
    FArr<i64, 1> MSTR(cb_GENCTL.MSTR, MAXGRP);
    FArr<i64, 1> METHOD(cb_GENCTL.METHOD, MAXGRP);
    FArr<i64, 1> IBASIS(cb_GENCTL.IBASIS, MAXEXT);
    FArr<i64, 1> NOCC(cb_GENCTL.NOCC, MAXEXT);
    i64& NOBIAS = cb_GENCTL.NOBIAS;
    i64& NEPS = cb_GENCTL.NEPS;
    i64& NVIR = cb_GENCTL.NVIR;
    FArr<i64, 1> NOTROT(cb_GENCTL.NOTROT, 5000);
    i64& LTEST = cb_GENCTL.LTEST;
    i64& IRESTART = cb_GENCTL.IRESTART;
    i64& IGUESSREAD = cb_GENCTL.IGUESSREAD;
    i64& MTHEORY = cb_GENCTL.MTHEORY;
    i64& NGPF = cb_GENCTL.NGPF;
    i64& MBASIS = cb_GENCTL.MBASIS;
    FArr<i64, 1> KEY(cb_GENCTL.KEY, MAXGRP);
    FArr<i64, 2> NASTR(NASTR_p, N, Dim(1, 0));
    FArr<double, 1> CSTR(CSTR_p, Dim(1, 0));
    FArr<double, 1> SIJ(SIJ_p, Dim(1, 0));
    FArr<double, 1> HIJ(HIJ_p, Dim(1, 0));
    FArr<double, 1> GIJKL(GIJKL_p, Dim(1, 0));
    FArr<double, 1> SRVB(SRVB_p, Dim(1, 0));
    FArr<double, 1> HRVB(HRVB_p, Dim(1, 0));
    FArr<double, 1> DM1(DM1_p, Dim(1, 0));
    FArr<double, 1> DM2(DM2_p, Dim(1, 0));
    FArr<double, 2> SS(SS_p, N, NORB);
    AlgebrantScratch AG(MSIZE);
    ParallelNodes parallel_nodes(MSIZE, 2);
    NodeWork main_work;
    main_work.AG = &AG;
    main_work.NAG1 = NAG1.ptr();
    main_work.SRVB = SRVB.ptr();
    main_work.HRVB = HRVB.ptr();
    main_work.DM1 = DM1.ptr();
    main_work.DM2 = DM2.ptr();
    std::vector<i64> KTNODE_v;
    FArr<i64, 2> KTNODE(nullptr, Dim(1,0), Dim(1,0));
    i64 IER{};
    i64 MAXNODE{};
    char MAPNNS_s[80];
    FStr MAPNNS(MAPNNS_s, 80);
    MAPNNS.fill();
    char VBPATH_s[80];
    FStr VBPATH(VBPATH_s, 80);
    VBPATH.fill();
    char MAPFILE_s[80];
    FStr MAPFILE(MAPFILE_s, 80);
    MAPFILE.fill();
    std::vector<double> SX_v((N - 1 + 1) * (NORB - 1 + 1));
    FArr<double, 2> SX(SX_v.data(), N, NORB);
    i64 IOMAP{};
    i64 K{};
    i64 IJ{};
    i64 NORB2{};
    i64 I_{};
    i64 IDERANK{};
    i64 ISTR{};
    i64 ISTR2{};
    i64 J{};
    i64 KK{};
    i64 KKJ{};
    i64 NODES{};
    i64 KT{};
    i64 IABCD{};
    i64 ITYPE{};
    i64 IDTHIS{};
    i64 IJVB{};
    i64 NPARITY{};
    i64 IDEN{};
    i64 IRANKL{};
    i64 IRANKH{};
    i64 NAGH{};
    i64 NAGL{};
    i64 NADDL{};
    i64 NADDH{};
    i64 IA{};
    i64 NADSTA{};
    i64 LX{};
    i64 NADD{};
    double CPARITY{};
    double CPA0{};
    double CPB0{};
    i64 LCRANK{};
    i64 IB{};
    i64 IC{};
    i64 ID{};
    i64 IW{};
    i64 IAI{};
    double DVALUE{};
    double D11PARITY{};
    double D11PAR{};
    double DXAG{};
    i64 JW{};
    i64 IBJ{};
    i64 IIAJIB{};
    i64 JSTR{};
    double VBHH0{};
    double VBGG0{};
    double VBSSN{};
    double S0{};
    i64 II{};
    double OVS{};
    static const char FMT_102[] = "(/,' MAP FILE IS: ',A80)";
    IOCtl io_;
    MAXNODE = (N + N * (N - 1) / 2) * N * NSTR;
    if (MAXNODE > 1000000L) MAXNODE = 1000000L;
    try {
        KTNODE_v.assign((5) * (MAXNODE), i64());
        KTNODE = FArr<i64, 2>(KTNODE_v.data(), 5, MAXNODE);
        IER = 0;
    } catch (std::bad_alloc&) {
        IER = 1;
    }
    if (IER != 0) {
        {
            Out iow_(6, nullptr, nullptr);
            iow_ << lit(" ALLOCATION FAILED. MAXNODE=");
            iow_ << MAXNODE;
            iow_ << lit("ERROR=");
            iow_ << IER;
        }
        ABORT0(lit("VBMATR01  "));
    }
    GETIOUNIT(lit("IOMAP   "), IOMAP);
    GETVBPATH(VBPATH);
    MAPNNS.assign(lit("MAP/MAP"));
    {
        Out iow_(sub(MAPNNS, 8, 9), lit("(I2.2)"), nullptr);
        iow_ << N;
    }
    {
        Out iow_(sub(MAPNNS, 10, 11), lit("(I2.2)"), nullptr);
        iow_ << NS;
    }
    K = 11;
    sub(MAPNNS, 12, 12).assign(lit("t"));
    K = 12;
    PATHST(MAPFILE, VBPATH, lit("/               "), MAPNNS, K);
    if (MEL != N || MSP != NS) {
        if (IPNT > 1) f_close(IOMAP, FStr());
        io_ = IOCtl();
        f_open_map(IOMAP, MAPFILE, io_);
        if (io_.err) goto L1112;
        goto L1111;
        L1112:;
        VBPATH.assign(lit("C:/VB2000NET/VB2000"));
        PATHST(MAPFILE, VBPATH, lit("/               "), MAPNNS, K);
        io_ = IOCtl();
        f_open_map(IOMAP, MAPFILE, io_);
        if (io_.err) goto L1113;
        goto L1111;
        L1113:;
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit("NO MAP FILE IS FOUND. THERE ARE TWO POSSIBILITIES");
        }
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit("1) THE JOB IS NOT RUNNING IN VB2000 DIRECTORY AND");
        }
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit("   VB2000PATH VARIABLE IS NOT SET ");
        }
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit("2) THE MAP FILE IS NOT AVAILABLE FOR THIS RELEASE");
        }
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit("   PLEASE CONTACT PROF. RODRIGO BITZER AT");
        }
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit("   BITZER@IQ.UFRJ.BR FOR HELP!");
        }
        ABRTVB();
        L1111:;
        {
            Out iow_(IOUTVB, FMT_102, nullptr);
            iow_ << MAPFILE;
        }
        FLUSH(IOUTVB);
        LOADMAP(IOMAP, N, NS, NTYPE, MAPINCORE, MVBM, LOOKTB.ptr(), NGRECD.ptr(), lv<i64>(MM));
        // loading may have moved the MAP block
        MAP = FArr<int32_t, 2>(vb2000::mapStore().data(), 3, MM);
        MSP = NS;
        MEL = N;
    } else {
        MAPFILE.assign(FStr(f_unit_name(IOMAP).c_str()));
        {
            Out iow_(IOUTVB, FMT_102, nullptr);
            iow_ << MAPFILE;
        }
        FLUSH(IOUTVB);
    }
    for (IJ = 1; IJ <= NSTR * (NSTR + 1) / 2; ++IJ) {
        SRVB(IJ) = 0.0e0;
        HRVB(IJ) = 0.0e0;
    }
    NORB2 = NORB * (NORB + 1) / 2;
    for (I_ = 1; I_ <= NORB2; ++I_) {
        DM1(I_) = 0.0e0;
    }
    for (I_ = 1; I_ <= NORB2 * (NORB2 + 1) / 2; ++I_) {
        DM2(I_) = 0.0e0;
    }
    parallel_nodes.setSizes({0, static_cast<size_t>(NSTR * (NSTR + 1) / 2), static_cast<size_t>(NORB2),
                             static_cast<size_t>(NORB2 * (NORB2 + 1) / 2)});
    IDERANK = 0;
    { const i64 hi206_ = NSTR;
      for (ISTR = 1; ISTR <= hi206_; ++ISTR) {
        ISTR2 = ISTR * (ISTR - 1) / 2;
        for (J = 1; J <= NORB; ++J) {
            for (K = 1; K <= N; ++K) {
                KK = NASTR(K, ISTR);
                if (KK > J) {
                    KKJ = IAA(KK) + J;
                } else {
                    KKJ = IAA(J) + KK;
                }
                SS(K, J) = SIJ(KKJ);
                SX(K, J) = SIJ(KKJ);
            }
        }
        if (NS == 0) {
            GSYMBO(N, NS, NASTR.ptr(), ISTR, KTNODE.ptr(), NODES, IDERANK, MAXNODE);
            auto run_nodes = [&](i64 KT_first, i64 KT_last, NodeWork& W) {
                // Private copies of everything the loop body assigns.
                double CPA0{};
                double CPARITY{};
                double CPB0{};
                double D11PAR{};
                double D11PARITY{};
                double DVALUE{};
                double DXAG{};
                i64 IA{};
                i64 IABCD{};
                i64 IAI{};
                i64 IB{};
                i64 IBJ{};
                i64 IC{};
                i64 ID{};
                i64 IDEN{};
                i64 IDTHIS{};
                i64 IIAJIB{};
                i64 IJVB{};
                i64 IRANKH{};
                i64 IRANKL{};
                i64 ITYPE{};
                i64 IW{};
                i64 I_{};
                i64 J{};
                i64 JW{};
                i64 KT{};
                i64 LCRANK{};
                i64 LX{};
                i64 NADD{};
                i64 NADDH{};
                i64 NADDL{};
                i64 NADSTA{};
                i64 NAGH{};
                i64 NAGL{};
                i64 NPARITY{};
                AlgebrantScratch& AG = *W.AG;
                FArr<i64, 1> NAG1(W.NAG1, 100);
                FArr<double, 1> SRVB(W.SRVB, Dim(1, 0));
                FArr<double, 1> HRVB(W.HRVB, Dim(1, 0));
                FArr<double, 1> DM1(W.DM1, Dim(1, 0));
                FArr<double, 1> DM2(W.DM2, Dim(1, 0));
                for (KT = KT_first; KT <= KT_last; ++KT) {
                    IABCD = KTNODE(1, KT);
                    ITYPE = KTNODE(2, KT);
                    IDTHIS = f_abs(KTNODE(3, KT));
                    IJVB = ISTR2 + IDTHIS;
                    NPARITY = 1;
                    if (KTNODE(3, KT) < 0) NPARITY = -1;
                    IDEN = KTNODE(5, KT);
                    IRANKL = LOOKTB(1, ITYPE);
                    IRANKH = LOOKTB(4, ITYPE);
                    if (IDEN != 1) {
                        NAGH = NGRECD(1, ITYPE);
                        NAGL = NGRECD(2, ITYPE);
                        if (IRANKL == 0) {
                            AG(1) = 1.0e0;
                            NAG1(1) = 1;
                        }
                        NAG1(IRANKH + 1) = NAG1(IRANKL + 1) + NAGL;
                        NADDL = NAG1(IRANKL + 1);
                        NADDH = NAG1(IRANKH + 1);
                        if (NADDH + NAGH > MSIZE) {
                            {
                                Out iow_(IOUTVB, nullptr, nullptr);
                                iow_ << lit("ARRAY AG OUT OF BOUNDARY, STOP");
                            }
                            {
                                Out iow_(IOUTVB, nullptr, nullptr);
                                iow_ << lit("TOTAL, AVAILABLE=");
                                iow_ << NADDH + NAGH;
                                iow_ << MSIZE;
                            }
                            ABRTVB();
                        }
                        IA = IABCD;
                        MAPADD(IOMAP, ITYPE, NADSTA, lv<i64>(MM));
                        AG.ensure(NADDH + NAGH);
                        LAPLACE(&AG(NADDL), &AG(NADDH), NAGH, IRANKH, &MAP(1, NADSTA), &SS(1, IA));
                        for (LX = 1; LX <= NAGH; ++LX) {
                            AG(NADDH - 1 + LX) = AG(NADDH - 1 + LX) * double(NPARITY);
                        }
                        NAG1(IRANKH + 2) = NAG1(IRANKH + 1) + NAGH;
                    } else {
                        NAGH = NGRECD(1, ITYPE);
                        NAGL = NGRECD(2, ITYPE);
                        if (IRANKL == 0) {
                            AG(1) = 1.0e0;
                            NAG1(1) = 1;
                        }
                        NADD = NAG1(IRANKL + 1) - 1;
                        CPARITY = CSTR(ISTR) * CSTR(IDTHIS) * double(NPARITY);
                        CPA0 = CSTR(ISTR) * double(NPARITY);
                        CPB0 = CSTR(IDTHIS) * double(NPARITY);
                        if (ISTR != IDTHIS) {
                            CPARITY = CPARITY + CPARITY;
                            CPA0 = CPA0 + CPA0;
                            CPB0 = CPB0 + CPB0;
                        }
                        IA = IABCD;
                        LCRANK = IRANKH - IRANKL;
                        IA = 0;
                        IB = 0;
                        IC = 0;
                        ID = 0;
                        if (LCRANK >= 4) {
                            ID = IABCD / NPK3;
                            IABCD = IABCD - ID * NPK3;
                        }
                        if (LCRANK >= 3) {
                            IC = IABCD / NPK2;
                            IABCD = IABCD - IC * NPK2;
                        }
                        if (LCRANK >= 2) {
                            IB = IABCD / NPK1;
                        }
                        IA = IABCD - IB * NPK1;
                        MAPADD(IOMAP, ITYPE, NADSTA, lv<i64>(MM));
                        LX = NADSTA - 1;
                        { const i64 hi207_ = N;
                          for (IW = 1; IW <= hi207_; ++IW) {
                            I_ = NASTR(IW, ISTR);
                            if (I_ > IA) {
                                IAI = IAA(I_) + IA;
                            } else {
                                IAI = IAA(IA) + I_;
                            }
                            if (LCRANK == 1) {
                                LX = LX + 1;
                                DVALUE = OVM(65 + MAP(2, LX));
                                D11PARITY = DVALUE * CPARITY;
                                D11PAR = DVALUE * double(NPARITY);
                                DXAG = D11PARITY * AG(NADD + MAP(3, LX));
                                DM1(IAI) = DM1(IAI) + DXAG;
                                SRVB(IJVB) = SRVB(IJVB) + D11PAR * AG(NADD + MAP(3, LX)) * SIJ(IAI);
                                HRVB(IJVB) = HRVB(IJVB) + D11PAR * AG(NADD + MAP(3, LX)) * HIJ(IAI);
                            } else {
                                { const i64 hi208_ = N;
                                  for (JW = 1; JW <= hi208_; ++JW) {
                                    if (JW == IW) goto L120;
                                    J = NASTR(JW, ISTR);
                                    if (J > IB) {
                                        IBJ = IAA(J) + IB;
                                    } else {
                                        IBJ = IAA(IB) + J;
                                    }
                                    if (LCRANK == 2) {
                                        LX = LX + 1;
                                        DVALUE = OVM(65 + MAP(2, LX));
                                        D11PARITY = DVALUE * CPARITY;
                                        D11PAR = DVALUE * double(NPARITY);
                                        DXAG = D11PARITY * AG(NADD + MAP(3, LX));
                                        if (IAI > IBJ) {
                                            IIAJIB = IAA(IAI) + IBJ;
                                        } else {
                                            IIAJIB = IAA(IBJ) + IAI;
                                        }
                                        DM2(IIAJIB) = DM2(IIAJIB) + DXAG;
                                        HRVB(IJVB) = HRVB(IJVB) + D11PAR * AG(NADD + MAP(3, LX)) * GIJKL(IIAJIB);
                                    } else {
                                        {
                                            Out iow_(IOUTVB, nullptr, nullptr);
                                            iow_ << lit("WRONG DATA, STOP");
                                        }
                                        ABRTVB();
                                    }
                                    L120:;
                                }
                                }
                            }
                        }
                        }
                    }
                }
            };
            parallel_nodes.run("VBMATR singlet", KTNODE.ptr(), NODES, LOOKTB.ptr(), NGRECD.ptr(), MAPINCORE == 1, main_work, run_nodes);
        } else {
            for (JSTR = 1; JSTR <= ISTR; ++JSTR) {
                GSYMBO(N, NS, &NASTR(1, JSTR), lv<i64>(1), KTNODE.ptr(), NODES, IDERANK, MAXNODE);
                auto run_nodes = [&](i64 KT_first, i64 KT_last, NodeWork& W) {
                    // Private copies of everything the loop body assigns.
                    double CPA0{};
                    double CPARITY{};
                    double CPB0{};
                    double D11PAR{};
                    double D11PARITY{};
                    double DVALUE{};
                    double DXAG{};
                    i64 IA{};
                    i64 IABCD{};
                    i64 IAI{};
                    i64 IB{};
                    i64 IBJ{};
                    i64 IC{};
                    i64 ID{};
                    i64 IDEN{};
                    i64 IDTHIS{};
                    i64 IIAJIB{};
                    i64 IJVB{};
                    i64 IRANKH{};
                    i64 IRANKL{};
                    i64 ITYPE{};
                    i64 IW{};
                    i64 I_{};
                    i64 J{};
                    i64 JW{};
                    i64 KT{};
                    i64 LCRANK{};
                    i64 LX{};
                    i64 NADD{};
                    i64 NADDH{};
                    i64 NADDL{};
                    i64 NADSTA{};
                    i64 NAGH{};
                    i64 NAGL{};
                    i64 NPARITY{};
                    AlgebrantScratch& AG = *W.AG;
                    FArr<i64, 1> NAG1(W.NAG1, 100);
                    FArr<double, 1> SRVB(W.SRVB, Dim(1, 0));
                    FArr<double, 1> HRVB(W.HRVB, Dim(1, 0));
                    FArr<double, 1> DM1(W.DM1, Dim(1, 0));
                    FArr<double, 1> DM2(W.DM2, Dim(1, 0));
                    for (KT = KT_first; KT <= KT_last; ++KT) {
                        IABCD = KTNODE(1, KT);
                        ITYPE = KTNODE(2, KT);
                        IDTHIS = JSTR;
                        IJVB = ISTR2 + IDTHIS;
                        NPARITY = 1;
                        if (KTNODE(3, KT) < 0) NPARITY = -1;
                        IDEN = KTNODE(5, KT);
                        IRANKL = LOOKTB(1, ITYPE);
                        IRANKH = LOOKTB(4, ITYPE);
                        if (IDEN != 1) {
                            NAGH = NGRECD(1, ITYPE);
                            NAGL = NGRECD(2, ITYPE);
                            if (IRANKL == 0) {
                                AG(1) = 1.0e0;
                                NAG1(1) = 1;
                            }
                            NAG1(IRANKH + 1) = NAG1(IRANKL + 1) + NAGL;
                            NADDL = NAG1(IRANKL + 1);
                            NADDH = NAG1(IRANKH + 1);
                            if (NADDH + NAGH > MSIZE) {
                                {
                                    Out iow_(IOUTVB, nullptr, nullptr);
                                    iow_ << lit("ARRAY AG OUT OF BOUNDARY, STOP");
                                }
                                {
                                    Out iow_(IOUTVB, nullptr, nullptr);
                                    iow_ << lit("TOTAL, AVAILABLE=");
                                    iow_ << NADDH + NAGH;
                                    iow_ << MSIZE;
                                }
                                ABRTVB();
                            }
                            IA = IABCD;
                            MAPADD(IOMAP, ITYPE, NADSTA, lv<i64>(MM));
                            AG.ensure(NADDH + NAGH);
                            LAPLACE(&AG(NADDL), &AG(NADDH), NAGH, IRANKH, &MAP(1, NADSTA), &SS(1, IA));
                            for (LX = 1; LX <= NAGH; ++LX) {
                                AG(NADDH - 1 + LX) = AG(NADDH - 1 + LX) * double(NPARITY);
                            }
                            NAG1(IRANKH + 2) = NAG1(IRANKH + 1) + NAGH;
                        } else {
                            NAGH = NGRECD(1, ITYPE);
                            NAGL = NGRECD(2, ITYPE);
                            if (IRANKL == 0) {
                                AG(1) = 1.0e0;
                                NAG1(1) = 1;
                            }
                            NADD = NAG1(IRANKL + 1) - 1;
                            CPARITY = CSTR(ISTR) * CSTR(IDTHIS) * double(NPARITY);
                            CPA0 = CSTR(ISTR) * double(NPARITY);
                            CPB0 = CSTR(IDTHIS) * double(NPARITY);
                            if (ISTR != IDTHIS) {
                                CPARITY = CPARITY + CPARITY;
                                CPA0 = CPA0 + CPA0;
                                CPB0 = CPB0 + CPB0;
                            }
                            IA = IABCD;
                            LCRANK = IRANKH - IRANKL;
                            IA = 0;
                            IB = 0;
                            IC = 0;
                            ID = 0;
                            if (LCRANK >= 4) {
                                ID = IABCD / NPK3;
                                IABCD = IABCD - ID * NPK3;
                            }
                            if (LCRANK >= 3) {
                                IC = IABCD / NPK2;
                                IABCD = IABCD - IC * NPK2;
                            }
                            if (LCRANK >= 2) {
                                IB = IABCD / NPK1;
                            }
                            IA = IABCD - IB * NPK1;
                            MAPADD(IOMAP, ITYPE, NADSTA, lv<i64>(MM));
                            LX = NADSTA - 1;
                            { const i64 hi209_ = N;
                              for (IW = 1; IW <= hi209_; ++IW) {
                                I_ = NASTR(IW, ISTR);
                                if (I_ > IA) {
                                    IAI = IAA(I_) + IA;
                                } else {
                                    IAI = IAA(IA) + I_;
                                }
                                if (LCRANK == 1) {
                                    LX = LX + 1;
                                    DVALUE = OVM(65 + MAP(2, LX));
                                    D11PARITY = DVALUE * CPARITY;
                                    D11PAR = DVALUE * double(NPARITY);
                                    DXAG = D11PARITY * AG(NADD + MAP(3, LX));
                                    DM1(IAI) = DM1(IAI) + DXAG;
                                    SRVB(IJVB) = SRVB(IJVB) + D11PAR * AG(NADD + MAP(3, LX)) * SIJ(IAI);
                                    HRVB(IJVB) = HRVB(IJVB) + D11PAR * AG(NADD + MAP(3, LX)) * HIJ(IAI);
                                } else {
                                    { const i64 hi210_ = N;
                                      for (JW = 1; JW <= hi210_; ++JW) {
                                        if (JW == IW) goto L125;
                                        J = NASTR(JW, ISTR);
                                        if (J > IB) {
                                            IBJ = IAA(J) + IB;
                                        } else {
                                            IBJ = IAA(IB) + J;
                                        }
                                        if (LCRANK == 2) {
                                            LX = LX + 1;
                                            DVALUE = OVM(65 + MAP(2, LX));
                                            D11PARITY = DVALUE * CPARITY;
                                            D11PAR = DVALUE * double(NPARITY);
                                            DXAG = D11PARITY * AG(NADD + MAP(3, LX));
                                            if (IAI > IBJ) {
                                                IIAJIB = IAA(IAI) + IBJ;
                                            } else {
                                                IIAJIB = IAA(IBJ) + IAI;
                                            }
                                            DM2(IIAJIB) = DM2(IIAJIB) + DXAG;
                                            HRVB(IJVB) = HRVB(IJVB) + D11PAR * AG(NADD + MAP(3, LX)) * GIJKL(IIAJIB);
                                        } else {
                                            {
                                                Out iow_(IOUTVB, nullptr, nullptr);
                                                iow_ << lit("WRONG DATA, STOP");
                                            }
                                            ABRTVB();
                                        }
                                        L125:;
                                    }
                                    }
                                }
                            }
                            }
                        }
                    }
                };
                parallel_nodes.run("VBMATR spin", KTNODE.ptr(), NODES, LOOKTB.ptr(), NGRECD.ptr(), MAPINCORE == 1, main_work, run_nodes);
            }
        }
    }
    }
    parallel_nodes.reduce(nullptr, SRVB.ptr(), HRVB.ptr(), DM1.ptr(), DM2.ptr());
    for (IJ = 1; IJ <= NSTR * (NSTR + 1) / 2; ++IJ) {
        SRVB(IJ) = SRVB(IJ) / double(N);
    }
    VBHH0 = 0.0e0;
    VBGG0 = 0.0e0;
    VBSSN = 0.0e0;
    for (I_ = 1; I_ <= NORB2; ++I_) {
        VBHH0 = VBHH0 + DM1(I_) * HIJ(I_);
        VBSSN = VBSSN + DM1(I_) * SIJ(I_);
    }
    for (I_ = 1; I_ <= NORB2 * (NORB2 + 1) / 2; ++I_) {
        VBGG0 = VBGG0 + DM2(I_) * GIJKL(I_);
    }
    S0 = VBSSN / double(N);
    E0 = (VBHH0 + VBGG0) / S0;
    for (I_ = 1; I_ <= NORB; ++I_) {
        II = I_ * (I_ - 1) / 2;
        for (J = 1; J <= I_ - 1; ++J) {
            DM1(II + J) = DM1(II + J) * 0.5e0;
        }
    }
    OVS = 1.0e0 / S0;
    for (I_ = 1; I_ <= NORB2; ++I_) {
        DM1(I_) = DM1(I_) * OVS;
    }
    for (I_ = 1; I_ <= NORB2 * (NORB2 + 1) / 2; ++I_) {
        DM2(I_) = DM2(I_) * OVS;
    }
    KTNODE_v.clear(); KTNODE_v.shrink_to_fit(); KTNODE = FArr<i64, 2>(nullptr, Dim(1,0), Dim(1,0));
    IER = 0;
    if (IER != 0) {
        {
            Out iow_(6, nullptr, nullptr);
            iow_ << lit(" DEALLOCATION FAILED. ERROR=");
            iow_ << IER;
        }
        ABORT0(lit("VBMATR02  "));
    }
    return;
}

void VBHESS(i64& __restrict__ N, i64& __restrict__ NSPIN, i64& __restrict__ NSTR, i64* __restrict__ NASTR_p, double* __restrict__ CSTR_p, i64& __restrict__ NORB, i64& __restrict__ NBRIL, i64* __restrict__ NBTAB_p, i64* __restrict__ NOTAB_p, double* __restrict__ SIJ_p, double* __restrict__ HIJ_p, double* __restrict__ GIJKL_p, double* __restrict__ SRVB_p, double* __restrict__ HRVB_p, double* __restrict__ DM1_p, double* __restrict__ DM2_p, double* __restrict__ DENSTY_p, double* __restrict__ HESS_p, double* __restrict__ SS_p, double* __restrict__ DEVE_p, i64& __restrict__ IDERANK, double& __restrict__ E0, i64& __restrict__ MSIZE) {
    constexpr i64 MAXNB2 = 100000L;
    const i64 MM = vb2000::mapRecordLimit();
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    i64& NTYPE = cb_LTAB.NTYPE;
    i64& MAPINCORE = cb_LTAB.MAPINCORE;
    i64& MEL = cb_LTAB.MEL;
    i64& MSP = cb_LTAB.MSP;
    FArr<i64, 2> LOOKTB(cb_LTAB.LOOKTB, 6, 100);
    FArr<i64, 2> NGRECD(cb_LTAB.NGRECD, 4, 100);
    FArr<int32_t, 2> MAP(vb2000::mapStore().data(), 3, MM);
    FArr<i64, 1> NALG(cb_MAP.NALG, 100);
    FArr<i64, 1> NRE(cb_MAP.NRE, 100);
    FArr<i64, 1> NAG1(cb_MAP.NAG1, 100);
    i64& MVBM = cb_MAP.MVBM;
    i64& NPK1 = cb_AGCODE.NPK1;
    i64& NPK2 = cb_AGCODE.NPK2;
    i64& NPK3 = cb_AGCODE.NPK3;
    FArr<double, 1> OVM(cb_INVERS.OVM, 129);
    FArr<i64, 1> IAA(cb_IAA.IA, 100000L);
    FArr<i64, 2> NASTR(NASTR_p, N, Dim(1, 0));
    FArr<double, 1> CSTR(CSTR_p, Dim(1, 0));
    FArr<i64, 2> NBTAB(NBTAB_p, NORB, Dim(1, 0));
    FArr<i64, 2> NOTAB(NOTAB_p, NORB, Dim(1, 0));
    FArr<double, 1> SIJ(SIJ_p, Dim(1, 0));
    FArr<double, 1> HIJ(HIJ_p, Dim(1, 0));
    FArr<double, 1> GIJKL(GIJKL_p, Dim(1, 0));
    FArr<double, 1> SRVB(SRVB_p, Dim(1, 0));
    FArr<double, 1> HRVB(HRVB_p, Dim(1, 0));
    FArr<double, 1> DM1(DM1_p, Dim(1, 0));
    FArr<double, 1> DM2(DM2_p, Dim(1, 0));
    FArr<double, 1> DENSTY(DENSTY_p, Dim(1, 0));
    FArr<double, 1> HESS(HESS_p, Dim(1, 0));
    FArr<double, 2> SS(SS_p, N, NORB);
    AlgebrantScratch AG(MSIZE);
    ParallelNodes parallel_nodes(MSIZE, 4);
    ParallelRows parallel_rows;
    NodeWork main_work;
    main_work.AG = &AG;
    main_work.NAG1 = NAG1.ptr();
    main_work.DENSTY = DENSTY.ptr();
    main_work.SRVB = SRVB.ptr();
    main_work.HRVB = HRVB.ptr();
    FArr<double, 1> DEVE(DEVE_p, Dim(1, 0));
    std::vector<i64> KTNODE_v;
    FArr<i64, 2> KTNODE(nullptr, Dim(1,0), Dim(1,0));
    i64 IER{};
    i64 MAXNODE{};
    i64 INDXW_s[100];
    FArr<i64, 1> INDXW(INDXW_s, 100);
    static i64 IJMAP_s[200000];
    FArr<i64, 2> IJMAP(IJMAP_s, 2, MAXNB2);
    double DEVS_s[1000];
    FArr<double, 1> DEVS(DEVS_s, 1000);
    i64 NVAR{};
    i64 IJ{};
    i64 MLAST{};
    i64 NORB2{};
    i64 NORB3{};
    i64 I_{};
    i64 J{};
    i64 N1SD{};
    i64 N1HD{};
    i64 N2SD{};
    i64 N2HD{};
    i64 N3SD{};
    i64 M1SD{};
    i64 M1HD{};
    i64 M2SD{};
    i64 ISTR{};
    i64 ISTR2{};
    i64 K{};
    i64 KK{};
    i64 KKJ{};
    i64 NODES{};
    i64 KT{};
    i64 IABCD{};
    i64 ITYPE{};
    i64 IDTHIS{};
    i64 IJVB{};
    i64 NPARITY{};
    i64 IDEN{};
    i64 IRANKL{};
    i64 IRANKH{};
    i64 NAGH{};
    i64 NAGL{};
    i64 NADDL{};
    i64 NADDH{};
    i64 MAGSIZE{};
    i64 IA{};
    i64 IOMAP{};
    i64 NADSTA{};
    i64 LX{};
    i64 NADD{};
    i64 ISQ1{};
    i64 JSQ1{};
    i64 ISQ2{};
    i64 JSQ2{};
    double CPARITY{};
    double CPA0{};
    double CPB0{};
    i64 LCRANK{};
    i64 IB{};
    i64 IC{};
    i64 ID{};
    i64 IW{};
    i64 IAI{};
    double DVALUE{};
    double D11PARITY{};
    double CPA{};
    double CPB{};
    double D11PAR{};
    double DXAG{};
    double CPAG{};
    double CPBG{};
    double SSSS{};
    double HHHH{};
    i64 JW{};
    i64 IBJ{};
    i64 IIAJIB{};
    double GGGG{};
    i64 KW{};
    i64 ICK{};
    i64 IIAKIC{};
    i64 JIBKIC{};
    i64 N3{};
    i64 LW{};
    i64 L{};
    i64 IDL{};
    i64 KICLID{};
    i64 JIBLID{};
    i64 IIALID{};
    i64 JSTR{};
    double VBHH0{};
    double VBGG0{};
    double VBSSN{};
    double S0{};
    i64 KA{};
    i64 KB{};
    i64 IAK{};
    i64 IBK{};
    i64 KC{};
    i64 KD{};
    i64 IKBCD{};
    i64 IAKCD{};
    i64 IDK{};
    i64 IABKD{};
    i64 IABCK{};
    double OVS{};
    i64 LB{};
    i64 KL{};
    i64 KLAB{};
    i64 LC{};
    i64 LD{};
    i64 ICL{};
    i64 IAKCL{};
    i64 IAKLD{};
    i64 IKBCL{};
    i64 IKBLD{};
    i64 IKLCD{};
    i64 IABKL{};
    i64 KLAC{};
    i64 KLAD{};
    i64 KLBC{};
    i64 KLBD{};
    i64 KLCD{};
    i64 N3SDIJK{};
    i64 JC{};
    i64 JD{};
    i64 KE{};
    i64 KF{};
    i64 LIA{};
    i64 LIB{};
    i64 LJC{};
    i64 LJD{};
    i64 LKE{};
    i64 LKF{};
    i64 L2A{};
    i64 L2B{};
    i64 L2C{};
    i64 L2D{};
    i64 L2E{};
    i64 L2F{};
    i64 IAL{};
    i64 IBL{};
    i64 JCL{};
    i64 JDL{};
    i64 KEL{};
    i64 KFL{};
    i64 LBCD{};
    i64 LACD{};
    i64 LABD{};
    i64 LABC{};
    i64 LBEF{};
    i64 LAEF{};
    i64 LABF{};
    i64 LABE{};
    i64 LDEF{};
    i64 LCEF{};
    i64 LCDF{};
    i64 LCDE{};
    double GLBCD{};
    double GLACD{};
    double GLABD{};
    double GLABC{};
    double GLBEF{};
    double GLAEF{};
    double GLABF{};
    double GLABE{};
    double GLDEF{};
    double GLCEF{};
    double GLCDE{};
    double GLCDF{};
    i64 M{};
    i64 MIA{};
    i64 MIB{};
    i64 MJC{};
    i64 MJD{};
    i64 MKE{};
    i64 MKF{};
    i64 M2A{};
    i64 M2B{};
    i64 M2C{};
    i64 M2D{};
    i64 M2E{};
    i64 M2F{};
    i64 IAM{};
    i64 IBM{};
    i64 JCM{};
    i64 JDM{};
    i64 KEM{};
    i64 KFM{};
    i64 L2AM2E{};
    i64 L2AM2F{};
    i64 L2BM2E{};
    i64 L2BM2F{};
    i64 L2CM2E{};
    i64 L2CM2F{};
    i64 L2DM2E{};
    i64 L2DM2F{};
    i64 L2AM2C{};
    i64 L2AM2D{};
    i64 L2BM2C{};
    i64 L2BM2D{};
    i64 L2EM2C{};
    i64 L2EM2D{};
    i64 L2FM2C{};
    i64 L2FM2D{};
    i64 L2CM2A{};
    i64 L2CM2B{};
    i64 L2DM2A{};
    i64 L2DM2B{};
    i64 L2EM2A{};
    i64 L2EM2B{};
    i64 L2FM2A{};
    i64 L2FM2B{};
    i64 LSQI{};
    i64 LLKA{};
    i64 LLKB{};
    i64 NORB4{};
    i64 LSQ2{};
    i64 LL{};
    i64 II{};
    i64 IIJJ{};
    MAXNODE = N + N * (N - 1) / 2;
    if (IDERANK > 0) MAXNODE = MAXNODE + N * (N - 1) * (N - 2) / 6;
    if (IDERANK > 1) MAXNODE = MAXNODE + N * (N - 1) * (N - 2) * (N - 3) / 24;
    MAXNODE = MAXNODE * N * NSTR;
    if (MAXNODE > 1000000L) MAXNODE = 1000000L;
    try {
        KTNODE_v.assign((5) * (MAXNODE), i64());
        KTNODE = FArr<i64, 2>(KTNODE_v.data(), 5, MAXNODE);
        IER = 0;
    } catch (std::bad_alloc&) {
        IER = 1;
    }
    if (IER != 0) {
        {
            Out iow_(6, nullptr, nullptr);
            iow_ << lit(" ALLOCATION FAILED. MAXNODE=");
            iow_ << MAXNODE;
            iow_ << lit("ERROR=");
            iow_ << IER;
        }
        ABORT0(lit("VBHESS01  "));
    }
    NVAR = NBRIL + NSTR;
    for (IJ = 1; IJ <= NSTR * (NSTR + 1) / 2; ++IJ) {
        SRVB(IJ) = 0.0e0;
        HRVB(IJ) = 0.0e0;
    }
    if (IDERANK >= 2) {
        for (IJ = 1; IJ <= NVAR * (NVAR + 1) / 2; ++IJ) {
            HESS(IJ) = 0.0e0;
        }
    }
    MLAST = NORB * (NORB + 1) / 2;
    if (IDERANK > 0) {
        NORB2 = NORB * (NORB + 1) / 2;
        INDXW(1) = NORB2;
        INDXW(2) = NORB2;
        INDXW(3) = NORB2;
        NORB3 = 1;
        if (N > 2) SETINXN(lv<i64>(3), INDXW.ptr(), NORB3);
        if (NVAR > 1000 || IAA(NORB + 1) > MAXNB2) {
            {
                Out iow_(IOUTVB, nullptr, nullptr);
                iow_ << lit("NVAR = ");
                iow_ << NVAR;
            }
            {
                Out iow_(IOUTVB, nullptr, nullptr);
                iow_ << lit("NORB = ");
                iow_ << NORB;
            }
            {
                Out iow_(IOUTVB, nullptr, nullptr);
                iow_ << lit("NBRIL = ");
                iow_ << NBRIL;
            }
            {
                Out iow_(IOUTVB, nullptr, nullptr);
                iow_ << lit("OUT OF BOUNDARY IN HESSAN, STOP");
            }
            ABRTVB();
        }
        for (I_ = 1; I_ <= NVAR; ++I_) {
            DEVS(I_) = 0.0e0;
            DEVE(I_) = 0.0e0;
        }
        IJ = 0;
        for (I_ = 1; I_ <= NORB; ++I_) {
            for (J = 1; J <= I_; ++J) {
                IJ = IJ + 1;
                IJMAP(1, IJ) = I_;
                IJMAP(2, IJ) = J;
            }
        }
    }
    N1SD = 0;
    N1HD = N1SD + NORB2;
    N2SD = N1HD + NORB2;
    N2HD = N2SD + NORB2 * (NORB2 + 1) / 2;
    N3SD = N2HD + NORB2 * (NORB2 + 1) / 2;
    M1SD = N3SD + NORB3;
    M1HD = M1SD + NORB2 * NSTR;
    M2SD = M1HD + NORB2 * NSTR;
    MLAST = M2SD + NORB2 * (NORB2 + 1) * NSTR / 2;
    for (I_ = 1; I_ <= MLAST; ++I_) {
        DENSTY(I_) = 0.0e0;
    }
    parallel_nodes.setSizes({static_cast<size_t>(MLAST), static_cast<size_t>(NSTR * (NSTR + 1) / 2), 0, 0});
    parallel_rows.setSize(static_cast<size_t>(NVAR * (NVAR + 1) / 2));
    if (MVBM > 0) goto L150;
    { const i64 hi211_ = NSTR;
      for (ISTR = 1; ISTR <= hi211_; ++ISTR) {
        ISTR2 = ISTR * (ISTR - 1) / 2;
        for (J = 1; J <= NORB; ++J) {
            for (K = 1; K <= N; ++K) {
                KK = NASTR(K, ISTR);
                if (KK > J) {
                    KKJ = IAA(KK) + J;
                } else {
                    KKJ = IAA(J) + KK;
                }
                SS(K, J) = SIJ(KKJ);
            }
        }
        if (NSPIN == 0) {
            GSYMBO(N, NSPIN, NASTR.ptr(), ISTR, KTNODE.ptr(), NODES, IDERANK, MAXNODE);
            auto run_nodes = [&](i64 KT_first, i64 KT_last, NodeWork& W) {
                // Private copies of everything the loop body assigns.
                double CPA{};
                double CPA0{};
                double CPAG{};
                double CPARITY{};
                double CPB{};
                double CPB0{};
                double CPBG{};
                double D11PAR{};
                double D11PARITY{};
                double DVALUE{};
                double DXAG{};
                double GGGG{};
                double HHHH{};
                i64 IA{};
                i64 IABCD{};
                i64 IAI{};
                i64 IB{};
                i64 IBJ{};
                i64 IC{};
                i64 ICK{};
                i64 ID{};
                i64 IDEN{};
                i64 IDL{};
                i64 IDTHIS{};
                i64 IIAJIB{};
                i64 IIAKIC{};
                i64 IIALID{};
                i64 IJVB{};
                i64 IOMAP{};
                i64 IRANKH{};
                i64 IRANKL{};
                i64 ISQ1{};
                i64 ISQ2{};
                i64 ITYPE{};
                i64 IW{};
                i64 I_{};
                i64 J{};
                i64 JIBKIC{};
                i64 JIBLID{};
                i64 JSQ1{};
                i64 JSQ2{};
                i64 JW{};
                i64 K{};
                i64 KICLID{};
                i64 KT{};
                i64 KW{};
                i64 L{};
                i64 LCRANK{};
                i64 LW{};
                i64 LX{};
                i64 MAGSIZE{};
                i64 N3{};
                i64 NADD{};
                i64 NADDH{};
                i64 NADDL{};
                i64 NADSTA{};
                i64 NAGH{};
                i64 NAGL{};
                i64 NPARITY{};
                double SSSS{};
                i64 INDXW_s[100];
                FArr<i64, 1> INDXW(INDXW_s, 100);
                AlgebrantScratch& AG = *W.AG;
                FArr<i64, 1> NAG1(W.NAG1, 100);
                FArr<double, 1> SRVB(W.SRVB, Dim(1, 0));
                FArr<double, 1> HRVB(W.HRVB, Dim(1, 0));
                FArr<double, 1> DENSTY(W.DENSTY, Dim(1, 0));
                for (KT = KT_first; KT <= KT_last; ++KT) {
                    IABCD = KTNODE(1, KT);
                    ITYPE = KTNODE(2, KT);
                    IDTHIS = f_abs(KTNODE(3, KT));
                    IJVB = ISTR2 + IDTHIS;
                    NPARITY = 1;
                    if (KTNODE(3, KT) < 0) NPARITY = -1;
                    IDEN = KTNODE(5, KT);
                    IRANKL = LOOKTB(1, ITYPE);
                    IRANKH = LOOKTB(4, ITYPE);
                    if (IDEN != 1) {
                        NAGH = NGRECD(1, ITYPE);
                        NAGL = NGRECD(2, ITYPE);
                        if (IRANKL == 0) {
                            AG(1) = 1.0e0;
                            NAG1(1) = 1;
                        }
                        NAG1(IRANKH + 1) = NAG1(IRANKL + 1) + NAGL;
                        NADDL = NAG1(IRANKL + 1);
                        NADDH = NAG1(IRANKH + 1);
                        if (NADDH + NAGH > MAGSIZE) MAGSIZE = NADDH + NAGH;
                        if (NADDH + NAGH > MSIZE) {
                            {
                                Out iow_(IOUTVB, nullptr, nullptr);
                                iow_ << lit("ARRAY AG OUT OF BOUNDARY, STOP");
                            }
                            ABRTVB();
                        }
                        IA = IABCD;
                        GETIOUNIT(lit("IOMAP   "), IOMAP);
                        MAPADD(IOMAP, ITYPE, NADSTA, lv<i64>(MM));
                        AG.ensure(NADDH + NAGH);
                        LAPLACE(&AG(NADDL), &AG(NADDH), NAGH, IRANKH, &MAP(1, NADSTA), &SS(1, IA));
                        for (LX = 1; LX <= NAGH; ++LX) {
                            AG(NADDH - 1 + LX) = AG(NADDH - 1 + LX) * double(NPARITY);
                        }
                        NAG1(IRANKH + 2) = NAG1(IRANKH + 1) + NAGH;
                    } else {
                        NAGH = NGRECD(1, ITYPE);
                        NAGL = NGRECD(2, ITYPE);
                        if (IRANKL == 0) {
                            AG(1) = 1.0e0;
                            NAG1(1) = 1;
                        }
                        NADD = NAG1(IRANKL + 1) - 1;
                        ISQ1 = (ISTR - 1) * NORB2;
                        JSQ1 = (IDTHIS - 1) * NORB2;
                        ISQ2 = (ISTR - 1) * NORB2 * (NORB2 + 1) / 2;
                        JSQ2 = (IDTHIS - 1) * NORB2 * (NORB2 + 1) / 2;
                        CPARITY = CSTR(ISTR) * CSTR(IDTHIS) * double(NPARITY);
                        CPA0 = CSTR(ISTR) * double(NPARITY);
                        CPB0 = CSTR(IDTHIS) * double(NPARITY);
                        if (ISTR != IDTHIS) {
                            CPARITY = CPARITY + CPARITY;
                            CPA0 = CPA0 + CPA0;
                            CPB0 = CPB0 + CPB0;
                        }
                        IA = IABCD;
                        LCRANK = IRANKH - IRANKL;
                        IA = 0;
                        IB = 0;
                        IC = 0;
                        ID = 0;
                        if (LCRANK >= 4) {
                            ID = IABCD / NPK3;
                            IABCD = IABCD - ID * NPK3;
                        }
                        if (LCRANK >= 3) {
                            IC = IABCD / NPK2;
                            IABCD = IABCD - IC * NPK2;
                        }
                        if (LCRANK >= 2) {
                            IB = IABCD / NPK1;
                        }
                        IA = IABCD - IB * NPK1;
                        MAPADD(IOMAP, ITYPE, NADSTA, lv<i64>(MM));
                        LX = NADSTA - 1;
                        { const i64 hi212_ = N;
                          for (IW = 1; IW <= hi212_; ++IW) {
                            I_ = NASTR(IW, ISTR);
                            if (I_ > IA) {
                                IAI = IAA(I_) + IA;
                            } else {
                                IAI = IAA(IA) + I_;
                            }
                            if (LCRANK == 1) {
                                LX = LX + 1;
                                DVALUE = 1.0e0 / double(MAP(2, LX));
                                D11PARITY = DVALUE * CPARITY;
                                CPA = CPA0 * DVALUE;
                                CPB = CPB0 * DVALUE;
                                D11PAR = DVALUE * double(NPARITY);
                                DXAG = D11PARITY * AG(NADD + MAP(3, LX));
                                CPAG = CPA * AG(NADD + MAP(3, LX));
                                CPBG = CPB * AG(NADD + MAP(3, LX));
                                DENSTY(N1SD + IAI) = DENSTY(N1SD + IAI) + DXAG;
                                DENSTY(M1SD + ISQ1 + IAI) = DENSTY(M1SD + ISQ1 + IAI) + CPBG;
                                DENSTY(M1SD + JSQ1 + IAI) = DENSTY(M1SD + JSQ1 + IAI) + CPAG;
                                SSSS = AG(NADD + MAP(3, LX)) * SIJ(IAI);
                                HHHH = AG(NADD + MAP(3, LX)) * HIJ(IAI);
                                SRVB(IJVB) = SRVB(IJVB) + SSSS * D11PAR;
                                HRVB(IJVB) = HRVB(IJVB) + HHHH * D11PAR;
                            } else {
                                { const i64 hi213_ = N;
                                  for (JW = 1; JW <= hi213_; ++JW) {
                                    if (JW == IW) goto L120;
                                    J = NASTR(JW, ISTR);
                                    if (J > IB) {
                                        IBJ = IAA(J) + IB;
                                    } else {
                                        IBJ = IAA(IB) + J;
                                    }
                                    if (LCRANK == 2) {
                                        LX = LX + 1;
                                        DVALUE = OVM(65 + MAP(2, LX));
                                        D11PARITY = DVALUE * CPARITY;
                                        CPA = CPA0 * DVALUE;
                                        CPB = CPB0 * DVALUE;
                                        D11PAR = DVALUE * double(NPARITY);
                                        DXAG = D11PARITY * AG(NADD + MAP(3, LX));
                                        CPAG = CPA * AG(NADD + MAP(3, LX));
                                        CPBG = CPB * AG(NADD + MAP(3, LX));
                                        if (IAI > IBJ) {
                                            IIAJIB = IAA(IAI) + IBJ;
                                        } else {
                                            IIAJIB = IAA(IBJ) + IAI;
                                        }
                                        DENSTY(N2SD + IIAJIB) = DENSTY(N2SD + IIAJIB) + DXAG;
                                        DENSTY(M2SD + ISQ2 + IIAJIB) = DENSTY(M2SD + ISQ2 + IIAJIB) + CPBG;
                                        DENSTY(M2SD + JSQ2 + IIAJIB) = DENSTY(M2SD + JSQ2 + IIAJIB) + CPAG;
                                        DENSTY(N1HD + IAI) = DENSTY(N1HD + IAI) + DXAG * HIJ(IBJ);
                                        DENSTY(N1HD + IBJ) = DENSTY(N1HD + IBJ) + DXAG * HIJ(IAI);
                                        DENSTY(M1HD + ISQ1 + IAI) = DENSTY(M1HD + ISQ1 + IAI) + CPBG * HIJ(IBJ);
                                        DENSTY(M1HD + ISQ1 + IBJ) = DENSTY(M1HD + ISQ1 + IBJ) + CPBG * HIJ(IAI);
                                        DENSTY(M1HD + JSQ1 + IAI) = DENSTY(M1HD + JSQ1 + IAI) + CPAG * HIJ(IBJ);
                                        DENSTY(M1HD + JSQ1 + IBJ) = DENSTY(M1HD + JSQ1 + IBJ) + CPAG * HIJ(IAI);
                                        GGGG = AG(NADD + MAP(3, LX)) * GIJKL(IIAJIB);
                                        HRVB(IJVB) = HRVB(IJVB) + GGGG * D11PAR;
                                    } else {
                                        { const i64 hi214_ = N;
                                          for (KW = 1; KW <= hi214_; ++KW) {
                                            if (KW == JW || KW == IW) goto L130;
                                            K = NASTR(KW, ISTR);
                                            if (K > IC) {
                                                ICK = IAA(K) + IC;
                                            } else {
                                                ICK = IAA(IC) + K;
                                            }
                                            INDXW(1) = IAI;
                                            INDXW(2) = IBJ;
                                            INDXW(3) = ICK;
                                            if (LCRANK == 3) {
                                                LX = LX + 1;
                                                DVALUE = OVM(65 + MAP(2, LX));
                                                DXAG = DVALUE * CPARITY * AG(NADD + MAP(3, LX));
                                                CPAG = CPA0 * DVALUE * AG(NADD + MAP(3, LX));
                                                CPBG = CPB0 * DVALUE * AG(NADD + MAP(3, LX));
                                                if (IAI > IBJ) {
                                                    IIAJIB = IAA(IAI) + IBJ;
                                                } else {
                                                    IIAJIB = IAA(IBJ) + IAI;
                                                }
                                                if (IAI > ICK) {
                                                    IIAKIC = IAA(IAI) + ICK;
                                                } else {
                                                    IIAKIC = IAA(ICK) + IAI;
                                                }
                                                if (IBJ > ICK) {
                                                    JIBKIC = IAA(IBJ) + ICK;
                                                } else {
                                                    JIBKIC = IAA(ICK) + IBJ;
                                                }
                                                SETINXN(lv<i64>(3), INDXW.ptr(), N3);
                                                DENSTY(N3SD + N3) = DENSTY(N3SD + N3) + DXAG;
                                                DENSTY(N2HD + JIBKIC) = DENSTY(N2HD + JIBKIC) + DXAG * HIJ(IAI);
                                                DENSTY(N2HD + IIAKIC) = DENSTY(N2HD + IIAKIC) + DXAG * HIJ(IBJ);
                                                DENSTY(N2HD + IIAJIB) = DENSTY(N2HD + IIAJIB) + DXAG * HIJ(ICK);
                                                DENSTY(N1HD + IAI) = DENSTY(N1HD + IAI) + DXAG * GIJKL(JIBKIC);
                                                DENSTY(N1HD + IBJ) = DENSTY(N1HD + IBJ) + DXAG * GIJKL(IIAKIC);
                                                DENSTY(N1HD + ICK) = DENSTY(N1HD + ICK) + DXAG * GIJKL(IIAJIB);
                                                DENSTY(M1HD + ISQ1 + IAI) = DENSTY(M1HD + ISQ1 + IAI) + CPBG * GIJKL(JIBKIC);
                                                DENSTY(M1HD + ISQ1 + IBJ) = DENSTY(M1HD + ISQ1 + IBJ) + CPBG * GIJKL(IIAKIC);
                                                DENSTY(M1HD + ISQ1 + ICK) = DENSTY(M1HD + ISQ1 + ICK) + CPBG * GIJKL(IIAJIB);
                                                DENSTY(M1HD + JSQ1 + IAI) = DENSTY(M1HD + JSQ1 + IAI) + CPAG * GIJKL(JIBKIC);
                                                DENSTY(M1HD + JSQ1 + IBJ) = DENSTY(M1HD + JSQ1 + IBJ) + CPAG * GIJKL(IIAKIC);
                                                DENSTY(M1HD + JSQ1 + ICK) = DENSTY(M1HD + JSQ1 + ICK) + CPAG * GIJKL(IIAJIB);
                                            } else {
                                                for (LW = 1; LW <= N; ++LW) {
                                                    if (LW == KW || LW == JW || LW == IW) goto L140;
                                                    L = NASTR(LW, ISTR);
                                                    if (L > ID) {
                                                        IDL = IAA(L) + ID;
                                                    } else {
                                                        IDL = IAA(ID) + L;
                                                    }
                                                    INDXW(4) = IDL;
                                                    if (LCRANK == 4) {
                                                        LX = LX + 1;
                                                        DXAG = CPARITY * OVM(65 + MAP(2, LX)) * AG(NADD + MAP(3, LX));
                                                        if (IAI > IBJ) {
                                                            IIAJIB = IAA(IAI) + IBJ;
                                                        } else {
                                                            IIAJIB = IAA(IBJ) + IAI;
                                                        }
                                                        if (ICK > IDL) {
                                                            KICLID = IAA(ICK) + IDL;
                                                        } else {
                                                            KICLID = IAA(IDL) + ICK;
                                                        }
                                                        if (IAI > ICK) {
                                                            IIAKIC = IAA(IAI) + ICK;
                                                        } else {
                                                            IIAKIC = IAA(ICK) + IAI;
                                                        }
                                                        if (IBJ > IDL) {
                                                            JIBLID = IAA(IBJ) + IDL;
                                                        } else {
                                                            JIBLID = IAA(IDL) + IBJ;
                                                        }
                                                        if (IAI > IDL) {
                                                            IIALID = IAA(IAI) + IDL;
                                                        } else {
                                                            IIALID = IAA(IDL) + IAI;
                                                        }
                                                        if (IBJ > ICK) {
                                                            JIBKIC = IAA(IBJ) + ICK;
                                                        } else {
                                                            JIBKIC = IAA(ICK) + IBJ;
                                                        }
                                                        DENSTY(N2HD + IIAJIB) = DENSTY(N2HD + IIAJIB) + DXAG * GIJKL(KICLID);
                                                        DENSTY(N2HD + IIAKIC) = DENSTY(N2HD + IIAKIC) + DXAG * GIJKL(JIBLID);
                                                        DENSTY(N2HD + IIALID) = DENSTY(N2HD + IIALID) + DXAG * GIJKL(JIBKIC);
                                                        DENSTY(N2HD + JIBKIC) = DENSTY(N2HD + JIBKIC) + DXAG * GIJKL(IIALID);
                                                        DENSTY(N2HD + JIBLID) = DENSTY(N2HD + JIBLID) + DXAG * GIJKL(IIAKIC);
                                                        DENSTY(N2HD + KICLID) = DENSTY(N2HD + KICLID) + DXAG * GIJKL(IIAJIB);
                                                    }
                                                    L140:;
                                                }
                                            }
                                            L130:;
                                        }
                                        }
                                    }
                                    L120:;
                                }
                                }
                            }
                        }
                        }
                    }
                }
            };
            parallel_nodes.run("VBHESS singlet", KTNODE.ptr(), NODES, LOOKTB.ptr(), NGRECD.ptr(), MAPINCORE == 1, main_work, run_nodes);
        } else {
            for (JSTR = 1; JSTR <= ISTR; ++JSTR) {
                GSYMBO(N, NSPIN, &NASTR(1, JSTR), lv<i64>(1), KTNODE.ptr(), NODES, IDERANK, MAXNODE);
                auto run_nodes = [&](i64 KT_first, i64 KT_last, NodeWork& W) {
                    // Private copies of everything the loop body assigns.
                    double CPA{};
                    double CPA0{};
                    double CPAG{};
                    double CPARITY{};
                    double CPB{};
                    double CPB0{};
                    double CPBG{};
                    double D11PAR{};
                    double D11PARITY{};
                    double DVALUE{};
                    double DXAG{};
                    double GGGG{};
                    double HHHH{};
                    i64 IA{};
                    i64 IABCD{};
                    i64 IAI{};
                    i64 IB{};
                    i64 IBJ{};
                    i64 IC{};
                    i64 ICK{};
                    i64 ID{};
                    i64 IDEN{};
                    i64 IDL{};
                    i64 IDTHIS{};
                    i64 IIAJIB{};
                    i64 IIAKIC{};
                    i64 IIALID{};
                    i64 IJVB{};
                    i64 IRANKH{};
                    i64 IRANKL{};
                    i64 ISQ1{};
                    i64 ISQ2{};
                    i64 ITYPE{};
                    i64 IW{};
                    i64 I_{};
                    i64 J{};
                    i64 JIBKIC{};
                    i64 JIBLID{};
                    i64 JSQ1{};
                    i64 JSQ2{};
                    i64 JW{};
                    i64 K{};
                    i64 KICLID{};
                    i64 KT{};
                    i64 KW{};
                    i64 L{};
                    i64 LCRANK{};
                    i64 LW{};
                    i64 LX{};
                    i64 N3{};
                    i64 NADD{};
                    i64 NADDH{};
                    i64 NADDL{};
                    i64 NADSTA{};
                    i64 NAGH{};
                    i64 NAGL{};
                    i64 NPARITY{};
                    double SSSS{};
                    i64 INDXW_s[100];
                    FArr<i64, 1> INDXW(INDXW_s, 100);
                    AlgebrantScratch& AG = *W.AG;
                    FArr<i64, 1> NAG1(W.NAG1, 100);
                    FArr<double, 1> SRVB(W.SRVB, Dim(1, 0));
                    FArr<double, 1> HRVB(W.HRVB, Dim(1, 0));
                    FArr<double, 1> DENSTY(W.DENSTY, Dim(1, 0));
                    for (KT = KT_first; KT <= KT_last; ++KT) {
                        IABCD = KTNODE(1, KT);
                        ITYPE = KTNODE(2, KT);
                        IDTHIS = JSTR;
                        IJVB = ISTR2 + IDTHIS;
                        NPARITY = 1;
                        if (KTNODE(3, KT) < 0) NPARITY = -1;
                        IDEN = KTNODE(5, KT);
                        IRANKL = LOOKTB(1, ITYPE);
                        IRANKH = LOOKTB(4, ITYPE);
                        if (IDEN != 1) {
                            NAGH = NGRECD(1, ITYPE);
                            NAGL = NGRECD(2, ITYPE);
                            if (IRANKL == 0) {
                                AG(1) = 1.0e0;
                                NAG1(1) = 1;
                            }
                            NAG1(IRANKH + 1) = NAG1(IRANKL + 1) + NAGL;
                            NADDL = NAG1(IRANKL + 1);
                            NADDH = NAG1(IRANKH + 1);
                            if (NADDH + NAGH > MSIZE) {
                                {
                                    Out iow_(IOUTVB, nullptr, nullptr);
                                    iow_ << lit("ARRAY AG OUT OF BOUNDARY, STOP");
                                }
                                ABRTVB();
                            }
                            IA = IABCD;
                            MAPADD(IOMAP, ITYPE, NADSTA, lv<i64>(MM));
                            AG.ensure(NADDH + NAGH);
                            LAPLACE(&AG(NADDL), &AG(NADDH), NAGH, IRANKH, &MAP(1, NADSTA), &SS(1, IA));
                            for (LX = 1; LX <= NAGH; ++LX) {
                                AG(NADDH - 1 + LX) = AG(NADDH - 1 + LX) * double(NPARITY);
                            }
                            NAG1(IRANKH + 2) = NAG1(IRANKH + 1) + NAGH;
                        } else {
                            NAGH = NGRECD(1, ITYPE);
                            NAGL = NGRECD(2, ITYPE);
                            if (IRANKL == 0) {
                                AG(1) = 1.0e0;
                                NAG1(1) = 1;
                            }
                            NADD = NAG1(IRANKL + 1) - 1;
                            ISQ1 = (ISTR - 1) * NORB2;
                            JSQ1 = (IDTHIS - 1) * NORB2;
                            ISQ2 = (ISTR - 1) * NORB2 * (NORB2 + 1) / 2;
                            JSQ2 = (IDTHIS - 1) * NORB2 * (NORB2 + 1) / 2;
                            CPARITY = CSTR(ISTR) * CSTR(IDTHIS) * double(NPARITY);
                            CPA0 = CSTR(ISTR) * double(NPARITY);
                            CPB0 = CSTR(IDTHIS) * double(NPARITY);
                            if (ISTR != IDTHIS) {
                                CPARITY = CPARITY + CPARITY;
                                CPA0 = CPA0 + CPA0;
                                CPB0 = CPB0 + CPB0;
                            }
                            IA = IABCD;
                            LCRANK = IRANKH - IRANKL;
                            IA = 0;
                            IB = 0;
                            IC = 0;
                            ID = 0;
                            if (LCRANK >= 4) {
                                ID = IABCD / NPK3;
                                IABCD = IABCD - ID * NPK3;
                            }
                            if (LCRANK >= 3) {
                                IC = IABCD / NPK2;
                                IABCD = IABCD - IC * NPK2;
                            }
                            if (LCRANK >= 2) {
                                IB = IABCD / NPK1;
                            }
                            IA = IABCD - IB * NPK1;
                            MAPADD(IOMAP, ITYPE, NADSTA, lv<i64>(MM));
                            LX = NADSTA - 1;
                            { const i64 hi215_ = N;
                              for (IW = 1; IW <= hi215_; ++IW) {
                                I_ = NASTR(IW, ISTR);
                                if (I_ > IA) {
                                    IAI = IAA(I_) + IA;
                                } else {
                                    IAI = IAA(IA) + I_;
                                }
                                if (LCRANK == 1) {
                                    LX = LX + 1;
                                    DVALUE = 1.0e0 / double(MAP(2, LX));
                                    D11PARITY = DVALUE * CPARITY;
                                    CPA = CPA0 * DVALUE;
                                    CPB = CPB0 * DVALUE;
                                    D11PAR = DVALUE * double(NPARITY);
                                    DXAG = D11PARITY * AG(NADD + MAP(3, LX));
                                    CPAG = CPA * AG(NADD + MAP(3, LX));
                                    CPBG = CPB * AG(NADD + MAP(3, LX));
                                    DENSTY(N1SD + IAI) = DENSTY(N1SD + IAI) + DXAG;
                                    DENSTY(M1SD + ISQ1 + IAI) = DENSTY(M1SD + ISQ1 + IAI) + CPBG;
                                    DENSTY(M1SD + JSQ1 + IAI) = DENSTY(M1SD + JSQ1 + IAI) + CPAG;
                                    SSSS = AG(NADD + MAP(3, LX)) * SIJ(IAI);
                                    HHHH = AG(NADD + MAP(3, LX)) * HIJ(IAI);
                                    SRVB(IJVB) = SRVB(IJVB) + SSSS * D11PAR;
                                    HRVB(IJVB) = HRVB(IJVB) + HHHH * D11PAR;
                                } else {
                                    { const i64 hi216_ = N;
                                      for (JW = 1; JW <= hi216_; ++JW) {
                                        if (JW == IW) goto L125;
                                        J = NASTR(JW, ISTR);
                                        if (J > IB) {
                                            IBJ = IAA(J) + IB;
                                        } else {
                                            IBJ = IAA(IB) + J;
                                        }
                                        if (J > IB) {
                                            IBJ = IAA(J) + IB;
                                        } else {
                                            IBJ = IAA(IB) + J;
                                        }
                                        if (LCRANK == 2) {
                                            LX = LX + 1;
                                            DVALUE = OVM(65 + MAP(2, LX));
                                            D11PARITY = DVALUE * CPARITY;
                                            CPA = CPA0 * DVALUE;
                                            CPB = CPB0 * DVALUE;
                                            D11PAR = DVALUE * double(NPARITY);
                                            DXAG = D11PARITY * AG(NADD + MAP(3, LX));
                                            CPAG = CPA * AG(NADD + MAP(3, LX));
                                            CPBG = CPB * AG(NADD + MAP(3, LX));
                                            if (IAI > IBJ) {
                                                IIAJIB = IAA(IAI) + IBJ;
                                            } else {
                                                IIAJIB = IAA(IBJ) + IAI;
                                            }
                                            DENSTY(N2SD + IIAJIB) = DENSTY(N2SD + IIAJIB) + DXAG;
                                            DENSTY(M2SD + ISQ2 + IIAJIB) = DENSTY(M2SD + ISQ2 + IIAJIB) + CPBG;
                                            DENSTY(M2SD + JSQ2 + IIAJIB) = DENSTY(M2SD + JSQ2 + IIAJIB) + CPAG;
                                            DENSTY(N1HD + IAI) = DENSTY(N1HD + IAI) + DXAG * HIJ(IBJ);
                                            DENSTY(N1HD + IBJ) = DENSTY(N1HD + IBJ) + DXAG * HIJ(IAI);
                                            DENSTY(M1HD + ISQ1 + IAI) = DENSTY(M1HD + ISQ1 + IAI) + CPBG * HIJ(IBJ);
                                            DENSTY(M1HD + ISQ1 + IBJ) = DENSTY(M1HD + ISQ1 + IBJ) + CPBG * HIJ(IAI);
                                            DENSTY(M1HD + JSQ1 + IAI) = DENSTY(M1HD + JSQ1 + IAI) + CPAG * HIJ(IBJ);
                                            DENSTY(M1HD + JSQ1 + IBJ) = DENSTY(M1HD + JSQ1 + IBJ) + CPAG * HIJ(IAI);
                                            GGGG = AG(NADD + MAP(3, LX)) * GIJKL(IIAJIB);
                                            HRVB(IJVB) = HRVB(IJVB) + GGGG * D11PAR;
                                        } else {
                                            { const i64 hi217_ = N;
                                              for (KW = 1; KW <= hi217_; ++KW) {
                                                if (KW == JW || KW == IW) goto L135;
                                                K = NASTR(KW, ISTR);
                                                if (K > IC) {
                                                    ICK = IAA(K) + IC;
                                                } else {
                                                    ICK = IAA(IC) + K;
                                                }
                                                INDXW(1) = IAI;
                                                INDXW(2) = IBJ;
                                                INDXW(3) = ICK;
                                                if (LCRANK == 3) {
                                                    LX = LX + 1;
                                                    DVALUE = OVM(65 + MAP(2, LX));
                                                    DXAG = DVALUE * CPARITY * AG(NADD + MAP(3, LX));
                                                    CPAG = CPA0 * DVALUE * AG(NADD + MAP(3, LX));
                                                    CPBG = CPB0 * DVALUE * AG(NADD + MAP(3, LX));
                                                    if (IAI > IBJ) {
                                                        IIAJIB = IAA(IAI) + IBJ;
                                                    } else {
                                                        IIAJIB = IAA(IBJ) + IAI;
                                                    }
                                                    if (IAI > ICK) {
                                                        IIAKIC = IAA(IAI) + ICK;
                                                    } else {
                                                        IIAKIC = IAA(ICK) + IAI;
                                                    }
                                                    if (IBJ > ICK) {
                                                        JIBKIC = IAA(IBJ) + ICK;
                                                    } else {
                                                        JIBKIC = IAA(ICK) + IBJ;
                                                    }
                                                    SETINXN(lv<i64>(3), INDXW.ptr(), N3);
                                                    DENSTY(N3SD + N3) = DENSTY(N3SD + N3) + DXAG;
                                                    DENSTY(N2HD + JIBKIC) = DENSTY(N2HD + JIBKIC) + DXAG * HIJ(IAI);
                                                    DENSTY(N2HD + IIAKIC) = DENSTY(N2HD + IIAKIC) + DXAG * HIJ(IBJ);
                                                    DENSTY(N2HD + IIAJIB) = DENSTY(N2HD + IIAJIB) + DXAG * HIJ(ICK);
                                                    DENSTY(N1HD + IAI) = DENSTY(N1HD + IAI) + DXAG * GIJKL(JIBKIC);
                                                    DENSTY(N1HD + IBJ) = DENSTY(N1HD + IBJ) + DXAG * GIJKL(IIAKIC);
                                                    DENSTY(N1HD + ICK) = DENSTY(N1HD + ICK) + DXAG * GIJKL(IIAJIB);
                                                    DENSTY(M1HD + ISQ1 + IAI) = DENSTY(M1HD + ISQ1 + IAI) + CPBG * GIJKL(JIBKIC);
                                                    DENSTY(M1HD + ISQ1 + IBJ) = DENSTY(M1HD + ISQ1 + IBJ) + CPBG * GIJKL(IIAKIC);
                                                    DENSTY(M1HD + ISQ1 + ICK) = DENSTY(M1HD + ISQ1 + ICK) + CPBG * GIJKL(IIAJIB);
                                                    DENSTY(M1HD + JSQ1 + IAI) = DENSTY(M1HD + JSQ1 + IAI) + CPAG * GIJKL(JIBKIC);
                                                    DENSTY(M1HD + JSQ1 + IBJ) = DENSTY(M1HD + JSQ1 + IBJ) + CPAG * GIJKL(IIAKIC);
                                                    DENSTY(M1HD + JSQ1 + ICK) = DENSTY(M1HD + JSQ1 + ICK) + CPAG * GIJKL(IIAJIB);
                                                } else {
                                                    for (LW = 1; LW <= N; ++LW) {
                                                        if (LW == KW || LW == JW || LW == IW) goto L145;
                                                        L = NASTR(LW, ISTR);
                                                        if (L > ID) {
                                                            IDL = IAA(L) + ID;
                                                        } else {
                                                            IDL = IAA(ID) + L;
                                                        }
                                                        INDXW(4) = IDL;
                                                        if (LCRANK == 4) {
                                                            LX = LX + 1;
                                                            DXAG = CPARITY * OVM(65 + MAP(2, LX)) * AG(NADD + MAP(3, LX));
                                                            if (IAI > IBJ) {
                                                                IIAJIB = IAA(IAI) + IBJ;
                                                            } else {
                                                                IIAJIB = IAA(IBJ) + IAI;
                                                            }
                                                            if (ICK > IDL) {
                                                                KICLID = IAA(ICK) + IDL;
                                                            } else {
                                                                KICLID = IAA(IDL) + ICK;
                                                            }
                                                            if (IAI > ICK) {
                                                                IIAKIC = IAA(IAI) + ICK;
                                                            } else {
                                                                IIAKIC = IAA(ICK) + IAI;
                                                            }
                                                            if (IBJ > IDL) {
                                                                JIBLID = IAA(IBJ) + IDL;
                                                            } else {
                                                                JIBLID = IAA(IDL) + IBJ;
                                                            }
                                                            if (IAI > IDL) {
                                                                IIALID = IAA(IAI) + IDL;
                                                            } else {
                                                                IIALID = IAA(IDL) + IAI;
                                                            }
                                                            if (IBJ > ICK) {
                                                                JIBKIC = IAA(IBJ) + ICK;
                                                            } else {
                                                                JIBKIC = IAA(ICK) + IBJ;
                                                            }
                                                            DENSTY(N2HD + IIAJIB) = DENSTY(N2HD + IIAJIB) + DXAG * GIJKL(KICLID);
                                                            DENSTY(N2HD + IIAKIC) = DENSTY(N2HD + IIAKIC) + DXAG * GIJKL(JIBLID);
                                                            DENSTY(N2HD + IIALID) = DENSTY(N2HD + IIALID) + DXAG * GIJKL(JIBKIC);
                                                            DENSTY(N2HD + JIBKIC) = DENSTY(N2HD + JIBKIC) + DXAG * GIJKL(IIALID);
                                                            DENSTY(N2HD + JIBLID) = DENSTY(N2HD + JIBLID) + DXAG * GIJKL(IIAKIC);
                                                            DENSTY(N2HD + KICLID) = DENSTY(N2HD + KICLID) + DXAG * GIJKL(IIAJIB);
                                                        }
                                                        L145:;
                                                    }
                                                }
                                                L135:;
                                            }
                                            }
                                        }
                                        L125:;
                                    }
                                    }
                                }
                            }
                            }
                        }
                    }
                };
                parallel_nodes.run("VBHESS spin", KTNODE.ptr(), NODES, LOOKTB.ptr(), NGRECD.ptr(), MAPINCORE == 1, main_work, run_nodes);
            }
        }
    }
    }
    parallel_nodes.reduce(DENSTY.ptr(), SRVB.ptr(), HRVB.ptr(), nullptr, nullptr);
    goto L250;
    L150:;
    {
        Out iow_(IOUTVB, nullptr, nullptr);
        iow_ << lit("MVBMAP=1 IS NOT IMPLEMETED YET");
    }
    ABRTVB();
    L250:;
    for (IJ = 1; IJ <= NSTR * (NSTR + 1) / 2; ++IJ) {
        SRVB(IJ) = SRVB(IJ) / double(N);
    }
    VBHH0 = 0.0e0;
    VBGG0 = 0.0e0;
    VBSSN = 0.0e0;
    for (I_ = 1; I_ <= NORB2; ++I_) {
        VBHH0 = VBHH0 + DENSTY(N1SD + I_) * HIJ(I_);
        VBSSN = VBSSN + DENSTY(N1SD + I_) * SIJ(I_);
    }
    for (I_ = 1; I_ <= NORB2 * (NORB2 + 1) / 2; ++I_) {
        VBGG0 = VBGG0 + DENSTY(N2SD + I_) * GIJKL(I_);
    }
    S0 = VBSSN / double(N);
    E0 = (VBHH0 + VBGG0) / S0;
    if (IDERANK == 0) goto L2000;
    for (I_ = 1; I_ <= NSTR; ++I_) {
        for (J = 1; J <= NSTR; ++J) {
            if (I_ > J) {
                IJ = I_ * (I_ - 1) / 2 + J;
            } else {
                IJ = J * (J - 1) / 2 + I_;
            }
            DEVS(NBRIL + I_) = DEVS(NBRIL + I_) + CSTR(J) * SRVB(IJ);
            DEVS(NBRIL + J) = DEVS(NBRIL + J) + CSTR(I_) * SRVB(IJ);
            DEVE(NBRIL + I_) = DEVE(NBRIL + I_) + CSTR(J) * (HRVB(IJ) - E0 * SRVB(IJ));
            DEVE(NBRIL + J) = DEVE(NBRIL + J) + CSTR(I_) * (HRVB(IJ) - E0 * SRVB(IJ));
        }
    }
    for (I_ = 1; I_ <= NORB2; ++I_) {
        IA = IJMAP(1, I_);
        IB = IJMAP(2, I_);
        for (K = 1; K <= NORB; ++K) {
            KA = NBTAB(K, IA);
            KB = NBTAB(K, IB);
            if (K > IA) {
                IAK = IAA(K) + IA;
            } else {
                IAK = IAA(IA) + K;
            }
            if (K > IB) {
                IBK = IAA(K) + IB;
            } else {
                IBK = IAA(IB) + K;
            }
            if (KA > 0) {
                DEVE(KA) = DEVE(KA) + SIJ(IBK) * DENSTY(N1HD + I_) + HIJ(IBK) * DENSTY(N1SD + I_) - E0 * SIJ(IBK) * DENSTY(N1SD + I_);
                DEVS(KA) = DEVS(KA) + SIJ(IBK) * DENSTY(N1SD + I_);
            }
            if (KB > 0) {
                DEVE(KB) = DEVE(KB) + SIJ(IAK) * DENSTY(N1HD + I_) + HIJ(IAK) * DENSTY(N1SD + I_) - E0 * SIJ(IAK) * DENSTY(N1SD + I_);
                DEVS(KB) = DEVS(KB) + SIJ(IAK) * DENSTY(N1SD + I_);
            }
        }
    }
    for (I_ = 1; I_ <= NORB2; ++I_) {
        IA = IJMAP(1, I_);
        IB = IJMAP(2, I_);
        for (J = 1; J <= I_; ++J) {
            IC = IJMAP(1, J);
            ID = IJMAP(2, J);
            if (J > I_) {
                IJ = IAA(J) + I_;
            } else {
                IJ = IAA(I_) + J;
            }
            for (K = 1; K <= NORB; ++K) {
                KA = NBTAB(K, IA);
                KB = NBTAB(K, IB);
                KC = NBTAB(K, IC);
                KD = NBTAB(K, ID);
                if (KA > 0) {
                    if (K > IB) {
                        IBK = IAA(K) + IB;
                    } else {
                        IBK = IAA(IB) + K;
                    }
                    if (J > IBK) {
                        IKBCD = IAA(J) + IBK;
                    } else {
                        IKBCD = IAA(IBK) + J;
                    }
                    DEVE(KA) = DEVE(KA) + GIJKL(IKBCD) * DENSTY(N2SD + IJ);
                }
                if (KB > 0) {
                    if (K > IA) {
                        IAK = IAA(K) + IA;
                    } else {
                        IAK = IAA(IA) + K;
                    }
                    if (J > IAK) {
                        IAKCD = IAA(J) + IAK;
                    } else {
                        IAKCD = IAA(IAK) + J;
                    }
                    DEVE(KB) = DEVE(KB) + GIJKL(IAKCD) * DENSTY(N2SD + IJ);
                }
                if (KC > 0) {
                    if (K > ID) {
                        IDK = IAA(K) + ID;
                    } else {
                        IDK = IAA(ID) + K;
                    }
                    if (I_ > IDK) {
                        IABKD = IAA(I_) + IDK;
                    } else {
                        IABKD = IAA(IDK) + I_;
                    }
                    DEVE(KC) = DEVE(KC) + GIJKL(IABKD) * DENSTY(N2SD + IJ);
                }
                if (KD > 0) {
                    if (K > IC) {
                        ICK = IAA(K) + IC;
                    } else {
                        ICK = IAA(IC) + K;
                    }
                    if (I_ > ICK) {
                        IABCK = IAA(I_) + ICK;
                    } else {
                        IABCK = IAA(ICK) + I_;
                    }
                    DEVE(KD) = DEVE(KD) + GIJKL(IABCK) * DENSTY(N2SD + IJ);
                }
            }
        }
    }
    OVS = 1.0e0 / S0;
    for (I_ = 1; I_ <= NBRIL + NSTR; ++I_) {
        DEVE(I_) = DEVE(I_) * OVS;
    }
    if (IDERANK == 1) goto L2000;
    for (I_ = 1; I_ <= NORB2; ++I_) {
        IA = IJMAP(1, I_);
        IB = IJMAP(2, I_);
        for (K = 1; K <= NORB; ++K) {
            KA = NBTAB(K, IA);
            for (L = 1; L <= NORB; ++L) {
                LB = NBTAB(L, IB);
                if (KA > 0 && LB > 0) {
                    if (K > L) {
                        KL = IAA(K) + L;
                    } else {
                        KL = IAA(L) + K;
                    }
                    if (KA > LB) {
                        KLAB = IAA(KA) + LB;
                    } else {
                        KLAB = IAA(LB) + KA;
                    }
                    HESS(KLAB) = HESS(KLAB) + SIJ(KL) * DENSTY(N1HD + I_) + HIJ(KL) * DENSTY(N1SD + I_) - E0 * SIJ(KL) * DENSTY(N1SD + I_);
                }
            }
        }
    }
    for (I_ = 1; I_ <= NORB2; ++I_) {
        IA = IJMAP(1, I_);
        IB = IJMAP(2, I_);
        for (J = 1; J <= I_; ++J) {
            IC = IJMAP(1, J);
            ID = IJMAP(2, J);
            if (I_ > J) {
                IJ = IAA(I_) + J;
            } else {
                IJ = IAA(J) + I_;
            }
            for (K = 1; K <= NORB; ++K) {
                KA = NBTAB(K, IA);
                KB = NBTAB(K, IB);
                KC = NBTAB(K, IC);
                KD = NBTAB(K, ID);
                if (K > IA) {
                    IAK = IAA(K) + IA;
                } else {
                    IAK = IAA(IA) + K;
                }
                if (K > IB) {
                    IBK = IAA(K) + IB;
                } else {
                    IBK = IAA(IB) + K;
                }
                for (L = 1; L <= NORB; ++L) {
                    LB = NBTAB(L, IB);
                    LC = NBTAB(L, IC);
                    LD = NBTAB(L, ID);
                    if (L > IC) {
                        ICL = IAA(L) + IC;
                    } else {
                        ICL = IAA(IC) + L;
                    }
                    if (L > ID) {
                        IDL = IAA(L) + ID;
                    } else {
                        IDL = IAA(ID) + L;
                    }
                    if (K > L) {
                        KL = IAA(K) + L;
                    } else {
                        KL = IAA(L) + K;
                    }
                    if (IAK > ICL) {
                        IAKCL = IAA(IAK) + ICL;
                    } else {
                        IAKCL = IAA(ICL) + IAK;
                    }
                    if (IAK > IDL) {
                        IAKLD = IAA(IAK) + IDL;
                    } else {
                        IAKLD = IAA(IDL) + IAK;
                    }
                    if (IBK > ICL) {
                        IKBCL = IAA(IBK) + ICL;
                    } else {
                        IKBCL = IAA(ICL) + IBK;
                    }
                    if (IBK > IDL) {
                        IKBLD = IAA(IBK) + IDL;
                    } else {
                        IKBLD = IAA(IDL) + IBK;
                    }
                    if (KL > J) {
                        IKLCD = IAA(KL) + J;
                    } else {
                        IKLCD = IAA(J) + KL;
                    }
                    if (I_ > KL) {
                        IABKL = IAA(I_) + KL;
                    } else {
                        IABKL = IAA(KL) + I_;
                    }
                    if (KA > 0 && LC > 0) {
                        if (KA > LC) {
                            KLAC = IAA(KA) + LC;
                        } else {
                            KLAC = IAA(LC) + KA;
                        }
                        HESS(KLAC) = HESS(KLAC) + SIJ(IBK) * SIJ(IDL) * DENSTY(N2HD + IJ) + (SIJ(IBK) * HIJ(IDL) + HIJ(IBK) * SIJ(IDL) + GIJKL(IKBLD) - E0 * SIJ(IBK) * SIJ(IDL)) * DENSTY(N2SD + IJ);
                    }
                    if (KA > 0 && LD > 0) {
                        if (KA > LD) {
                            KLAD = IAA(KA) + LD;
                        } else {
                            KLAD = IAA(LD) + KA;
                        }
                        HESS(KLAD) = HESS(KLAD) + SIJ(IBK) * SIJ(ICL) * DENSTY(N2HD + IJ) + (HIJ(IBK) * SIJ(ICL) + SIJ(IBK) * HIJ(ICL) + GIJKL(IKBCL) - E0 * SIJ(IBK) * SIJ(ICL)) * DENSTY(N2SD + IJ);
                    }
                    if (KB > 0 && LC > 0) {
                        if (KB > LC) {
                            KLBC = IAA(KB) + LC;
                        } else {
                            KLBC = IAA(LC) + KB;
                        }
                        HESS(KLBC) = HESS(KLBC) + SIJ(IAK) * SIJ(IDL) * DENSTY(N2HD + IJ) + (SIJ(IAK) * HIJ(IDL) + HIJ(IAK) * SIJ(IDL) + GIJKL(IAKLD) - E0 * SIJ(IAK) * SIJ(IDL)) * DENSTY(N2SD + IJ);
                    }
                    if (KB > 0 && LD > 0) {
                        if (KB > LD) {
                            KLBD = IAA(KB) + LD;
                        } else {
                            KLBD = IAA(LD) + KB;
                        }
                        HESS(KLBD) = HESS(KLBD) + SIJ(IAK) * SIJ(ICL) * DENSTY(N2HD + IJ) + (SIJ(IAK) * HIJ(ICL) + HIJ(IAK) * SIJ(ICL) + GIJKL(IAKCL) - E0 * SIJ(IAK) * SIJ(ICL)) * DENSTY(N2SD + IJ);
                    }
                    if (KA > 0 && LB > 0) {
                        if (KA > LB) {
                            KLAB = IAA(KA) + LB;
                        } else {
                            KLAB = IAA(LB) + KA;
                        }
                        HESS(KLAB) = HESS(KLAB) + GIJKL(IKLCD) * DENSTY(N2SD + IJ);
                    }
                    if (KC > 0 && LD > 0) {
                        if (KC > LD) {
                            KLCD = IAA(KC) + LD;
                        } else {
                            KLCD = IAA(LD) + KC;
                        }
                        HESS(KLCD) = HESS(KLCD) + GIJKL(IABKL) * DENSTY(N2SD + IJ);
                    }
                }
            }
        }
    }
    if (N < 3) goto L333;
    N3SDIJK = N3SD;
    {
        auto run_rows = [&](i64 row_first, i64 row_last, double* hess_accumulator) {
            // Private copies of everything the loop body assigns.
            double GLABC{};
            double GLABD{};
            double GLABE{};
            double GLABF{};
            double GLACD{};
            double GLAEF{};
            double GLBCD{};
            double GLBEF{};
            double GLCDE{};
            double GLCDF{};
            double GLCEF{};
            double GLDEF{};
            i64 IA{};
            i64 IAL{};
            i64 IAM{};
            i64 IB{};
            i64 IBL{};
            i64 IBM{};
            i64 I_{};
            i64 J{};
            i64 JC{};
            i64 JCL{};
            i64 JCM{};
            i64 JD{};
            i64 JDL{};
            i64 JDM{};
            i64 K{};
            i64 KE{};
            i64 KEL{};
            i64 KEM{};
            i64 KF{};
            i64 KFL{};
            i64 KFM{};
            i64 L{};
            i64 L2A{};
            i64 L2AM2C{};
            i64 L2AM2D{};
            i64 L2AM2E{};
            i64 L2AM2F{};
            i64 L2B{};
            i64 L2BM2C{};
            i64 L2BM2D{};
            i64 L2BM2E{};
            i64 L2BM2F{};
            i64 L2C{};
            i64 L2CM2A{};
            i64 L2CM2B{};
            i64 L2CM2E{};
            i64 L2CM2F{};
            i64 L2D{};
            i64 L2DM2A{};
            i64 L2DM2B{};
            i64 L2DM2E{};
            i64 L2DM2F{};
            i64 L2E{};
            i64 L2EM2A{};
            i64 L2EM2B{};
            i64 L2EM2C{};
            i64 L2EM2D{};
            i64 L2F{};
            i64 L2FM2A{};
            i64 L2FM2B{};
            i64 L2FM2C{};
            i64 L2FM2D{};
            i64 LABC{};
            i64 LABD{};
            i64 LABE{};
            i64 LABF{};
            i64 LACD{};
            i64 LAEF{};
            i64 LBCD{};
            i64 LBEF{};
            i64 LCDE{};
            i64 LCDF{};
            i64 LCEF{};
            i64 LDEF{};
            i64 LIA{};
            i64 LIB{};
            i64 LJC{};
            i64 LJD{};
            i64 LKE{};
            i64 LKF{};
            i64 M{};
            i64 M2A{};
            i64 M2B{};
            i64 M2C{};
            i64 M2D{};
            i64 M2E{};
            i64 M2F{};
            i64 MIA{};
            i64 MIB{};
            i64 MJC{};
            i64 MJD{};
            i64 MKE{};
            i64 MKF{};
            i64 N3SDIJK{};
            FArr<double, 1> HESS(hess_accumulator, Dim(1, 0));
            // The running index of the three-index density at the start of row row_first.
            N3SDIJK = N3SD + (row_first - 1) * row_first * (row_first + 1) / 6;
            for (I_ = row_first; I_ <= row_last; ++I_) {
                IA = IJMAP(1, I_);
                IB = IJMAP(2, I_);
                for (J = 1; J <= I_; ++J) {
                    JC = IJMAP(1, J);
                    JD = IJMAP(2, J);
                    for (K = 1; K <= J; ++K) {
                        KE = IJMAP(1, K);
                        KF = IJMAP(2, K);
                        N3SDIJK = N3SDIJK + 1;
                        for (L = 1; L <= NORB - 1; ++L) {
                            LIA = NOTAB(L, IA);
                            LIB = NOTAB(L, IB);
                            LJC = NOTAB(L, JC);
                            LJD = NOTAB(L, JD);
                            LKE = NOTAB(L, KE);
                            LKF = NOTAB(L, KF);
                            L2A = NBTAB(LIA, IA);
                            L2B = NBTAB(LIB, IB);
                            L2C = NBTAB(LJC, JC);
                            L2D = NBTAB(LJD, JD);
                            L2E = NBTAB(LKE, KE);
                            L2F = NBTAB(LKF, KF);
                            if (IA > LIB) {
                                IAL = IAA(IA) + LIB;
                            } else {
                                IAL = IAA(LIB) + IA;
                            }
                            if (IB > LIA) {
                                IBL = IAA(IB) + LIA;
                            } else {
                                IBL = IAA(LIA) + IB;
                            }
                            if (JC > LJD) {
                                JCL = IAA(JC) + LJD;
                            } else {
                                JCL = IAA(LJD) + JC;
                            }
                            if (JD > LJC) {
                                JDL = IAA(JD) + LJC;
                            } else {
                                JDL = IAA(LJC) + JD;
                            }
                            if (KE > LKF) {
                                KEL = IAA(KE) + LKF;
                            } else {
                                KEL = IAA(LKF) + KE;
                            }
                            if (KF > LKE) {
                                KFL = IAA(KF) + LKE;
                            } else {
                                KFL = IAA(LKE) + KF;
                            }
                            if (IBL > J) {
                                LBCD = IAA(IBL) + J;
                            } else {
                                LBCD = IAA(J) + IBL;
                            }
                            if (IAL > J) {
                                LACD = IAA(IAL) + J;
                            } else {
                                LACD = IAA(J) + IAL;
                            }
                            if (I_ > JDL) {
                                LABD = IAA(I_) + JDL;
                            } else {
                                LABD = IAA(JDL) + I_;
                            }
                            if (I_ > JCL) {
                                LABC = IAA(I_) + JCL;
                            } else {
                                LABC = IAA(JCL) + I_;
                            }
                            if (IBL > K) {
                                LBEF = IAA(IBL) + K;
                            } else {
                                LBEF = IAA(K) + IBL;
                            }
                            if (IAL > K) {
                                LAEF = IAA(IAL) + K;
                            } else {
                                LAEF = IAA(K) + IAL;
                            }
                            if (I_ > KFL) {
                                LABF = IAA(I_) + KFL;
                            } else {
                                LABF = IAA(KFL) + I_;
                            }
                            if (I_ > KEL) {
                                LABE = IAA(I_) + KEL;
                            } else {
                                LABE = IAA(KEL) + I_;
                            }
                            if (JDL > K) {
                                LDEF = IAA(JDL) + K;
                            } else {
                                LDEF = IAA(K) + JDL;
                            }
                            if (JCL > K) {
                                LCEF = IAA(JCL) + K;
                            } else {
                                LCEF = IAA(K) + JCL;
                            }
                            if (J > KFL) {
                                LCDF = IAA(J) + KFL;
                            } else {
                                LCDF = IAA(KFL) + J;
                            }
                            if (J > KEL) {
                                LCDE = IAA(J) + KEL;
                            } else {
                                LCDE = IAA(KEL) + J;
                            }
                            GLBCD = GIJKL(LBCD) * DENSTY(N3SDIJK);
                            GLACD = GIJKL(LACD) * DENSTY(N3SDIJK);
                            GLABD = GIJKL(LABD) * DENSTY(N3SDIJK);
                            GLABC = GIJKL(LABC) * DENSTY(N3SDIJK);
                            GLBEF = GIJKL(LBEF) * DENSTY(N3SDIJK);
                            GLAEF = GIJKL(LAEF) * DENSTY(N3SDIJK);
                            GLABF = GIJKL(LABF) * DENSTY(N3SDIJK);
                            GLABE = GIJKL(LABE) * DENSTY(N3SDIJK);
                            GLDEF = GIJKL(LDEF) * DENSTY(N3SDIJK);
                            GLCEF = GIJKL(LCEF) * DENSTY(N3SDIJK);
                            GLCDE = GIJKL(LCDE) * DENSTY(N3SDIJK);
                            GLCDF = GIJKL(LCDF) * DENSTY(N3SDIJK);
                            for (M = 1; M <= NORB - 1; ++M) {
                                MIA = NOTAB(M, IA);
                                MIB = NOTAB(M, IB);
                                MJC = NOTAB(M, JC);
                                MJD = NOTAB(M, JD);
                                MKE = NOTAB(M, KE);
                                MKF = NOTAB(M, KF);
                                M2A = NBTAB(MIA, IA);
                                M2B = NBTAB(MIB, IB);
                                M2C = NBTAB(MJC, JC);
                                M2D = NBTAB(MJD, JD);
                                M2E = NBTAB(MKE, KE);
                                M2F = NBTAB(MKF, KF);
                                if (IA > MIB) {
                                    IAM = IAA(IA) + MIB;
                                } else {
                                    IAM = IAA(MIB) + IA;
                                }
                                if (IB > MIA) {
                                    IBM = IAA(IB) + MIA;
                                } else {
                                    IBM = IAA(MIA) + IB;
                                }
                                if (JC > MJD) {
                                    JCM = IAA(JC) + MJD;
                                } else {
                                    JCM = IAA(MJD) + JC;
                                }
                                if (JD > MJC) {
                                    JDM = IAA(JD) + MJC;
                                } else {
                                    JDM = IAA(MJC) + JD;
                                }
                                if (KE > MKF) {
                                    KEM = IAA(KE) + MKF;
                                } else {
                                    KEM = IAA(MKF) + KE;
                                }
                                if (KF > MKE) {
                                    KFM = IAA(KF) + MKE;
                                } else {
                                    KFM = IAA(MKE) + KF;
                                }
                                if (L2A > 0 && M2E > 0) {
                                    if (L2A > M2E) {
                                        L2AM2E = IAA(L2A) + M2E;
                                    } else {
                                        L2AM2E = IAA(M2E) + L2A;
                                    }
                                    HESS(L2AM2E) = HESS(L2AM2E) + GLBCD * SIJ(KFM);
                                }
                                if (L2A > 0 && M2F > 0) {
                                    if (L2A > M2F) {
                                        L2AM2F = IAA(L2A) + M2F;
                                    } else {
                                        L2AM2F = IAA(M2F) + L2A;
                                    }
                                    HESS(L2AM2F) = HESS(L2AM2F) + GLBCD * SIJ(KEM);
                                }
                                if (L2B > 0 && M2E > 0) {
                                    if (L2B > M2E) {
                                        L2BM2E = IAA(L2B) + M2E;
                                    } else {
                                        L2BM2E = IAA(M2E) + L2B;
                                    }
                                    HESS(L2BM2E) = HESS(L2BM2E) + GLACD * SIJ(KFM);
                                }
                                if (L2B > 0 && M2F > 0) {
                                    if (L2B > M2F) {
                                        L2BM2F = IAA(L2B) + M2F;
                                    } else {
                                        L2BM2F = IAA(M2F) + L2B;
                                    }
                                    HESS(L2BM2F) = HESS(L2BM2F) + GLACD * SIJ(KEM);
                                }
                                if (L2C > 0 && M2E > 0) {
                                    if (L2C > M2E) {
                                        L2CM2E = IAA(L2C) + M2E;
                                    } else {
                                        L2CM2E = IAA(M2E) + L2C;
                                    }
                                    HESS(L2CM2E) = HESS(L2CM2E) + GLABD * SIJ(KFM);
                                }
                                if (L2C > 0 && M2F > 0) {
                                    if (L2C > M2F) {
                                        L2CM2F = IAA(L2C) + M2F;
                                    } else {
                                        L2CM2F = IAA(M2F) + L2C;
                                    }
                                    HESS(L2CM2F) = HESS(L2CM2F) + GLABD * SIJ(KEM);
                                }
                                if (L2D > 0 && M2E > 0) {
                                    if (L2D > M2E) {
                                        L2DM2E = IAA(L2D) + M2E;
                                    } else {
                                        L2DM2E = IAA(M2E) + L2D;
                                    }
                                    HESS(L2DM2E) = HESS(L2DM2E) + GLABC * SIJ(KFM);
                                }
                                if (L2D > 0 && M2F > 0) {
                                    if (L2D > M2F) {
                                        L2DM2F = IAA(L2D) + M2F;
                                    } else {
                                        L2DM2F = IAA(M2F) + L2D;
                                    }
                                    HESS(L2DM2F) = HESS(L2DM2F) + GLABC * SIJ(KEM);
                                }
                                if (L2A > 0 && M2C > 0) {
                                    if (L2A > M2C) {
                                        L2AM2C = IAA(L2A) + M2C;
                                    } else {
                                        L2AM2C = IAA(M2C) + L2A;
                                    }
                                    HESS(L2AM2C) = HESS(L2AM2C) + GLBEF * SIJ(JDM);
                                }
                                if (L2A > 0 && M2D > 0) {
                                    if (L2A > M2D) {
                                        L2AM2D = IAA(L2A) + M2D;
                                    } else {
                                        L2AM2D = IAA(M2D) + L2A;
                                    }
                                    HESS(L2AM2D) = HESS(L2AM2D) + GLBEF * SIJ(JCM);
                                }
                                if (L2B > 0 && M2C > 0) {
                                    if (L2B > M2C) {
                                        L2BM2C = IAA(L2B) + M2C;
                                    } else {
                                        L2BM2C = IAA(M2C) + L2B;
                                    }
                                    HESS(L2BM2C) = HESS(L2BM2C) + GLAEF * SIJ(JDM);
                                }
                                if (L2B > 0 && M2D > 0) {
                                    if (L2B > M2D) {
                                        L2BM2D = IAA(L2B) + M2D;
                                    } else {
                                        L2BM2D = IAA(M2D) + L2B;
                                    }
                                    HESS(L2BM2D) = HESS(L2BM2D) + GLAEF * SIJ(JCM);
                                }
                                if (L2E > 0 && M2C > 0) {
                                    if (L2E > M2C) {
                                        L2EM2C = IAA(L2E) + M2C;
                                    } else {
                                        L2EM2C = IAA(M2C) + L2E;
                                    }
                                    HESS(L2EM2C) = HESS(L2EM2C) + GLABF * SIJ(JDM);
                                }
                                if (L2E > 0 && M2D > 0) {
                                    if (L2E > M2D) {
                                        L2EM2D = IAA(L2E) + M2D;
                                    } else {
                                        L2EM2D = IAA(M2D) + L2E;
                                    }
                                    HESS(L2EM2D) = HESS(L2EM2D) + GLABF * SIJ(JCM);
                                }
                                if (L2F > 0 && M2C > 0) {
                                    if (L2F > M2C) {
                                        L2FM2C = IAA(L2F) + M2C;
                                    } else {
                                        L2FM2C = IAA(M2C) + L2F;
                                    }
                                    HESS(L2FM2C) = HESS(L2FM2C) + GLABE * SIJ(JDM);
                                }
                                if (L2F > 0 && M2D > 0) {
                                    if (L2F > M2D) {
                                        L2FM2D = IAA(L2F) + M2D;
                                    } else {
                                        L2FM2D = IAA(M2D) + L2F;
                                    }
                                    HESS(L2FM2D) = HESS(L2FM2D) + GLABE * SIJ(JCM);
                                }
                                if (L2C > 0 && M2A > 0) {
                                    if (L2C > M2A) {
                                        L2CM2A = IAA(L2C) + M2A;
                                    } else {
                                        L2CM2A = IAA(M2A) + L2C;
                                    }
                                    HESS(L2CM2A) = HESS(L2CM2A) + GLDEF * SIJ(IBM);
                                }
                                if (L2C > 0 && M2B > 0) {
                                    if (L2C > M2B) {
                                        L2CM2B = IAA(L2C) + M2B;
                                    } else {
                                        L2CM2B = IAA(M2B) + L2C;
                                    }
                                    HESS(L2CM2B) = HESS(L2CM2B) + GLDEF * SIJ(IAM);
                                }
                                if (L2D > 0 && M2A > 0) {
                                    if (L2D > M2A) {
                                        L2DM2A = IAA(L2D) + M2A;
                                    } else {
                                        L2DM2A = IAA(M2A) + L2D;
                                    }
                                    HESS(L2DM2A) = HESS(L2DM2A) + GLCEF * SIJ(IBM);
                                }
                                if (L2D > 0 && M2B > 0) {
                                    if (L2D > M2B) {
                                        L2DM2B = IAA(L2D) + M2B;
                                    } else {
                                        L2DM2B = IAA(M2B) + L2D;
                                    }
                                    HESS(L2DM2B) = HESS(L2DM2B) + GLCEF * SIJ(IAM);
                                }
                                if (L2E > 0 && M2A > 0) {
                                    if (L2E > M2A) {
                                        L2EM2A = IAA(L2E) + M2A;
                                    } else {
                                        L2EM2A = IAA(M2A) + L2E;
                                    }
                                    HESS(L2EM2A) = HESS(L2EM2A) + GLCDF * SIJ(IBM);
                                }
                                if (L2E > 0 && M2B > 0) {
                                    if (L2E > M2B) {
                                        L2EM2B = IAA(L2E) + M2B;
                                    } else {
                                        L2EM2B = IAA(M2B) + L2E;
                                    }
                                    HESS(L2EM2B) = HESS(L2EM2B) + GLCDF * SIJ(IAM);
                                }
                                if (L2F > 0 && M2A > 0) {
                                    if (L2F > M2A) {
                                        L2FM2A = IAA(L2F) + M2A;
                                    } else {
                                        L2FM2A = IAA(M2A) + L2F;
                                    }
                                    HESS(L2FM2A) = HESS(L2FM2A) + GLCDE * SIJ(IBM);
                                }
                                if (L2F > 0 && M2B > 0) {
                                    if (L2F > M2B) {
                                        L2FM2B = IAA(L2F) + M2B;
                                    } else {
                                        L2FM2B = IAA(M2B) + L2F;
                                    }
                                    HESS(L2FM2B) = HESS(L2FM2B) + GLCDE * SIJ(IAM);
                                }
                            }
                        }
                    }
                }
            }
        };
        parallel_rows.run("VBHESS three-index", NORB2,
                          [&](i64 row) { return static_cast<double>(row) * static_cast<double>(row + 1) / 2.0 *
                                         static_cast<double>(NORB - 1) * static_cast<double>(NORB - 1) * kHessianInnerNs; },
                          HESS.ptr(), run_rows);
        parallel_rows.reduce(HESS.ptr());
    }
    L333:;
    for (I_ = 1; I_ <= NORB2; ++I_) {
        IA = IJMAP(1, I_);
        IB = IJMAP(2, I_);
        for (K = 1; K <= NORB; ++K) {
            KA = NBTAB(K, IA);
            KB = NBTAB(K, IB);
            if (IA > K) {
                IAK = IAA(IA) + K;
            } else {
                IAK = IAA(K) + IA;
            }
            if (IB > K) {
                IBK = IAA(IB) + K;
            } else {
                IBK = IAA(K) + IB;
            }
            if (KA > 0) {
                for (L = 1; L <= NSTR; ++L) {
                    LSQI = (L - 1) * NORB2 + I_;
                    LLKA = (L + NBRIL) * (L + NBRIL - 1) / 2 + KA;
                    HESS(LLKA) = HESS(LLKA) + SIJ(IBK) * DENSTY(M1HD + LSQI) + HIJ(IBK) * DENSTY(M1SD + LSQI) - E0 * SIJ(IBK) * DENSTY(M1SD + LSQI);
                }
            }
            if (KB > 0) {
                for (L = 1; L <= NSTR; ++L) {
                    LSQI = (L - 1) * NORB2 + I_;
                    LLKB = (L + NBRIL) * (L + NBRIL - 1) / 2 + KB;
                    HESS(LLKB) = HESS(LLKB) + SIJ(IAK) * DENSTY(M1HD + LSQI) + HIJ(IAK) * DENSTY(M1SD + LSQI) - E0 * SIJ(IAK) * DENSTY(M1SD + LSQI);
                }
            }
        }
    }
    for (I_ = 1; I_ <= NORB2; ++I_) {
        IA = IJMAP(1, I_);
        IB = IJMAP(2, I_);
        for (J = 1; J <= I_; ++J) {
            IC = IJMAP(1, J);
            ID = IJMAP(2, J);
            if (I_ > J) {
                IJ = IAA(I_) + J;
            } else {
                IJ = IAA(J) + I_;
            }
            for (K = 1; K <= NORB; ++K) {
                KA = NBTAB(K, IA);
                KB = NBTAB(K, IB);
                KC = NBTAB(K, IC);
                KD = NBTAB(K, ID);
                if (IA > K) {
                    IAK = IAA(IA) + K;
                } else {
                    IAK = IAA(K) + IA;
                }
                if (IB > K) {
                    IBK = IAA(IB) + K;
                } else {
                    IBK = IAA(K) + IB;
                }
                if (IC > K) {
                    ICK = IAA(IC) + K;
                } else {
                    ICK = IAA(K) + IC;
                }
                if (ID > K) {
                    IDK = IAA(ID) + K;
                } else {
                    IDK = IAA(K) + ID;
                }
                if (I_ > ICK) {
                    IABCK = IAA(I_) + ICK;
                } else {
                    IABCK = IAA(ICK) + I_;
                }
                if (I_ > IDK) {
                    IABKD = IAA(I_) + IDK;
                } else {
                    IABKD = IAA(IDK) + I_;
                }
                if (J > IAK) {
                    IAKCD = IAA(J) + IAK;
                } else {
                    IAKCD = IAA(IAK) + J;
                }
                if (J > IBK) {
                    IKBCD = IAA(J) + IBK;
                } else {
                    IKBCD = IAA(IBK) + J;
                }
                NORB4 = NORB2 * (NORB2 + 1) / 2;
                LSQ2 = M2SD - NORB4;
                for (L = 1; L <= NSTR; ++L) {
                    LL = (L + NBRIL) * (L + NBRIL - 1) / 2;
                    LSQ2 = LSQ2 + NORB4;
                    if (KA > 0) HESS(LL + KA) = HESS(LL + KA) + GIJKL(IKBCD) * DENSTY(LSQ2 + IJ);
                    if (KB > 0) HESS(LL + KB) = HESS(LL + KB) + GIJKL(IAKCD) * DENSTY(LSQ2 + IJ);
                    if (KC > 0) HESS(LL + KC) = HESS(LL + KC) + GIJKL(IABKD) * DENSTY(LSQ2 + IJ);
                    if (KD > 0) HESS(LL + KD) = HESS(LL + KD) + GIJKL(IABCK) * DENSTY(LSQ2 + IJ);
                }
            }
        }
    }
    OVS = 1.0e0 / S0;
    IJ = 0;
    for (I_ = 1; I_ <= NSTR; ++I_) {
        II = (NBRIL + I_) * (NBRIL + I_ - 1) / 2;
        for (J = 1; J <= I_; ++J) {
            IJ = IJ + 1;
            IIJJ = II + NBRIL + J;
            HESS(IIJJ) = 2.0e0 * (HRVB(IJ) - E0 * SRVB(IJ));
        }
    }
    for (I_ = 1; I_ <= NBRIL; ++I_) {
        II = I_ * (I_ + 1) / 2;
        HESS(II) = HESS(II) + HESS(II);
    }
    IJ = 0;
    for (I_ = 1; I_ <= NBRIL + NSTR; ++I_) {
        II = I_ * (I_ - 1) / 2;
        for (J = 1; J <= I_; ++J) {
            IJ = IJ + 1;
            HESS(IJ) = (HESS(IJ) - DEVE(I_) * DEVS(J) - DEVE(J) * DEVS(I_)) * OVS;
        }
    }
    L2000:;
    for (I_ = 1; I_ <= NORB; ++I_) {
        II = I_ * (I_ - 1) / 2;
        for (J = 1; J <= I_ - 1; ++J) {
            DENSTY(II + J) = DENSTY(II + J) * 0.5e0;
        }
    }
    for (I_ = 1; I_ <= NORB2; ++I_) {
        DM1(I_) = DENSTY(I_);
    }
    for (I_ = 1; I_ <= NORB2 * (NORB2 + 1) / 2; ++I_) {
        DM2(I_) = DENSTY(N2SD + I_);
    }
    KTNODE_v.clear(); KTNODE_v.shrink_to_fit(); KTNODE = FArr<i64, 2>(nullptr, Dim(1,0), Dim(1,0));
    IER = 0;
    if (IER != 0) {
        {
            Out iow_(6, nullptr, nullptr);
            iow_ << lit(" DEALLOCATION FAILED. ERROR=");
            iow_ << IER;
        }
        ABORT0(lit("VBHESS02  "));
    }
    return;
}

void INTEQU(i64* __restrict__ NA_p, i64* __restrict__ NB_p, i64& __restrict__ N) {
    FArr<i64, 1> NA(NA_p, Dim(1, 0));
    FArr<i64, 1> NB(NB_p, Dim(1, 0));
    i64 I_{};
    for (I_ = 1; I_ <= N; ++I_) {
        NA(I_) = NB(I_);
    }
    return;
}

void SETABL() {
    constexpr i64 NMAX = 4;
    constexpr i64 MAXNORB2 = 500;
    constexpr i64 MAXLEV = 20;
    FArr<i64, 2> ITABLE(cb_ITABLE.ITABLE, NMAX, MAXNORB2);
    FArr<i64, 2> IYANG(cb_YANG.IYANG, MAXNORB2, MAXLEV);
    i64 I_{};
    i64 J{};
    i64 ITEMP{};
    i64 K{};
    for (I_ = 1; I_ <= NMAX; ++I_) {
        for (J = 1; J <= MAXNORB2; ++J) {
            ITEMP = 0.0e0;
            for (K = 1; K <= J; ++K) {
                ITEMP = ITEMP + IBINOM(lv<i64>(I_ - 1), lv<i64>(K - 1)) * IBINOM(J, K);
            }
            ITABLE(I_, J) = ITEMP;
        }
    }
    return;
}

i64 IBINOM(i64& __restrict__ N, i64& __restrict__ M) {
    i64 result_{};
    i64 I_{};
    result_ = 1;
    for (I_ = 1; I_ <= M; ++I_) {
        result_ = (i64)((uint64_t)result_ * (uint64_t)(N - I_ + 1));  // wraps for unused large table entries
    }
    for (I_ = 2; I_ <= M; ++I_) {
        result_ = result_ / I_;
    }
    return result_;
    return result_;
}

void SETINXN(i64& __restrict__ N, i64* __restrict__ INDX_p, i64& __restrict__ IDCOMP) {
    constexpr i64 NMAX = 4;
    constexpr i64 MAXNORB2 = 500;
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    FArr<i64, 2> ITABLE(cb_ITABLE.ITABLE, NMAX, MAXNORB2);
    FArr<i64, 1> INDX(INDX_p, N);
    i64 K{};
    i64 ITEMP{};
    static const char FMT_101[] = "('N.GT.NMAX')";
    if (N > NMAX) {
        {
            Out iow_(IOUTVB, FMT_101, nullptr);
        }
        f_stop();
    }
    SHELL2(N, INDX.ptr());
    IDCOMP = 1;
    { const i64 hi218_ = N - 1;
      for (K = 0; K <= hi218_; ++K) {
        ITEMP = INDX(N - K) - 1;
        if (ITEMP > MAXNORB2) {
            ABORT0(lit("MAXNORB2=500 "));
        }
        if (ITEMP > 0) {
            IDCOMP = IDCOMP + ITABLE(N - K, ITEMP);
        }
    }
    }
    return;
}

void SHELL2(i64& __restrict__ N, i64* __restrict__ IX_p) {
    FArr<i64, 1> IX(IX_p, N);
    i64 J{};
    i64 NMJ{};
    i64 IFLAG{};
    i64 I_{};
    i64 L{};
    i64 ITX{};
    if (N <= 1) return;
    J = N;
    L5:;
    if (J == 1) goto L20;
    J = J / 2;
    NMJ = N - J;
    L8:;
    IFLAG = 0;
    for (I_ = 1; I_ <= NMJ; ++I_) {
        L = I_ + J;
        if (IX(I_) <= IX(L)) goto L10;
        ITX = IX(I_);
        IX(I_) = IX(L);
        IX(L) = ITX;
        IFLAG = 1;
        L10:;
    }
    if (IFLAG == 1) goto L8;
    goto L5;
    L20:;
    return;
}

void RVB(i64& __restrict__ NSTR, double* __restrict__ CSTR_p, double* __restrict__ VBS_p, double* __restrict__ VBH_p, i64& __restrict__ MWRK, double& __restrict__ F2, FStr FLAG, i64& __restrict__ LASTITER, i64& __restrict__ MGRP) {
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    FArr<double, 1> CSTR(CSTR_p, Dim(1, 0));
    FArr<double, 1> VBS(VBS_p, Dim(1, 0));
    FArr<double, 1> VBH(VBH_p, Dim(1, 0));
    double E_s[5000];
    FArr<double, 1> E(E_s, 5000);
    i64 IOENGI{};
    i64 NROOT{};
    i64 NROOTPRT{};
    i64 NW1{};
    i64 NW2{};
    i64 NW3{};
    i64 NW4{};
    i64 NW5{};
    i64 IJ{};
    i64 I_{};
    i64 J{};
    i64 IOK{};
    i64 NWROOT{};
    GETIOUNIT(lit("IOENGI  "), IOENGI);
    if (NSTR > 5000) ABORT0(lit("TooBigBstr"));
    sub(FLAG, 4, 7).assign(lit("ROOT"));
    NROOT = 1;
    NROOTPRT = 0;
    NW1 = 0;
    NW2 = NW1 + NSTR * NSTR;
    NW3 = NW2 + NSTR * NSTR;
    NW4 = NW3 + NSTR * NSTR;
    NW5 = NW4 + NSTR * NSTR;
    if (NW5 > MWRK) ABORT0(lit("RVB0000001"));
    const i64 work_size = std::max(NW5, NW4 + NSTR * (NSTR + 1) / 2 + 8 * NSTR);
    if (work_size > MWRK) ABORT0(lit("RVB0000001"));
    std::vector<double> scratch(static_cast<size_t>(work_size));
    FArr<double, 1> W(scratch.data(), Dim(1, 0));
    IJ = 0;
    for (I_ = 1; I_ <= NSTR; ++I_) {
        for (J = 1; J <= NSTR; ++J) {
            IJ = IJ + 1;
            W(NW1 + IJ) = VBH(IJ00(I_, J));
            W(NW2 + IJ) = VBS(IJ00(I_, J));
        }
    }
    IJ = 0;
    EG(NSTR, &W(NW1 + 1), &W(NW2 + 1), E.ptr(), &W(NW3 + 1), &W(NW4 + 1));
    LOCTOR(IOENGI, FLAG.p, lv<i64>(7), IOK, lv<i64>(0));
    if (IOK == 1) {
        {
            In ior_(IOENGI, nullptr, nullptr);
            ior_ >> NROOT;
        }
    }
    NWROOT = NW3 + (NROOT - 1) * NSTR;
    F2 = E(NROOT);
    for (I_ = 1; I_ <= NSTR; ++I_) {
        CSTR(I_) = W(NWROOT + I_);
    }
    sub(FLAG, 4, 9).assign(lit("NROOTP"));
    LOCTOR(IOENGI, FLAG.p, lv<i64>(9), IOK, lv<i64>(0));
    if (IOK == 1) {
        {
            In ior_(IOENGI, nullptr, nullptr);
            ior_ >> NROOTPRT;
        }
    }
    if (NROOTPRT > NSTR) NROOTPRT = NSTR;
    if (NROOTPRT > 0) {
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit("EIGENVALUES");
        }
        {
            Out iow_(IOUTVB, lit("(5F15.8)"), nullptr);
            { i64 hi219_ = NROOTPRT;
            for (I_ = 1; I_ <= hi219_; ++I_) {
                iow_ << E(I_);
            }
            }
        }
    }
    STRSYM(CSTR.ptr(), NSTR, FLAG);
    LOCTOR(IOENGI, lit("$PRINTHS").p, lv<i64>(8), IOK, lv<i64>(0));
    if (LASTITER == 1 && IOK == 1) {
        MPRINT3(NSTR, VBS.ptr(), VBH.ptr(), MGRP);
    }
    if (LASTITER == 1 && NSTR > 1) STRWEIT(NSTR, CSTR.ptr(), VBS.ptr(), MWRK);
    return;
}

void STRWEIT(i64& __restrict__ NSTR, double* __restrict__ CSTR_p, double* __restrict__ VBS_p, i64& __restrict__ MWRK) {
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    FArr<double, 1> CSTR(CSTR_p, Dim(1, 0));
    FArr<double, 1> VBS(VBS_p, Dim(1, 0));
    std::vector<double> scratch;
    FArr<double, 1> W;
    double CLWD_s[5000];
    FArr<double, 1> CLWD(CLWD_s, 5000);
    double WEIGHT_s[5000];
    FArr<double, 1> WEIGHT(WEIGHT_s, 5000);
    double CSTRN_s[5000];
    FArr<double, 1> CSTRN(CSTRN_s, 5000);
    double SHF_s[5000];
    FArr<double, 1> SHF(SHF_s, 5000);
    double SM1_s[5000];
    FArr<double, 1> SM1(SM1_s, 5000);
    i64 IOENGI{};
    i64 NWSHALF{};
    i64 LOWDINOLD{};
    i64 NW1{};
    i64 NW2{};
    i64 NW3{};
    i64 NW4{};
    i64 I_{};
    i64 IJ{};
    i64 J{};
    double WSUM{};
    double SHALF{};
    static const char FMT_1000[] = "(1X,'====Normalized structure coefficients====')";
    static const char FMT_1010[] = "(1X,'====Mulliken Weight (Chirgwin-Coulson)====')";
    static const char FMT_1020[] = "(1X,'====Lowdin Weight====')";
    static const char FMT_1030[] = "(1X,'====Hiberty Weight====')";
    static const char FMT_1040[] = "(1X,'====Inverse Overlap Weight (Gallup-Norbeck)====')";
    GETIOUNIT(lit("IOENGI  "), IOENGI);
    if (NSTR > 5000) ABORT0(lit("TooBigBstr"));
    NWSHALF = 0;
    LOWDINOLD = 0;
    NW1 = NWSHALF + NSTR * NSTR;
    NW2 = NW1 + NSTR * NSTR;
    NW3 = NW2 + NSTR * NSTR;
    NW4 = NW3 + NSTR * NSTR;
    if (NW4 > MWRK) ABORT0(lit("STRWEIT001"));
    scratch.assign(static_cast<size_t>(NW4), 0.0);
    W = FArr<double, 1>(scratch.data(), Dim(1, 0));
    GETIOUNIT(lit("IOENGI  "), IOENGI);
    LOCTOR(IOENGI, lit("$OLDLOWDIN").p, lv<i64>(10), LOWDINOLD, lv<i64>(0));
    for (I_ = 1; I_ <= NSTR; ++I_) {
        SHF(I_) = std::sqrt(VBS(IJ00(I_, I_)));
        if (LOWDINOLD == 1) SHF(I_) = 1.0e0;
    }
    IJ = 0;
    for (I_ = 1; I_ <= NSTR; ++I_) {
        for (J = 1; J <= NSTR; ++J) {
            IJ = IJ + 1;
            W(NW1 + IJ) = SHF(I_) * SHF(J) * VBS(IJ00(I_, J));
        }
    }
    SHALFMAT(NSTR, &W(NW1 + 1), &W(NWSHALF + 1), SM1.ptr(), &W(NW2 + 1), &W(NW3 + 1));
    WSUM = 0.0e0;
    for (I_ = 1; I_ <= NSTR; ++I_) {
        WEIGHT(I_) = 0.0e0;
        SHALF = std::sqrt(VBS(IJ00(I_, I_)));
        CSTRN(I_) = CSTR(I_) * SHALF;
        for (J = 1; J <= NSTR; ++J) {
            WEIGHT(I_) = WEIGHT(I_) + CSTR(I_) * CSTR(J) * VBS(IJ00(I_, J));
        }
        WSUM = WSUM + WEIGHT(I_);
    }
    for (I_ = 1; I_ <= NSTR; ++I_) {
        WEIGHT(I_) = WEIGHT(I_) / WSUM;
    }
    {
        Out iow_(IOUTVB, nullptr, nullptr);
    }
    {
        Out iow_(IOUTVB, FMT_1000, nullptr);
    }
    {
        Out iow_(IOUTVB, lit("(10F8.4)"), nullptr);
        { i64 hi220_ = NSTR;
        for (I_ = 1; I_ <= hi220_; ++I_) {
            iow_ << CSTRN(I_);
        }
        }
    }
    {
        Out iow_(IOUTVB, nullptr, nullptr);
    }
    {
        Out iow_(IOUTVB, FMT_1010, nullptr);
    }
    {
        Out iow_(IOUTVB, lit("(10F8.4)"), nullptr);
        { i64 hi221_ = NSTR;
        for (I_ = 1; I_ <= hi221_; ++I_) {
            iow_ << WEIGHT(I_);
        }
        }
    }
    {
        Out iow_(IOUTVB, nullptr, nullptr);
    }
    WSUM = 0.0e0;
    for (I_ = 1; I_ <= NSTR; ++I_) {
        WEIGHT(I_) = CSTRN(I_) * CSTRN(I_) / SM1(I_);
        WSUM = WSUM + WEIGHT(I_);
    }
    for (I_ = 1; I_ <= NSTR; ++I_) {
        WEIGHT(I_) = WEIGHT(I_) / WSUM;
    }
    {
        Out iow_(IOUTVB, FMT_1040, nullptr);
    }
    {
        Out iow_(IOUTVB, lit("(10F8.4)"), nullptr);
        { i64 hi222_ = NSTR;
        for (I_ = 1; I_ <= hi222_; ++I_) {
            iow_ << WEIGHT(I_);
        }
        }
    }
    {
        Out iow_(IOUTVB, nullptr, nullptr);
    }
    WSUM = 0.0e0;
    for (I_ = 1; I_ <= NSTR; ++I_) {
        CLWD(I_) = 0.0e0;
        for (J = 1; J <= NSTR; ++J) {
            IJ = (J - 1) * NSTR + I_;
            CLWD(I_) = CLWD(I_) + W(NWSHALF + IJ) * CSTR(J) * SHF(J);
        }
        WEIGHT(I_) = CLWD(I_) * CLWD(I_);
        WSUM = WSUM + WEIGHT(I_);
    }
    for (I_ = 1; I_ <= NSTR; ++I_) {
        WEIGHT(I_) = WEIGHT(I_) / WSUM;
    }
    if (LOWDINOLD == 1) {
        {
            Out iow_(IOUTVB, lit("(\" OLD LOWDIN WEIGHTS WILL BE PRINTED\")"), nullptr);
        }
    }
    {
        Out iow_(IOUTVB, FMT_1020, nullptr);
    }
    {
        Out iow_(IOUTVB, lit("(10F8.4)"), nullptr);
        { i64 hi223_ = NSTR;
        for (I_ = 1; I_ <= hi223_; ++I_) {
            iow_ << WEIGHT(I_);
        }
        }
    }
    {
        Out iow_(IOUTVB, nullptr, nullptr);
    }
    WSUM = 0.0e0;
    for (I_ = 1; I_ <= NSTR; ++I_) {
        WEIGHT(I_) = f_pow(CSTRN(I_), 2);
        WSUM = WSUM + WEIGHT(I_);
    }
    for (I_ = 1; I_ <= NSTR; ++I_) {
        WEIGHT(I_) = WEIGHT(I_) / WSUM;
    }
    {
        Out iow_(IOUTVB, FMT_1030, nullptr);
    }
    {
        Out iow_(IOUTVB, lit("(10F8.4)"), nullptr);
        { i64 hi224_ = NSTR;
        for (I_ = 1; I_ <= hi224_; ++I_) {
            iow_ << WEIGHT(I_);
        }
        }
    }
    {
        Out iow_(IOUTVB, nullptr, nullptr);
    }
    return;
}

i64 IJ00(i64& __restrict__ I_, i64& __restrict__ J) {
    FArr<i64, 1> IA(cb_IAA.IA, 100000L);
    i64 result_{};
    if (I_ > J) {
        result_ = IA(I_) + J;
    } else {
        result_ = IA(J) + I_;
    }
    return result_;
    return result_;
}

i64 IJ01(i64& __restrict__ I_, i64& __restrict__ J) {
    FArr<i64, 1> IB(cb_IBB.IB, 100000L);
    i64& MWIN = cb_IBB.MWIN;
    i64& MORBI = cb_IBB.MORBI;
    i64 result_{};
    if (I_ > J) {
        if (J <= MORBI) result_ = IB(I_) + J;
        if (J > MORBI) result_ = IB(MWIN) + (I_ - MORBI) * (I_ - MORBI - 1) / 2 + J;
    } else {
        if (I_ <= MORBI) result_ = IB(J) + I_;
        if (I_ > MORBI) result_ = IB(MWIN) + (J - MORBI) * (J - MORBI - 1) / 2 + I_;
    }
    return result_;
    return result_;
}

void SETIAA() {
    FArr<i64, 1> IA(cb_IAA.IA, 100000L);
    i64 I_{};
    IA(1) = 0;
    for (I_ = 2; I_ <= 100000L; ++I_) {
        IA(I_) = IA(I_ - 1) + I_ - 1;
    }
    return;
}

void SETIND(i64& __restrict__ M, i64& __restrict__ NORT) {
    FArr<i64, 1> IA(cb_IAA.IA, 100000L);
    FArr<i64, 1> IB(cb_IBB.IB, 100000L);
    i64& MWIN = cb_IBB.MWIN;
    i64& MORBI = cb_IBB.MORBI;
    FArr<i64, 1> IC(cb_ICC.IC, 100000L);
    FArr<i64, 1> ID(cb_IDD.ID, 100000L);
    i64 MSQ{};
    i64 NORTSQ{};
    i64 I_{};
    i64 NV{};
    MORBI = NORT;
    MWIN = M;
    MSQ = IA(M + 1);
    NORTSQ = IA(NORT + 1);
    for (I_ = 1; I_ <= NORT; ++I_) {
        IB(I_) = I_ * (I_ - 1) / 2;
    }
    for (I_ = NORT + 1; I_ <= M; ++I_) {
        IB(I_) = IB(NORT) + (I_ - NORT) * NORT;
    }
    IB(M + 1) = IB(M) + NORT;
    NV = IB(M + 1);
    for (I_ = 1; I_ <= NV + 1; ++I_) {
        IC(I_) = (I_ - 1) * NV;
    }
    for (I_ = NV + 2; I_ <= MSQ; ++I_) {
        IC(I_) = IC(NV + 1) + (I_ - NV - 1) * NORTSQ;
    }
    IC(MSQ + 1) = IC(MSQ) + NORTSQ;
    for (I_ = 1; I_ <= NV + 1; ++I_) {
        ID(I_) = I_ * (I_ - 1) / 2;
    }
    for (I_ = NV + 2; I_ <= MSQ; ++I_) {
        ID(I_) = ID(NV + 1) + (I_ - NV - 1) * NORTSQ;
    }
    ID(MSQ + 1) = ID(MSQ) + NORTSQ;
    return;
}
