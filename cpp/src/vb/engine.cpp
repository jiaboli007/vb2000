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

// Top level VB engine and ALGEBRANT driver
// Translated from vb2000.f by tools/f2cpp (direct translation, Fortran names and
// semantics preserved).  Routines: VBENGINE, ALGEBRANT, COMPSIZE
#include "vb2000_decl.hpp"

#include <algorithm>
#include <cstring>
#include <vector>

void VBENGINE(double& __restrict__ ETOTAL) {
    constexpr i64 MAXCEN = 200;
    constexpr i64 MAXBFN = 1350;
    constexpr i64 NEXTRA = 20;
    constexpr i64 MAXEXT = MAXBFN + NEXTRA;
    constexpr i64 MAXGRP = 49;
    i64& NATOM = cb_GENINF.NATOM;
    i64& NELE = cb_GENINF.NELE;
    i64& NSPIN = cb_GENINF.NSPIN;
    i64& NBASIS = cb_GENINF.NBASIS;
    FArr<i64, 1> NATNUM(cb_GENINF.NATNUM, MAXCEN);
    FArr<i64, 1> NATBAS(cb_GENINF.NATBAS, MAXCEN);
    double& ENREP = cb_GENINF.ENREP;
    FArr<double, 2> XYZ(cb_GENINF.XYZ, 3, MAXCEN);
    CArr<1> BFLABE(cb_GENINF.BFLABE, 12, MAXBFN);
    FStr BASNAME(cb_GENINF.BASNAME, 20);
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
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    i64& MEMWRK = cb_VB2MEM.MEMWRK;
    i64& MSCRATCH = cb_VB2MEM.MSCRATCH;
    i64& MHIGH = cb_VB2MEM.MHIGH;
    double E_s[5000];
    FArr<double, 1> E(E_s, 5000);
    char SOURCEDAT_s[64];
    FStr SOURCEDAT(SOURCEDAT_s, 64);
    SOURCEDAT.fill();
    i64 MAXWRK{};
    i64 IFLAG{};
    i64 ICHARGE{};
    i64 MULTI{};
    i64 IOHFORB{};
    i64 NE{};
    double ENERGY{};
    KEY(49) = 0;
    MAXWRK = 6500000L;
    MAXWRK = MEMWRK;
    {
        Out iow_(IOUTVB, lit("(\" MAXIMUM DYNAMIC MEMORY IS: \",I14,/)"), nullptr);
        iow_ << MAXWRK;
    }
    IFLAG = 0;
    IFLAG = 1;
    PRECALC(ICHARGE, MULTI, SOURCEDAT, IFLAG);
    GETIOUNIT(lit("IOHFORB "), IOHFORB);
    if (IFLAG == 1) {
        NE = 0;
        {
            vb2000::MolecularIntegralInfo info = vb2000::integralEngine().compute(std::string(SOURCEDAT.p, (size_t)f_len_trim(SOURCEDAT)));
            ENREP = info.nuclear_repulsion;
            NBASIS = info.nbasis;
            NATOM = info.natom;
            NE = info.nelectrons;
        }
        NELE = NE - ICHARGE;
        NSPIN = MULTI - 1;
        {
            const i64 nsq = NBASIS * NBASIS;
            // EG uses a packed matrix and an eight-column GIVEIS work array.
            const i64 work_size = std::max(3 * nsq, nsq + NBASIS * (NBASIS + 1) / 2 + 8 * NBASIS);
            // The original program drew six matrices and the work array from its memory limit.
            if (9 * nsq > MEMWRK || 6 * nsq + work_size > MEMWRK) {
                {
                    Out iow_(IOUTVB, nullptr, nullptr);
                    iow_ << lit("SCRATCH SPACE IS TOO SMALL");
                }
                ABORT0(lit("VBENGINE01"));
            }
            MHIGH = f_max(MHIGH, 9 * nsq);
            std::vector<double> S(static_cast<size_t>(nsq));
            std::vector<double> H(static_cast<size_t>(nsq));
            std::vector<double> V(static_cast<size_t>(nsq));
            std::vector<double> F(static_cast<size_t>(nsq));
            std::vector<double> P(static_cast<size_t>(nsq));
            std::vector<double> PW(static_cast<size_t>(nsq));
            std::vector<double> W(static_cast<size_t>(work_size));
            vb2000::integralEngine().read1e(S.data(), H.data());
            if (IMOLDEN != 1) {
                if (IPNT <= 1) HFSCF(NELE, NSPIN, S.data(), H.data(), V.data(), F.data(), P.data(), PW.data(), W.data(), NBASIS, IOHFORB, lv<i64>(128), ENERGY, ENREP, E.ptr(), BFLABE.ptr());
                ETOTAL = ENERGY;
            }
        }
    }
    L1:;
    ALGEBRANT(ETOTAL);
    return;
}

void ALGEBRANT(double& __restrict__ ETOTAL) {
    constexpr i64 MAXCEN = 200;
    constexpr i64 MAXBFN = 1350;
    constexpr i64 NEXTRA = 20;
    constexpr i64 MAXEXT = MAXBFN + NEXTRA;
    constexpr i64 MAXGRP = 49;
    constexpr i64 MAXNAB = MAXCEN * MAXBFN / 2;
    constexpr i64 MAXBF2 = MAXBFN * MAXBFN;
    i64& NATOM = cb_GENINF.NATOM;
    i64& NELE = cb_GENINF.NELE;
    i64& NSPIN = cb_GENINF.NSPIN;
    i64& NBASIS = cb_GENINF.NBASIS;
    FArr<i64, 1> NATNUM(cb_GENINF.NATNUM, MAXCEN);
    FArr<i64, 1> NATBAS(cb_GENINF.NATBAS, MAXCEN);
    double& ENREP = cb_GENINF.ENREP;
    FArr<double, 2> XYZ(cb_GENINF.XYZ, 3, MAXCEN);
    CArr<1> BFLABE(cb_GENINF.BFLABE, 12, MAXBFN);
    FStr BASNAME(cb_GENINF.BASNAME, 20);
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
    i64& NAOBAS = cb_ROTADD.NAOBAS;
    i64& LAOBAS = cb_ROTADD.LAOBAS;
    i64& NOCBAS = cb_ROTADD.NOCBAS;
    i64& LOCBAS = cb_ROTADD.LOCBAS;
    i64& ND1STA = cb_ROTADD.ND1STA;
    i64& ND2STA = cb_ROTADD.ND2STA;
    i64& LD1STA = cb_ROTADD.LD1STA;
    i64& LD2STA = cb_ROTADD.LD2STA;
    i64& LGDMP = cb_ROTADD.LGDMP;
    FArr<i64, 1> N1DADD(cb_ROTADD.N1DADD, 100);
    FArr<i64, 1> N2DADD(cb_ROTADD.N2DADD, 100);
    FArr<i64, 1> NB1ADD(cb_ROTADD.NB1ADD, 100);
    FArr<i64, 1> NB2ADD(cb_ROTADD.NB2ADD, 100);
    i64& MEMWRK = cb_VB2MEM.MEMWRK;
    i64& MSCRATCH = cb_VB2MEM.MSCRATCH;
    i64& MHIGH = cb_VB2MEM.MHIGH;
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    double& DPW = cb_DPENAL.DPW;
    double& DEPS = cb_DPENAL.DEPS;
    double& DPWMAX = cb_DPENAL.DPWMAX;
    double& DENERGY = cb_DPENAL.DENERGY;
    i64& NITER = cb_DPENAL.NITER;
    i64& MAXMICRO = cb_DPENAL.MAXMICRO;
    std::vector<double> state;
    FArr<double, 1> RWRK;
    i64& NTYPE = cb_LTAB.NTYPE;
    i64& MAPINCORE = cb_LTAB.MAPINCORE;
    i64& MEL = cb_LTAB.MEL;
    i64& MSP = cb_LTAB.MSP;
    FArr<i64, 2> LOOKTB(cb_LTAB.LOOKTB, 6, 100);
    FArr<i64, 2> NGRECD(cb_LTAB.NGRECD, 4, 100);
    i64& NPK1 = cb_AGCODE.NPK1;
    i64& NPK2 = cb_AGCODE.NPK2;
    i64& NPK3 = cb_AGCODE.NPK3;
    FArr<double, 1> OVM(cb_INVERS.OVM, 129);
    FArr<double, 1> VMO(cb_LMODAT.VMO, MAXBF2);
    FArr<double, 1> VLMO(cb_LMODAT.VLMO, MAXBF2);
    FArr<i64, 2> LMOLAB(cb_LMODAT.LMOLAB, 2, MAXBFN);
    FArr<i64, 2> LMOATM(cb_LMODAT.LMOATM, 5, MAXBFN);
    FArr<double, 1> PGM(cb_LMODAT.PGM, MAXNAB);
    FArr<double, 1> ENGLMO(cb_LMODAT.ENGLMO, MAXBFN);
    CArr<1> BONDLAB(cb_LMODAT.BONDLAB, 8, MAXBFN);
    FArr<i64, 2> MCLMO(cb_LMODAT.MCLMO, 5, 80);
    i64& LHFLAG = cb_LMODAT.LHFLAG;
    double ETOLD{};
    i64 I_{};
    double TIME1{};
    double TIME0{};
    i64 NFIRST{};
    i64 MSIZE1{};
    i64 IOVBORB{};
    i64 IOENGI{};
    i64 ISTEP{};
    double EPS{};
    i64 LWRK1{};
    i64 LWRK2{};
    i64 LWRK3{};
    i64 MSIZE2{};
    i64 MSIZE3{};
    i64 MSIZE4{};
    i64 NWNEED{};
    i64 LNAOBAS{};
    i64 LLAOBAS{};
    i64 LND1STA{};
    i64 LND2STA{};
    i64 LASTITER{};
    i64 MITER1{};
    i64 MITER{};
    double EDIFF{};
    double ABSDIF{};
    i64 ICHAPRT{};
    i64 IOK{};
    i64 NORBX{};
    i64 NOCB{};
    i64 NPRT{};
    i64 NFIST{};
    i64 NLAST{};
    i64 K{};
    i64 J{};
    i64 orbital_count{};
    i64 window_count{};
    i64 transform_count{};
    i64 orbital_end{};
    double TIME2{};
    double TIME{};
    static const char FMT_101[] = "(' INSUFFICIENT MEMORY - NWNEED =',I16)";
    static const char FMT_1599[] = "(//' ********** MACRO ITERATION IS NOT FULLY CONVERGED. ',      '********** '//,       ' ENERGY DIFF =',F14.10,', ENERGY THREHSOLD =',F14.10//)";
    static const char FMT_1600[] = "(' NOT CONVERGED WITH FULL DPW. THE CURRENT DPW = ',F15.5)";
    static const char FMT_1000[] = "(/' ENERGY AND DIFF OF MACROITER',I5,' =',2F18.10)";
    static const char FMT_1100[] = "(/,' STATISTICS OF CPU TIMES (SECONDS)'/       ' CPU TIME FOR INITIALIZATION ',F12.3/       ' CPU TIME FOR MACROITERATION ',F12.3/       ' TOTAL CPU TIME              ',F12.3/)";
    static const char FMT_1101[] = "(/,\" WORDS OF DYNAMIC MEMORY USED IN VB2000 CODE ONLY:\",I12)";
    static const char FMT_1700[] = "(/' ORBITALS OF EACH ELECTRON GROUP IN AO BASIS: ORBITAL(GROUP)')";
    static const char FMT_1800[] = "(1X,75(1H=)/'    Orbital#    ',6I10)";
    static const char FMT_1810[] = "('      Group#    ',6I10)";
    static const char FMT_1850[] = "(1X,75(1H-)/'  AO# LABELS')";
    static const char FMT_1900[] = "(I4,A12,6F10.5)";
    MEL = 0;
    MSP = 0;
    ETOLD = 0.0e0;
    DPW = 0.0e0;
    DPWMAX = 0.0e0;
    NPK1 = 64;
    NPK2 = NPK1 * NPK1;
    NPK3 = NPK2 * NPK1;
    for (I_ = -64; I_ <= 64; ++I_) {
        if (I_ != 0) OVM(I_ + 65) = 1.0e0 / double(I_);
    }
    if (MTHEORY == 1) goto L998;
    YANGHUI();
    TIME1 = XCLOCK();
    SETABL();
    TIME0 = XCLOCK();
    L998:;
    NFIRST = 1;
    MSIZE1 = MEMWRK;
    GETIOUNIT(lit("IOVBORB "), IOVBORB);
    GETIOUNIT(lit("IOENGI  "), IOENGI);
    f_rewind(IOVBORB);
    INPUTVB(state, MSIZE1);
    // Orbital and density state; the allocation covers at least the orbital and window-orbital arrays.
    if (state.size() < static_cast<size_t>((NBASIS + NEXTRA) * NBASIS + NBASIS * NBASIS)) {
        state.resize(static_cast<size_t>((NBASIS + NEXTRA) * NBASIS + NBASIS * NBASIS));
    }
    RWRK = FArr<double, 1>(state.data(), Dim(1, 0));
    ISTEP = IPNT;
    if (LTEST == 1) {
        VISUAL(VLMO.ptr(), state.data(), ISTEP);
        {
            Out iow_(IOUTVB, lit("(A23,/)"), nullptr);
            iow_ << lit(" TEST RUN ONLY - ENDING");
        }
        return;
    }
    if (IRESTART < 0 && MTHEORY != 1) return;
    EPS = f_pow(10.0e0, (-NEPS));
    DEPS = EPS;
    TIME1 = XCLOCK();
    LWRK1 = LGDMP + NBASIS * (NBASIS + 1) / 2;
    LWRK2 = LWRK1 + NBASIS * NBASIS;
    LWRK3 = LWRK2 + NBASIS * (NBASIS + 1);
    MSIZE2 = MSIZE1 - LWRK2 + 1;
    MSIZE3 = MSIZE1 - LGDMP + 1;
    MSIZE4 = MSIZE1 - LWRK3 + 1;
    MHIGH = f_max(MHIGH, LWRK3 - 1);
    COMPSIZE(NWNEED);
    if (NWNEED > MSIZE1) {
        {
            Out iow_(IOUTVB, FMT_101, nullptr);
            iow_ << NWNEED;
        }
        ABORT0(lit("ALGEBRANT0"));
    }
    if (MSIZE4 <= 0) ABORT0(lit("ALGEBRANT1"));
    LNAOBAS = NAOBAS + NFIRST - 1;
    LLAOBAS = LAOBAS + NFIRST - 1;
    if (MTHEORY == 1) goto L999;
    LND1STA = ND1STA + NFIRST - 1;
    LND2STA = ND2STA + NFIRST - 1;
    orbital_count = 0;
    window_count = 0;
    transform_count = 0;
    for (I_ = 1; I_ <= NSUB; ++I_) {
        orbital_count += MLORBIT(I_);
        window_count = std::max(window_count, MWIN(I_));
        transform_count = std::max(transform_count, MLORBIT(I_) * NBASIS);
    }
    orbital_count = std::max({orbital_count, MBASIS, NBASIS + NEXTRA});
    orbital_end = std::max(NAOBAS + orbital_count * NBASIS - 1,
                           LAOBAS + window_count * NBASIS - 1);
    orbital_end = std::max(orbital_end, LWRK1 + transform_count - 1);
    if (orbital_end > MSIZE1) ABORT0(lit("ALGEBRANT2"));
    // Keep the whole orbital arrays addressable, as the offset layout requires.
    if (state.size() < static_cast<size_t>(orbital_end)) {
        state.resize(static_cast<size_t>(orbital_end));
        RWRK = FArr<double, 1>(state.data(), Dim(1, 0));
    }
    LASTITER = 0;
    { const i64 hi20_ = IMACRO;
      for (MITER1 = 1; MITER1 <= hi20_; ++MITER1) {
        MITER = MITER1;
        if (MITER == IMACRO) LASTITER = 1;
        VBOSYM(NBASIS, &RWRK(LNAOBAS));
        DVDCON(MITER, &RWRK(LNAOBAS), &RWRK(LLAOBAS), &RWRK(LND1STA), &RWRK(LND2STA), MSIZE2, ENREP, ETOTAL, LASTITER);
        ROTRAN(state.data(), MSIZE3, ETOTAL, MITER);
        VBOSYM(NBASIS, &RWRK(LNAOBAS));
        EDIFF = ETOTAL - ETOLD;
        {
            Out iow_(IOUTVB, FMT_1000, nullptr);
            iow_ << MITER;
            iow_ << ETOTAL;
            iow_ << EDIFF;
        }
        STOPNAN(ETOTAL);
        STOPNAN(EDIFF);
        FLUSH(IOUTVB);
        ETOLD = ETOTAL;
        DENERGY = f_abs(EDIFF);
        FLUSH(IOUTVB);
        if (LASTITER == 1) goto L100;
        ABSDIF = f_abs(EDIFF);
        if (f_abs(EDIFF) < EPS && DPW >= DPWMAX) LASTITER = 1;
    }
    }
    L100:;
    if (ABSDIF > EPS) {
        {
            Out iow_(IOUTVB, FMT_1599, nullptr);
            iow_ << ABSDIF;
            iow_ << EPS;
        }
    }
    if (DPW < DPWMAX) {
        {
            Out iow_(IOUTVB, FMT_1600, nullptr);
            iow_ << DPW;
        }
    }
    ICHAPRT = 0;
    LOCTOR(IOENGI, lit("$CHAPRT").p, lv<i64>(7), IOK, lv<i64>(0));
    if (IOK == 1) ICHAPRT = 1;
    VBPOPL(NSUB, MLORBIT.ptr(), state.data(), ICHAPRT, MSIZE1);
    f_rewind(IOVBORB);
    {
        UIn ior_(IOVBORB, -1, nullptr);
    }
    {
        UIn ior_(IOVBORB, -1, nullptr);
        ior_ >> I_;
        ior_ >> I_;
        ior_ >> NORBX;
    }
    {
        UIn ior_(IOVBORB, -1, nullptr);
        { i64 hi21_ = NBASIS * NORBX;
        for (I_ = 1; I_ <= hi21_; ++I_) {
            ior_ >> RWRK(LNAOBAS - 1 + I_);
        }
        }
    }
    NOCB = NB1ADD(NSUB + 1) - 1;
    NPRT = (NOCB + 5) / 6;
    {
        Out iow_(IOUTVB, FMT_1700, nullptr);
    }
    NFIST = 1;
    for (I_ = 1; I_ <= NPRT; ++I_) {
        NLAST = NFIST + 5;
        if (NLAST > NOCB) NLAST = NOCB;
        {
            Out iow_(IOUTVB, FMT_1800, nullptr);
            { i64 hi22_ = NLAST;
            for (K = NFIST; K <= hi22_; ++K) {
                iow_ << K;
            }
            }
        }
        {
            Out iow_(IOUTVB, FMT_1810, nullptr);
            { i64 hi23_ = NLAST;
            for (K = NFIST; K <= hi23_; ++K) {
                iow_ << IBASIS(K);
            }
            }
        }
        {
            Out iow_(IOUTVB, FMT_1850, nullptr);
        }
        for (J = 1; J <= NBASIS; ++J) {
            {
                Out iow_(IOUTVB, FMT_1900, nullptr);
                iow_ << J;
                iow_ << BFLABE(J);
                { i64 hi24_ = NLAST;
                for (K = NFIST; K <= hi24_; ++K) {
                    iow_ << RWRK(LNAOBAS - 1 + J + (K - 1) * NBASIS);
                }
                }
            }
        }
        {
            Out iow_(IOUTVB, nullptr, nullptr);
        }
        NFIST = NLAST + 1;
    }
    if (MTHEORY == 1) goto L999;
    VISUAL(&RWRK(LNAOBAS), &RWRK(LLAOBAS), ISTEP);
    VBOLGN(NATOM, NBASIS, NATNUM.ptr(), XYZ.ptr(), NATBAS.ptr(), BFLABE.ptr(), &RWRK(LNAOBAS), IOENGI);
    LOCTOR(IOENGI, lit("$PUNCHS").p, lv<i64>(7), IOK, lv<i64>(0));
    if (LASTITER == 1 && IOK == 1) PUNCHS(state.data(), LNAOBAS, LLAOBAS, NBASIS);
    {
        Out iow_(IOUTVB, FMT_1101, nullptr);
        iow_ << MHIGH;
    }
    L999:;
    TIME2 = XCLOCK();
    TIME = TIME2 - TIME0;
    TIME2 = TIME2 - TIME1;
    TIME1 = TIME1 - TIME0;
    {
        Out iow_(IOUTVB, FMT_1100, nullptr);
        iow_ << TIME1;
        iow_ << TIME2;
        iow_ << TIME;
    }
}

void COMPSIZE(i64& __restrict__ NWNEED) {
    constexpr i64 MAXCEN = 200;
    constexpr i64 MAXBFN = 1350;
    constexpr i64 NEXTRA = 20;
    constexpr i64 MAXEXT = MAXBFN + NEXTRA;
    constexpr i64 MAXGRP = 49;
    i64& NATOM = cb_GENINF.NATOM;
    i64& NELE = cb_GENINF.NELE;
    i64& NSPIN = cb_GENINF.NSPIN;
    i64& NBASIS = cb_GENINF.NBASIS;
    FArr<i64, 1> NATNUM(cb_GENINF.NATNUM, MAXCEN);
    FArr<i64, 1> NATBAS(cb_GENINF.NATBAS, MAXCEN);
    double& ENREP = cb_GENINF.ENREP;
    FArr<double, 2> XYZ(cb_GENINF.XYZ, 3, MAXCEN);
    CArr<1> BFLABE(cb_GENINF.BFLABE, 12, MAXBFN);
    FStr BASNAME(cb_GENINF.BASNAME, 20);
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
    i64& NAOBAS = cb_ROTADD.NAOBAS;
    i64& LAOBAS = cb_ROTADD.LAOBAS;
    i64& NOCBAS = cb_ROTADD.NOCBAS;
    i64& LOCBAS = cb_ROTADD.LOCBAS;
    i64& ND1STA = cb_ROTADD.ND1STA;
    i64& ND2STA = cb_ROTADD.ND2STA;
    i64& LD1STA = cb_ROTADD.LD1STA;
    i64& LD2STA = cb_ROTADD.LD2STA;
    i64& LGDMP = cb_ROTADD.LGDMP;
    FArr<i64, 1> N1DADD(cb_ROTADD.N1DADD, 100);
    FArr<i64, 1> N2DADD(cb_ROTADD.N2DADD, 100);
    FArr<i64, 1> NB1ADD(cb_ROTADD.NB1ADD, 100);
    FArr<i64, 1> NB2ADD(cb_ROTADD.NB2ADD, 100);
    i64 NOCORB{};
    i64 I_{};
    i64 NWHES{};
    i64 J{};
    i64 NDIMGRP{};
    i64 NSQ{};
    i64 MSQ{};
    i64 NV{};
    i64 NGSQ{};
    i64 MSCR1{};
    i64 MSCR3{};
    i64 MSCR{};
    i64 LWRK1{};
    i64 LWRK2{};
    i64 MXSIZE{};
    i64 MWKMISC{};
    i64 NX{};
    i64 NAGSIZE{};
    i64 MXSIZE2{};
    NOCORB = 0;
    for (I_ = 1; I_ <= NSUB; ++I_) {
        NOCORB = NOCORB + MLORBIT(I_);
    }
    NWHES = 0;
    for (I_ = 1; I_ <= NSUB - 1; ++I_) {
        for (J = I_ + 1; J <= NSUB; ++J) {
            if (NOTROT((J - 1) * (J - 2) / 2 + I_) == 0) {
                NDIMGRP = MLORBIT(I_) * MLORBIT(J);
                NWHES = NWHES + NDIMGRP * (NDIMGRP + 1) / 2;
            }
        }
    }
    for (I_ = 1; I_ <= NSUB; ++I_) {
        if (NOTROT(NSUB * (NSUB - 1) / 2 + I_) == 0) {
            NDIMGRP = MLORBIT(I_) * NVIR;
            NWHES = NWHES + NDIMGRP * (NDIMGRP + 1) / 2;
        }
    }
    NSQ = NOCORB * (NOCORB + 1) / 2;
    MSQ = NBASIS * (NBASIS + 1) / 2;
    NV = NSQ + NOCORB * NVIR;
    NGSQ = NV * (NV + 1) / 2 + (MSQ - NV) * NSQ;
    MSCR1 = f_pow(NBASIS, 3);
    MSCR3 = NGSQ + f_pow(NBASIS, 2);
    MSCR = f_max(MSCR1, MSCR3);
    LWRK1 = LGDMP + NBASIS * (NBASIS + 1) / 2;
    LWRK2 = LWRK1 + NBASIS * NBASIS;
    MXSIZE = LGDMP + NWHES + MSCR;
    for (I_ = 1; I_ <= NSUB; ++I_) {
        if (METHOD(I_) == 1 || MELE(I_) == 2 * MLORBIT(I_)) goto L10;
        MWKMISC = f_pow(MLORBIT(I_), 4);
        NX = (MELE(I_) + 1) / 2;
        NAGSIZE = 100 * f_pow(4, NX);
        MXSIZE2 = LWRK2 + MWKMISC + NAGSIZE;
        if (MXSIZE < MXSIZE2) MXSIZE = MXSIZE2;
        L10:;
    }
    NWNEED = MXSIZE;
    return;
}
