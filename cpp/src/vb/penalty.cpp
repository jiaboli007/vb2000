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

// Penalty functions
// Translated from vb2000.f by tools/f2cpp (direct translation, Fortran names and
// semantics preserved).  Routines: DPENALTY1, OPENALTY, SPROD, DPENALTY2
#include "vb2000_decl.hpp"

void DPENALTY1(double* __restrict__ VBOS_p, i64& __restrict__ NORB, double* __restrict__ S_p, i64& __restrict__ NBRIL, i64* __restrict__ INDX_p, i64& __restrict__ MGRP, double* __restrict__ SXBAR_p, double* __restrict__ DEV_p, double* __restrict__ HESS_p, i64& __restrict__ LASTITER, i64& __restrict__ ICONV, i64& __restrict__ MITER, double& __restrict__ TDELOCAL, i64& __restrict__ ITER) {
    constexpr i64 MAXBRIL = 10000;
    constexpr i64 MAXMSK = 10000;
    constexpr i64 MAXCEN = 200;
    constexpr i64 MAXBFN = 1350;
    constexpr i64 MAXNAB = MAXCEN * MAXBFN / 2;
    constexpr i64 MAXBF2 = MAXBFN * MAXBFN;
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
    double& DPW = cb_DPENAL.DPW;
    double& DEPS = cb_DPENAL.DEPS;
    double& DPWMAX = cb_DPENAL.DPWMAX;
    double& DENERGY = cb_DPENAL.DENERGY;
    i64& NITER = cb_DPENAL.NITER;
    i64& MAXMICRO = cb_DPENAL.MAXMICRO;
    FArr<double, 1> VMO(cb_LMODAT.VMO, MAXBF2);
    FArr<double, 1> VLMO(cb_LMODAT.VLMO, MAXBF2);
    FArr<i64, 2> LMOLAB(cb_LMODAT.LMOLAB, 2, MAXBFN);
    FArr<i64, 2> LMOATM(cb_LMODAT.LMOATM, 5, MAXBFN);
    FArr<double, 1> PGM(cb_LMODAT.PGM, MAXNAB);
    FArr<double, 1> ENGLMO(cb_LMODAT.ENGLMO, MAXBFN);
    CArr<1> BONDLAB(cb_LMODAT.BONDLAB, 8, MAXBFN);
    FArr<i64, 2> MCLMO(cb_LMODAT.MCLMO, 5, 80);
    i64& LHFLAG = cb_LMODAT.LHFLAG;
    FArr<double, 2> VBOS(VBOS_p, NBASIS, Dim(1, 0));
    FArr<double, 1> S(S_p, Dim(1, 0));
    FArr<i64, 2> INDX(INDX_p, 2, Dim(1, 0));
    FArr<double, 1> SXBAR(SXBAR_p, Dim(1, 0));
    FArr<double, 1> DEV(DEV_p, Dim(1, 0));
    FArr<double, 1> HESS(HESS_p, Dim(1, 0));
    char FLAG_s[80];
    FStr FLAG(FLAG_s, 80);
    FLAG.fill();
    i64 NAOATM_s[2000];
    FArr<i64, 1> NAOATM(NAOATM_s, 2000);
    i64 LOCATM_s[1350];
    FArr<i64, 1> LOCATM(LOCATM_s, MAXBFN);
    static double DEVT_s[10000];
    FArr<double, 1> DEVT(DEVT_s, MAXBRIL);
    static i64 LAMASK_s[10000];
    FArr<i64, 1> LAMASK(LAMASK_s, MAXMSK);
    i64 LMASK_s[1350];
    FArr<i64, 1> LMASK(LMASK_s, MAXBFN);
    i64 ITEMP_s[200];
    FArr<i64, 1> ITEMP(ITEMP_s, MAXCEN);
    double SN_s[1350];
    FArr<double, 1> SN(SN_s, MAXBFN);
    static i64 LMOALIST_s[10000];
    FArr<i64, 1> LMOALIST(LMOALIST_s, 10000);
    i64 LATMS_s[1000];
    FArr<i64, 1> LATMS(LATMS_s, 1000);
    i64 IOENGI{};
    double WSTART{};
    double WDX{};
    i64 IOK{};
    i64 I_{};
    i64 II{};
    i64 J{};
    i64 K{};
    i64 JJ{};
    i64 NADD{};
    double WD{};
    i64 LVBO{};
    i64 IVBO{};
    i64 LATM{};
    i64 IX{};
    i64 IXX{};
    i64 JK{};
    double DELOCAL{};
    i64 IK{};
    double XSBARK{};
    double XSBARX{};
    double XSK{};
    i64 J1{};
    i64 J2{};
    double P1{};
    double P2{};
    double P3{};
    double P4{};
    double P5{};
    double P6{};
    double P7{};
    i64 IJ{};
    static const char FMT_1002[] = "(\" \",20I4)";
    static const char FMT_1000[] = "(\" DELOCALIZATION FOR VB ORBITALS OF GROUP \",I2)";
    static const char FMT_1001[] = "(\" =============================================\")";
    IOCtl io_;
    if (NBRIL > MAXBRIL) ABORT0(lit("DPENALTY0A"));
    if (NORB * NATOM > MAXMSK) ABORT0(lit("DPENALTY1A"));
    if (NORB > MAXBFN) ABORT0(lit("DPENALTY2A"));
    GETIOUNIT(lit("IOENGI  "), IOENGI);
    WSTART = 10.0e+10;
    WDX = 0.1e0;
    TDELOCAL = 0.0e0;
    LOCTOR(IOENGI, lit("$WSTART").p, lv<i64>(7), IOK, lv<i64>(0));
    if (IOK == 1) {
        io_ = IOCtl();
        {
            In ior_(IOENGI, nullptr, &io_);
            ior_ >> WSTART;
        }
        if (io_.err) goto L101;
        if (MITER == 1 && ITER == 1) {
            {
                Out iow_(IOUTVB, lit("(\" $WSTART IS \",F6.3,/)"), nullptr);
                iow_ << WSTART;
            }
        }
    }
    if (MITER == 1) {
        DPW = WSTART;
        NITER = 0;
        MAXMICRO = 100;
        DENERGY = 1.0e0;
    }
    for (I_ = 1; I_ <= NORB; ++I_) {
        LOCATM(I_) = 0;
        II = (I_ - 1) * NATOM;
        for (J = 1; J <= NATOM; ++J) {
            LAMASK(II + J) = 0;
        }
        SN(I_) = 1.0e0;
    }
    if (LHFLAG >= 1) {
        LMOATMLIST(LHFLAG, NORB, LMOATM.ptr(), LMOALIST.ptr(), LATMS.ptr());
        if (ITER == 1 && MITER == 1) {
            {
                Out iow_(IOUTVB, nullptr, nullptr);
                iow_ << lit("  LENHANCE");
            }
        }
        if (ITER == 1 && MITER == 1) {
            {
                Out iow_(IOUTVB, FMT_1002, nullptr);
                iow_ << NORB;
            }
        }
        for (I_ = 1; I_ <= NORB; ++I_) {
            if (MITER == 1 && ITER == 1) {
                {
                    Out iow_(IOUTVB, FMT_1002, nullptr);
                    iow_ << I_;
                    iow_ << LMOATM(5, I_);
                    { i64 hi380_ = LMOATM(5, I_);
                    for (K = 1; K <= hi380_; ++K) {
                        iow_ << LMOATM(K, I_);
                    }
                    }
                }
            }
            LOCATM(I_) = LATMS(I_ + 1) - LATMS(I_);
            II = (I_ - 1) * NATOM;
            for (J = LATMS(I_); J <= LATMS(I_ + 1) - 1; ++J) {
                JJ = LMOALIST(J);
                if (JJ > 0) LAMASK(II + JJ) = 1;
            }
        }
    }
    FLAG.assign(lit("$"));
    {
        Out iow_(sub(FLAG, 2, 3), lit("(I2.2)"), nullptr);
        iow_ << MGRP;
    }
    sub(FLAG, 4, 11).assign(lit("LENHANCE"));
    NADD = 1;
    for (I_ = 1; I_ <= NATOM; ++I_) {
        for (J = 1; J <= NATBAS(I_); ++J) {
            NAOATM(NADD) = I_;
            NADD = NADD + 1;
        }
    }
    LOCTOR(IOENGI, lit("$DPWEIGHT").p, lv<i64>(9), IOK, lv<i64>(0));
    if (IOK == 1) {
        io_ = IOCtl();
        {
            In ior_(IOENGI, nullptr, &io_);
            ior_ >> WDX;
        }
        if (io_.err) goto L101;
    }
    LOCTOR(IOENGI, FLAG.p, lv<i64>(11), IOK, lv<i64>(0));
    if (IOK == 1 || LHFLAG >= 1) {
        if (MITER == 1 && ITER == 1) {
            {
                Out iow_(IOUTVB, lit("(\" $DPWEIGHT IS \",D20.3,/)"), nullptr);
                iow_ << WDX;
            }
        }
        WD = DPW + 0.1e0 * double(NITER) * DPW;
        if (NITER > 10) WD = DPW + DPW;
        if (WDX < WD) WD = WDX;
    }
    if (IOK == 1) {
        io_ = IOCtl();
        {
            In ior_(IOENGI, nullptr, &io_);
            ior_ >> LVBO;
        }
        if (io_.err) goto L101;
        if (MITER == 1 && ITER == 1) {
            {
                Out iow_(IOUTVB, lit("(\" $LENHANCE APPLIES WITH\",I4,\" CONDITIONS\")"), nullptr);
                iow_ << LVBO;
            }
        }
        for (I_ = 1; I_ <= LVBO; ++I_) {
            io_ = IOCtl();
            {
                In ior_(IOENGI, nullptr, &io_);
                ior_ >> IVBO;
                ior_ >> LATM;
                { i64 hi381_ = LATM;
                for (J = 1; J <= hi381_; ++J) {
                    ior_ >> ITEMP(J);
                }
                }
            }
            if (io_.err) goto L101;
            LOCATM(IVBO) = LATM;
            II = (IVBO - 1) * NATOM;
            for (J = 1; J <= LATM; ++J) {
                LAMASK(II + ITEMP(J)) = 1;
            }
        }
    } else if (LHFLAG < 1) {
        return;
    }
    if (LASTITER == 1 && ICONV == 1) {
        {
            Out iow_(IOUTVB, nullptr, nullptr);
        }
        {
            Out iow_(IOUTVB, FMT_1000, nullptr);
            iow_ << MGRP;
        }
        {
            Out iow_(IOUTVB, FMT_1001, nullptr);
        }
    }
    { const i64 hi382_ = NORB;
      for (IX = 1; IX <= hi382_; ++IX) {
        if (LOCATM(IX) > 0) {
            IXX = (IX - 1) * NATOM;
            for (J = 1; J <= NBASIS; ++J) {
                LMASK(J) = 0;
                if (LAMASK(IXX + NAOATM(J)) == 0) LMASK(J) = 1;
            }
            JK = 0;
            for (J = 1; J <= NBASIS; ++J) {
                JJ = J * (J - 1) / 2;
                for (K = 1; K <= J; ++K) {
                    JK = JK + 1;
                    SXBAR(JK) = S(JK) * double(LMASK(J) * LMASK(K));
                    if (NAOATM(J) != NAOATM(K)) SXBAR(JK) = 0.0e0;
                }
            }
            SPROD(NBASIS, &VBOS(1, IX), SXBAR.ptr(), &VBOS(1, IX), DELOCAL);
            TDELOCAL = TDELOCAL + DELOCAL * WD;
            if (LASTITER == 1 && ICONV == 1) {
                {
                    Out iow_(IOUTVB, lit("(\" VBO INDEX =\",I3, \" DELOCALIZATION =\", F10.5)"), nullptr);
                    iow_ << IX;
                    iow_ << DELOCAL;
                }
            }
        }
    }
    }
    { const i64 hi383_ = NBRIL;
      for (I_ = 1; I_ <= hi383_; ++I_) {
        IX = INDX(1, I_);
        IK = INDX(2, I_);
        if (LOCATM(IX) == 0) {
            DEVT(I_) = 0.0e0;
        } else {
            IXX = (IX - 1) * NATOM;
            for (J = 1; J <= NBASIS; ++J) {
                LMASK(J) = 0;
                if (LAMASK(IXX + NAOATM(J)) == 0) LMASK(J) = 1;
            }
            JK = 0;
            for (J = 1; J <= NBASIS; ++J) {
                JJ = J * (J - 1) / 2;
                for (K = 1; K <= J; ++K) {
                    JK = JK + 1;
                    SXBAR(JK) = S(JK) * double(LMASK(J) * LMASK(K));
                    if (NAOATM(J) != NAOATM(K)) SXBAR(JK) = 0.0e0;
                }
            }
            DEVT(I_) = 0.0e0;
            SPROD(NBASIS, &VBOS(1, IX), SXBAR.ptr(), &VBOS(1, IK), XSBARK);
            SPROD(NBASIS, &VBOS(1, IX), SXBAR.ptr(), &VBOS(1, IX), XSBARX);
            SPROD(NBASIS, &VBOS(1, IX), S.ptr(), &VBOS(1, IK), XSK);
            DEVT(I_) = DEVT(I_) + (2.0e0 * XSBARK / SN(IX) - 2.0e0 * XSBARX * XSK / (SN(IX) * SN(IX))) * WD;
        }
    }
    }
    { const i64 hi384_ = NBRIL;
      for (I_ = 1; I_ <= hi384_; ++I_) {
        IX = INDX(1, I_);
        IK = INDX(2, I_);
        if (LOCATM(IX) != 0) {
            IXX = (IX - 1) * NATOM;
            for (J = 1; J <= NBASIS; ++J) {
                LMASK(J) = 0;
                if (LAMASK(IXX + NAOATM(J)) == 0) LMASK(J) = 1;
            }
            JK = 0;
            for (J = 1; J <= NBASIS; ++J) {
                for (K = 1; K <= J; ++K) {
                    JK = JK + 1;
                    SXBAR(JK) = S(JK) * double(LMASK(J) * LMASK(K));
                    if (NAOATM(J) != NAOATM(K)) SXBAR(JK) = 0.0e0;
                }
            }
            for (J = 1; J <= I_; ++J) {
                J1 = INDX(1, J);
                J2 = INDX(2, J);
                if (J1 == IX) {
                    SPROD(NBASIS, &VBOS(1, IK), SXBAR.ptr(), &VBOS(1, J2), P1);
                    SPROD(NBASIS, &VBOS(1, IX), SXBAR.ptr(), &VBOS(1, IK), P2);
                    SPROD(NBASIS, &VBOS(1, IX), S.ptr(), &VBOS(1, J2), P3);
                    SPROD(NBASIS, &VBOS(1, IX), SXBAR.ptr(), &VBOS(1, J2), P4);
                    SPROD(NBASIS, &VBOS(1, IX), S.ptr(), &VBOS(1, IK), P5);
                    SPROD(NBASIS, &VBOS(1, IX), SXBAR.ptr(), &VBOS(1, IX), P6);
                    SPROD(NBASIS, &VBOS(1, IK), S.ptr(), &VBOS(1, J2), P7);
                    IJ = I_ * (I_ - 1) / 2 + J;
                    HESS(IJ) = HESS(IJ) + (2.0e0 * P1 / SN(IX) - 4.0e0 * P2 * P3 / (SN(IX) * SN(IX)) - 4.0e0 * P4 * P5 / (SN(IX) * SN(IX)) - 2.0e0 * P6 * P7 / (SN(IX) * SN(IX)) + 8.0e0 * P5 * P6 * P3 / (SN(IX) * SN(IX) * SN(IX))) * WD;
                }
            }
        }
    }
    }
    for (I_ = 1; I_ <= NBRIL; ++I_) {
        DEV(I_) = DEV(I_) + DEVT(I_);
    }
    return;
    L101:;
    {
        Out iow_(IOUTVB, nullptr, nullptr);
        iow_ << lit("WRONG DATA 1");
    }
}

void OPENALTY(i64& __restrict__ NORB, double* __restrict__ S_p, i64& __restrict__ NBRIL, i64* __restrict__ INDX_p, i64& __restrict__ MGRP, double* __restrict__ DEV_p, double* __restrict__ HESS_p, i64& __restrict__ LASTITER, i64& __restrict__ ICONV, double& __restrict__ TOVERLAP) {
    constexpr i64 MAXBRIL = 10000;
    constexpr i64 MAXMSK = 10000;
    constexpr i64 MAXCEN = 200;
    constexpr i64 MAXBFN = 1350;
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
    FArr<double, 1> S(S_p, Dim(1, 0));
    FArr<i64, 2> INDX(INDX_p, 2, Dim(1, 0));
    FArr<double, 1> DEV(DEV_p, Dim(1, 0));
    FArr<double, 1> HESS(HESS_p, Dim(1, 0));
    static double DEVT_s[10000];
    FArr<double, 1> DEVT(DEVT_s, MAXBRIL);
    double WOX{};
    i64 IOENGI{};
    i64 IOK{};
    i64 I_{};
    i64 II{};
    i64 J{};
    i64 IJ{};
    double SIJ{};
    double A{};
    i64 I1{};
    i64 I2{};
    i64 I12{};
    double S12{};
    i64 J1{};
    i64 J2{};
    i64 J12{};
    static const char FMT_1000[] = "(\" OVERLAP SUM  FOR VB ORBITALS OF GROUP \",I2)";
    static const char FMT_1001[] = "(\" =============================================\")";
    if (NBRIL > MAXBRIL) ABORT0(lit("OPENALTY0A"));
    if (NORB * NATOM > MAXMSK) ABORT0(lit("OPENALTY1A"));
    if (NORB > MAXBFN) ABORT0(lit("OPENALTY2A"));
    WOX = 0.001e0;
    TOVERLAP = 0.0e0;
    GETIOUNIT(lit("IOENGI  "), IOENGI);
    LOCTOR(IOENGI, lit("$WOX").p, lv<i64>(4), IOK, lv<i64>(0));
    if (IOK == 1) {
        {
            In ior_(IOENGI, nullptr, nullptr);
            ior_ >> WOX;
        }
    }
    if (LASTITER == 1 && ICONV == 1) {
        {
            Out iow_(IOUTVB, nullptr, nullptr);
        }
        {
            Out iow_(IOUTVB, FMT_1000, nullptr);
            iow_ << MGRP;
        }
        {
            Out iow_(IOUTVB, FMT_1001, nullptr);
        }
    }
    for (I_ = 1; I_ <= NORB; ++I_) {
        II = I_ * (I_ - 1) / 2;
        for (J = 1; J <= I_ - 1; ++J) {
            IJ = II + J;
            SIJ = S(IJ);
            if (SIJ > 1.0e0) SIJ = 1.0e0;
            if (SIJ < -1.0e0) SIJ = -1.0e0;
            A = std::acos(SIJ);
            TOVERLAP = TOVERLAP + std::cos(2.0e0 * A);
        }
    }
    TOVERLAP = TOVERLAP * WOX;
    for (I_ = 1; I_ <= NBRIL; ++I_) {
        I1 = INDX(1, I_);
        I2 = INDX(2, I_);
        I12 = IJ00(I1, I2);
        S12 = S(I12);
        if (S12 > 1.0e0) S12 = 1.0e0;
        if (S12 < -1.0e0) S12 = -1.0e0;
        A = std::acos(S12);
        DEVT(I_) = 2.0e0 * std::sin(2.0e0 * A) * std::sin(A);
        for (J = 1; J <= I_; ++J) {
            J1 = INDX(1, J);
            J2 = INDX(2, J);
            J12 = IJ00(J1, J2);
            IJ = I_ * (I_ - 1) / 2 + J;
            if (I12 == J12) {
                HESS(IJ) = HESS(IJ) - (4.0e0 * std::cos(2.0e0 * A) * std::sin(A) + 2.0e0 * std::sin(2.0e0 * A) * std::cos(A)) * std::sin(A) * WOX;
            }
        }
    }
    for (I_ = 1; I_ <= NBRIL; ++I_) {
        DEV(I_) = DEV(I_) + WOX * DEVT(I_);
    }
    return;
}

void SPROD(i64& __restrict__ N, double* __restrict__ V1_p, double* __restrict__ S_p, double* __restrict__ V2_p, double& __restrict__ PROD) {
    FArr<double, 1> V1(V1_p, Dim(1, 0));
    FArr<double, 1> S(S_p, Dim(1, 0));
    FArr<double, 1> V2(V2_p, Dim(1, 0));
    double V3_s[1000];
    FArr<double, 1> V3(V3_s, 1000);
    i64 J{};
    PROD = 0.0e0;
    MATSYM(N, lv<i64>(1), S.ptr(), V1.ptr(), V3.ptr());
    for (J = 1; J <= N; ++J) {
        PROD = PROD + V2(J) * V3(J);
    }
    return;
}

void DPENALTY2(double* __restrict__ VBON_p, double* __restrict__ VBOL_p, double* __restrict__ BASLOC_p, i64* __restrict__ NB2ADD_p, double* __restrict__ S_p, i64& __restrict__ NHDIM, i64* __restrict__ NHDADD_p, i64* __restrict__ NHESADD_p, i64* __restrict__ IRDEX_p, double* __restrict__ SXBAR_p, double* __restrict__ DEV_p, double* __restrict__ HESS_p, i64& __restrict__ NSUB, i64* __restrict__ MLORBIT_p, i64* __restrict__ MNORBIT_p, i64& __restrict__ NHGRP, i64& __restrict__ MITER) {
    constexpr i64 MAXWRK = 1000000L;
    constexpr i64 MAXHDM = 10000;
    constexpr i64 MAXLOC = 1000;
    constexpr i64 MAXNBS = 1000;
    constexpr i64 MAXMSK = 10000;
    constexpr i64 MAXCEN = 200;
    constexpr i64 MAXBFN = 1350;
    constexpr i64 MAXNAB = MAXCEN * MAXBFN / 2;
    constexpr i64 MAXBF2 = MAXBFN * MAXBFN;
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
    double& DPW = cb_DPENAL.DPW;
    double& DEPS = cb_DPENAL.DEPS;
    double& DPWMAX = cb_DPENAL.DPWMAX;
    double& DENERGY = cb_DPENAL.DENERGY;
    i64& NITER = cb_DPENAL.NITER;
    i64& MAXMICRO = cb_DPENAL.MAXMICRO;
    FArr<double, 1> VMO(cb_LMODAT.VMO, MAXBF2);
    FArr<double, 1> VLMO(cb_LMODAT.VLMO, MAXBF2);
    FArr<i64, 2> LMOLAB(cb_LMODAT.LMOLAB, 2, MAXBFN);
    FArr<i64, 2> LMOATM(cb_LMODAT.LMOATM, 5, MAXBFN);
    FArr<double, 1> PGM(cb_LMODAT.PGM, MAXNAB);
    FArr<double, 1> ENGLMO(cb_LMODAT.ENGLMO, MAXBFN);
    CArr<1> BONDLAB(cb_LMODAT.BONDLAB, 8, MAXBFN);
    FArr<i64, 2> MCLMO(cb_LMODAT.MCLMO, 5, 80);
    i64& LHFLAG = cb_LMODAT.LHFLAG;
    FArr<double, 2> VBON(VBON_p, NBASIS, Dim(1, 0));
    FArr<double, 2> VBOL(VBOL_p, NBASIS, Dim(1, 0));
    FArr<double, 1> BASLOC(BASLOC_p, Dim(1, 0));
    FArr<i64, 1> NB2ADD(NB2ADD_p, Dim(1, 0));
    FArr<double, 1> S(S_p, Dim(1, 0));
    FArr<i64, 1> NHDADD(NHDADD_p, Dim(1, 0));
    FArr<i64, 1> NHESADD(NHESADD_p, Dim(1, 0));
    FArr<i64, 2> IRDEX(IRDEX_p, 3, Dim(1, 0));
    FArr<double, 1> SXBAR(SXBAR_p, Dim(1, 0));
    FArr<double, 1> DEV(DEV_p, Dim(1, 0));
    FArr<double, 1> HESS(HESS_p, Dim(1, 0));
    FArr<i64, 1> MLORBIT(MLORBIT_p, Dim(1, 0));
    FArr<i64, 1> MNORBIT(MNORBIT_p, Dim(1, 0));
    char FLAG_s[80];
    FStr FLAG(FLAG_s, 80);
    FLAG.fill();
    i64 NAOATM_s[2000];
    FArr<i64, 1> NAOATM(NAOATM_s, 2000);
    i64 LOCATM_s[1000];
    FArr<i64, 1> LOCATM(LOCATM_s, MAXLOC);
    double GDW_s[1000];
    FArr<double, 1> GDW(GDW_s, MAXLOC);
    i64 LOCORB_s[1000];
    FArr<i64, 1> LOCORB(LOCORB_s, MAXLOC);
    static double DEVT_s[10000];
    FArr<double, 1> DEVT(DEVT_s, MAXHDM);
    i64 IGROUP_s[1000];
    FArr<i64, 1> IGROUP(IGROUP_s, MAXNBS);
    i64 LOCIDX_s[1000];
    FArr<i64, 1> LOCIDX(LOCIDX_s, MAXNBS);
    static i64 LAMASK_s[10000];
    FArr<i64, 1> LAMASK(LAMASK_s, MAXMSK);
    i64 LMASK_s[1000];
    FArr<i64, 1> LMASK(LMASK_s, MAXNBS);
    i64 ITEMP_s[500];
    FArr<i64, 1> ITEMP(ITEMP_s, 500);
    i64 NBOADD_s[100];
    FArr<i64, 1> NBOADD(NBOADD_s, 100);
    i64 LBOADD_s[100];
    FArr<i64, 1> LBOADD(LBOADD_s, 100);
    static double SPRODLL_s[1000000];
    FArr<double, 1> SPRODLL(SPRODLL_s, MAXWRK);
    static double SPRODLN_s[1000000];
    FArr<double, 1> SPRODLN(SPRODLN_s, MAXWRK);
    i64 LATMS_s[1000];
    FArr<i64, 1> LATMS(LATMS_s, 1000);
    static i64 LMOALIST_s[10000];
    FArr<i64, 1> LMOALIST(LMOALIST_s, 10000);
    double EPS{};
    double SFACTOR{};
    double WD{};
    double WDX{};
    double WSTART{};
    i64 IOENGI{};
    i64 IOK{};
    i64 NORB{};
    i64 LORB{};
    i64 NLOCORB{};
    i64 I_{};
    i64 J{};
    i64 II{};
    i64 JJ{};
    i64 NADD{};
    i64 NDIM{};
    i64 LDPEN{};
    double DEPSX{};
    i64 MGRP{};
    i64 LVBO{};
    i64 IVBO{};
    i64 LATM{};
    i64 M{};
    i64 KK{};
    i64 KXX{};
    i64 JL{};
    i64 L{};
    i64 IA{};
    i64 IB{};
    double ALSB{};
    double ANSB{};
    i64 MMMM{};
    i64 IAB{};
    i64 JB{};
    i64 MG{};
    i64 IAG{};
    i64 JBG{};
    i64 IAL{};
    i64 JBL{};
    double HESST{};
    i64 I2{};
    i64 K{};
    double FACTOR{};
    double FACTOR2{};
    i64 JBKK{};
    i64 IAKK{};
    i64 JBB{};
    double APSA{};
    double APPSA{};
    double APSAP{};
    i64 IAA{};
    double BPSB{};
    double BPPSB{};
    double BPSBP{};
    i64 I1{};
    i64 IA1{};
    i64 JB1{};
    i64 MG1{};
    i64 IAG1{};
    i64 JBG1{};
    i64 IAL1{};
    i64 JBL1{};
    i64 II1{};
    i64 I21{};
    i64 K1{};
    i64 KK1{};
    i64 JBB1{};
    i64 IAA1{};
    IOCtl io_;
    if (NHDIM > MAXHDM) ABORT0(lit("DPENALTY2A"));
    if (NBASIS > MAXNBS) ABORT0(lit("DPENALTY2B"));
    EPS = 1.0e-10;
    SFACTOR = 0.0e0;
    WD = 0.0e0;
    WDX = 0.1e0;
    WSTART = 10.0e+10;
    GETIOUNIT(lit("IOENGI  "), IOENGI);
    LOCTOR(IOENGI, lit("$WSTART").p, lv<i64>(7), IOK, lv<i64>(0));
    if (IOK == 1) {
        io_ = IOCtl();
        {
            In ior_(IOENGI, nullptr, &io_);
            ior_ >> WSTART;
        }
        if (io_.err) goto L101;
    }
    if (MITER == 1) {
        DPW = WSTART;
        NITER = 0;
        MAXMICRO = 100;
        DENERGY = 1.0e0;
    }
    GETIOUNIT(lit("IOENGI  "), IOENGI);
    LOCTOR(IOENGI, lit("$SFACTOR").p, lv<i64>(8), IOK, lv<i64>(0));
    if (IOK == 1) {
        {
            In ior_(IOENGI, nullptr, nullptr);
            ior_ >> SFACTOR;
        }
    }
    NORB = 0;
    LORB = 0;
    NBOADD(1) = 0;
    LBOADD(1) = 0;
    NLOCORB = 0;
    for (I_ = 1; I_ <= NBASIS; ++I_) {
        LOCIDX(I_) = 0;
    }
    for (I_ = 1; I_ <= NSUB; ++I_) {
        NORB = NORB + MLORBIT(I_);
        LORB = LORB + MNORBIT(I_);
        NBOADD(I_ + 1) = NBOADD(I_) + MLORBIT(I_);
        LBOADD(I_ + 1) = LBOADD(I_) + MNORBIT(I_);
        for (J = LBOADD(I_) + 1; J <= LBOADD(I_ + 1); ++J) {
            IGROUP(J) = I_;
        }
    }
    for (J = LBOADD(NSUB + 1) + 1; J <= 1000; ++J) {
        IGROUP(J) = NSUB + 1;
    }
    if (NORB * NATOM > MAXMSK) ABORT0(lit("DPENALTY2C"));
    for (I_ = 1; I_ <= NORB; ++I_) {
        LOCATM(I_) = 0;
        II = (I_ - 1) * NATOM;
        for (J = 1; J <= NATOM; ++J) {
            LAMASK(II + J) = 0;
        }
    }
    if (LHFLAG >= 1) {
        LMOATMLIST(LHFLAG, NORB, LMOATM.ptr(), LMOALIST.ptr(), LATMS.ptr());
        for (I_ = 1; I_ <= NORB; ++I_) {
            LOCATM(I_) = LATMS(I_ + 1) - LATMS(I_);
            II = (I_ - 1) * NATOM;
            for (J = LATMS(I_); J <= LATMS(I_ + 1) - 1; ++J) {
                JJ = LMOALIST(J);
                if (JJ > 0) LAMASK(II + JJ) = 1;
            }
            NLOCORB = NLOCORB + 1;
            LOCIDX(I_) = NLOCORB;
            LOCORB(NLOCORB) = I_;
        }
    }
    NADD = 1;
    for (I_ = 1; I_ <= NATOM; ++I_) {
        for (J = 1; J <= NATBAS(I_); ++J) {
            NAOATM(NADD) = I_;
            NADD = NADD + 1;
        }
    }
    for (I_ = 1; I_ <= NHGRP; ++I_) {
        NDIM = NHDADD(I_ + 1) - NHDADD(I_);
        for (J = 1; J <= NDIM; ++J) {
            JJ = NHESADD(I_) + J * (J - 1) / 2;
        }
    }
    for (I_ = 1; I_ <= NSUB; ++I_) {
        for (J = 1; J <= MLORBIT(I_); ++J) {
            JJ = (J - 1) * MNORBIT(I_) - 1;
        }
    }
    LDPEN = 0;
    LOCTOR(IOENGI, lit("$DPWEIGHT").p, lv<i64>(9), IOK, lv<i64>(0));
    if (IOK == 1) {
        io_ = IOCtl();
        {
            In ior_(IOENGI, nullptr, &io_);
            ior_ >> WDX;
        }
        if (io_.err) goto L101;
    }
    if (DPWMAX < WDX) DPWMAX = WDX;
    WD = DPW + 0.1e0 * double(NITER) * DPW;
    if (NITER > 10) WD = DPW + DPW;
    DEPSX = DEPS;
    if (DPW > 2.0e0) DEPSX = DEPS / 10.0e0;
    if ((DENERGY < DEPSX && NITER > 10) || NITER >= MAXMICRO) {
        DPW = DPW + DPW;
        NITER = 0;
        if (DPW > DPWMAX) DPW = DPWMAX;
    }
    NITER = NITER + 1;
    if (WDX < WD) WD = WDX;
    if (NHDIM == 0) return;
    GDW(NSUB + 1) = 0.0e0;
    { const i64 hi385_ = NSUB;
      for (MGRP = 1; MGRP <= hi385_; ++MGRP) {
        FLAG.assign(lit("$"));
        {
            Out iow_(sub(FLAG, 2, 3), lit("(I2.2)"), nullptr);
            iow_ << MGRP;
        }
        sub(FLAG, 4, 11).assign(lit("LENHANCE"));
        GDW(MGRP) = 0.0e0;
        LOCTOR(IOENGI, FLAG.p, lv<i64>(11), IOK, lv<i64>(0));
        if (IOK == 1) {
            io_ = IOCtl();
            {
                In ior_(IOENGI, nullptr, &io_);
                ior_ >> LVBO;
            }
            if (io_.err) goto L101;
            for (I_ = 1; I_ <= LVBO; ++I_) {
                io_ = IOCtl();
                {
                    In ior_(IOENGI, nullptr, &io_);
                    ior_ >> IVBO;
                    ior_ >> LATM;
                    { i64 hi386_ = LATM;
                    for (J = 1; J <= hi386_; ++J) {
                        ior_ >> ITEMP(J);
                    }
                    }
                }
                if (io_.err) goto L101;
                LOCATM(NBOADD(MGRP) + IVBO) = LATM;
                II = (NBOADD(MGRP) + IVBO - 1) * NATOM;
                for (J = 1; J <= LATM; ++J) {
                    LAMASK(II + ITEMP(J)) = 1;
                }
                if (LHFLAG < 1) {
                    NLOCORB = NLOCORB + 1;
                    LOCIDX(NBOADD(MGRP) + IVBO) = NLOCORB;
                    LOCORB(NLOCORB) = NBOADD(MGRP) + IVBO;
                }
            }
            GDW(MGRP) = WD;
        }
        if (LHFLAG >= 1) GDW(MGRP) = WD;
        if (WD > EPS) LDPEN = 1;
        if (WD < -EPS) ABORT0(lit("DPENALTY2B"));
    }
    }
    if (NLOCORB * NBASIS * NBASIS > MAXWRK) ABORT0(lit("DPENALTY2D"));
    if (LDPEN == 0) return;
    for (M = 1; M <= NLOCORB; ++M) {
        KK = LOCORB(M);
        KXX = (KK - 1) * NATOM;
        for (J = 1; J <= NBASIS; ++J) {
            LMASK(J) = 0;
            if (LAMASK(KXX + NAOATM(J)) == 0) LMASK(J) = 1;
        }
        JL = 0;
        for (J = 1; J <= NBASIS; ++J) {
            for (L = 1; L <= J; ++L) {
                JL = JL + 1;
                SXBAR(JL) = S(JL) * double(LMASK(J) * LMASK(L));
                if (NAOATM(J) != NAOATM(L)) SXBAR(JL) = 0.0e0;
            }
        }
        { const i64 hi387_ = NBASIS;
          for (IA = 1; IA <= hi387_; ++IA) {
            { const i64 hi388_ = NBASIS;
              for (IB = 1; IB <= hi388_; ++IB) {
                SPROD(NBASIS, &VBOL(1, IA), SXBAR.ptr(), &VBOL(1, IB), ALSB);
                SPROD(NBASIS, &VBOL(1, IA), SXBAR.ptr(), &VBON(1, IB), ANSB);
                MMMM = (M - 1) * NBASIS * NBASIS;
                IAB = MMMM + (IA - 1) * NBASIS + IB;
                SPRODLL(IAB) = ALSB;
                SPRODLN(IAB) = ANSB;
            }
            }
        }
        }
    }
    for (I_ = 1; I_ <= NHDIM; ++I_) {
        IA = IRDEX(1, I_);
        JB = IRDEX(2, I_);
        MG = IRDEX(3, I_);
        IAG = IGROUP(IA);
        JBG = IGROUP(JB);
        IAL = IA - LBOADD(IAG);
        JBL = JB - LBOADD(JBG);
        DEVT(I_) = 0.0e0;
        HESST = 0.0e0;
        II = I_ - NHDADD(MG);
        I2 = NHESADD(MG) + II * (II + 1) / 2;
        for (K = 1; K <= MLORBIT(IAG); ++K) {
            FACTOR = BASLOC(NB2ADD(IAG) - 1 + (K - 1) * MNORBIT(IAG) + IAL);
            FACTOR2 = FACTOR * FACTOR;
            KK = NBOADD(IAG) + K;
            if (LOCATM(KK) != 0 && GDW(IAG) > EPS) {
                MMMM = (LOCIDX(KK) - 1) * NBASIS * NBASIS;
                JBKK = MMMM + (JB - 1) * NBASIS + KK;
                IAKK = MMMM + (IA - 1) * NBASIS + KK;
                JBB = MMMM + (JB - 1) * NBASIS + JB;
                APSA = SPRODLN(JBKK);
                APPSA = SPRODLN(IAKK);
                APSAP = SPRODLL(JBB);
                DEVT(I_) = DEVT(I_) + 2.0e0 * FACTOR * APSA * GDW(IAG);
                HESST = HESST + (2.0e0 * FACTOR2 * APSAP - 2.0e0 * FACTOR * APPSA) * GDW(IAG);
            }
        }
        for (K = 1; K <= MLORBIT(JBG); ++K) {
            FACTOR = BASLOC(NB2ADD(JBG) - 1 + (K - 1) * MNORBIT(JBG) + JBL);
            FACTOR2 = FACTOR * FACTOR;
            KK = NBOADD(JBG) + K;
            if (LOCATM(KK) != 0 && GDW(JBG) > EPS) {
                MMMM = (LOCIDX(KK) - 1) * NBASIS * NBASIS;
                JBKK = MMMM + (JB - 1) * NBASIS + KK;
                IAKK = MMMM + (IA - 1) * NBASIS + KK;
                IAA = MMMM + (IA - 1) * NBASIS + IA;
                BPSB = SPRODLN(IAKK);
                BPPSB = SPRODLN(JBKK);
                BPSBP = SPRODLL(IAA);
                DEVT(I_) = DEVT(I_) - 2.0e0 * FACTOR * BPSB * GDW(JBG);
                HESST = HESST + (2.0e0 * FACTOR2 * BPSBP - 2.0e0 * FACTOR * BPPSB) * GDW(JBG);
            }
        }
        HESS(I2) = HESS(I2) + HESST + SFACTOR * (GDW(JBG) + GDW(IAG));
        for (I1 = 1; I1 <= I_ - 1; ++I1) {
            IA1 = IRDEX(1, I1);
            JB1 = IRDEX(2, I1);
            MG1 = IRDEX(3, I1);
            IAG1 = IGROUP(IA1);
            JBG1 = IGROUP(JB1);
            if (IAG != IAG1 || JBG != JBG1) goto L102;
            IAL1 = IA1 - LBOADD(IAG1);
            JBL1 = JB1 - LBOADD(JBG1);
            HESST = 0.0e0;
            II1 = I1 - NHDADD(MG1);
            I21 = NHESADD(MG1) + II * (II - 1) / 2 + II1;
            for (K1 = 1; K1 <= MLORBIT(IAG1); ++K1) {
                FACTOR2 = BASLOC(NB2ADD(IAG1) - 1 + (K1 - 1) * MNORBIT(IAG1) + IAL1) * BASLOC(NB2ADD(IAG1) - 1 + (K1 - 1) * MNORBIT(IAG1) + IAL);
                KK1 = NBOADD(IAG1) + K1;
                if (LOCATM(KK1) != 0 && GDW(IAG1) > EPS) {
                    JBB1 = (LOCIDX(KK1) - 1) * NBASIS * NBASIS + (JB - 1) * NBASIS + JB1;
                    APSAP = SPRODLL(JBB1);
                    HESST = HESST + 2.0e0 * FACTOR2 * APSAP * GDW(IAG1);
                }
            }
            for (K1 = 1; K1 <= MLORBIT(JBG1); ++K1) {
                FACTOR2 = BASLOC(NB2ADD(JBG1) - 1 + (K1 - 1) * MNORBIT(JBG1) + JBL1) * BASLOC(NB2ADD(JBG1) - 1 + (K1 - 1) * MNORBIT(JBG1) + JBL);
                KK1 = NBOADD(JBG1) + K1;
                if (LOCATM(KK1) != 0 && GDW(JBG1) > EPS) {
                    IAA1 = (LOCIDX(KK1) - 1) * NBASIS * NBASIS + (IA - 1) * NBASIS + IA1;
                    BPSBP = SPRODLL(IAA1);
                    HESST = HESST + 2.0e0 * FACTOR2 * BPSBP * GDW(JBG1);
                }
            }
            HESS(I21) = HESS(I21) + HESST;
            L102:;
        }
    }
    for (I_ = 1; I_ <= NHDIM; ++I_) {
        DEV(I_) = DEV(I_) + DEVT(I_);
    }
    return;
    L101:;
    {
        Out iow_(IOUTVB, nullptr, nullptr);
        iow_ << lit("WRONG DATA 2");
    }
}
