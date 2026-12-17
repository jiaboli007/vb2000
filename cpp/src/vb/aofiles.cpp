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

// AO integral/orbital file access and Hessian helpers
// Translated from vb2000.f by tools/f2cpp (direct translation, Fortran names and
// semantics preserved).  Routines: READ1E, READ2E, IJKLGG, RDMORB, SHREAD, GREAD, GWRTE, DISLMO, EXPAND, ZHESS, BRIMASK, CONDEN, RCONST, STRSYM, RDGUES, WTGUES, PIVBO
#include "vb2000_decl.hpp"

void READ1E(double* __restrict__ S_p, double* __restrict__ H_p) {
    vb2000::integralEngine().read1e(S_p, H_p);
}

void READ2E(double* __restrict__ G_p) {
    vb2000::integralEngine().read2e(G_p);
}

void IJKLGG(double* __restrict__ GG_p, i64* __restrict__ II_p, i64* __restrict__ JJ_p, i64* __restrict__ KK_p, i64* __restrict__ LL_p, i64& __restrict__ NINT) {
    NINT = vb2000::integralEngine().next2eBlock(GG_p, II_p, JJ_p, KK_p, LL_p);
}

void RDMORB(i64& __restrict__ IOHFORB, double* __restrict__ V_p, double* __restrict__ E_p, i64& __restrict__ N) {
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
    FArr<double, 1> V(V_p, Dim(1, 0));
    FArr<double, 1> E(E_p, Dim(1, 0));
    char FILE__s[64];
    FStr FILE_(FILE__s, 64);
    FILE_.fill();
    i64 NB{};
    i64 I_{};
    FILE_.assign(cat(cat(sub(FSTR, 1, LENFIL), lit(".")), FUNIT(3)));
    f_open(IOHFORB, OpenSpec().file(FILE_).status(lit("UNKNOWN")).access(lit("SEQUENTIAL")).form(lit("UNFORMATTED")));
    if (ICON == 2) {
    } else {
        f_rewind(IOHFORB);
        {
            UIn ior_(IOHFORB, -1, nullptr);
            ior_ >> NB;
            { i64 hi140_ = NB;
            for (I_ = 1; I_ <= hi140_; ++I_) {
                ior_ >> NOCC(I_);
            }
            }
        }
        {
            UIn ior_(IOHFORB, -1, nullptr);
            { i64 hi141_ = NB;
            for (I_ = 1; I_ <= hi141_; ++I_) {
                ior_ >> E(I_);
            }
            }
        }
        {
            UIn ior_(IOHFORB, -1, nullptr);
            { i64 hi142_ = NB * N;
            for (I_ = 1; I_ <= hi142_; ++I_) {
                ior_ >> V(I_);
            }
            }
        }
        f_close(IOHFORB, FStr());
    }
    return;
}

void SHREAD(double* __restrict__ S_p, double* __restrict__ H_p, i64& __restrict__ MSQ, i64& __restrict__ IOSH) {
    FArr<double, 1> S(S_p, Dim(1, 0));
    FArr<double, 1> H(H_p, Dim(1, 0));
    i64 I_{};
    f_rewind(IOSH);
    {
        UIn ior_(IOSH, -1, nullptr);
        { i64 hi143_ = MSQ;
        for (I_ = 1; I_ <= hi143_; ++I_) {
            ior_ >> S(I_);
        }
        }
    }
    {
        UIn ior_(IOSH, -1, nullptr);
        { i64 hi144_ = MSQ;
        for (I_ = 1; I_ <= hi144_; ++I_) {
            ior_ >> H(I_);
        }
        }
    }
    return;
}

void GREAD(double* __restrict__ G_p, i64& __restrict__ MSQ, i64& __restrict__ NBF, i64& __restrict__ IOVB2E) {
    FArr<double, 1> G(G_p, Dim(1, 0));
    i64 MX{};
    i64 NRE{};
    i64 I_{};
    i64 NNN{};
    i64 J{};
    i64 KKK{};
    f_rewind(IOVB2E);
    {
        UIn ior_(IOVB2E, -1, nullptr);
    }
    {
        UIn ior_(IOVB2E, -1, nullptr);
    }
    MX = 0;
    NRE = (MSQ + NBF - 1) / NBF;
    for (I_ = 1; I_ <= NRE; ++I_) {
        NNN = NBF;
        if (I_ == NRE) NNN = MSQ - NRE * NBF + NBF;
        {
            UIn ior_(IOVB2E, -1, nullptr);
            { i64 hi145_ = NNN;
            for (J = 1; J <= hi145_; ++J) {
                ior_ >> KKK;
                ior_ >> G(KKK);
            }
            }
        }
        MX = MX + NBF;
    }
    return;
}

void GWRTE(double* __restrict__ G_p, i64& __restrict__ MSQ, i64& __restrict__ LBUFF, i64& __restrict__ IOVB2E) {
    FArr<double, 1> G(G_p, Dim(1, 0));
    i64 MX{};
    i64 NRE{};
    i64 I_{};
    i64 NNN{};
    i64 J{};
    f_rewind(IOVB2E);
    {
        UIn ior_(IOVB2E, -1, nullptr);
    }
    {
        UIn ior_(IOVB2E, -1, nullptr);
    }
    MX = 0;
    NRE = (MSQ + LBUFF - 1) / LBUFF;
    for (I_ = 1; I_ <= NRE; ++I_) {
        NNN = LBUFF;
        if (I_ == NRE) NNN = MSQ - NRE * LBUFF + LBUFF;
        {
            UOut iow_(IOVB2E, -1, nullptr);
            { i64 hi146_ = NNN;
            for (J = 1; J <= hi146_; ++J) {
                iow_ << MX + J;
                iow_ << G(MX + J);
            }
            }
        }
        MX = MX + LBUFF;
    }
    return;
}

void DISLMO(i64& __restrict__ NBASIS, i64& __restrict__ NSUB, i64* __restrict__ MLORBIT_p, i64* __restrict__ ISPLIT_p, i64* __restrict__ NGP_p, i64& __restrict__ NATOMS, i64* __restrict__ NAO_p, double* __restrict__ V_p, double* __restrict__ WK_p, double* __restrict__ PGM_p, double& __restrict__ DISCON, char* BONDLAB_p, char* VBOLAB_p) {
    constexpr i64 MAXFIL = 50000L;
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    FArr<i64, 1> MLORBIT(MLORBIT_p, Dim(1, 0));
    FArr<i64, 1> ISPLIT(ISPLIT_p, Dim(1, 0));
    FArr<i64, 1> NGP(NGP_p, Dim(1, 0));
    FArr<i64, 1> NAO(NAO_p, Dim(1, 0));
    FArr<double, 2> V(V_p, NBASIS, Dim(1, 0));
    FArr<double, 2> WK(WK_p, NBASIS, Dim(1, 0));
    FArr<double, 2> PGM(PGM_p, NATOMS, Dim(1, 0));
    CArr<1> BONDLAB(BONDLAB_p, 8, Dim(1, 0));
    CArr<1> VBOLAB(VBOLAB_p, 8, Dim(1, 0));
    i64 NA_s[5000];
    FArr<i64, 1> NA(NA_s, 5000);
    i64 NWA_s[1000];
    FArr<i64, 1> NWA(NWA_s, 1000);
    double WPGM_s[1000];
    FArr<double, 1> WPGM(WPGM_s, 1000);
    i64 NWK_s[1000];
    FArr<i64, 1> NWK(NWK_s, 1000);
    static double FILTER_s[50000];
    FArr<double, 1> FILTER(FILTER_s, MAXFIL);
    i64 NPT_s[4];
    FArr<i64, 1> NPT(NPT_s, 4);
    i64 NGATM_s[1000];
    FArr<i64, 1> NGATM(NGATM_s, 1000);
    i64 I_{};
    i64 NT{};
    i64 J{};
    i64 NBG{};
    i64 L{};
    i64 MBG{};
    i64 K{};
    double RAT{};
    i64 NAHALF{};
    i64 NAJ{};
    i64 NTMP{};
    i64 KK{};
    i64 K4{};
    i64 MMK{};
    double FACT{};
    double RATD{};
    i64 II{};
    static const char FMT_1000[] = "(' WARNING: you are splitting a lone-pair LMO(',I3,')')";
    static const char FMT_1002[] = "(' WARNING: Initial orbital',I3, ' undefined from DISLMO'/       ' Initial orbital',I3, ' by an arbitrary vector')";
    if (NATOMS > 1000) ABORT0(lit("DISLMO01  "));
    if (NATOMS * (NBASIS + 20) > MAXFIL) {
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit("NATOMS*NBASIS .GT. 50000");
        }
        ABORT0(lit("DISLMO02  "));
    }
    for (I_ = 1; I_ <= 1000; ++I_) {
        NWK(I_) = -1;
    }
    for (I_ = 1; I_ <= NATOMS * (NBASIS + 20); ++I_) {
        FILTER(I_) = 1.0e0;
    }
    NT = 0;
    for (I_ = 1; I_ <= NATOMS; ++I_) {
        for (J = 1; J <= NAO(I_); ++J) {
            NT = NT + 1;
            NA(NT) = I_;
        }
    }
    NBG = 0;
    { const i64 hi147_ = NSUB;
      for (L = 1; L <= hi147_; ++L) {
        MBG = 0;
        { const i64 hi148_ = NBASIS;
          for (K = 1; K <= hi148_; ++K) {
            for (I_ = 1; I_ <= 4; ++I_) {
                NPT(I_) = 1;
            }
            if (NGP(K) != L) goto L120;
            RAT = 0.0e0;
            if (ISPLIT(K) == 0) {
                MBG = MBG + 1;
                NWK(NBG + MBG) = K;
                VBOLAB(NBG + MBG).assign(BONDLAB(K));
            } else {
                for (J = 1; J <= NATOMS; ++J) {
                    WPGM(J) = PGM(J, K);
                }
                SHELL(WPGM.ptr(), NWA.ptr(), NATOMS);
                NAHALF = NATOMS / 2;
                for (J = 1; J <= NAHALF; ++J) {
                    NAJ = NWA(J);
                    NWA(J) = NWA(NATOMS - J + 1);
                    NWA(NATOMS - J + 1) = NAJ;
                }
                if (NATOMS >= 3 && PGM(NWA(2), K) > 0.3e0 && PGM(NWA(3), K) / PGM(NWA(2), K) > 0.95e0) NPT(2) = 2;
                NTMP = 0;
                for (KK = 1; KK <= NATOMS; ++KK) {
                    NGATM(KK) = 0;
                }
                for (K4 = 1; K4 <= 4; ++K4) {
                    for (KK = 1; KK <= NPT(K4); ++KK) {
                        NTMP = NTMP + 1;
                        if (NTMP > NATOMS) goto L111;
                        NGATM(NWA(NTMP)) = K4;
                    }
                }
                L111:;
                for (KK = 1; KK <= ISPLIT(K) + 1; ++KK) {
                    RAT = PGM(NWA(KK), K) / PGM(NWA(1), K);
                    NWK(NBG + MBG + KK) = K;
                    VBOLAB(NBG + MBG + KK).assign(BONDLAB(K));
                    MMK = (NBG + MBG + KK - 1) * NATOMS;
                    for (J = 1; J <= NATOMS; ++J) {
                        FACT = 1.0e0 - DISCON;
                        if (NGATM(J) == KK) FACT = 1.0e0 + DISCON;
                        FILTER(MMK + J) = FACT;
                    }
                }
                MBG = MBG + 1 + ISPLIT(K);
                if (RAT < 0.1e0) {
                    {
                        Out iow_(IOUTVB, FMT_1000, nullptr);
                        iow_ << K;
                    }
                }
            }
            RATD = RAT;
            if (RATD < 0.1e0) RATD = 0.1e0;
            if (MBG >= MLORBIT(L)) goto L110;
            L120:;
        }
        }
        L110:;
        NBG = NBG + MLORBIT(L);
    }
    }
    for (I_ = 1; I_ <= NBG; ++I_) {
        II = (I_ - 1) * NATOMS;
        if (NWK(I_) > 0) {
            for (J = 1; J <= NBASIS; ++J) {
                NAJ = NA(J);
                WK(J, I_) = FILTER(II + NAJ) * V(J, NWK(I_));
            }
        } else {
            {
                Out iow_(IOUTVB, FMT_1002, nullptr);
                iow_ << I_;
            }
            for (J = 1; J <= NBASIS; ++J) {
                WK(J, I_) = VBRAND(lv<i64>(0));
            }
        }
    }
    for (J = 1; J <= NBASIS; ++J) {
        for (I_ = 1; I_ <= NBG; ++I_) {
            V(J, I_) = WK(J, I_);
        }
    }
    return;
}

void EXPAND(double* __restrict__ VECT_p, double* __restrict__ CONSTR_p, i64* __restrict__ ICONST_p, i64& __restrict__ NPAR) {
    FArr<double, 1> VECT(VECT_p, Dim(1, 0));
    FArr<double, 1> CONSTR(CONSTR_p, Dim(1, 0));
    FArr<i64, 1> ICONST(ICONST_p, Dim(1, 0));
    double V_s[5000];
    FArr<double, 1> V(V_s, 5000);
    i64 I_{};
    for (I_ = 1; I_ <= NPAR; ++I_) {
        if (ICONST(I_) > 0) {
            V(I_) = CONSTR(I_) * VECT(ICONST(I_));
        } else {
            V(I_) = 0.0e0;
        }
    }
    for (I_ = 1; I_ <= NPAR; ++I_) {
        VECT(I_) = V(I_);
    }
    return;
}

void ZHESS(double* __restrict__ HESS_p, i64& __restrict__ NSTR, double* __restrict__ CSTR_p, i64& __restrict__ NBRIL, double* __restrict__ DEV1_p) {
    FArr<double, 1> HESS(HESS_p, Dim(1, 0));
    FArr<double, 1> CSTR(CSTR_p, Dim(1, 0));
    FArr<double, 1> DEV1(DEV1_p, Dim(1, 0));
    double SUM{};
    i64 I_{};
    i64 II{};
    i64 J{};
    i64 IJ{};
    SUM = 0.0e0;
    for (I_ = 1; I_ <= NSTR; ++I_) {
        SUM = SUM + f_pow(DEV1(NBRIL + I_), 2);
    }
    SUM = std::sqrt(SUM / double(NSTR));
    for (I_ = 1; I_ <= NSTR; ++I_) {
        II = (NBRIL + I_ - 1) * (NBRIL + I_) / 2;
        for (J = 1; J <= I_; ++J) {
            IJ = II + NBRIL + J;
            HESS(IJ) = HESS(IJ) + CSTR(I_) * CSTR(J);
        }
    }
    return;
}

void BRIMASK(double* __restrict__ HESS_p, i64& __restrict__ NSTR, i64& __restrict__ NBRIL, double* __restrict__ DEV1_p, i64* __restrict__ MASKBRI_p) {
    FArr<double, 1> HESS(HESS_p, Dim(1, 0));
    FArr<double, 1> DEV1(DEV1_p, Dim(1, 0));
    FArr<i64, 1> MASKBRI(MASKBRI_p, Dim(1, 0));
    i64 I_{};
    i64 II{};
    i64 J{};
    i64 IJ{};
    for (I_ = 1; I_ <= NBRIL; ++I_) {
        II = I_ * (I_ - 1) / 2;
        if (MASKBRI(I_) == 0) {
            for (J = 1; J <= I_ - 1; ++J) {
                IJ = II + J;
                HESS(IJ) = 0.0e0;
            }
            for (J = I_ + 1; J <= NBRIL + NSTR; ++J) {
                IJ = J * (J - 1) / 2 + I_;
                HESS(IJ) = 0.0e0;
            }
            HESS(II + I_) = 1.0e0;
            DEV1(I_) = 0.0e0;
        }
    }
    return;
}

void CONDEN(double* __restrict__ HESS_p, double* __restrict__ HESSW_p, double* __restrict__ DEV1_p, double* __restrict__ DEV_p, i64& __restrict__ NPAR, i64& __restrict__ NONLIN, i64& __restrict__ IDERANK, i64& __restrict__ IOHES, double* __restrict__ CONSTR_p, i64* __restrict__ ICONST_p) {
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    FArr<double, 1> HESS(HESS_p, Dim(1, 0));
    FArr<double, 1> HESSW(HESSW_p, Dim(1, 0));
    FArr<double, 1> DEV1(DEV1_p, Dim(1, 0));
    FArr<double, 1> DEV(DEV_p, Dim(1, 0));
    FArr<double, 1> CONSTR(CONSTR_p, Dim(1, 0));
    FArr<i64, 1> ICONST(ICONST_p, Dim(1, 0));
    char FILE__s[64];
    FStr FILE_(FILE__s, 64);
    FILE_.fill();
    i64 IOENGI{};
    i64 NSQ2{};
    i64 I_{};
    i64 II{};
    i64 IJ{};
    i64 J{};
    i64 JJ{};
    i64 IIJJ{};
    double FACTOR{};
    GETIOUNIT(lit("IOENGI  "), IOENGI);
    NSQ2 = NONLIN * (NONLIN + 1) / 2;
    for (I_ = 1; I_ <= NONLIN; ++I_) {
        DEV(I_) = 0.0e0;
    }
    for (I_ = 1; I_ <= NPAR; ++I_) {
        II = ICONST(I_);
        if (II > 0) DEV(II) = DEV(II) + CONSTR(I_) * DEV1(I_);
    }
    if (IDERANK <= 1) {
        FILE_.assign(cat(cat(sub(FSTR, 1, LENFIL), lit(".")), FUNIT(8)));
        f_open(IOHES, OpenSpec().file(FILE_).status(lit("UNKNOWN")).access(lit("SEQUENTIAL")).form(lit("UNFORMATTED")));
        f_rewind(IOHES);
        {
            UIn ior_(IOHES, -1, nullptr);
            { i64 hi149_ = NSQ2;
            for (I_ = 1; I_ <= hi149_; ++I_) {
                ior_ >> HESS(I_);
            }
            }
        }
        f_close(IOHES, FStr());
        return;
    }
    for (I_ = 1; I_ <= NSQ2; ++I_) {
        HESSW(I_) = 0.0e0;
    }
    IJ = 0;
    for (I_ = 1; I_ <= NPAR; ++I_) {
        II = ICONST(I_);
        for (J = 1; J <= I_; ++J) {
            IJ = IJ + 1;
            JJ = ICONST(J);
            if (II > 0 && JJ > 0) {
                IIJJ = IJ00(II, JJ);
                FACTOR = 1.0e0;
                if (II == JJ && I_ != J) FACTOR = 2.0e0;
                HESSW(IIJJ) = HESSW(IIJJ) + CONSTR(I_) * CONSTR(J) * HESS(IJ) * FACTOR;
            }
        }
    }
    IJ = 0;
    for (I_ = 1; I_ <= NONLIN; ++I_) {
        for (J = 1; J <= I_; ++J) {
            IJ = IJ + 1;
            HESS(IJ) = HESSW(IJ);
        }
    }
    FILE_.assign(cat(cat(sub(FSTR, 1, LENFIL), lit(".")), FUNIT(8)));
    f_open(IOHES, OpenSpec().file(FILE_).status(lit("UNKNOWN")).access(lit("SEQUENTIAL")).form(lit("UNFORMATTED")));
    f_rewind(IOHES);
    {
        UOut iow_(IOHES, -1, nullptr);
        { i64 hi150_ = NSQ2;
        for (I_ = 1; I_ <= hi150_; ++I_) {
            iow_ << HESS(I_);
        }
        }
    }
    f_close(IOHES, FStr());
    return;
}

void RCONST(double* __restrict__ CONSTR_p, i64* __restrict__ ICONST_p, i64& __restrict__ NBRI, i64& __restrict__ NPAR, i64& __restrict__ NLORBI, i64& __restrict__ NLCSTR, FStr FLAG) {
    constexpr i64 MAXPAR = 10000;
    FArr<double, 1> CONSTR(CONSTR_p, Dim(1, 0));
    FArr<i64, 1> ICONST(ICONST_p, Dim(1, 0));
    static i64 MAPCON_s[10000];
    FArr<i64, 1> MAPCON(MAPCON_s, MAXPAR);
    i64 IOENGI{};
    i64 I_{};
    i64 IOK{};
    i64 NP{};
    i64 J{};
    i64 IND{};
    i64 NCOUNT{};
    GETIOUNIT(lit("IOENGI  "), IOENGI);
    if (NPAR > MAXPAR) ABORT0(lit("RCONST0001"));
    for (I_ = 1; I_ <= NPAR; ++I_) {
        ICONST(I_) = I_;
        CONSTR(I_) = 1.0e0;
        MAPCON(I_) = 0;
    }
    sub(FLAG, 4, 8).assign(lit("CONST"));
    LOCTOR(IOENGI, FLAG.p, lv<i64>(8), IOK, lv<i64>(0));
    if (IOK == 1) {
        {
            In ior_(IOENGI, nullptr, nullptr);
            ior_ >> NP;
        }
        {
            In ior_(IOENGI, nullptr, nullptr);
            { i64 hi151_ = NP;
            for (J = 1; J <= hi151_; ++J) {
                ior_ >> IND;
                ior_ >> CONSTR(IND);
                ior_ >> ICONST(IND);
            }
            }
        }
    }
    NCOUNT = 0;
    for (I_ = 1; I_ <= NPAR; ++I_) {
        if (ICONST(I_) > 0 && MAPCON(ICONST(I_)) == 0) {
            NCOUNT = NCOUNT + 1;
            MAPCON(ICONST(I_)) = NCOUNT;
        }
        if (I_ == NBRI) NLORBI = NCOUNT;
        if (ICONST(I_) > 0) ICONST(I_) = MAPCON(ICONST(I_));
    }
    NLCSTR = NCOUNT - NLORBI;
    return;
}

void STRSYM(double* __restrict__ CSTR_p, i64& __restrict__ NSTR, FStr FLAG) {
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    FArr<double, 1> CSTR(CSTR_p, Dim(1, 0));
    i64 IOENGI{};
    i64 IOK{};
    i64 NP{};
    i64 I_{};
    i64 IA{};
    double FACTOR{};
    i64 IB{};
    GETIOUNIT(lit("IOENGI  "), IOENGI);
    sub(FLAG, 4, 8).assign(lit("STRSY"));
    LOCTOR(IOENGI, FLAG.p, lv<i64>(8), IOK, lv<i64>(0));
    if (IOK == 1) {
        {
            In ior_(IOENGI, nullptr, nullptr);
            ior_ >> NP;
        }
        for (I_ = 1; I_ <= NP; ++I_) {
            {
                In ior_(IOENGI, nullptr, nullptr);
                ior_ >> IA;
                ior_ >> FACTOR;
                ior_ >> IB;
            }
            if (IA > NSTR || IB > NSTR) {
                {
                    Out iow_(IOUTVB, nullptr, nullptr);
                    iow_ << lit("WRONG DATA!!!");
                }
            }
            CSTR(IA) = CSTR(IB) * FACTOR;
        }
    }
    return;
}

void RDGUES(i64& __restrict__ NBASIS, double* __restrict__ BASIS_p, i64& __restrict__ IOUNIT, i64& __restrict__ IOENGI) {
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    FArr<double, 2> BASIS(BASIS_p, NBASIS, Dim(1, 0));
    char FILEGUESS_s[64];
    FStr FILEGUESS(FILEGUESS_s, 64);
    FILEGUESS.fill();
    i64 IOK{};
    i64 NBA{};
    i64 NORB{};
    i64 J{};
    i64 I_{};
    static const char FMT_1000[] = "(8F9.5)";
    static const char FMT_2000[] = "(2I5)";
    LOCTOR(IOENGI, lit("$READGUESS").p, lv<i64>(10), IOK, lv<i64>(0));
    if (IOK == 1) {
        {
            In ior_(IOENGI, nullptr, nullptr);
            ior_ >> FILEGUESS;
        }
        f_open(IOUNIT, OpenSpec().file(FILEGUESS).status(lit("OLD")));
        {
            In ior_(IOUNIT, FMT_2000, nullptr);
            ior_ >> NBA;
            ior_ >> NORB;
        }
        if (NBA != NBASIS || NORB > NBASIS) {
            {
                Out iow_(IOUTVB, nullptr, nullptr);
                iow_ << lit("INITIAL GUESS FILE IS NOT CORRECT");
            }
            {
                Out iow_(IOUTVB, nullptr, nullptr);
                iow_ << lit("PLEASE CHECK NBASIS AND NORB IN YOUR GUESS FILE");
            }
            ABORT0(lit("RDGUESS01 "));
        } else {
            {
                Out iow_(IOUTVB, lit("(\" READING INITIAL GUESS FROM \",A64)"), nullptr);
                iow_ << FILEGUESS;
            }
        }
        FLUSH(IOUTVB);
        for (J = 1; J <= NORB; ++J) {
            {
                In ior_(IOUNIT, FMT_1000, nullptr);
                { i64 hi152_ = NBASIS;
                for (I_ = 1; I_ <= hi152_; ++I_) {
                    ior_ >> BASIS(I_, J);
                }
                }
            }
        }
        FLUSH(IOUTVB);
        f_close(IOUNIT, FStr());
    }
    return;
}

void WTGUES(i64& __restrict__ NBASIS, double* __restrict__ BASIS_p, i64& __restrict__ NORB, i64& __restrict__ IOUNIT, i64& __restrict__ IOENGI) {
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    FArr<double, 2> BASIS(BASIS_p, NBASIS, Dim(1, 0));
    char FILEGUESS_s[64];
    FStr FILEGUESS(FILEGUESS_s, 64);
    FILEGUESS.fill();
    i64 IOK{};
    i64 J{};
    i64 I_{};
    static const char FMT_1000[] = "(8F9.5)";
    static const char FMT_2000[] = "(2I5)";
    LOCTOR(IOENGI, lit("$WRITEGUESS").p, lv<i64>(11), IOK, lv<i64>(0));
    if (IOK == 1) {
        {
            In ior_(IOENGI, nullptr, nullptr);
            ior_ >> FILEGUESS;
        }
        f_open(IOUNIT, OpenSpec().file(FILEGUESS).status(lit("UNKNOWN")));
        {
            Out iow_(IOUNIT, FMT_2000, nullptr);
            iow_ << NBASIS;
            iow_ << NORB;
        }
        for (J = 1; J <= NORB; ++J) {
            {
                Out iow_(IOUNIT, FMT_1000, nullptr);
                { i64 hi153_ = NBASIS;
                for (I_ = 1; I_ <= hi153_; ++I_) {
                    iow_ << BASIS(I_, J);
                }
                }
            }
        }
        f_close(IOUNIT, FStr());
        {
            Out iow_(IOUTVB, lit("(\" WRITING GUESS TO \",A64)"), nullptr);
            iow_ << FILEGUESS;
        }
    }
    return;
}

void PIVBO(i64& __restrict__ N, double* __restrict__ V_p, i64* __restrict__ NB1ADD_p) {
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    FArr<double, 2> V(V_p, N, Dim(1, 0));
    FArr<i64, 1> NB1ADD(NB1ADD_p, Dim(1, 0));
    i64 NWA_s[100];
    FArr<i64, 1> NWA(NWA_s, 100);
    i64 NPI_s[2000];
    FArr<i64, 2> NPI(NPI_s, 2, 1000);
    i64 IOENGI{};
    i64 I_{};
    i64 NPIORB{};
    i64 IOK{};
    i64 IDXPI{};
    i64 IDXAO{};
    i64 K{};
    static const char FMT_900[] = "(/' Group assignment of AOs'/1X,71(1H=))";
    static const char FMT_1000[] = "(' AO#:    ',20I3)";
    static const char FMT_1100[] = "(' Group#: ',20I3)";
    IOCtl io_;
    GETIOUNIT(lit("IOENGI  "), IOENGI);
    for (I_ = 1; I_ <= 99; ++I_) {
        NWA(I_) = NB1ADD(I_);
    }
    NPIORB = 0;
    LOCTOR(IOENGI, lit("$PIORB").p, lv<i64>(6), IOK, lv<i64>(0));
    if (IOK == 0) LOCTOR(IOENGI, lit("$AOGROUP").p, lv<i64>(8), IOK, lv<i64>(0));
    if (IOK == 1) {
        io_ = IOCtl();
        {
            In ior_(IOENGI, nullptr, &io_);
            ior_ >> NPIORB;
        }
        if (io_.err) goto L101;
        io_ = IOCtl();
        {
            In ior_(IOENGI, nullptr, &io_);
            { i64 hi154_ = NPIORB;
            for (I_ = 1; I_ <= hi154_; ++I_) {
                ior_ >> NPI(1, I_);
            }
            }
        }
        if (io_.err) goto L101;
        io_ = IOCtl();
        {
            In ior_(IOENGI, nullptr, &io_);
            { i64 hi155_ = NPIORB;
            for (I_ = 1; I_ <= hi155_; ++I_) {
                ior_ >> NPI(2, I_);
            }
            }
        }
        if (io_.err) goto L101;
    }
    goto L102;
    L101:;
    {
        Out iow_(IOUTVB, nullptr, nullptr);
        iow_ << lit("ERROR IN $AOGROUP");
    }
    ABORT0(lit("PIVBO00001"));
    L102:;
    LOCTOR(IOENGI, lit("$ALLAOS").p, lv<i64>(7), IOK, lv<i64>(0));
    if (IOK == 1) {
        NPIORB = N;
        for (I_ = 1; I_ <= NPIORB; ++I_) {
            NPI(1, I_) = I_;
            NPI(2, I_) = 1;
        }
    }
    if (NPIORB > 0) {
        {
            Out iow_(IOUTVB, FMT_900, nullptr);
        }
        {
            Out iow_(IOUTVB, FMT_1000, nullptr);
            { i64 hi156_ = NPIORB;
            for (I_ = 1; I_ <= hi156_; ++I_) {
                iow_ << NPI(1, I_);
            }
            }
        }
        {
            Out iow_(IOUTVB, FMT_1100, nullptr);
            { i64 hi157_ = NPIORB;
            for (I_ = 1; I_ <= hi157_; ++I_) {
                iow_ << NPI(2, I_);
            }
            }
        }
    }
    for (I_ = 1; I_ <= NPIORB; ++I_) {
        IDXPI = NWA(NPI(2, I_));
        IDXAO = NPI(1, I_);
        for (K = 1; K <= N; ++K) {
            V(K, IDXPI) = 0.0e0;
            V(IDXAO, K) = 0.0e0;
        }
        V(IDXAO, IDXPI) = 1.0e0;
        NWA(NPI(2, I_)) = NWA(NPI(2, I_)) + 1;
    }
    return;
}
