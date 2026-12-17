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

// Initialisation and index helpers
// Translated from vb2000ints.f by tools/f2cpp (direct translation, Fortran names and
// semantics preserved).  Routines: CINIT, DENFAN, DENFAC, INDXA, INDXB, STRUCT, PRTBUF, VECOUT
#include "vb2000_decl.hpp"

void CINIT() {
    constexpr i64 MAXCEN = 200;
    constexpr i64 MAXN3 = 600;
    constexpr i64 MAXEXP = 4400;
    constexpr i64 MAXBFN = 1350;
    constexpr i64 MAXSHL = 500;
    constexpr i64 MAXBF1 = MAXBFN + 1;
    constexpr i64 MAXEX4 = MAXEXP * 4;
    constexpr i64 MAXSH7 = MAXSHL * 7 + 2;
    constexpr i64 MAXN2 = MAXCEN * 2;
    constexpr i64 MAXN31 = MAXN3 + 1;
    constexpr i64 MAXC37 = MAXCEN + 37;
    constexpr i64 MAXINA = (MAXCEN * 29) / 2 + 8;
    constexpr i64 MAXINB = 5 * MAXCEN + MAXBFN + MAXBFN / 2;
    constexpr i64 MAXSYM = 251 + MAXSHL * 12;
    constexpr i64 MAXOPT = 7 * MAXN3 + 12;
    constexpr i64 MAXSML = MAXCEN * MAXCEN + 40;
    constexpr i64 MAXNX = (MAXBFN * (MAXBFN + 1)) / 2;
    constexpr i64 MXBIGG = 3 * MAXNX + 1040;
    constexpr i64 JKBIGG = MXBIGG - 4096;
    constexpr i64 MXBIGK = MAXNX;
    constexpr i64 MAXBIG = 2 * MAXN3 * MAXN3 + 3 * MAXN3;
    FArr<double, 1> QBIG1(reinterpret_cast<double*>(cb_BIG + 0), MAXBIG);
    FArr<double, 1> QGX(reinterpret_cast<double*>(cb_BIGG + 0), 2048);
    FArr<double, 1> QGY(reinterpret_cast<double*>(cb_BIGG + 16384), 2048);
    FArr<double, 1> QGZ(reinterpret_cast<double*>(cb_BIGG + 32768), JKBIGG);
    FArr<double, 1> QK(cb_BIGK.QK, MXBIGK);
    FArr<double, 1> QSMALL(reinterpret_cast<double*>(cb_SMALL + 0), MAXSML);
    i64& IMAX = *reinterpret_cast<i64*>(cb_MAXLEN + 0);
    FArr<double, 1> QRTDAT(reinterpret_cast<double*>(cb_RTDATA + 0), 84);
    FArr<i64, 1> IRTDAT(reinterpret_cast<i64*>(cb_RTDATA + 672), 29);
    FArr<double, 1> QRTWT(reinterpret_cast<double*>(cb_RTWT + 0), 86);
    FArr<double, 1> QATMWT(reinterpret_cast<double*>(cb_ATMWT + 0), MAXC37);
    FArr<double, 1> QHERM(reinterpret_cast<double*>(cb_HERMIT + 0), 28);
    FArr<double, 1> QWERM(reinterpret_cast<double*>(cb_WERMIT + 0), 28);
    FArr<i64, 1> IWORK(reinterpret_cast<i64*>(cb_WORK + 0), 83);
    CArr<1> IWORKB((cb_WORKB + 0), 4, 20);
    FArr<double, 1> QOPTNS(reinterpret_cast<double*>(cb_OPTNS + 0), 51);
    CArr<1> QOPTNB((cb_OPTNSB + 0), 8, 14);
    FArr<double, 1> QTIMEX(reinterpret_cast<double*>(cb_TIMEX + 0), 6);
    FArr<double, 1> QSCF(reinterpret_cast<double*>(cb_SCFBLK + 0), 23);
    FArr<double, 1> QINFOA(reinterpret_cast<double*>(cb_INFOA + 0), MAXINA);
    CArr<1> QINFOB((cb_INFOB + 0), 8, MAXINB);
    FArr<double, 1> QTEMP2(cb_TEMP2.QTEMP2, 25);
    FArr<i64, 1> ISECT(reinterpret_cast<i64*>(cb_SECTOR + 0), 77);
    FArr<double, 1> QBLKIN(reinterpret_cast<double*>(cb_BLKIN + 0), 511);
    FArr<i64, 1> ISTRM(reinterpret_cast<i64*>(cb_STREAM + 0), 2);
    FArr<i64, 1> IMAP(reinterpret_cast<i64*>(cb_MAPPER + 0), MAXBF1);
    FArr<double, 1> QNSHEL(reinterpret_cast<double*>(cb_NSHEL + 0), MAXEX4);
    FArr<i64, 1> INSHEL(reinterpret_cast<i64*>(cb_NSHEL + 140800), MAXSH7);
    FArr<i64, 1> IINCRS(reinterpret_cast<i64*>(cb_INCRS + 0), 24);
    FArr<i64, 1> ISHLNS(reinterpret_cast<i64*>(cb_SHLNOS + 0), 22);
    FArr<double, 1> QSHLIN(reinterpret_cast<double*>(cb_SHLINF + 0), 334);
    FArr<i64, 1> ISHLIN(reinterpret_cast<i64*>(cb_SHLINF + 2672), 4);
    FArr<double, 1> RSHLIN(reinterpret_cast<double*>(cb_SHLINF + 2704), 401);
    FArr<double, 1> QMISC(reinterpret_cast<double*>(cb_MISC + 0), 5);
    FArr<i64, 1> IMISC(reinterpret_cast<i64*>(cb_MISC + 40), 14);
    FArr<double, 1> QSETIN(reinterpret_cast<double*>(cb_SETINT + 0), 16);
    FArr<i64, 1> ISETIN(reinterpret_cast<i64*>(cb_SETINT + 128), 34);
    FArr<double, 1> QINTPR(reinterpret_cast<double*>(cb_INTPR + 0), 6);
    FArr<i64, 1> IINTPR(reinterpret_cast<i64*>(cb_INTPR + 48), 16);
    FArr<i64, 1> IGESBL(reinterpret_cast<i64*>(cb_GESBLK + 0), 53);
    FArr<double, 1> QSYMTR(reinterpret_cast<double*>(cb_SYMTRY + 0), MAXSYM);
    FStr QSYMB((cb_SYMTRB + 0), 8);
    FArr<i64, 1> IDISC(reinterpret_cast<i64*>(cb_DISC + 0), 37);
    CArr<1> IDISCB((cb_DISCB + 0), 4, 256);
    FArr<double, 1> QGRAD(reinterpret_cast<double*>(cb_GRAD + 0), MAXN3);
    FArr<i64, 1> ILIM(cb_ALIM.ILIM, MAXN2);
    FArr<double, 1> QDGRAD(cb_TGRAD.QDGRAD, 9);
    FArr<i64, 1> IUSE(cb_USEFUL.IUSE, 5);
    FArr<double, 1> QFUNCT(cb_FUNCT.QFUNCT, MAXN31);
    FArr<double, 1> QOPTMZ(cb_OPTMIZ.QOPTMZ, MAXOPT);
    FArr<double, 1> QBUFIN(reinterpret_cast<double*>(cb_BUFIN + 0), 511);
    CArr<1> QCUFIN((cb_CUFIN + 0), 8, 127);
    FArr<i64, 1> IPROPS(reinterpret_cast<i64*>(cb_PRPSEC + 0), 10);
    FArr<double, 1> QPROPS(reinterpret_cast<double*>(cb_PRPSEC + 80), 3);
    FArr<double, 1> QDIP(cb_INTDIP.QDIP, 21);
    FArr<double, 1> QVIB4(cb_VIB104.QVIB4, 5);
    static char IBLANK_s[4];
    FStr IBLANK(IBLANK_s, 4);
    static char BLANK_s[8];
    FStr BLANK(BLANK_s, 8);
    i64 I_{};
    static const char FMT_1919[] = "(1H ,'Wrong Parameterization for BIG for these values '  ,'of MAXBFN and MAXCEN')";
    static const char FMT_3939[] = "(1H ,'MAXBFN out of range')";
    static bool data_done_ = false;
    if (!data_done_) {
        data_done_ = true;
        BLANK.assign(lit("        "));
        IBLANK.assign(lit("    "));
    }
    goto L9999;
    if (MAXBFN > 425 * MAXCEN / 100) {
        {
            Out iow_(97, FMT_1919, nullptr);
        }
        f_stop();
    }
    if ((MAXBFN < 63) || (MAXBFN > 127)) {
        {
            Out iow_(97, FMT_3939, nullptr);
        }
        {
            Out iow_(6, FMT_3939, nullptr);
        }
        f_stop();
    }
    L9999:;
    for (I_ = 1; I_ <= MAXBIG; ++I_) {
        QBIG1(I_) = 0.0e0;
    }
    for (I_ = 1; I_ <= MAXSML; ++I_) {
        QSMALL(I_) = 0.0e0;
    }
    IMAX = 0;
    for (I_ = 1; I_ <= 29; ++I_) {
        IRTDAT(I_) = 0;
    }
    for (I_ = 1; I_ <= 84; ++I_) {
        QRTDAT(I_) = 0.0e0;
    }
    for (I_ = 1; I_ <= 86; ++I_) {
        QRTWT(I_) = 0.0e0;
    }
    for (I_ = 1; I_ <= MAXC37; ++I_) {
        QATMWT(I_) = 0.0e0;
    }
    for (I_ = 1; I_ <= 28; ++I_) {
        QHERM(I_) = 0.0e0;
        QWERM(I_) = 0.0e0;
    }
    for (I_ = 1; I_ <= 83; ++I_) {
        IWORK(I_) = 0;
    }
    for (I_ = 1; I_ <= 20; ++I_) {
        IWORKB(I_).assign(IBLANK);
    }
    for (I_ = 1; I_ <= 51; ++I_) {
        QOPTNS(I_) = 0.0e0;
    }
    for (I_ = 1; I_ <= 14; ++I_) {
        QOPTNB(I_).assign(BLANK);
    }
    for (I_ = 1; I_ <= 6; ++I_) {
        QTIMEX(I_) = 0.0e0;
    }
    for (I_ = 1; I_ <= 23; ++I_) {
        QSCF(I_) = 0.0e0;
    }
    for (I_ = 1; I_ <= MAXINA; ++I_) {
        QINFOA(I_) = 0.0e0;
    }
    for (I_ = 1; I_ <= MAXINB; ++I_) {
        QINFOB(I_).assign(BLANK);
    }
    for (I_ = 1; I_ <= 25; ++I_) {
        QTEMP2(I_) = 0.0e0;
    }
    for (I_ = 1; I_ <= 77; ++I_) {
        ISECT(I_) = 0;
    }
    for (I_ = 1; I_ <= 511; ++I_) {
        QBLKIN(I_) = 0.0e0;
    }
    for (I_ = 1; I_ <= 2; ++I_) {
        ISTRM(I_) = 0;
    }
    for (I_ = 1; I_ <= MAXBF1; ++I_) {
        IMAP(I_) = 0;
    }
    for (I_ = 1; I_ <= MAXEX4; ++I_) {
        QNSHEL(I_) = 0.0e0;
    }
    for (I_ = 1; I_ <= MAXSH7; ++I_) {
        INSHEL(I_) = 0;
    }
    for (I_ = 1; I_ <= 24; ++I_) {
        IINCRS(I_) = 0;
    }
    for (I_ = 1; I_ <= 22; ++I_) {
        ISHLNS(I_) = 0;
    }
    for (I_ = 1; I_ <= 334; ++I_) {
        QSHLIN(I_) = 0.0e0;
    }
    for (I_ = 1; I_ <= 4; ++I_) {
        ISHLIN(I_) = 0;
    }
    for (I_ = 1; I_ <= 401; ++I_) {
        RSHLIN(I_) = 0.0e0;
    }
    for (I_ = 1; I_ <= 5; ++I_) {
        QMISC(I_) = 0.0e0;
    }
    for (I_ = 1; I_ <= 14; ++I_) {
        IMISC(I_) = 0;
    }
    for (I_ = 1; I_ <= 16; ++I_) {
        QSETIN(I_) = 0.0e0;
    }
    for (I_ = 1; I_ <= 34; ++I_) {
        ISETIN(I_) = 0;
    }
    for (I_ = 1; I_ <= 6; ++I_) {
        QINTPR(I_) = 0.0e0;
    }
    for (I_ = 1; I_ <= 16; ++I_) {
        IINTPR(I_) = 0;
    }
    for (I_ = 1; I_ <= 53; ++I_) {
        IGESBL(I_) = 0;
    }
    for (I_ = 1; I_ <= MAXSYM; ++I_) {
        QSYMTR(I_) = 0.0e0;
    }
    QSYMB.assign(BLANK);
    for (I_ = 1; I_ <= 37; ++I_) {
        IDISC(I_) = 0;
    }
    for (I_ = 1; I_ <= 16; ++I_) {
        IDISCB(I_).assign(IBLANK);
    }
    for (I_ = 1; I_ <= MAXN3; ++I_) {
        QGRAD(I_) = 0.0e0;
    }
    for (I_ = 1; I_ <= MAXN2; ++I_) {
        ILIM(I_) = 0;
    }
    for (I_ = 1; I_ <= 9; ++I_) {
        QDGRAD(I_) = 0.0e0;
    }
    for (I_ = 1; I_ <= 5; ++I_) {
        IUSE(I_) = 0;
    }
    for (I_ = 1; I_ <= MAXN31; ++I_) {
        QFUNCT(I_) = 0.0e0;
    }
    for (I_ = 1; I_ <= MAXOPT; ++I_) {
        QOPTMZ(I_) = 0.0e0;
    }
    for (I_ = 1; I_ <= 2048; ++I_) {
        QGX(I_) = 0.0e0;
        QGY(I_) = 0.0e0;
    }
    for (I_ = 1; I_ <= JKBIGG; ++I_) {
        QGZ(I_) = 0.0e0;
    }
    for (I_ = 1; I_ <= MXBIGK; ++I_) {
        QK(I_) = 0.0e0;
    }
    for (I_ = 1; I_ <= 511; ++I_) {
        QBUFIN(I_) = 0.0e0;
    }
    for (I_ = 1; I_ <= 127; ++I_) {
        QCUFIN(I_).assign(BLANK);
    }
    for (I_ = 1; I_ <= 10; ++I_) {
        IPROPS(I_) = 0;
    }
    for (I_ = 1; I_ <= 3; ++I_) {
        QPROPS(I_) = 0.0e0;
    }
    for (I_ = 1; I_ <= 21; ++I_) {
        QDIP(I_) = 0.0e0;
    }
    for (I_ = 1; I_ <= 5; ++I_) {
        QVIB4(I_) = 0.0e0;
    }
    return;
}

void DENFAN(double* __restrict__ DIJ_p, double& __restrict__ CSI, double& __restrict__ CPI, double& __restrict__ CDI, double& __restrict__ CSJ, double& __restrict__ CPJ, double& __restrict__ CDJ, i64& __restrict__ MINI, i64& __restrict__ MAXI, i64& __restrict__ MINJ, i64& __restrict__ MAXJ, lgc& __restrict__ IANDJ, lgc& __restrict__ DOUBLE, lgc& __restrict__ NORM) {
    FArr<double, 1> DIJ(DIJ_p, Dim(1, 0));
    double SQRT3{};
    i64 MAX_{};
    i64 NN{};
    i64 I_{};
    double DUM1{};
    i64 J{};
    double DUM2{};
    SQRT3 = std::sqrt(3.0e0);
    MAX_ = MAXJ;
    NN = 0;
    for (I_ = MINI; I_ <= MAXI; ++I_) {
        switch (I_) {
            case 1: goto L10;
            case 2: goto L20;
            case 3: goto L60;
            case 4: goto L60;
            case 5: goto L30;
            case 6: goto L60;
            case 7: goto L60;
            case 8: goto L40;
            case 9: goto L60;
            case 10: goto L60;
            default: break;
        }
        L10:;
        DUM1 = CSI;
        goto L60;
        L20:;
        DUM1 = CPI;
        goto L60;
        L30:;
        DUM1 = CDI;
        goto L60;
        L40:;
        if (NORM) DUM1 = DUM1 * SQRT3;
        goto L60;
        L60:;
        if (IANDJ) MAX_ = I_;
        for (J = MINJ; J <= MAX_; ++J) {
            switch (J) {
                case 1: goto L70;
                case 2: goto L90;
                case 3: goto L130;
                case 4: goto L130;
                case 5: goto L100;
                case 6: goto L130;
                case 7: goto L130;
                case 8: goto L110;
                case 9: goto L130;
                case 10: goto L130;
                default: break;
            }
            L70:;
            DUM2 = DUM1 * CSJ;
            if (!DOUBLE) goto L130;
            if (I_ > 1) goto L80;
            DUM2 = DUM2 + DUM2;
            goto L130;
            L80:;
            DUM2 = DUM2 + CSI * CPJ;
            goto L130;
            L90:;
            DUM2 = DUM1 * CPJ;
            if (DOUBLE) DUM2 = DUM2 + DUM2;
            goto L130;
            L100:;
            DUM2 = DUM1 * CDJ;
            if (DOUBLE) DUM2 = DUM2 + DUM2;
            goto L130;
            L110:;
            if (NORM) DUM2 = DUM2 * SQRT3;
            goto L130;
            L130:;
            NN = NN + 1;
            DIJ(NN) = DUM2;
        }
    }
    return;
}

void DENFAC(double* __restrict__ DKL_p, double& __restrict__ CSK, double& __restrict__ CPK, double& __restrict__ CDK, double& __restrict__ CSL, double& __restrict__ CPL, double& __restrict__ CDL, i64& __restrict__ MINK, i64& __restrict__ MAXK, i64& __restrict__ MINL, i64& __restrict__ MAXL, lgc& __restrict__ KANDL, lgc& __restrict__ DOUBLE) {
    FArr<double, 1> DKL(DKL_p, Dim(1, 0));
    i64 N{};
    i64 MAX_{};
    i64 K{};
    double DUM1{};
    i64 L{};
    double DUM2{};
    N = 0;
    MAX_ = MAXL;
    for (K = MINK; K <= MAXK; ++K) {
        if (KANDL) MAX_ = K;
        switch (K) {
            case 1: goto L10;
            case 2: goto L20;
            case 3: goto L40;
            case 4: goto L40;
            case 5: goto L30;
            case 6: goto L40;
            case 7: goto L40;
            case 8: goto L40;
            case 9: goto L40;
            case 10: goto L40;
            default: break;
        }
        L10:;
        DUM1 = CSK;
        goto L40;
        L20:;
        DUM1 = CPK;
        goto L40;
        L30:;
        DUM1 = CDK;
        L40:;
        for (L = MINL; L <= MAX_; ++L) {
            switch (L) {
                case 1: goto L50;
                case 2: goto L70;
                case 3: goto L90;
                case 4: goto L90;
                case 5: goto L80;
                case 6: goto L90;
                case 7: goto L90;
                case 8: goto L90;
                case 9: goto L90;
                case 10: goto L90;
                default: break;
            }
            L50:;
            DUM2 = DUM1 * CSL;
            if (!DOUBLE) goto L90;
            if (K > 1) goto L60;
            DUM2 = DUM2 + DUM2;
            goto L90;
            L60:;
            DUM2 = DUM2 + CSK * CPL;
            goto L90;
            L70:;
            DUM2 = DUM1 * CPL;
            if (DOUBLE) DUM2 = DUM2 + DUM2;
            goto L90;
            L80:;
            DUM2 = DUM1 * CDL;
            if (DOUBLE) DUM2 = DUM2 + DUM2;
            L90:;
            N = N + 1;
            DKL(N) = DUM2;
        }
    }
    return;
}

void INDXA(i64* __restrict__ IJX_p, i64* __restrict__ IJY_p, i64* __restrict__ IJZ_p, i64& __restrict__ IJ, i64& __restrict__ MINI, i64& __restrict__ MAXI, i64& __restrict__ MINJ, i64& __restrict__ MAXJ, lgc& __restrict__ IANDJ, i64& __restrict__ INC1, i64& __restrict__ INC2, i64& __restrict__ INC3) {
    FArr<i64, 1> IJX(IJX_p, 36);
    FArr<i64, 1> IJY(IJY_p, 36);
    FArr<i64, 1> IJZ(IJZ_p, 36);
    static i64 IX_s[10];
    FArr<i64, 1> IX(IX_s, 10);
    static i64 IY_s[10];
    FArr<i64, 1> IY(IY_s, 10);
    static i64 IZ_s[10];
    FArr<i64, 1> IZ(IZ_s, 10);
    i64 JMAX{};
    i64 I_{};
    i64 NX{};
    i64 NY{};
    i64 NZ{};
    i64 J{};
    static bool data_done_ = false;
    if (!data_done_) {
        data_done_ = true;
        IX.at0(0) = 0;
        IX.at0(1) = 1;
        IX.at0(2) = 0;
        IX.at0(3) = 0;
        IX.at0(4) = 2;
        IX.at0(5) = 0;
        IX.at0(6) = 0;
        IX.at0(7) = 1;
        IX.at0(8) = 1;
        IX.at0(9) = 0;
        IY.at0(0) = 0;
        IY.at0(1) = 0;
        IY.at0(2) = 1;
        IY.at0(3) = 0;
        IY.at0(4) = 0;
        IY.at0(5) = 2;
        IY.at0(6) = 0;
        IY.at0(7) = 1;
        IY.at0(8) = 0;
        IY.at0(9) = 1;
        IZ.at0(0) = 0;
        IZ.at0(1) = 0;
        IZ.at0(2) = 0;
        IZ.at0(3) = 1;
        IZ.at0(4) = 0;
        IZ.at0(5) = 0;
        IZ.at0(6) = 2;
        IZ.at0(7) = 0;
        IZ.at0(8) = 1;
        IZ.at0(9) = 1;
    }
    if (MAXI > 10 || MAXJ > 10) {
        {
            Out iow_(6, nullptr, nullptr);
            iow_ << lit("MAXI,MAXJ =");
            iow_ << MAXI;
            iow_ << MAXJ;
        }
        ABORT0(lit("INDXA00001"));
    }
    IJ = 0;
    JMAX = MAXJ;
    for (I_ = MINI; I_ <= MAXI; ++I_) {
        NX = IX(I_) * INC1 + INC3;
        NY = IY(I_) * INC1 + INC3;
        NZ = IZ(I_) * INC1 + INC3;
        if (IANDJ) JMAX = I_;
        for (J = MINJ; J <= JMAX; ++J) {
            IJ = IJ + 1;
            IJX(IJ) = NX + IX(J) * INC2;
            IJY(IJ) = NY + IY(J) * INC2;
            IJZ(IJ) = NZ + IZ(J) * INC2;
        }
    }
    return;
}

void INDXB(i64* __restrict__ IJGT_p, i64& __restrict__ MINI, i64& __restrict__ MAXI, i64& __restrict__ MINJ, i64& __restrict__ MAXJ, lgc& __restrict__ IANDJ, i64& __restrict__ INC1, i64& __restrict__ INC2, i64& __restrict__ INC3) {
    FArr<i64, 1> IJGT(IJGT_p, Dim(1, 0));
    i64 IJ1{};
    i64 JMAX{};
    i64 I_{};
    i64 J{};
    IJ1 = 0;
    JMAX = MAXJ;
    for (I_ = MINI; I_ <= MAXI; ++I_) {
        if (IANDJ) JMAX = I_;
        for (J = MINJ; J <= JMAX; ++J) {
            IJ1 = IJ1 + 1;
            IJGT(IJ1) = INC1 * (I_ - MINI) + INC2 * (J - MINJ) + INC3;
        }
    }
    return;
}

void STRUCT(i64& __restrict__ N, double* __restrict__ C_p, double* __restrict__ AZ_p) {
    constexpr i64 MAXCEN = 200;
    constexpr i64 MAXN3 = 600;
    constexpr i64 MAXEXP = 4400;
    constexpr i64 MAXBFN = 1350;
    constexpr i64 MAXSHL = 500;
    FArr<double, 2> BL(reinterpret_cast<double*>(cb_SMALL + 0), MAXCEN, MAXCEN);
    FArr<double, 1> V(reinterpret_cast<double*>(cb_SMALL + 320000), 8);
    FArr<i64, 2> M(reinterpret_cast<i64*>(cb_SMALL + 320064), 4, 8);
    CArr<1> TITLE((cb_OPTNSB + 0), 8, 10);
    FStr SCFTYP((cb_OPTNSB + 80), 8);
    FStr RUNTYP((cb_OPTNSB + 88), 8);
    FStr GUESS((cb_OPTNSB + 96), 8);
    FStr CONF((cb_OPTNSB + 104), 8);
    double& TIMLIM = *reinterpret_cast<double*>(cb_OPTNS + 0);
    double& VIBSIZ = *reinterpret_cast<double*>(cb_OPTNS + 8);
    i64& NOPT = *reinterpret_cast<i64*>(cb_OPTNS + 16);
    i64& NVIB = *reinterpret_cast<i64*>(cb_OPTNS + 24);
    i64& IREST2 = *reinterpret_cast<i64*>(cb_OPTNS + 32);
    i64& IREST3 = *reinterpret_cast<i64*>(cb_OPTNS + 40);
    lgc& LADAPT = *reinterpret_cast<lgc*>(cb_OPTNS + 48);
    lgc& LSKIP = *reinterpret_cast<lgc*>(cb_OPTNS + 56);
    i64& NPRINT = *reinterpret_cast<i64*>(cb_OPTNS + 64);
    i64& ITOL = *reinterpret_cast<i64*>(cb_OPTNS + 72);
    i64& ICUT = *reinterpret_cast<i64*>(cb_OPTNS + 80);
    i64& NORMF = *reinterpret_cast<i64*>(cb_OPTNS + 88);
    i64& NORMP = *reinterpret_cast<i64*>(cb_OPTNS + 96);
    i64& IREST = *reinterpret_cast<i64*>(cb_OPTNS + 104);
    i64& NREC = *reinterpret_cast<i64*>(cb_OPTNS + 112);
    i64& INTLOC = *reinterpret_cast<i64*>(cb_OPTNS + 120);
    i64& IST = *reinterpret_cast<i64*>(cb_OPTNS + 128);
    i64& JST = *reinterpret_cast<i64*>(cb_OPTNS + 136);
    i64& KST = *reinterpret_cast<i64*>(cb_OPTNS + 144);
    i64& LST = *reinterpret_cast<i64*>(cb_OPTNS + 152);
    i64& IR = *reinterpret_cast<i64*>(cb_OPTNS + 160);
    i64& IW = *reinterpret_cast<i64*>(cb_OPTNS + 168);
    i64& IBLKD = *reinterpret_cast<i64*>(cb_OPTNS + 176);
    i64& IFILD = *reinterpret_cast<i64*>(cb_OPTNS + 184);
    i64& IBLKS = *reinterpret_cast<i64*>(cb_OPTNS + 192);
    i64& IFILS = *reinterpret_cast<i64*>(cb_OPTNS + 200);
    i64& IBLKM = *reinterpret_cast<i64*>(cb_OPTNS + 208);
    i64& IFILM = *reinterpret_cast<i64*>(cb_OPTNS + 216);
    i64& MBLKM = *reinterpret_cast<i64*>(cb_OPTNS + 224);
    FArr<i64, 1> NOTAPE(reinterpret_cast<i64*>(cb_OPTNS + 232), 3);
    FArr<i64, 1> IBLK(reinterpret_cast<i64*>(cb_OPTNS + 256), 3);
    FArr<i64, 1> LBLK(reinterpret_cast<i64*>(cb_OPTNS + 280), 3);
    i64& ILOW = *reinterpret_cast<i64*>(cb_OPTNS + 304);
    i64& NCOORB = *reinterpret_cast<i64*>(cb_OPTNS + 312);
    i64& NSA = *reinterpret_cast<i64*>(cb_OPTNS + 320);
    i64& MINVEC = *reinterpret_cast<i64*>(cb_OPTNS + 328);
    double& DIISE = *reinterpret_cast<double*>(cb_OPTNS + 336);
    double& DIISD = *reinterpret_cast<double*>(cb_OPTNS + 344);
    i64& MINULL = *reinterpret_cast<i64*>(cb_OPTNS + 352);
    i64& ICONV = *reinterpret_cast<i64*>(cb_OPTNS + 360);
    i64& NRUNS = *reinterpret_cast<i64*>(cb_OPTNS + 368);
    FArr<i64, 1> NMUL(reinterpret_cast<i64*>(cb_OPTNS + 376), 2);
    i64& IPOSM = *reinterpret_cast<i64*>(cb_OPTNS + 392);
    FArr<i64, 1> LDA(reinterpret_cast<i64*>(cb_OPTNS + 400), 24);
    FArr<i64, 1> ISEX(reinterpret_cast<i64*>(cb_OPTNS + 592), 24);
    i64& NUM3 = *reinterpret_cast<i64*>(cb_SECTOR + 0);
    i64& IBLK3 = *reinterpret_cast<i64*>(cb_SECTOR + 8);
    FArr<i64, 1> IODA(reinterpret_cast<i64*>(cb_SECTOR + 16), 24);
    FArr<i64, 1> ICLASS(reinterpret_cast<i64*>(cb_SECTOR + 208), 24);
    FArr<i64, 1> ILEN(reinterpret_cast<i64*>(cb_SECTOR + 400), 24);
    i64& MAXB = *reinterpret_cast<i64*>(cb_SECTOR + 592);
    i64& KBLKLA = *reinterpret_cast<i64*>(cb_SECTOR + 600);
    lgc& REVISE = *reinterpret_cast<lgc*>(cb_SECTOR + 608);
    FArr<double, 2> C(C_p, 3, MAXCEN);
    FArr<double, 1> AZ(AZ_p, MAXCEN);
    i64 P{};
    static double COV_s[36];
    FArr<double, 1> COV(COV_s, 36);
    static double PI{};
    static double ZERO{};
    static double ONE{};
    static double TWO{};
    i64 NM1{};
    i64 I_{};
    i64 IZ{};
    double COVI{};
    i64 IP1{};
    i64 J{};
    i64 JZ{};
    double COVJ{};
    i64 MAX_{};
    i64 JP1{};
    i64 K{};
    double COSINE{};
    double A{};
    double XIJ{};
    double YIJ{};
    double ZIJ{};
    double XIK{};
    double YIK{};
    double ZIK{};
    double DOT{};
    i64 L{};
    double XJL{};
    double YJL{};
    double ZJL{};
    double SINE{};
    static const char FMT_20[] = "(' BOND LENGTHS IN BOHR (ANGSTROM)')";
    static const char FMT_50[] = "('      NONE')";
    static const char FMT_60[] = "(' BOND ANGLES')";
    static const char FMT_110[] = "(' DIHEDRAL ANGLES')";
    static const char FMT_170[] = "(///)";
    static bool data_done_ = false;
    if (!data_done_) {
        data_done_ = true;
        PI = 3.14159265358979e0;
        COV.at0(0) = 0.57e0;
        COV.at0(1) = 2.50e0;
        COV.at0(2) = 2.53e0;
        COV.at0(3) = 2.00e0;
        COV.at0(4) = 1.53e0;
        COV.at0(5) = 1.46e0;
        COV.at0(6) = 1.42e0;
        COV.at0(7) = 1.38e0;
        COV.at0(8) = 1.34e0;
        COV.at0(9) = 3.00e0;
        COV.at0(10) = 2.91e0;
        COV.at0(11) = 2.69e0;
        COV.at0(12) = 2.46e0;
        COV.at0(13) = 2.23e0;
        COV.at0(14) = 2.08e0;
        COV.at0(15) = 1.93e0;
        COV.at0(16) = 1.87e0;
        COV.at0(17) = 3.50e0;
        COV.at0(18) = 4.00e0;
        COV.at0(19) = 4.00e0;
        COV.at0(20) = 4.00e0;
        COV.at0(21) = 4.00e0;
        COV.at0(22) = 4.00e0;
        COV.at0(23) = 4.00e0;
        COV.at0(24) = 4.00e0;
        COV.at0(25) = 4.00e0;
        COV.at0(26) = 4.00e0;
        COV.at0(27) = 4.00e0;
        COV.at0(28) = 4.00e0;
        COV.at0(29) = 4.00e0;
        COV.at0(30) = 4.00e0;
        COV.at0(31) = 4.00e0;
        COV.at0(32) = 4.00e0;
        COV.at0(33) = 4.00e0;
        COV.at0(34) = 4.00e0;
        COV.at0(35) = 4.00e0;
        ZERO = 0.0e0;
        ONE = 1.0e0;
        TWO = 2.0e0;
    }
    NM1 = N - 1;
    if (NM1 <= 0) return;
    for (I_ = 1; I_ <= NM1; ++I_) {
        IZ = i64(AZ(I_) + 0.1e0);
        COVI = TWO;
        if (IZ > 0 && IZ <= 36) COVI = COV(IZ);
        BL(I_, I_) = ZERO;
        IP1 = I_ + 1;
        for (J = IP1; J <= N; ++J) {
            BL(I_, J) = std::sqrt(f_pow((C(1, J) - C(1, I_)), 2) + f_pow((C(2, J) - C(2, I_)), 2) + f_pow((C(3, J) - C(3, I_)), 2));
            JZ = i64(AZ(J) + 0.1e0);
            COVJ = TWO;
            if (JZ > 0 && JZ <= 18) COVJ = COV(JZ);
            if (BL(I_, J) > (COVI + COVJ) * 1.1f) BL(I_, J) = -BL(I_, J);
            BL(J, I_) = BL(I_, J);
        }
    }
    BL(N, N) = ZERO;
    {
        Out iow_(IW, FMT_20, nullptr);
    }
    MAX_ = 5;
    P = 0;
    for (I_ = 1; I_ <= NM1; ++I_) {
        IP1 = I_ + 1;
        { const i64 hi428_ = N;
          for (J = IP1; J <= hi428_; ++J) {
            if (BL(I_, J) <= ZERO) goto L40;
            P = P + 1;
            if (P <= MAX_) goto L30;
            PRTBUF(MAX_, lv<i64>(2), M.ptr(), V.ptr());
            P = 1;
            L30:;
            M(1, P) = I_;
            M(2, P) = J;
            V(P) = BL(I_, J);
            L40:;
        }
        }
    }
    if (P > 0) PRTBUF(P, lv<i64>(2), M.ptr(), V.ptr());
    if (P == 0) {
        {
            Out iow_(IW, FMT_50, nullptr);
        }
    }
    {
        Out iow_(IW, FMT_60, nullptr);
    }
    MAX_ = 6;
    P = 0;
    for (J = 1; J <= NM1; ++J) {
        { const i64 hi429_ = N;
          for (I_ = 1; I_ <= hi429_; ++I_) {
            if (BL(I_, J) <= ZERO || J == I_) goto L90;
            JP1 = J + 1;
            { const i64 hi430_ = N;
              for (K = JP1; K <= hi430_; ++K) {
                if (BL(I_, K) <= ZERO || K == I_) goto L80;
                P = P + 1;
                if (P <= MAX_) goto L70;
                PRTBUF(MAX_, lv<i64>(3), M.ptr(), V.ptr());
                P = 1;
                L70:;
                M(1, P) = J;
                M(2, P) = I_;
                M(3, P) = K;
                COSINE = (f_pow(BL(I_, J), 2) + f_pow(BL(I_, K), 2) - f_pow(BL(J, K), 2)) / (TWO * BL(I_, J) * BL(I_, K));
                if (f_abs(COSINE) > ONE) COSINE = f_sign(ONE, COSINE);
                V(P) = (180.0e0 / PI) * std::acos(COSINE);
                L80:;
            }
            }
            L90:;
        }
        }
    }
    if (P > 0) PRTBUF(P, lv<i64>(3), M.ptr(), V.ptr());
    if (P == 0) {
        {
            Out iow_(IW, FMT_50, nullptr);
        }
    }
    {
        Out iow_(IW, FMT_110, nullptr);
    }
    MAX_ = 5;
    P = 0;
    for (I_ = 1; I_ <= NM1; ++I_) {
        IP1 = I_ + 1;
        { const i64 hi431_ = N;
          for (J = IP1; J <= hi431_; ++J) {
            if (BL(I_, J) <= ZERO) goto L150;
            A = BL(I_, J);
            XIJ = (C(1, J) - C(1, I_)) / A;
            YIJ = (C(2, J) - C(2, I_)) / A;
            ZIJ = (C(3, J) - C(3, I_)) / A;
            { const i64 hi432_ = N;
              for (K = 1; K <= hi432_; ++K) {
                if (BL(I_, K) <= ZERO || K == I_ || K == J) goto L140;
                XIK = C(1, K) - C(1, I_);
                YIK = C(2, K) - C(2, I_);
                ZIK = C(3, K) - C(3, I_);
                DOT = XIK * XIJ + YIK * YIJ + ZIK * ZIJ;
                XIK = XIK - DOT * XIJ;
                YIK = YIK - DOT * YIJ;
                ZIK = ZIK - DOT * ZIJ;
                A = std::sqrt(f_pow(XIK, 2) + f_pow(YIK, 2) + f_pow(ZIK, 2));
                if (A < 1.0e-4) goto L140;
                XIK = XIK / A;
                YIK = YIK / A;
                ZIK = ZIK / A;
                { const i64 hi433_ = N;
                  for (L = 1; L <= hi433_; ++L) {
                    if (BL(J, L) <= ZERO || L == I_ || L == K) goto L130;
                    XJL = C(1, L) - C(1, J);
                    YJL = C(2, L) - C(2, J);
                    ZJL = C(3, L) - C(3, J);
                    DOT = XJL * XIJ + YJL * YIJ + ZJL * ZIJ;
                    XJL = XJL - DOT * XIJ;
                    YJL = YJL - DOT * YIJ;
                    ZJL = ZJL - DOT * ZIJ;
                    A = std::sqrt(f_pow(XJL, 2) + f_pow(YJL, 2) + f_pow(ZJL, 2));
                    if (A < 1.0e-4) goto L140;
                    XJL = XJL / A;
                    YJL = YJL / A;
                    ZJL = ZJL / A;
                    P = P + 1;
                    if (P <= MAX_) goto L120;
                    PRTBUF(MAX_, lv<i64>(4), M.ptr(), V.ptr());
                    P = 1;
                    L120:;
                    M(1, P) = K;
                    M(2, P) = I_;
                    M(3, P) = J;
                    M(4, P) = L;
                    COSINE = XIK * XJL + YIK * YJL + ZIK * ZJL;
                    SINE = XIJ * (YJL * ZIK - ZJL * YIK) + YIJ * (ZJL * XIK - XJL * ZIK) + ZIJ * (XJL * YIK - YJL * XIK);
                    V(P) = (180.0e0 / PI) * std::atan2(SINE, COSINE);
                    L130:;
                }
                }
                L140:;
            }
            }
            L150:;
        }
        }
    }
    if (P > 0) PRTBUF(P, lv<i64>(4), M.ptr(), V.ptr());
    if (P == 0) {
        {
            Out iow_(IW, FMT_50, nullptr);
        }
    }
    {
        Out iow_(IW, FMT_170, nullptr);
    }
    return;
}

void PRTBUF(i64& __restrict__ N, i64& __restrict__ K, i64* __restrict__ M_p, double* __restrict__ V_p) {
    constexpr i64 MAXCEN = 200;
    constexpr i64 MAXN3 = 600;
    constexpr i64 MAXEXP = 4400;
    constexpr i64 MAXBFN = 1350;
    constexpr i64 MAXSHL = 500;
    double& TIMLIM = *reinterpret_cast<double*>(cb_OPTNS + 0);
    double& VIBSIZ = *reinterpret_cast<double*>(cb_OPTNS + 8);
    i64& NOPT = *reinterpret_cast<i64*>(cb_OPTNS + 16);
    i64& NVIB = *reinterpret_cast<i64*>(cb_OPTNS + 24);
    i64& IREST2 = *reinterpret_cast<i64*>(cb_OPTNS + 32);
    i64& IREST3 = *reinterpret_cast<i64*>(cb_OPTNS + 40);
    lgc& LADAPT = *reinterpret_cast<lgc*>(cb_OPTNS + 48);
    lgc& LSKIP = *reinterpret_cast<lgc*>(cb_OPTNS + 56);
    i64& NPRINT = *reinterpret_cast<i64*>(cb_OPTNS + 64);
    i64& ITOL = *reinterpret_cast<i64*>(cb_OPTNS + 72);
    i64& ICUT = *reinterpret_cast<i64*>(cb_OPTNS + 80);
    i64& NORMF = *reinterpret_cast<i64*>(cb_OPTNS + 88);
    i64& NORMP = *reinterpret_cast<i64*>(cb_OPTNS + 96);
    i64& IREST = *reinterpret_cast<i64*>(cb_OPTNS + 104);
    i64& NREC = *reinterpret_cast<i64*>(cb_OPTNS + 112);
    i64& INTLOC = *reinterpret_cast<i64*>(cb_OPTNS + 120);
    i64& IST = *reinterpret_cast<i64*>(cb_OPTNS + 128);
    i64& JST = *reinterpret_cast<i64*>(cb_OPTNS + 136);
    i64& KST = *reinterpret_cast<i64*>(cb_OPTNS + 144);
    i64& LST = *reinterpret_cast<i64*>(cb_OPTNS + 152);
    i64& IR = *reinterpret_cast<i64*>(cb_OPTNS + 160);
    i64& IW = *reinterpret_cast<i64*>(cb_OPTNS + 168);
    i64& IBLKD = *reinterpret_cast<i64*>(cb_OPTNS + 176);
    i64& IFILD = *reinterpret_cast<i64*>(cb_OPTNS + 184);
    i64& IBLKS = *reinterpret_cast<i64*>(cb_OPTNS + 192);
    i64& IFILS = *reinterpret_cast<i64*>(cb_OPTNS + 200);
    i64& IBLKM = *reinterpret_cast<i64*>(cb_OPTNS + 208);
    i64& IFILM = *reinterpret_cast<i64*>(cb_OPTNS + 216);
    i64& MBLKM = *reinterpret_cast<i64*>(cb_OPTNS + 224);
    FArr<i64, 1> NOTAPE(reinterpret_cast<i64*>(cb_OPTNS + 232), 3);
    FArr<i64, 1> IBLK(reinterpret_cast<i64*>(cb_OPTNS + 256), 3);
    FArr<i64, 1> LBLK(reinterpret_cast<i64*>(cb_OPTNS + 280), 3);
    i64& ILOW = *reinterpret_cast<i64*>(cb_OPTNS + 304);
    i64& NCOORB = *reinterpret_cast<i64*>(cb_OPTNS + 312);
    i64& NSA = *reinterpret_cast<i64*>(cb_OPTNS + 320);
    i64& MINVEC = *reinterpret_cast<i64*>(cb_OPTNS + 328);
    double& DIISE = *reinterpret_cast<double*>(cb_OPTNS + 336);
    double& DIISD = *reinterpret_cast<double*>(cb_OPTNS + 344);
    i64& MINULL = *reinterpret_cast<i64*>(cb_OPTNS + 352);
    i64& ICONV = *reinterpret_cast<i64*>(cb_OPTNS + 360);
    i64& NRUNS = *reinterpret_cast<i64*>(cb_OPTNS + 368);
    FArr<i64, 1> NMUL(reinterpret_cast<i64*>(cb_OPTNS + 376), 2);
    i64& IPOSM = *reinterpret_cast<i64*>(cb_OPTNS + 392);
    FArr<i64, 1> LDA(reinterpret_cast<i64*>(cb_OPTNS + 400), 24);
    FArr<i64, 1> ISEX(reinterpret_cast<i64*>(cb_OPTNS + 592), 24);
    i64& NUM3 = *reinterpret_cast<i64*>(cb_SECTOR + 0);
    i64& IBLK3 = *reinterpret_cast<i64*>(cb_SECTOR + 8);
    FArr<i64, 1> IODA(reinterpret_cast<i64*>(cb_SECTOR + 16), 24);
    FArr<i64, 1> ICLASS(reinterpret_cast<i64*>(cb_SECTOR + 208), 24);
    FArr<i64, 1> ILEN(reinterpret_cast<i64*>(cb_SECTOR + 400), 24);
    i64& MAXB = *reinterpret_cast<i64*>(cb_SECTOR + 592);
    i64& KBLKLA = *reinterpret_cast<i64*>(cb_SECTOR + 600);
    lgc& REVISE = *reinterpret_cast<lgc*>(cb_SECTOR + 608);
    FArr<i64, 2> M(M_p, 4, 8);
    FArr<double, 1> V(V_p, 8);
    static char BRA_s[1];
    FStr BRA(BRA_s, 1);
    static char KET_s[1];
    FStr KET(KET_s, 1);
    i64 I_{};
    i64 J{};
    static const char FMT_30[] = "(///5(I2, '-', I2, F9.5, 2X))";
    static const char FMT_50[] = "(5(5X, A1, F7.5, A1,2X))";
    static const char FMT_70[] = "(/1X,5(I2,2('-',I2),F12.6,2X),I2,2('-',I2),F12.6)";
    static const char FMT_90[] = "(///1X, 5(I2, 3('-', I2), F12.6, 2X))";
    static bool data_done_ = false;
    if (!data_done_) {
        data_done_ = true;
        BRA.assign(lit("("));
        KET.assign(lit(")"));
    }
    for (I_ = 1; I_ <= N; ++I_) {
        for (J = 2; J <= K; ++J) {
            if (M(J, I_) < 10) M(J, I_) = -M(J, I_);
        }
    }
    switch (K) {
        case 1: goto L20;
        case 2: goto L20;
        case 3: goto L60;
        case 4: goto L80;
        default: break;
    }
    L20:;
    {
        Out iow_(IW, FMT_30, nullptr);
        { i64 hi434_ = N;
        for (I_ = 1; I_ <= hi434_; ++I_) {
            iow_ << M(1, I_);
            iow_ << M(2, I_);
            iow_ << V(I_);
        }
        }
    }
    for (I_ = 1; I_ <= N; ++I_) {
        V(I_) = V(I_) * 0.52917724924e0;
    }
    {
        Out iow_(IW, FMT_50, nullptr);
        { i64 hi435_ = N;
        for (I_ = 1; I_ <= hi435_; ++I_) {
            iow_ << BRA;
            iow_ << V(I_);
            iow_ << KET;
        }
        }
    }
    return;
    L60:;
    {
        Out iow_(IW, FMT_70, nullptr);
        { i64 hi436_ = N;
        for (I_ = 1; I_ <= hi436_; ++I_) {
            iow_ << M(1, I_);
            iow_ << M(2, I_);
            iow_ << M(3, I_);
            iow_ << V(I_);
        }
        }
    }
    return;
    L80:;
    {
        Out iow_(IW, FMT_90, nullptr);
        { i64 hi437_ = N;
        for (I_ = 1; I_ <= hi437_; ++I_) {
            iow_ << M(1, I_);
            iow_ << M(2, I_);
            iow_ << M(3, I_);
            iow_ << M(4, I_);
            iow_ << V(I_);
        }
        }
    }
    return;
}

void VECOUT(double* __restrict__ V_p, double* __restrict__ E_p, i64& __restrict__ N, i64& __restrict__ M, i64& __restrict__ NDIM, i64& __restrict__ IW, char* BFLAB_p) {
    FArr<double, 2> V(V_p, NDIM, M);
    FArr<double, 1> E(E_p, 2);
    CArr<1> BFLAB(BFLAB_p, 12, 2);
    i64 MAX_{};
    i64 MIN_{};
    i64 J{};
    i64 I_{};
    static const char FMT_9999[] = "(/)";
    static const char FMT_9998[] = "(15X,5(5X,I3,5X))";
    static const char FMT_9997[] = "(I5,2X,A8,7F13.8)";
    static const char FMT_9996[] = "(15X,5F13.8)";
    MAX_ = 0;
    L10:;
    MIN_ = MAX_ + 1;
    MAX_ = MAX_ + 5;
    if (MAX_ > M) MAX_ = M;
    {
        Out iow_(IW, FMT_9999, nullptr);
    }
    {
        Out iow_(IW, FMT_9996, nullptr);
        { i64 hi438_ = MAX_;
        for (J = MIN_; J <= hi438_; ++J) {
            iow_ << E(J);
        }
        }
    }
    {
        Out iow_(IW, FMT_9999, nullptr);
    }
    {
        Out iow_(IW, FMT_9998, nullptr);
        { i64 hi439_ = MAX_;
        for (J = MIN_; J <= hi439_; ++J) {
            iow_ << J;
        }
        }
    }
    {
        Out iow_(IW, FMT_9999, nullptr);
    }
    for (I_ = 1; I_ <= N; ++I_) {
        {
            Out iow_(IW, FMT_9997, nullptr);
            iow_ << I_;
            iow_ << BFLAB(I_);
            { i64 hi440_ = MAX_;
            for (J = MIN_; J <= hi440_; ++J) {
                iow_ << V(I_, J);
            }
            }
        }
    }
    if (MAX_ < M) goto L10;
    return;
}
