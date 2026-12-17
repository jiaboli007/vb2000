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

// VBSCF and LHF SCF iteration drivers
// Translated from vb2000.f by tools/f2cpp (direct translation, Fortran names and
// semantics preserved).  Routines: VBSCF, LHFSCF, BRITAB, LOOKUP
#include "vb2000_decl.hpp"
#include "core/padded_array.hpp"

#include <algorithm>
#include <vector>

void VBSCF(i64& __restrict__ MELX, i64& __restrict__ MSPX, i64& __restrict__ NBASIS, i64& __restrict__ MORBX, i64& __restrict__ MWINX, double* __restrict__ WBASIS_p, double* __restrict__ DMP_p, double* __restrict__ DMLOC_p, double* __restrict__ DM2LOC_p, i64& __restrict__ MW, i64& __restrict__ MGRP, FStr FLAG, i64& __restrict__ MITER, i64& __restrict__ LASTITER) {
    constexpr i64 NPA = 4000;
    constexpr i64 MAXNOB = 200;
    constexpr i64 MAXBFN = 1350;
    constexpr i64 MAXRBF = MAXNOB * MAXBFN;
    constexpr i64 MAXBLL = 12500;
    constexpr i64 NEXTRA = 20;
    constexpr i64 MAXEXT = MAXBFN + NEXTRA;
    constexpr i64 MAXGRP = 49;
    const i64 MM = vb2000::mapRecordLimit();
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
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
    FArr<double, 1> CSTR(cb_VBSTR.CSTR, 10000);
    FArr<i64, 1> NPHI(cb_VBSTR.NPHI, 100000L);
    i64& NSTR = cb_VBSTR.NSTR;
    double& EPS = cb_VBCTL.EPS;
    i64& MAXIT = cb_VBCTL.MAXIT;
    i64& NOPT = cb_VBCTL.NOPT;
    i64& IHESS = cb_VBCTL.IHESS;
    i64& NEWTON = cb_VBCTL.NEWTON;
    FArr<i64, 1> NOB(cb_VBCTL.NOB, MAXNOB);
    FArr<i64, 1> NVBI(cb_VBCTL.NVBI, 5000);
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
    FArr<i64, 1> NBTAB(cb_NBRTAB.NBTAB, MAXBLL);
    FArr<i64, 1> NOTAB(cb_NBRTAB.NOTAB, MAXBLL);
    FArr<double, 1> WBASIS(WBASIS_p, Dim(1, 0));
    FArr<double, 1> DMP(DMP_p, Dim(1, 0));
    FArr<double, 1> DMLOC(DMLOC_p, Dim(1, 0));
    FArr<double, 1> DM2LOC(DM2LOC_p, Dim(1, 0));
    char VBPATH_s[80];
    FStr VBPATH(VBPATH_s, 80);
    VBPATH.fill();
    lgc DECREASE{};
    static i64 INTDAT_s[270000];
    FArr<i64, 1> INTDAT(INTDAT_s, MAXRBF);
    double CONSTR_s[1000];
    FArr<double, 1> CONSTR(CONSTR_s, 1000);
    i64 ICONST_s[1000];
    FArr<i64, 1> ICONST(ICONST_s, 1000);
    static i64 MASKBRI_s[10000];
    FArr<i64, 1> MASKBRI(MASKBRI_s, 10000);
    static double BASIS0_s[33334];
    FArr<double, 1> BASIS0(BASIS0_s, 33334L);
    double CNORM_s[5000];
    FArr<double, 1> CNORM(CNORM_s, 5000);
    double DEV_s[4000];
    FArr<double, 1> DEV(DEV_s, NPA);
    i64 INDX_s[8000];
    FArr<i64, 2> INDX(INDX_s, 2, NPA);
    double DEV1_s[4000];
    FArr<double, 1> DEV1(DEV1_s, NPA);
    double VECT_s[4000];
    FArr<double, 1> VECT(VECT_s, NPA);
    static i64 NASTR_s[100000];
    FArr<i64, 1> NASTR(NASTR_s, 100000L);
    i64 INDXW_s[10];
    FArr<i64, 1> INDXW(INDXW_s, 10);
    double CSTRX_s[1000];
    FArr<double, 1> CSTRX(CSTRX_s, 1000);
    double XFACTOR_s[1000];
    FArr<double, 1> XFACTOR(XFACTOR_s, 1000);
    double DUMMY_s[1];
    FArr<double, 1> DUMMY(DUMMY_s, 1);
    static double SDM_s[270000];
    FArr<double, 1> SDM(SDM_s, MAXRBF);
    static double ORBLOC_s[270000];
    FArr<double, 1> ORBLOC(ORBLOC_s, MAXRBF);
    char MAPNNS_s[80];
    FStr MAPNNS(MAPNNS_s, 80);
    MAPNNS.fill();
    char MAPFILE_s[80];
    FStr MAPFILE(MAPFILE_s, 80);
    MAPFILE.fill();
    double CMAXCUT{};
    double CMAXX{};
    double CMAX{};
    i64 NORB{};
    i64 NOCORB{};
    i64 I_{};
    i64 IOMAP{};
    i64 IOHES{};
    i64 IOENGI{};
    i64 IVBO2E{};
    double CTLVAL{};
    i64 IDIIS{};
    i64 IOK{};
    i64 NOCCORB{};
    i64 NS{};
    i64 N{};
    i64 K{};
    i64 NBRIL{};
    i64 NORB2{};
    i64 NORB3{};
    i64 NWDM{};
    i64 NADDHESS{};
    i64 NADDS{};
    i64 NADDH{};
    i64 NADDG{};
    i64 NADDVBS{};
    i64 NADDVBH{};
    i64 NADDM{};
    i64 NADDSS{};
    i64 NADDAG{};
    i64 NREM1{};
    i64 MMX1{};
    i64 MMX2{};
    i64 MMX3{};
    i64 ICONV{};
    i64 NPAR{};
    i64 MSQ{};
    i64 MGSQ{};
    i64 MTX{};
    i64 MTXSQ{};
    i64 MSS{};
    i64 MHH{};
    i64 MGG{};
    i64 MMT1{};
    i64 MMT2{};
    i64 MMT3{};
    i64 MLAST{};
    i64 NREM2{};
    i64 NLORBI{};
    i64 NLCSTR{};
    i64 NONLIN{};
    i64 IFIX{};
    double RGQT{};
    double BGQT{};
    double EPT{};
    double RDAMP{};
    double TK{};
    double ERCTL{};
    double ENG1{};
    double ENG2{};
    double CMAXOLD{};
    i64 ITER{};
    i64 LDIAG{};
    i64 NDIISS{};
    i64 NDIISMAX{};
    i64 IOTEMPA{};
    i64 IOTEMPB{};
    i64 LBUFF{};
    i64 NSIZE{};
    i64 IHFPO{};
    i64 II{};
    double TIME{};
    i64 IDERANK{};
    i64 LPENADD1{};
    i64 LPENADD2{};
    double TDELOCAL{};
    double F2{};
    double SEIG{};
    double DAMPVEC{};
    double CRATE{};
    i64 ISTR{};
    i64 ISYMOPER{};
    double SSS{};
    double CN{};
    double SUM{};
    i64 IJ{};
    i64 J{};
    double CNN{};
    i64 ISPDEN{};
    i64 MWRK{};
    i64 NADDW{};
    i64 MADDSD{};
    i64 MADDW{};
    std::vector<double> hessian;
    std::vector<double> overlap_scratch;
    std::vector<double> density_scratch;
    std::vector<double> structure_overlap;
    std::vector<double> structure_hamiltonian;
    vb2000::PaddedArray overlap_integrals;
    vb2000::PaddedArray one_electron_integrals;
    vb2000::PaddedArray two_electron_integrals;
    static const char FMT_101[] = "(/' VB-ORBITAL OPTIMIZATION OF GROUP',I3,' ...')";
    static const char FMT_103[] = "(' GROUP =',I3,'  ITER =',I3,' CMAX = ',F17.14)";
    static const char FMT_1100[] = "(\" VBSCF NOT CONVERGED. CMAX = \",F17.14, \" AFTER \",        I3,\" ITERATIONS\")";
    IOCtl io_;
    CMAXCUT = 0.025e0;
    CMAXX = 0.0e0;
    CMAX = 0.0e0;
    if (LCIONLY == 1) return;
    MVBM = 0;
    NORB = MWINX;
    NOCORB = MORBX;
    for (I_ = 1; I_ <= NSTR; ++I_) {
        CSTRX(I_) = 1.0e0;
    }
    GETIOUNIT(lit("IOMAP   "), IOMAP);
    GETIOUNIT(lit("IOHES   "), IOHES);
    GETIOUNIT(lit("IOENGI  "), IOENGI);
    GETIOUNIT(lit("IVBO2E  "), IVBO2E);
    GETVBPATH(VBPATH);
    GETCTLVAL(lit("DIIS      "), CTLVAL, IDIIS);
    LOCTOR(IOENGI, lit("$CMAXCUT").p, lv<i64>(8), IOK, lv<i64>(0));
    if (IOK == 1) {
        {
            In ior_(IOENGI, nullptr, nullptr);
            ior_ >> CMAXCUT;
        }
    }
    NOCCORB = 0;
    for (I_ = 1; I_ <= MELX * NSTR; ++I_) {
        if (NPHI(I_) > NOCCORB) NOCCORB = NPHI(I_);
    }
    NOCORB = NOCCORB;
    NS = MSPX;
    N = MELX;
    for (K = 1; K <= NSTR * N; ++K) {
        NASTR(K) = NPHI(K);
    }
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
        io_ = IOCtl();
        f_open(IOMAP, OpenSpec().file(MAPFILE).status(lit("OLD")).form(lit("FORMATTED")), &io_);
        if (io_.err) goto L2112;
        goto L2111;
        L2112:;
        VBPATH.assign(lit("C:/VB2000NET/VB2000"));
        PATHST(MAPFILE, VBPATH, lit("/               "), MAPNNS, K);
        io_ = IOCtl();
        f_open(IOMAP, OpenSpec().file(MAPFILE).status(lit("OLD")).form(lit("FORMATTED")), &io_);
        if (io_.err) goto L2113;
        goto L2111;
        L2113:;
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
        L2111:;
        LOADMAP(IOMAP, N, NS, NTYPE, MAPINCORE, MVBM, LOOKTB.ptr(), NGRECD.ptr(), lv<i64>(MM));
        MAP = FArr<int32_t, 2>(vb2000::mapStore().data(), 3, MM);
        MSP = NS;
        MEL = N;
    }
    BRITAB(NOCORB, NORB, INDX.ptr(), NBRIL, NBTAB.ptr(), NOTAB.ptr(), MASKBRI.ptr(), MITER);
    NORB2 = NORB * (NORB + 1) / 2;
    INDXW(1) = NORB2;
    INDXW(2) = NORB2;
    INDXW(3) = NORB2;
    SETINXN(lv<i64>(3), INDXW.ptr(), NORB3);
    NWDM = NORB2 * (2 + 2 * NSTR) + NORB2 * (NORB2 + 1) * (2 + NSTR) / 2 + NORB3;
    NADDHESS = 1;
    NADDS = NADDHESS + (NBRIL + NSTR) * (NBRIL + NSTR + 1) / 2;
    NADDH = NADDS + NORB2;
    NADDG = NADDH + NORB2;
    NADDVBS = NADDG + NORB2 * (NORB2 + 1) / 2;
    NADDVBH = NADDVBS + NSTR * (NSTR + 1) / 2;
    NADDM = NADDVBH + NSTR * (NSTR + 1) / 2;
    NADDSS = NADDM + NWDM;
    NADDAG = NADDSS + N * NORB;
    NREM1 = MW - NADDAG;
    MMX1 = NADDG + NORB2 * (NORB2 + 1) / 2;
    MMX2 = MMX1 + NORB * NORB;
    MMX3 = MMX2 + NORB * NORB2;
    if (NREM1 < 0) ABORT0(lit("VBSCF01   "));
    ICONV = 0;
    if (NOPT <= 0) return;
    if (NSTR > 899) {
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit("NO MORE THAN 899 VB STRUCTURES CAN BE OPTIMIZED");
        }
        ABORT0(lit("VBSCF02   "));
    }
    SETIND(MWINX, MORBX);
    NPAR = NBRIL + NSTR;
    MSQ = MWINX * (MWINX + 1) / 2;
    MGSQ = MSQ * (MSQ + 1) / 2;
    MTX = NBASIS;
    if (NORB > NBASIS) MTX = NORB;
    MTXSQ = MTX * (MTX + 1) / 2;
    MSS = 1;
    MHH = MSS + MTXSQ;
    MGG = MHH + MTXSQ;
    MMT1 = MGG;
    MMT2 = MMT1 + MTX * MTX;
    MMT3 = MMT2 + MTX * MTXSQ;
    MLAST = MMT3 + MTXSQ;
    NREM2 = MW - MLAST;
    if (NREM2 < 0) ABORT0(lit("VBSCF03   "));
    hessian.resize(static_cast<size_t>(NADDS - NADDHESS));
    overlap_scratch.resize(static_cast<size_t>(NADDAG - NADDSS));
    density_scratch.resize(static_cast<size_t>(NADDSS - NADDM));
    structure_overlap.resize(static_cast<size_t>(NADDVBH - NADDVBS));
    structure_hamiltonian.resize(static_cast<size_t>(NADDM - NADDVBH));
    overlap_integrals.resize(static_cast<size_t>(NADDH - NADDS));
    one_electron_integrals.resize(static_cast<size_t>(NADDG - NADDH));
    two_electron_integrals.resize(static_cast<size_t>(NADDVBS - NADDG));
    RCONST(CONSTR.ptr(), ICONST.ptr(), NBRIL, NPAR, NLORBI, NLCSTR, FLAG);
    NONLIN = NLORBI + NLCSTR;
    // Newton-step, constraint and DIIS work arrays.
    std::vector<double> solver_work(static_cast<size_t>(std::max<i64>({NPAR * (NPAR + 1) / 2, NONLIN * NONLIN + 1 + 8 * NONLIN, NONLIN * NONLIN}) + 1));
    std::vector<double> diis_work(static_cast<size_t>(NORB * std::max<i64>(NORB, NOCORB) + 1));
    IFIX = 1;
    if (NEWTON >= 2) IFIX = 0;
    RGQT = 0.1e0;
    BGQT = 0.9e0;
    EPT = 0.0e0;
    RDAMP = 0.1e0;
    TK = 0.1e0;
    ERCTL = 0.15e0;
    ENG1 = 0.0e0;
    ENG2 = 0.0e0;
    DECREASE = 0;
    CMAXOLD = 1000.0e0;
    LOCTOR(IOENGI, lit("$ERCTL").p, lv<i64>(6), IOK, lv<i64>(0));
    if (IOK == 1) {
        {
            In ior_(IOENGI, nullptr, nullptr);
            ior_ >> ERCTL;
        }
    }
    ITER = 0;
    if (LPTALL == 1) {
        FLUSH(IOUTVB);
        {
            Out iow_(IOUTVB, FMT_101, nullptr);
            iow_ << MGRP;
        }
        FLUSH(IOUTVB);
    }
    LDIAG = 0;
    GETIOUNIT(lit("IOENGI  "), IOENGI);
    LOCTOR(IOENGI, lit("$LDIAGVB").p, lv<i64>(8), IOK, lv<i64>(0));
    if (IOK == 1) LDIAG = 1;
    if (MLORBIT(MGRP) * NBASIS > MAXRBF) ABORT0(lit("VBSCF00001"));
    NDIISS = 5;
    LOCTOR(IOENGI, lit("$DIISSTART").p, lv<i64>(10), IOK, lv<i64>(0));
    if (IOK == 1) {
        {
            In ior_(IOENGI, nullptr, nullptr);
            ior_ >> NDIISS;
        }
    }
    NDIISMAX = 10;
    if (IDIIS != 1) NDIISS = 1000;
    L100:;
    TK = TK / 2.0e0;
    ITER = ITER + 1;
    GETIOUNIT(lit("IOTEMPA "), IOTEMPA);
    GETIOUNIT(lit("IOTEMPB "), IOTEMPB);
    if (ITER <= 1) {
        LBUFF = 4095;
        NSIZE = MW - MGG;
        {
            // Overlap, Hamiltonian and the one-electron transformation work.
            std::vector<double> initial_work(static_cast<size_t>(MLAST - 1));
            FArr<double, 1> IW(initial_work.data(), Dim(1, 0));
            READ1E(&IW(MSS), &IW(MHH));
            VBONORM(NBASIS, MLORBIT(MGRP), WBASIS.ptr(), &IW(MSS), CNORM.ptr());
            RNCSTR(NSTR, CSTR.ptr(), XFACTOR.ptr(), CNORM.ptr(), MELX, NPHI.ptr());
            READ1E(&IW(MSS), &IW(MHH));
            for (I_ = 1; I_ <= NBASIS * (NBASIS + 1) / 2; ++I_) {
                IW(MMT3 - 1 + I_) = DMP(I_);
            }
            IHFPO = 1;
            f_rewind(IVBO2E);
            TRAN1E(NBASIS, NORB, &IW(MSS), &IW(MHH), WBASIS.ptr(), &IW(MMT1), &IW(MMT2), &IW(MMT3), IHFPO, IVBO2E);
        }
        TRANP2E(NBASIS, NORB, lv<i64>(0), WBASIS.ptr(), NSIZE, LBUFF, IOTEMPA, IOTEMPB);
        SHREAD(overlap_integrals.data(), one_electron_integrals.data(), MSQ, IVBO2E);
        GREAD(two_electron_integrals.data(), MGSQ, LBUFF, IVBO2E);
        DSTORE(lv<i64>(0), lv<i64>(1), MSQ, lv<i64>(2), INTDAT.ptr(), overlap_integrals.data());
        DSTORE(lv<i64>(0), lv<i64>(1), MSQ, lv<i64>(3), INTDAT.ptr(), one_electron_integrals.data());
        DSTORE(lv<i64>(0), lv<i64>(1), MGSQ, lv<i64>(4), INTDAT.ptr(), two_electron_integrals.data());
        if (NBASIS * NORB > MAXRBF) ABORT0(lit("BASIS10000"));
        for (I_ = 1; I_ <= NORB * NORB; ++I_) {
            ORBLOC(I_) = 0.0e0;
        }
        for (I_ = 1; I_ <= NORB; ++I_) {
            II = (I_ - 1) * NORB + I_;
            ORBLOC(II) = 1.0e0;
        }
        for (I_ = 1; I_ <= NBASIS * NORB; ++I_) {
            BASIS0(I_) = WBASIS(I_);
        }
    } else {
        DSTORE(lv<i64>(0), lv<i64>(0), MSQ, lv<i64>(2), INTDAT.ptr(), overlap_integrals.data());
        DSTORE(lv<i64>(0), lv<i64>(0), MSQ, lv<i64>(3), INTDAT.ptr(), one_electron_integrals.data());
        DSTORE(lv<i64>(0), lv<i64>(0), MGSQ, lv<i64>(4), INTDAT.ptr(), two_electron_integrals.data());
        TIME = XCLOCK();
        I_ = f_nint(TIME);
        f_rewind(IVBO2E);
        IHFPO = 0;
        {
            // Orbital matrix, half-transformed integrals and packed work.
            std::vector<double> retransform_work(static_cast<size_t>(NORB * NORB + NORB * NORB2 + NORB2));
            FArr<double, 1> TW(retransform_work.data(), Dim(1, 0));
            i64 NTW1 = 1;
            i64 NTW2 = NTW1 + NORB * NORB;
            i64 NTW3 = NTW2 + NORB * NORB2;
            TRAN1E(NORB, NORB, overlap_integrals.data(), one_electron_integrals.data(), ORBLOC.ptr(), &TW(NTW1), &TW(NTW2), DUMMY.ptr(), IHFPO, IVBO2E);
            TRANN2E(NORB, NORB, lv<i64>(0), two_electron_integrals.data(), ORBLOC.ptr(), &TW(NTW1), &TW(NTW2), &TW(NTW3), LBUFF, IVBO2E);
        }
    }
    SHREAD(overlap_integrals.data(), one_electron_integrals.data(), MSQ, IVBO2E);
    GREAD(two_electron_integrals.data(), MGSQ, LBUFF, IVBO2E);
    if (ITER == 1) VBDIISINIT(NDIISMAX, NDIISS, overlap_integrals.data(), MSQ);
    IDERANK = 2;
    if (ICONV == 1) IDERANK = 1;
    if (ITER > 1 && CMAX < CMAXCUT && DECREASE) IDERANK = 1;
    if (ITER > 1 && CMAX < CMAXCUT && IDIIS == 1) IDERANK = 1;
    VBHESS(N, NS, NSTR, NASTR.ptr(), CSTR.ptr(), NORB, NBRIL, NBTAB.ptr(), NOTAB.ptr(), overlap_integrals.data(), one_electron_integrals.data(), two_electron_integrals.data(), structure_overlap.data(), structure_hamiltonian.data(), DMLOC.ptr(), DM2LOC.ptr(), density_scratch.data(), hessian.data(), overlap_scratch.data(), DEV1.ptr(), IDERANK, ENG2, NREM1);
    LPENADD1 = NADDAG;
    LPENADD2 = LPENADD1 + NBASIS * NBASIS;
    {
        const i64 packed_basis = NBASIS * (NBASIS + 1) / 2;
        const i64 work_size = NBASIS * NBASIS + packed_basis;
        if (LPENADD1 - 1 + work_size > MW) ABORT0(lit("VBSCF01   "));
        std::vector<double> penalty_work(static_cast<size_t>(work_size));
        double* overlap = penalty_work.data();
        double* masked_overlap = overlap + LPENADD2 - LPENADD1;
        READ1E(overlap, masked_overlap);
        DPENALTY1(WBASIS.ptr(), NORB, overlap, NBRIL, INDX.ptr(), MGRP, masked_overlap, DEV1.ptr(), hessian.data(), LASTITER, ICONV, MITER, TDELOCAL, ITER);
    }
    ENG2 = ENG2 + TDELOCAL;
    if (LDIAG == 1) RVB(NSTR, CSTRX.ptr(), structure_overlap.data(), structure_hamiltonian.data(), NREM1, F2, FLAG, lv<i64>(0), MGRP);
    ZHESS(hessian.data(), NSTR, CSTR.ptr(), NBRIL, DEV1.ptr());
    BRIMASK(hessian.data(), NSTR, NBRIL, DEV1.ptr(), MASKBRI.ptr());
    if (ENG2 - ENG1 < 0.0e0) DECREASE = 1;
    CONDEN(hessian.data(), solver_work.data(), DEV1.ptr(), DEV.ptr(), NPAR, NONLIN, IDERANK, IOHES, CONSTR.ptr(), ICONST.ptr());
    if (NEWTON >= 1) {
        if (IDERANK >= 2) DIAGHER(hessian.data(), NONLIN, DEV.ptr(), SEIG, solver_work.data(), IFIX, lv<lgc>(0));
        if (IFIX == 1) {
            NRDATE(NONLIN, DEV.ptr(), hessian.data(), VECT.ptr(), CMAX, ERCTL, solver_work.data(), RDAMP, SEIG, EPT, ENG1, ENG2);
        } else {
            NRGQT3(NONLIN, DEV.ptr(), hessian.data(), VECT.ptr(), CMAX, ERCTL, solver_work.data(), RGQT, BGQT, SEIG, EPT, ENG1, ENG2);
        }
        DAMPVEC = 1.0e0;
        GETIOUNIT(lit("IOENGI  "), IOENGI);
        LOCTOR(IOENGI, lit("$DAMPVEC").p, lv<i64>(8), IOK, lv<i64>(0));
        if (IOK == 1) {
            {
                In ior_(IOENGI, nullptr, nullptr);
                ior_ >> DAMPVEC;
            }
        }
        for (I_ = 1; I_ <= NPAR; ++I_) {
            VECT(I_) = VECT(I_) * DAMPVEC;
        }
        EXPAND(VECT.ptr(), CONSTR.ptr(), ICONST.ptr(), NPAR);
        for (K = 1; K <= NBRIL; ++K) {
            if (MASKBRI(K) == 0) VECT(K) = 0.0e0;
        }
        if (LDIAG == 1) {
            CRATE = CSTR(1) / CSTRX(1);
            for (ISTR = 1; ISTR <= NSTR; ++ISTR) {
                CSTR(ISTR) = CRATE * CSTRX(ISTR);
            }
        } else {
            for (ISTR = 1; ISTR <= NSTR; ++ISTR) {
                CSTR(ISTR) = CSTR(ISTR) + VECT(NBRIL + ISTR);
            }
        }
        STRSYM(CSTR.ptr(), NSTR, FLAG);
    } else {
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit("SORRY, CONJUGATE-GRADIENT METHOD HAS BEEN TAKEN AWAY");
        }
        ABRTVB();
    }
    if (ICONV != 1) {
        CMAXX = 1.0e0;
        VBDIIS(NOCORB, NORB, NBASIS, NBRIL, INDX.ptr(), diis_work.data(), BASIS0.ptr(), WBASIS.ptr(), ORBLOC.ptr(), DEV1.ptr(), VECT.ptr(), CMAX, CNORM.ptr());
        SYMVBO(MGRP, MORBX, WBASIS.ptr(), ISYMOPER, CNORM.ptr());
        if (ISYMOPER == 1) {
            if (NORB != MORBX) ABORT0(lit("LSFIT00001"));
            LSFIT(NBASIS, NORB, BASIS0.ptr(), WBASIS.ptr(), ORBLOC.ptr());
        }
        CMAXX = CMAX;
        RNCSTR(NSTR, CSTR.ptr(), XFACTOR.ptr(), CNORM.ptr(), MELX, NPHI.ptr());
        if (LPTALL == 1) {
            {
                Out iow_(IOUTVB, FMT_103, nullptr);
                iow_ << MGRP;
                iow_ << ITER;
                iow_ << CMAX;
            }
        }
    }
    if (CMAX > CMAXOLD) DECREASE = 0;
    CMAXOLD = CMAX;
    if (CMAXX > EPS && ICONV == 1) {
        {
            Out iow_(IOUTVB, FMT_1100, nullptr);
            iow_ << CMAXX;
            iow_ << ITER;
        }
    }
    if (CMAX > EPS && ITER < MAXIT && ICONV != 1) goto L100;
    if (ICONV == 0) {
        ICONV = 1;
        goto L100;
    }
    if (LASTITER == 1) {
        SHREAD(overlap_integrals.data(), one_electron_integrals.data(), MSQ, IVBO2E);
        MPRINT2(NORB, overlap_integrals.data(), lv<i64>(1), MGRP);
    }
    SSS = 0.0e0;
    for (I_ = 1; I_ <= NORB2; ++I_) {
        DMLOC(I_) = density_scratch[static_cast<size_t>(I_ - 1)];
        SSS = SSS + overlap_integrals[static_cast<size_t>(I_ - 1)] * DMLOC(I_) * 2.0e0;
    }
    for (I_ = 1; I_ <= NORB; ++I_) {
        SSS = SSS - overlap_integrals[static_cast<size_t>(IJ00(I_, I_) - 1)] * DMLOC(IJ00(I_, I_));
    }
    CN = double(MELX) / SSS;
    for (I_ = 1; I_ <= NORB2; ++I_) {
        DMLOC(I_) = DMLOC(I_) * CN;
    }
    for (I_ = 1; I_ <= NORB2 * (NORB2 + 1) / 2; ++I_) {
        DM2LOC(I_) = DM2LOC(I_) * CN;
    }
    SUM = 0.0e0;
    IJ = 0;
    for (I_ = 1; I_ <= NSTR; ++I_) {
        for (J = 1; J <= I_; ++J) {
            IJ = IJ + 1;
            SUM = SUM + 2.0e0 * CSTR(I_) * CSTR(J) * structure_overlap[static_cast<size_t>(IJ - 1)];
        }
        SUM = SUM - CSTR(I_) * CSTR(I_) * structure_overlap[static_cast<size_t>(IJ - 1)];
    }
    CNN = 1.0e0 / std::sqrt(SUM);
    for (I_ = 1; I_ <= NSTR; ++I_) {
        CSTR(I_) = CSTR(I_) * CNN;
    }
    ISPDEN = 0;
    GETCTLVAL(lit("SPINDEN   "), CTLVAL, ISPDEN);
    GETIOUNIT(lit("IOENGI  "), IOENGI);
    LOCTOR(IOENGI, lit("$SPDEN").p, lv<i64>(6), IOK, lv<i64>(0));
    if (IOK == 1) ISPDEN = 1;
    if (LASTITER == 1 && NS > 0 && ISPDEN == 1) {
        SPDEN(N, NS, NSTR, overlap_integrals.data(), NORB, NPHI.ptr(), CSTR.ptr(), SDM.ptr());
    }
    LOCTOR(IOENGI, lit("$PRINTHS").p, lv<i64>(8), IOK, lv<i64>(0));
    if (LASTITER == 1 && IOK == 1) {
        MPRINT3(NSTR, structure_overlap.data(), structure_hamiltonian.data(), MGRP);
    }
    MWRK = MW - NSTR * (NSTR + 1) / 2;
    if (LASTITER == 1 && NSTR > 1) {
        if (4 * NSTR * NSTR > MWRK) ABORT0(lit("STRWEIT001"));
        STRWEIT(NSTR, CSTR.ptr(), structure_overlap.data(), MWRK);
    }
    if (LASTITER == 1 && NS > 0 && ISPDEN == 1) {
        IJ = 0;
        for (I_ = 1; I_ <= NORB; ++I_) {
            for (J = 1; J <= I_; ++J) {
                IJ = IJ + 1;
                SDM(IJ) = SDM(IJ);
            }
        }
        MADDSD = 1;
        MADDW = MADDSD + NBASIS * (NBASIS + 1) / 2;
        const i64 work_size = std::max(NORB * NBASIS, NBASIS * (NBASIS + 1));
        if (MADDW - 1 + work_size > MW) ABORT0(lit("VBSCF03   "));
        std::vector<double> spin_density(static_cast<size_t>(MADDW - MADDSD));
        std::vector<double> spin_work(static_cast<size_t>(work_size));
        MATRAN1(NORB, NBASIS, WBASIS.ptr(), spin_work.data(), SDM.ptr(), spin_density.data());
        SPDATM(spin_density.data(), spin_work.data());
    }
    return;
}

void LHFSCF(i64& __restrict__ MELX, i64& __restrict__ NBASIS, i64& __restrict__ MORBX, i64& __restrict__ MWINX, double* __restrict__ WBASIS_p, double* __restrict__ DMP_p, double* __restrict__ DMLOC_p, double* __restrict__ DM2LOC_p, i64& __restrict__ MW, i64& __restrict__ MGRP, FStr FLAG, i64& __restrict__ MITER, i64& __restrict__ LASTITER) {
    constexpr i64 NPA = 4000;
    constexpr i64 MAXNOB = 200;
    constexpr i64 MAXPAR = 10000;
    constexpr i64 MAXBFN = 1350;
    constexpr i64 MAXRBF = MAXNOB * MAXBFN;
    constexpr i64 MAXBLL = 12500;
    constexpr i64 NEXTRA = 20;
    constexpr i64 MAXEXT = MAXBFN + NEXTRA;
    constexpr i64 MAXGRP = 49;
    const i64 MM = vb2000::mapRecordLimit();
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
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
    FArr<double, 1> CSTR(cb_VBSTR.CSTR, 10000);
    FArr<i64, 1> NPHI(cb_VBSTR.NPHI, 100000L);
    i64& NSTR = cb_VBSTR.NSTR;
    double& EPS = cb_VBCTL.EPS;
    i64& MAXIT = cb_VBCTL.MAXIT;
    i64& NOPT = cb_VBCTL.NOPT;
    i64& IHESS = cb_VBCTL.IHESS;
    i64& NEWTON = cb_VBCTL.NEWTON;
    FArr<i64, 1> NOB(cb_VBCTL.NOB, MAXNOB);
    FArr<i64, 1> NVBI(cb_VBCTL.NVBI, 5000);
    FArr<int32_t, 2> MAP(vb2000::mapStore().data(), 3, MM);
    FArr<i64, 1> NALG(cb_MAP.NALG, 100);
    FArr<i64, 1> NRE(cb_MAP.NRE, 100);
    FArr<i64, 1> NAG1(cb_MAP.NAG1, 100);
    i64& MVBM = cb_MAP.MVBM;
    FArr<i64, 1> NBTAB(cb_NBRTAB.NBTAB, MAXBLL);
    FArr<i64, 1> NOTAB(cb_NBRTAB.NOTAB, MAXBLL);
    FArr<double, 1> WBASIS(WBASIS_p, Dim(1, 0));
    FArr<double, 1> DMP(DMP_p, Dim(1, 0));
    FArr<double, 1> DMLOC(DMLOC_p, Dim(1, 0));
    FArr<double, 1> DM2LOC(DM2LOC_p, Dim(1, 0));
    char VBPATH_s[80];
    FStr VBPATH(VBPATH_s, 80);
    VBPATH.fill();
    lgc DECREASE{};
    static i64 INTDAT_s[270000];
    FArr<i64, 1> INTDAT(INTDAT_s, MAXRBF);
    static double CONSTR_s[10000];
    FArr<double, 1> CONSTR(CONSTR_s, MAXPAR);
    static i64 ICONST_s[10000];
    FArr<i64, 1> ICONST(ICONST_s, MAXPAR);
    static i64 MASKBRI_s[10000];
    FArr<i64, 1> MASKBRI(MASKBRI_s, MAXPAR);
    static double BASIS0_s[33334];
    FArr<double, 1> BASIS0(BASIS0_s, 33334L);
    double CNORM_s[5000];
    FArr<double, 1> CNORM(CNORM_s, 5000);
    double DEV_s[4000];
    FArr<double, 1> DEV(DEV_s, NPA);
    i64 INDX_s[8000];
    FArr<i64, 2> INDX(INDX_s, 2, NPA);
    double DEV1_s[4000];
    FArr<double, 1> DEV1(DEV1_s, NPA);
    double VECT_s[4000];
    FArr<double, 1> VECT(VECT_s, NPA);
    double CSTRX_s[1000];
    FArr<double, 1> CSTRX(CSTRX_s, 1000);
    double XFACTOR_s[1000];
    FArr<double, 1> XFACTOR(XFACTOR_s, 1000);
    double DUMMY_s[1];
    FArr<double, 1> DUMMY(DUMMY_s, 1);
    static double ORBLOC_s[270000];
    FArr<double, 1> ORBLOC(ORBLOC_s, MAXRBF);
    double CMAXCUT{};
    double CMAXX{};
    double CMAX{};
    i64 NORB{};
    i64 NOCORB{};
    i64 I_{};
    i64 IOMAP{};
    i64 IOHES{};
    i64 IOENGI{};
    i64 IVBO2E{};
    double CTLVAL{};
    i64 IDIIS{};
    i64 IOK{};
    i64 NOCCORB{};
    i64 N{};
    i64 K{};
    i64 NBRIL{};
    i64 NORB2{};
    i64 NORB3{};
    i64 NWDM{};
    i64 NADDHESS{};
    i64 NADDS{};
    i64 NADDH{};
    i64 NADDG{};
    i64 NADDVBS{};
    i64 NADDVBH{};
    i64 NADDM{};
    i64 NADDSS{};
    i64 NADDAG{};
    i64 NREM1{};
    i64 NLAST{};
    i64 MMX1{};
    i64 MMX2{};
    i64 ICONV{};
    i64 NPAR{};
    i64 MSQ{};
    i64 MTX{};
    i64 MTXSQ{};
    i64 MSS{};
    i64 MHH{};
    i64 MGG{};
    i64 MMT1{};
    i64 MMT2{};
    i64 MMT3{};
    i64 MLAST{};
    i64 NREM2{};
    i64 NLORBI{};
    i64 NLCSTR{};
    i64 NONLIN{};
    i64 IFIX{};
    double RGQT{};
    double BGQT{};
    double EPT{};
    double RDAMP{};
    double TK{};
    double ERCTL{};
    double ENG1{};
    double ENG2{};
    double CMAXOLD{};
    i64 ITER{};
    i64 LDIAG{};
    i64 NDIISS{};
    i64 NDIISMAX{};
    i64 IOTEMPA{};
    i64 IOTEMPB{};
    i64 IHFPO{};
    i64 II{};
    i64 IDERANK{};
    i64 NVAR{};
    std::vector<double> lhf_hessian;
    i64 IJ{};
    i64 J{};
    i64 LPENADD1{};
    i64 LPENADD2{};
    double TDELOCAL{};
    double TOVERLAP{};
    double F2{};
    double SEIG{};
    double DAMPVEC{};
    double CRATE{};
    i64 ISTR{};
    i64 NADDS0{};
    i64 NADDV{};
    i64 NADDSA{};
    i64 NADDA{};
    i64 NADDW{};
    i64 IJ2{};
    i64 JI2{};
    i64 IERR{};
    i64 NADDM1{};
    i64 I2{};
    i64 IIJJ{};
    double FACTOR{};
    i64 NADDP{};
    i64 NADDT{};
    i64 NADDN{};
    static const char FMT_101[] = "(/' VB-ORBITAL OPTIMIZATION OF GROUP',I3,' ...')";
    static const char FMT_103[] = "(' GROUP =',I3,'  ITER =',I3,' CMAX = ',F17.14)";
    static const char FMT_1100[] = "(\" VBSCF NOT CONVERGED. CMAX = \",F17.14, \" AFTER \",        I3,\" ITERATIONS\")";
    CMAXCUT = 0.025e0;
    CMAXX = 0.0e0;
    CMAX = 10.0e0;
    if (LCIONLY == 1) return;
    MVBM = 0;
    NORB = MWINX;
    NOCORB = MORBX;
    for (I_ = 1; I_ <= NSTR; ++I_) {
        CSTRX(I_) = 1.0e0;
    }
    GETIOUNIT(lit("IOMAP   "), IOMAP);
    GETIOUNIT(lit("IOHES   "), IOHES);
    GETIOUNIT(lit("IOENGI  "), IOENGI);
    GETIOUNIT(lit("IVBO2E  "), IVBO2E);
    GETVBPATH(VBPATH);
    GETCTLVAL(lit("DIIS      "), CTLVAL, IDIIS);
    LOCTOR(IOENGI, lit("$CMAXCUT").p, lv<i64>(8), IOK, lv<i64>(0));
    if (IOK == 1) {
        {
            In ior_(IOENGI, nullptr, nullptr);
            ior_ >> CMAXCUT;
        }
    }
    NOCCORB = 0;
    for (I_ = 1; I_ <= MELX * NSTR; ++I_) {
        if (NPHI(I_) > NOCCORB) NOCCORB = NPHI(I_);
    }
    NOCORB = NOCCORB;
    N = MELX;
    for (K = 1; K <= NSTR * N; ++K) {
    }
    BRITAB(NOCORB, NORB, INDX.ptr(), NBRIL, NBTAB.ptr(), NOTAB.ptr(), MASKBRI.ptr(), MITER);
    NORB2 = NORB * (NORB + 1) / 2;
    NORB3 = 1;
    NWDM = NORB2 * (2 + 2 * NSTR) + NORB2 * (NORB2 + 1) * (2 + NSTR) / 2 + NORB3;
    NADDHESS = 1;
    NADDS = NADDHESS + (NBRIL + NSTR) * (NBRIL + NSTR + 1) / 2;
    NADDH = NADDS + NORB2;
    NADDG = NADDH + NORB2;
    NADDVBS = NADDG + NORB2 * (NORB2 + 1) / 2;
    NADDVBH = NADDVBS + NSTR * (NSTR + 1) / 2;
    NADDM = NADDVBH + NSTR * (NSTR + 1) / 2;
    NADDSS = NADDM + NWDM;
    NADDAG = NADDSS + N * NORB;
    NREM1 = MW - NADDAG;
    NLAST = NADDAG;
    MMX1 = NADDG + NORB2 * (NORB2 + 1) / 2;
    MMX2 = MMX1 + NORB * NORB;
    if (NREM1 < 0) ABORT0(lit("VBSCF01   "));
    ICONV = 0;
    if (NOPT <= 0) return;
    if (NSTR > 250) {
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit("NO MORE THAN 250 VB STRUCTURES CAN BE OPTIMIZED");
        }
        ABORT0(lit("VBSCF02   "));
    }
    SETIND(MWINX, MORBX);
    NPAR = NBRIL + NSTR;
    MSQ = MWINX * (MWINX + 1) / 2;
    MTX = NBASIS;
    if (NORB > NBASIS) MTX = NORB;
    MTXSQ = MTX * (MTX + 1) / 2;
    MSS = 1;
    MHH = MSS + MTXSQ;
    MGG = MHH + MTXSQ;
    MMT1 = MGG;
    MMT2 = MMT1 + MTX * MTX;
    MMT3 = MMT2 + MTX * MTXSQ;
    MLAST = MMT3 + MTXSQ;
    NREM2 = MW - MLAST;
    if (NREM2 < 0) ABORT0(lit("VBSCF03   "));
    lhf_hessian.resize(static_cast<size_t>(NADDS - NADDHESS));
    std::vector<double> overlap_integrals(static_cast<size_t>(NORB2));
    std::vector<double> one_electron_integrals(static_cast<size_t>(NORB2));
    RCONST(CONSTR.ptr(), ICONST.ptr(), NBRIL, NPAR, NLORBI, NLCSTR, FLAG);
    NONLIN = NLORBI + NLCSTR;
    // Newton-step, constraint and DIIS work arrays.
    std::vector<double> solver_work(static_cast<size_t>(std::max<i64>({NPAR * (NPAR + 1) / 2, NONLIN * NONLIN + 1 + 8 * NONLIN, NONLIN * NONLIN}) + 1));
    std::vector<double> diis_work(static_cast<size_t>(NORB * std::max<i64>(NORB, NOCORB) + 1));
    IFIX = 1;
    if (NEWTON >= 2) IFIX = 0;
    RGQT = 0.1e0;
    BGQT = 0.9e0;
    EPT = 0.0e0;
    RDAMP = 0.1e0;
    TK = 0.1e0;
    ERCTL = 0.15e0;
    ENG1 = 0.0e0;
    ENG2 = 0.0e0;
    DECREASE = 0;
    CMAXOLD = 1000.0e0;
    LOCTOR(IOENGI, lit("$ERCTL").p, lv<i64>(6), IOK, lv<i64>(0));
    if (IOK == 1) {
        {
            In ior_(IOENGI, nullptr, nullptr);
            ior_ >> ERCTL;
        }
    }
    ITER = 0;
    if (LPTALL == 1) {
        {
            Out iow_(IOUTVB, FMT_101, nullptr);
            iow_ << MGRP;
        }
    }
    LDIAG = 0;
    if (MLORBIT(MGRP) * NBASIS > 33334L) ABORT0(lit("VBSCF00001"));
    NDIISS = 5;
    LOCTOR(IOENGI, lit("$DIISSTART").p, lv<i64>(10), IOK, lv<i64>(0));
    if (IOK == 1) {
        {
            In ior_(IOENGI, nullptr, nullptr);
            ior_ >> NDIISS;
        }
    }
    NDIISMAX = 10;
    if (IDIIS != 1) NDIISS = 1000;
    L100:;
    ENG2 = 0.0e0;
    TK = TK / 2.0e0;
    ITER = ITER + 1;
    GETIOUNIT(lit("IOTEMPA "), IOTEMPA);
    GETIOUNIT(lit("IOTEMPB "), IOTEMPB);
    if (ITER <= 1) {
        {
            // Overlap, Hamiltonian and the one-electron transformation work.
            std::vector<double> initial_work(static_cast<size_t>(MLAST - 1));
            FArr<double, 1> IW(initial_work.data(), Dim(1, 0));
            READ1E(&IW(MSS), &IW(MHH));
            VBONORM(NBASIS, MLORBIT(MGRP), WBASIS.ptr(), &IW(MSS), CNORM.ptr());
            RNCSTR(NSTR, CSTR.ptr(), XFACTOR.ptr(), CNORM.ptr(), MELX, NPHI.ptr());
            READ1E(&IW(MSS), &IW(MHH));
            for (I_ = 1; I_ <= NBASIS * (NBASIS + 1) / 2; ++I_) {
                IW(MMT3 - 1 + I_) = DMP(I_);
            }
            IHFPO = 1;
            f_rewind(IVBO2E);
            TRAN1E(NBASIS, NORB, &IW(MSS), &IW(MHH), WBASIS.ptr(), &IW(MMT1), &IW(MMT2), &IW(MMT3), IHFPO, IVBO2E);
        }
        SHREAD(overlap_integrals.data(), one_electron_integrals.data(), MSQ, IVBO2E);
        DSTORE(lv<i64>(0), lv<i64>(1), MSQ, lv<i64>(2), INTDAT.ptr(), overlap_integrals.data());
        DSTORE(lv<i64>(0), lv<i64>(1), MSQ, lv<i64>(3), INTDAT.ptr(), one_electron_integrals.data());
        if (NBASIS * NORB > MAXRBF) ABORT0(lit("BASIS10000"));
        for (I_ = 1; I_ <= NORB * NORB; ++I_) {
            ORBLOC(I_) = 0.0e0;
        }
        for (I_ = 1; I_ <= NORB; ++I_) {
            II = (I_ - 1) * NORB + I_;
            ORBLOC(II) = 1.0e0;
        }
        for (I_ = 1; I_ <= NBASIS * NORB; ++I_) {
            BASIS0(I_) = WBASIS(I_);
        }
    } else {
        DSTORE(lv<i64>(0), lv<i64>(0), MSQ, lv<i64>(2), INTDAT.ptr(), overlap_integrals.data());
        DSTORE(lv<i64>(0), lv<i64>(0), MSQ, lv<i64>(3), INTDAT.ptr(), one_electron_integrals.data());
        f_rewind(IVBO2E);
        IHFPO = 0;
        std::vector<double> retransform_work(static_cast<size_t>(NORB * NORB + NORB * NORB2));
        TRAN1E(NORB, NORB, overlap_integrals.data(), one_electron_integrals.data(), ORBLOC.ptr(), retransform_work.data(), retransform_work.data() + NORB * NORB, DUMMY.ptr(), IHFPO, IVBO2E);
    }
    SHREAD(overlap_integrals.data(), one_electron_integrals.data(), MSQ, IVBO2E);
    if (ITER == 1) VBDIISINIT(NDIISMAX, NDIISS, overlap_integrals.data(), MSQ);
    IDERANK = 2;
    if (ICONV == 1) IDERANK = 1;
    if (ITER > 1 && CMAX < CMAXCUT && DECREASE) IDERANK = 1;
    if (ITER > 1 && CMAX < CMAXCUT && IDIIS == 1) IDERANK = 1;
    NVAR = NBRIL + NSTR;
    IJ = 0;
    for (I_ = 1; I_ <= NVAR; ++I_) {
        DEV1(I_) = 0.0e0;
        for (J = 1; J <= I_; ++J) {
            IJ = IJ + 1;
            lhf_hessian[static_cast<size_t>(IJ - 1)] = 0.0e0;
        }
    }
    LPENADD1 = NADDAG;
    LPENADD2 = LPENADD1 + NBASIS * NBASIS;
    {
        const i64 packed_basis = NBASIS * (NBASIS + 1) / 2;
        const i64 work_size = std::max(packed_basis, MSQ) + NBASIS * NBASIS;
        if (LPENADD1 - 1 + work_size > MW) ABORT0(lit("VBSCF01   "));
        std::vector<double> penalty_work(static_cast<size_t>(work_size));
        double* overlap = penalty_work.data();
        double* masked_overlap = overlap + LPENADD2 - LPENADD1;
        READ1E(overlap, masked_overlap);
        DPENALTY1(WBASIS.ptr(), NORB, overlap, NBRIL, INDX.ptr(), MGRP, masked_overlap, DEV1.ptr(), lhf_hessian.data(), LASTITER, ICONV, MITER, TDELOCAL, ITER);
        ENG2 = ENG2 + TDELOCAL;
        SHREAD(overlap, masked_overlap, MSQ, IVBO2E);
        OPENALTY(NORB, overlap, NBRIL, INDX.ptr(), MGRP, DEV1.ptr(), lhf_hessian.data(), LASTITER, ICONV, TOVERLAP);
    }
    ENG2 = ENG2 + TOVERLAP;
    if (LDIAG == 1) {
        // Closed-shell group: the structure matrices are not produced in this driver.
        std::vector<double> structure_overlap(static_cast<size_t>(NSTR * (NSTR + 1) / 2));
        std::vector<double> structure_hamiltonian(static_cast<size_t>(NSTR * (NSTR + 1) / 2));
        RVB(NSTR, CSTRX.ptr(), structure_overlap.data(), structure_hamiltonian.data(), NREM1, F2, FLAG, lv<i64>(0), MGRP);
    }
    ZHESS(lhf_hessian.data(), NSTR, CSTR.ptr(), NBRIL, DEV1.ptr());
    BRIMASK(lhf_hessian.data(), NSTR, NBRIL, DEV1.ptr(), MASKBRI.ptr());
    if (ENG2 - ENG1 < 0.0e0) DECREASE = 1;
    CONDEN(lhf_hessian.data(), solver_work.data(), DEV1.ptr(), DEV.ptr(), NPAR, NONLIN, IDERANK, IOHES, CONSTR.ptr(), ICONST.ptr());
    if (NEWTON >= 1) {
        if (IDERANK >= 2) DIAGHER(lhf_hessian.data(), NONLIN, DEV.ptr(), SEIG, solver_work.data(), IFIX, lv<lgc>(0));
        if (IFIX == 1) {
            NRDATE(NONLIN, DEV.ptr(), lhf_hessian.data(), VECT.ptr(), CMAX, ERCTL, solver_work.data(), RDAMP, SEIG, EPT, ENG1, ENG2);
        } else {
            NRGQT3(NONLIN, DEV.ptr(), lhf_hessian.data(), VECT.ptr(), CMAX, ERCTL, solver_work.data(), RGQT, BGQT, SEIG, EPT, ENG1, ENG2);
        }
        DAMPVEC = 1.0e0;
        GETIOUNIT(lit("IOENGI  "), IOENGI);
        LOCTOR(IOENGI, lit("$DAMPVEC").p, lv<i64>(8), IOK, lv<i64>(0));
        if (IOK == 1) {
            {
                In ior_(IOENGI, nullptr, nullptr);
                ior_ >> DAMPVEC;
            }
        }
        for (I_ = 1; I_ <= NBRIL; ++I_) {
            VECT(I_) = VECT(I_) * DAMPVEC;
        }
        EXPAND(VECT.ptr(), CONSTR.ptr(), ICONST.ptr(), NPAR);
        for (K = 1; K <= NBRIL; ++K) {
            if (MASKBRI(K) == 0) VECT(K) = 0.0e0;
        }
        if (LDIAG == 1) {
            CRATE = CSTR(1) / CSTRX(1);
            for (ISTR = 1; ISTR <= NSTR; ++ISTR) {
                CSTR(ISTR) = CRATE * CSTRX(ISTR);
            }
        } else {
            for (ISTR = 1; ISTR <= NSTR; ++ISTR) {
                CSTR(ISTR) = CSTR(ISTR) + VECT(NBRIL + ISTR);
            }
        }
        STRSYM(CSTR.ptr(), NSTR, FLAG);
    } else {
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit("SORRY, CONJUGATE-GRADIENT METHOD HAS BEEN TAKEN AWAY");
        }
        ABRTVB();
    }
    if (ICONV != 1) {
        CMAXX = 1.0e0;
        VBDIIS(NOCORB, NORB, NBASIS, NBRIL, INDX.ptr(), diis_work.data(), BASIS0.ptr(), WBASIS.ptr(), ORBLOC.ptr(), DEV1.ptr(), VECT.ptr(), CMAX, CNORM.ptr());
        CMAXX = CMAX;
        RNCSTR(NSTR, CSTR.ptr(), XFACTOR.ptr(), CNORM.ptr(), MELX, NPHI.ptr());
        if (LPTALL == 1) {
            {
                Out iow_(IOUTVB, FMT_103, nullptr);
                iow_ << MGRP;
                iow_ << ITER;
                iow_ << CMAX;
            }
        }
    }
    if (CMAX > CMAXOLD) DECREASE = 0;
    CMAXOLD = CMAX;
    if (CMAXX > EPS && ICONV == 1) {
        {
            Out iow_(IOUTVB, FMT_1100, nullptr);
            iow_ << CMAXX;
            iow_ << ITER;
        }
    }
    if (CMAX > EPS && ITER < MAXIT && ICONV != 1) goto L100;
    if (ICONV == 0) {
        ICONV = 1;
        goto L100;
    }
    if (LASTITER == 1) {
        SHREAD(overlap_integrals.data(), one_electron_integrals.data(), MSQ, IVBO2E);
        MPRINT2(NORB, overlap_integrals.data(), lv<i64>(1), MGRP);
    }
    NADDS0 = NADDH;
    NADDV = NADDS0 + NORB * NORB;
    NADDSA = NADDV + NORB * NORB;
    NADDA = NADDSA + NORB * NORB;
    NADDW = NADDA + NORB * NORB;
    NLAST = NADDW + NORB * NORB * 5;
    if (NLAST > MW) ABORT0(lit("LHFSCF0001"));
    // Offsets of the density transformation, which reuses the Lowdin orbitals at NADDV.
    NADDP = NADDV + NORB * NORB;
    NADDT = NADDP + NORB * NORB;
    NADDN = NADDT + NORB * NORB;
    const i64 NADDW2 = NADDN + NORB2 * (NORB2 + 1) / 2;
    const i64 NLAST2 = NADDW2 + NORB2 * NORB;
    std::vector<double> lowdin_storage(static_cast<size_t>(std::max(NLAST, NLAST2) - 1));
    FArr<double, 1> lowdin(lowdin_storage.data(), Dim(1, 0));
    {
        for (I_ = 1; I_ <= NORB; ++I_) {
            for (J = 1; J <= I_; ++J) {
                IJ = I_ * (I_ - 1) / 2 + J;
                IJ2 = (I_ - 1) * NORB + J;
                JI2 = (J - 1) * NORB + I_;
                lowdin(NADDS0 - 1 + IJ2) = overlap_integrals[static_cast<size_t>(IJ - 1)];
                lowdin(NADDS0 - 1 + JI2) = overlap_integrals[static_cast<size_t>(IJ - 1)];
                lowdin(NADDA - 1 + IJ2) = 0.0e0;
                lowdin(NADDA - 1 + JI2) = 0.0e0;
            }
            lowdin(NADDA - 1 + JI2) = 1.0e0;
        }
        LOWD(NORB, NORB, &lowdin(NADDS0), &lowdin(NADDA), &lowdin(NADDSA), &lowdin(NADDV), &lowdin(NADDW), IERR);
        NADDM1 = NADDS0;
        for (I_ = 1; I_ <= NORB2; ++I_) {
            lowdin(NADDM1 - 1 + I_) = 0.0e0;
        }
        for (I_ = 1; I_ <= NORB; ++I_) {
            I2 = I_ * (I_ + 1) / 2;
            lowdin(NADDM1 - 1 + I2) = 2.0e0;
        }
        MATRAN2(NORB, NORB, &lowdin(NADDV), &lowdin(NADDW), &lowdin(NADDM1), DMLOC.ptr(), lv<i64>(0));
    }
    for (I_ = 1; I_ <= NORB2 * (NORB2 + 1) / 2; ++I_) {
        DM2LOC(I_) = 0.0e0;
    }
    for (I_ = 1; I_ <= NORB; ++I_) {
        II = I_ * (I_ - 1) / 2;
        I2 = I_ * (I_ + 1) / 2;
        for (J = 1; J <= I_; ++J) {
            IJ = II + J;
            IJ2 = IJ * (IJ + 1) / 2;
            IIJJ = I2 * (I2 - 1) / 2 + J * (J + 1) / 2;
            FACTOR = -2.0e0;
            if (I_ == J) FACTOR = 1.0e0;
            DM2LOC(IJ2) = FACTOR;
            if (I_ != J) DM2LOC(IIJJ) = 4.0e0;
        }
    }
    NADDW = NADDW2;
    NLAST = NLAST2;
    if (NLAST > MW) ABORT0(lit("LHFSCF0002"));
    {
        M4TRAN(NORB, NORB, &lowdin(NADDV), &lowdin(NADDW), &lowdin(NADDP), DM2LOC.ptr(), &lowdin(NADDN), &lowdin(NADDT));
        for (I_ = 1; I_ <= NORB2 * (NORB2 + 1) / 2; ++I_) {
            DM2LOC(I_) = lowdin(NADDN - 1 + I_);
        }
    }
    CSTR(1) = 1.0e0;
    return;
}

void BRITAB(i64& __restrict__ NOCORB, i64& __restrict__ NORB, i64* __restrict__ INDX_p, i64& __restrict__ NBRIL, i64* __restrict__ NBTAB_p, i64* __restrict__ NOTAB_p, i64* __restrict__ MASKBRI_p, i64& __restrict__ MITER) {
    constexpr i64 MAXCEN = 200;
    constexpr i64 MAXBFN = 1350;
    constexpr i64 MAXBLL = 12500;
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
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
    FArr<i64, 2> INDX(INDX_p, 2, Dim(1, 0));
    FArr<i64, 2> NBTAB(NBTAB_p, NORB, Dim(1, 0));
    FArr<i64, 2> NOTAB(NOTAB_p, NORB, Dim(1, 0));
    FArr<i64, 1> MASKBRI(MASKBRI_p, Dim(1, 0));
    lgc GOTAOGRP{};
    i64 IOENGI{};
    i64 NBLL{};
    i64 KATOM_s[1350];
    FArr<i64, 1> KATOM(KATOM_s, MAXBFN);
    i64 NPJ_s[1350];
    FArr<i64, 1> NPJ(NPJ_s, MAXBFN);
    i64 I_{};
    i64 J{};
    i64 K{};
    i64 I1{};
    i64 J1{};
    i64 JT{};
    i64 IOK{};
    i64 IOK2{};
    i64 NP{};
    static i64 MASK_s[40000];
    FArr<i64, 2> MASK(MASK_s, 200, 200);
    i64 NMASK{};
    IOCtl io_;
    if (NOCORB > 200 || NORB > 200) ABORT0(lit("BRITAB0001"));
    GETIOUNIT(lit("IOENGI  "), IOENGI);
    for (I_ = 1; I_ <= NOCORB; ++I_) {
        for (J = 1; J <= NORB; ++J) {
            MASK(J, I_) = 1;
        }
        MASK(I_, I_) = 0;
    }
    LOCTOR(IOENGI, lit("$AOGROUP").p, lv<i64>(8), IOK2, lv<i64>(0));
    GOTAOGRP = IOK2 == 1;
    LOCTOR(IOENGI, lit("$BRILLMASK").p, lv<i64>(10), IOK, lv<i64>(0));
    if (IOK == 1) {
        NMASK = 0;
        io_ = IOCtl();
        {
            In ior_(IOENGI, nullptr, &io_);
            ior_ >> NMASK;
        }
        if (io_.end) goto L1;
        if (io_.err) goto L1;
        if (NMASK > 0) goto L301;
        if (NMASK < 0) NP = -NMASK;
        L1:;
        if (MITER == 1) {
            {
                Out iow_(IOUTVB, lit("(\" $BRILLMASK WILL OBTAIN PARAMETERS AUTOMATICALLY\")"), nullptr);
            }
        }
        if (GOTAOGRP) {
            LOCTOR(IOENGI, lit("$AOGROUP").p, lv<i64>(8), IOK2, lv<i64>(0));
            io_ = IOCtl();
            {
                In ior_(IOENGI, nullptr, &io_);
                ior_ >> NP;
            }
            if (io_.err) goto L101;
            io_ = IOCtl();
            {
                In ior_(IOENGI, nullptr, &io_);
                { i64 hi180_ = NP;
                for (I_ = 1; I_ <= hi180_; ++I_) {
                    ior_ >> NPJ(I_);
                }
                }
            }
            if (io_.err) goto L101;
            for (I_ = 1; I_ <= NP; ++I_) {
                {
                    In ior_(sub(BFLABE(NPJ(I_)), 1, 3), lit("(I3)"), nullptr);
                    ior_ >> KATOM(I_);
                }
            }
        } else {
            io_ = IOCtl();
            {
                In ior_(IOENGI, nullptr, &io_);
                { i64 hi181_ = NP;
                for (I_ = 1; I_ <= hi181_; ++I_) {
                    ior_ >> KATOM(I_);
                }
                }
            }
            if (io_.err) goto L102;
        }
        NMASK = 0;
        for (I_ = 1; I_ <= NOCORB; ++I_) {
            I1 = KATOM(I_);
            for (J = 1; J <= NP; ++J) {
                J1 = KATOM(J);
                if (J1 != I1 && I_ != J) {
                    NMASK = NMASK + 1;
                    MASK(J, I_) = 0;
                }
            }
        }
        if (MITER == 1) {
            {
                Out iow_(IOUTVB, lit("(\" $BRILLMASK FINDS \",I4,\" CONDITIONS AND\",I3,    \" ACTIVE VBOS\")"), nullptr);
                iow_ << NMASK;
                iow_ << NOCORB;
            }
        }
        goto L300;
        L101:;
        ABORT0(lit("BRITAB0002"));
        L102:;
        {
            Out iow_(IOUTVB, lit("(\" NO ATOM ARRAY FOUND, WITH AOGROUP ABSENT\")"), nullptr);
        }
        ABORT0(lit("BRITAB0003"));
        L301:;
        if (MITER == 1) {
            {
                Out iow_(IOUTVB, lit("(/,\" $BRILLMASK APPLIES WITH \",I4,\" CONDITIONS\")"), nullptr);
                iow_ << NMASK;
            }
        }
        for (I_ = 1; I_ <= NMASK; ++I_) {
            {
                In ior_(IOENGI, nullptr, nullptr);
                ior_ >> J;
                ior_ >> K;
            }
            MASK(K, J) = 0;
        }
    }
    L300:;
    NBRIL = 0;
    { const i64 hi182_ = NOCORB;
      for (I_ = 1; I_ <= hi182_; ++I_) {
        JT = 0;
        { const i64 hi183_ = NORB;
          for (J = 1; J <= hi183_; ++J) {
            if (I_ == J) {
                NBTAB(J, I_) = 0;
            } else {
                NBRIL = NBRIL + 1;
                JT = JT + 1;
                NBTAB(J, I_) = NBRIL;
                NOTAB(JT, I_) = J;
                INDX(1, NBRIL) = I_;
                INDX(2, NBRIL) = J;
                if (NBRIL > 10000) ABORT0(lit("BRITAB0004"));
                if (MASK(J, I_) == 0) {
                    MASKBRI(NBRIL) = 0;
                } else {
                    MASKBRI(NBRIL) = 1;
                }
            }
        }
        }
    }
    }
    NBLL = NOCORB + (NORB - 1);
    if (NBLL >= MAXBFN) SIZEABT(NBLL, lv<i64>(MAXBLL), lit("BRILLMASK arrays  "), lit("MAXBLL"), IOUTVB, lv<lgc>(1));
    return;
}

void LOOKUP(i64* __restrict__ NWK_p, i64& __restrict__ LPTYPE) {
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
    FArr<i64, 1> NWK(NWK_p, 6);
    i64 I_{};
    i64 K{};
    if (NWK(1) > NWK(4)) {
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit("WRONG DATA, STOP");
        }
        ABRTVB();
    }
    for (I_ = 1; I_ <= NTYPE; ++I_) {
        for (K = 1; K <= 6; ++K) {
            if (NWK(K) != LOOKTB(K, I_)) goto L100;
        }
        LPTYPE = I_;
        return;
        L100:;
    }
    NTYPE = NTYPE + 1;
    for (K = 1; K <= 6; ++K) {
        LOOKTB(K, NTYPE) = NWK(K);
    }
    LPTYPE = NTYPE;
    return;
}
