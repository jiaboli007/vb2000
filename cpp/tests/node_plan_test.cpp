// Unit tests of the task pool and of the node-list planner.
//
// The planner is tested semantically: random trees of nodes are evaluated symbolically, once in
// order and once task by task (each task on a fresh workspace, prerequisites first), and every
// terminal node must see the same level in both runs.
#include "core/task_pool.hpp"
#include "vb/node_plan.hpp"

#include <algorithm>
#include <atomic>
#include <cassert>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <mutex>
#include <random>
#include <set>
#include <stdexcept>
#include <thread>
#include <vector>

using vb2000::NodePlan;
using vb2000::PlanNode;
using vb2000::TaskPool;

namespace {

void testPool() {
    TaskPool pool(4);
    for (int64_t tasks : {1, 5, 101}) {
        std::vector<std::atomic<int>> visits(static_cast<size_t>(tasks));
        pool.run(tasks, 4, [&](int64_t t, unsigned) { ++visits[static_cast<size_t>(t)]; });
        for (auto& v : visits) assert(v == 1);
    }
    // Workers that wake after a region has finished must not disturb the next region.
    for (int repeat = 0; repeat < 3000; ++repeat) {
        const int64_t tasks = repeat % 7 + 1;
        std::vector<std::atomic<int>> visits(static_cast<size_t>(tasks));
        pool.run(tasks, 4, [&](int64_t t, unsigned) { ++visits[static_cast<size_t>(t)]; });
        for (auto& v : visits) assert(v == 1);
    }
    // Only the requested number of threads takes part; thread 0 is the caller.
    for (unsigned participants : {1u, 2u, 3u}) {
        std::set<unsigned> seen;
        std::mutex mutex;
        pool.run(64, participants, [&](int64_t, unsigned worker) {
            std::this_thread::sleep_for(std::chrono::microseconds(200));
            std::lock_guard<std::mutex> lock(mutex);
            seen.insert(worker);
        });
        assert(*seen.rbegin() < participants);
    }
    // A stalled task must not delay the others: they are claimed by the remaining threads.
    {
        std::atomic<int> others{0}, seen_by_stalled{-1};
        pool.run(100, 4, [&](int64_t t, unsigned) {
            if (t == 0) {
                std::this_thread::sleep_for(std::chrono::milliseconds(300));
                seen_by_stalled = others.load();
            } else {
                ++others;
            }
        });
        assert(seen_by_stalled == 99);
    }
    // The first exception is rethrown and the pool stays usable.
    bool thrown = false;
    try {
        pool.run(50, 4, [&](int64_t t, unsigned) { if (t == 7) throw std::runtime_error("boom"); });
    } catch (const std::runtime_error&) {
        thrown = true;
    }
    assert(thrown);
    std::atomic<int> after{0};
    pool.run(10, 4, [&](int64_t, unsigned) { ++after; });
    assert(after == 10);
    pool.run(0, 4, [](int64_t, unsigned) { assert(false); });
}

// A random list in the shape the algebrant trees have: groups that share a prefix of levels and end
// in a terminal node reading the deepest level of the group.
std::vector<PlanNode> randomTree(std::mt19937& rng, int max_rank, int groups) {
    std::vector<PlanNode> nodes;
    int valid = 0;   // levels 1..valid hold the current chain
    for (int g = 0; g < groups; ++g) {
        int depth = std::uniform_int_distribution<int>(1, max_rank)(rng);
        const int keep = std::uniform_int_distribution<int>(0, std::min(valid, depth - 1))(rng);
        for (int r = keep + 1; r <= depth; ++r) {
            nodes.push_back({r - 1, r, false, 1.0 + std::uniform_int_distribution<int>(0, 40)(rng)});
        }
        valid = depth;
        nodes.push_back({depth, max_rank + 1, true, 1.0 + std::uniform_int_distribution<int>(0, 200)(rng)});
    }
    return nodes;
}

// Symbolic evaluation: a level is a hash of the chain that produced it.
struct Machine {
    std::vector<uint64_t> level;
    explicit Machine(size_t ranks) : level(ranks, 0xdeadbeefULL) {}
    static uint64_t mix(uint64_t a, uint64_t b) { return (a ^ (b + 0x9e3779b97f4a7c15ULL + (a << 6) + (a >> 2))) * 0xff51afd7ed558ccdULL; }
    // Returns the value a terminal node reads, or 0 for a non-terminal node.
    uint64_t run(const PlanNode& node, size_t index) {
        const uint64_t input = node.rank_in == 0 ? 0 : level[static_cast<size_t>(node.rank_in)];
        if (node.terminal) return mix(input, index + 1);
        level[static_cast<size_t>(node.rank_out)] = mix(input, index + 1);
        return 0;
    }
};

void testPlanner() {
    std::mt19937 rng(12345);
    for (int round = 0; round < 300; ++round) {
        const int max_rank = std::uniform_int_distribution<int>(2, 9)(rng);
        const std::vector<PlanNode> nodes = randomTree(rng, max_rank, std::uniform_int_distribution<int>(3, 120)(rng));
        const unsigned wanted = std::uniform_int_distribution<unsigned>(2, 40)(rng);
        const unsigned slots = std::uniform_int_distribution<unsigned>(1, 9)(rng);
        const NodePlan plan = vb2000::planNodeTasks(nodes, wanted, slots);
        if (plan.tasks.empty()) continue;

        // The tasks partition the list.
        std::vector<int> covered(nodes.size(), 0);
        for (const auto& task : plan.tasks) {
            assert(task.first < task.last);
            for (int64_t q = task.first; q < task.last; ++q) ++covered[static_cast<size_t>(q)];
            assert(std::is_sorted(task.prerequisites.begin(), task.prerequisites.end()));
            for (int64_t p : task.prerequisites) assert(p < task.first && !nodes[static_cast<size_t>(p)].terminal);
        }
        assert(std::all_of(covered.begin(), covered.end(), [](int c) { return c == 1; }));

        // Every task is in exactly one slot, and the plan does not depend on anything but its input.
        std::vector<int> assigned(plan.tasks.size(), 0);
        assert(plan.slots.size() == slots);
        for (const auto& slot : plan.slots)
            for (size_t task : slot) ++assigned[task];
        assert(std::all_of(assigned.begin(), assigned.end(), [](int c) { return c == 1; }));
        const NodePlan again = vb2000::planNodeTasks(nodes, wanted, slots);
        assert(again.slots == plan.slots && again.tasks.size() == plan.tasks.size());

        // Task by task on fresh workspaces gives what the serial order gives.
        std::vector<uint64_t> expected(nodes.size(), 0), actual(nodes.size(), 0);
        Machine serial(static_cast<size_t>(max_rank) + 2);
        for (size_t q = 0; q < nodes.size(); ++q) expected[q] = serial.run(nodes[q], q);
        for (const auto& task : plan.tasks) {
            Machine fresh(static_cast<size_t>(max_rank) + 2);
            for (int64_t p : task.prerequisites) fresh.run(nodes[static_cast<size_t>(p)], static_cast<size_t>(p));
            for (int64_t q = task.first; q < task.last; ++q)
                actual[static_cast<size_t>(q)] = fresh.run(nodes[static_cast<size_t>(q)], static_cast<size_t>(q));
        }
        assert(expected == actual);
    }
    // Lists that are not valid trees, or have nothing to share, give no plan.
    assert(vb2000::planNodeTasks({}, 8, 4).tasks.empty());
    assert(vb2000::planNodeTasks({{0, 1, false, 1.0}}, 1, 4).tasks.empty());
    assert(vb2000::planNodeTasks({{3, 4, false, 1.0}, {4, 9, true, 1.0}}, 8, 4).tasks.empty());   // no producer of rank 3
    assert(vb2000::planNodeTasks({{0, 1, false, 0.0}, {1, 9, true, 0.0}}, 8, 4).tasks.empty());   // no work
}

void testDeal() {
    // Every item goes to exactly one slot, in ascending order, and the result is repeatable.
    std::mt19937 rng(99);
    for (int round = 0; round < 200; ++round) {
        std::vector<double> cost(std::uniform_int_distribution<int>(0, 300)(rng));
        for (double& c : cost) c = std::uniform_int_distribution<int>(1, 1000)(rng);
        const unsigned slots = std::uniform_int_distribution<unsigned>(1, 12)(rng);
        const auto dealt = vb2000::dealByCost(cost, slots);
        assert(dealt.size() == slots && dealt == vb2000::dealByCost(cost, slots));
        std::vector<int> seen(cost.size(), 0);
        std::vector<double> load(slots, 0.0);
        double total = 0.0, largest = 0.0;
        for (size_t s = 0; s < dealt.size(); ++s) {
            assert(std::is_sorted(dealt[s].begin(), dealt[s].end()));
            for (size_t item : dealt[s]) { ++seen[item]; load[s] += cost[item]; }
        }
        for (double c : cost) { total += c; largest = std::max(largest, c); }
        assert(std::all_of(seen.begin(), seen.end(), [](int c) { return c == 1; }));
        // Largest-first dealing is never worse than the mean plus the largest item.
        if (!cost.empty()) assert(*std::max_element(load.begin(), load.end()) <= total / slots + largest);
    }
    // Triangular weights (the rows of a triangular loop) are balanced to a small fraction.
    std::vector<double> rows(190);
    for (size_t i = 0; i < rows.size(); ++i) rows[i] = static_cast<double>(i + 1) * (i + 2) / 2;
    const auto dealt = vb2000::dealByCost(rows, 8);
    double total = 0.0, busiest = 0.0;
    for (const auto& slot : dealt) {
        double load = 0.0;
        for (size_t i : slot) load += rows[i];
        total += load;
        busiest = std::max(busiest, load);
    }
    assert(busiest < 1.02 * total / 8);
}

}  // namespace

int main() {
    testPool();
    testPlanner();
    testDeal();
    std::puts("ok");
}
