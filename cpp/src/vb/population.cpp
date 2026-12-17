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

// Populations, density cubes, input check
// Translated from vb2000.f by tools/f2cpp (direct translation, Fortran names and
// semantics preserved).  Routines: VBPOPL, DENSCUBE, PUNCHS, READVEC, CHKINPUT, GETCOM, STOPNAN
#include "vb2000_decl.hpp"

#include <algorithm>
#include <vector>

void VBPOPL(i64& __restrict__ NSUB, i64* __restrict__ MORBIT_p, double* __restrict__ RWRK_p, i64& __restrict__ ICHAPRT, i64& __restrict__ MSIZE) {
    constexpr i64 MAXCEN = 200;
    constexpr i64 MAXBFN = 1350;
    i64& IDENS = cb_DCUBE.IDENS;
    lgc& LDENS = cb_DCUBE.LDENS;
    lgc& LTOT = cb_DCUBE.LTOT;
    lgc& LGRP = cb_DCUBE.LGRP;
    lgc& LSD = cb_DCUBE.LSD;
    lgc& LGMS = cb_DCUBE.LGMS;
    lgc& LPRT = cb_DCUBE.LPRT;
    FStr DENFILE(cb_DCUBE2.DENFILE, 64);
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
    FArr<i64, 1> MORBIT(MORBIT_p, Dim(1, 0));
    FArr<double, 1> RWRK(RWRK_p, Dim(1, 0));
    double CHATOM_s[1000];
    FArr<double, 1> CHATOM(CHATOM_s, 1000);
    static i64 NBAS2A_s[10000];
    FArr<i64, 1> NBAS2A(NBAS2A_s, 10000);
    double CEATOM_s[1000];
    FArr<double, 1> CEATOM(CEATOM_s, 1000);
    i64 NBA2{};
    i64 LDMA{};
    i64 MMS{};
    i64 MMH{};
    i64 LWK1{};
    i64 LWK2{};
    i64 LLAST{};
    double CTLVAL{};
    i64 I1{};
    i64 IOENGI{};
    i64 IOK{};
    i64 J1{};
    i64 I_{};
    i64 IC{};
    i64 J{};
    i64 NOBADD1{};
    i64 K{};
    i64 II{};
    i64 JJ{};
    double FACTOR{};
    i64 IFLAG{};
    static const char FMT_1000[] = "(/1X,\"MULLIKEN CHARGES ON ATOMS\",/1X,          \"-------------------------\")";
    static const char FMT_1100[] = "(1X,\" ATOM             CHARGE \",/)";
    static const char FMT_1200[] = "(1X,I4,8X,F12.5)";
    static const char FMT_1300[] = "(1X,\"-------------------------\",/)";
    static const char FMT_1010[] = "(/1X,\"ELECTRON CHARGES ON ATOMS\",/1X,            \"OF ELECTRON GROUP\",I4,/1X,          \"-------------------------\")";
    static const char FMT_1110[] = "(1X,\"ATOM       ELECTRON CHARGE\",/)";
    NBA2 = NBASIS * (NBASIS + 1) / 2;
    LDMA = LGDMP;
    MMS = LDMA + NBA2;
    MMH = MMS + NBA2;
    LWK1 = MMS;
    LWK2 = LWK1 + NBA2 * 2;
    LLAST = LWK2;
    if (LLAST > MSIZE) ABORT0(lit("POPANA0201"));
    std::vector<double> density_storage(static_cast<size_t>(NBA2));
    FArr<double, 1> density(density_storage.data(), NBA2);
    i64 work_size = 2 * NBA2;
    for (K = 1; K <= NSUB; ++K) work_size = std::max(work_size, MORBIT(K) * NBASIS);
    if (work_size > MSIZE - MMS + 1) ABORT0(lit("POPANA0201"));
    std::vector<double> work_storage(static_cast<size_t>(work_size));
    FArr<double, 1> work(work_storage.data(), work_size);
    if (LSD) {
        GETCTLVAL(lit("SPINDEN   "), CTLVAL, I1);
        GETIOUNIT(lit("IOENGI  "), IOENGI);
        f_rewind(IOENGI);
        LOCTOR(IOENGI, lit("$SPDEN").p, lv<i64>(6), IOK, lv<i64>(0));
        if (IOK == 1) I1 = 1;
        if (I1 != 1) {
            {
                Out iow_(IOUTVB, lit("(/,\" SPIN DENSITY CUBE NOT ALLOWED - SPDEN NOT PRESENT\")"), nullptr);
            }
            LSD = 0;
        }
    }
    if (LTOT || LGRP) {
        f_open(IDENS, OpenSpec().file(DENFILE).status(lit("UNKNOWN")).form(lit("UNFORMATTED")));
        if (LSD) {
            {
                UIn ior_(IDENS, -1, nullptr);
                { i64 hi389_ = NBA2;
                for (J1 = 1; J1 <= hi389_; ++J1) {
                    ior_ >> density(J1);
                }
                }
            }
        }
    }
    for (I_ = 1; I_ <= NBA2; ++I_) {
        density(I_) = 0.0e0;
    }
    IC = 0;
    for (I_ = 1; I_ <= NATOM; ++I_) {
        CHATOM(I_) = double(NATNUM(I_));
        for (J = 1; J <= NATBAS(I_); ++J) {
            IC = IC + 1;
            NBAS2A(IC) = I_;
        }
    }
    NOBADD1 = NAOBAS;
    if (LGRP) {
        {
            UOut iow_(IDENS, -1, nullptr);
            iow_ << NSUB;
        }
    }
    { const i64 hi390_ = NSUB;
      for (K = 1; K <= hi390_; ++K) {
        MATRAN2(MORBIT(K), NBASIS, &RWRK(NOBADD1), work.ptr(), &RWRK(ND1STA - 1 + N1DADD(K)), density.ptr(), lv<i64>(0));
        NOBADD1 = NOBADD1 + MORBIT(K) * NBASIS;
        READ1E(work.ptr(), &work(NBA2 + 1));
        for (I_ = 1; I_ <= NATOM; ++I_) {
            CEATOM(I_) = 0.0e0;
        }
        IC = 0;
        for (I_ = 1; I_ <= NBASIS; ++I_) {
            II = NBAS2A(I_);
            for (J = 1; J <= I_; ++J) {
                JJ = NBAS2A(J);
                FACTOR = 1.0e0;
                if (I_ == J) FACTOR = 0.5e0;
                IC = IC + 1;
                CHATOM(II) = CHATOM(II) - density(IC) * work(IC) * FACTOR;
                CHATOM(JJ) = CHATOM(JJ) - density(IC) * work(IC) * FACTOR;
                CEATOM(II) = CEATOM(II) - density(IC) * work(IC) * FACTOR;
                CEATOM(JJ) = CEATOM(JJ) - density(IC) * work(IC) * FACTOR;
            }
        }
        if (LGRP) {
            {
                UOut iow_(IDENS, -1, nullptr);
                { i64 hi391_ = NBA2;
                for (J1 = 1; J1 <= hi391_; ++J1) {
                    iow_ << density(J1);
                }
                }
            }
        }
        if (ICHAPRT == 1) {
            {
                Out iow_(IOUTVB, FMT_1010, nullptr);
                iow_ << K;
            }
            {
                Out iow_(IOUTVB, FMT_1110, nullptr);
            }
            for (I_ = 1; I_ <= NATOM; ++I_) {
                {
                    Out iow_(IOUTVB, FMT_1200, nullptr);
                    iow_ << I_;
                    iow_ << CEATOM(I_);
                }
            }
            {
                Out iow_(IOUTVB, nullptr, nullptr);
            }
            {
                Out iow_(IOUTVB, FMT_1300, nullptr);
            }
        }
        if (K == NSUB) {
            {
                Out iow_(IOUTVB, FMT_1000, nullptr);
            }
            {
                Out iow_(IOUTVB, FMT_1100, nullptr);
            }
            for (I_ = 1; I_ <= NATOM; ++I_) {
                {
                    Out iow_(IOUTVB, FMT_1200, nullptr);
                    iow_ << I_;
                    iow_ << CHATOM(I_);
                }
            }
            {
                Out iow_(IOUTVB, nullptr, nullptr);
            }
            {
                Out iow_(IOUTVB, FMT_1300, nullptr);
            }
        }
    }
    }
    for (I_ = 1; I_ <= NBA2; ++I_) {
        density(I_) = 0.0e0;
    }
    NOBADD1 = NAOBAS;
    IFLAG = 1;
    { const i64 hi392_ = NSUB;
      for (K = 1; K <= hi392_; ++K) {
        MATRAN2(MORBIT(K), NBASIS, &RWRK(NOBADD1), work.ptr(), &RWRK(ND1STA - 1 + N1DADD(K)), density.ptr(), IFLAG);
        NOBADD1 = NOBADD1 + MORBIT(K) * NBASIS;
    }
    }
    if (LTOT) {
        {
            UOut iow_(IDENS, -1, nullptr);
            { i64 hi393_ = NBA2;
            for (J1 = 1; J1 <= hi393_; ++J1) {
                iow_ << density(J1);
            }
            }
        }
    }
    if (LTOT || LGRP || LTOT || LGMS) f_close(IDENS, FStr());
    return;
}

void DENSCUBE(double* __restrict__ D_p, FStr TITLE, i64& __restrict__ NP, i64& __restrict__ KVB, lgc& __restrict__ LFIRST, i64& __restrict__ NOEL, i64& __restrict__ NO) {
    constexpr i64 MAXEXP = 4400;
    constexpr i64 MAXBFN = 1350;
    constexpr i64 MAXCEN = 200;
    constexpr i64 MAXSHL = 500;
    constexpr i64 MAXPRM = 15;
    FArr<double, 1> XE(cb_CUBEC.XE, MAXEXP);
    FArr<double, 1> C(cb_CUBEC.C, MAXEXP);
    FArr<i64, 1> IT(cb_CUBEC.IT, MAXEXP);
    FArr<i64, 1> JT(cb_CUBEC.JT, MAXEXP);
    FArr<i64, 1> KT(cb_CUBEC.KT, MAXEXP);
    FArr<i64, 1> MT(cb_CUBEC.MT, MAXBFN);
    FArr<i64, 1> MCT(cb_CUBEC.MCT, MAXBFN);
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    FArr<double, 2> XEXP(cb_SEEING.XEXP, MAXSHL, MAXPRM);
    FArr<double, 2> COEFF(cb_SEEING.COEFF, MAXSHL, MAXPRM);
    FArr<i64, 1> NF(cb_SEEING.NF, MAXSHL);
    FArr<i64, 1> KATOM(cb_SEEING.KATOM, MAXCEN);
    i64& IMOL = cb_SEEING.IMOL;
    i64& JMOL = cb_SEEING.JMOL;
    lgc& LOGMOL = cb_SEEING.LOGMOL;
    CArr<1> SYM(cb_SEEING.SYM, 1, MAXSHL);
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
    FArr<double, 1> ATMCHG(cb_ATMCH.ATMCHG, MAXCEN);
    FArr<double, 1> D(D_p, Dim(1, 0));
    i64 I_{};
    i64 J{};
    i64 N{};
    i64 K{};
    i64 I1{};
    i64 I2{};
    i64 I3{};
    i64 L{};
    i64 NVB{};
    static double TOANG{};
    static double ZERO{};
    double X{};
    double Y{};
    double Z{};
    double SUM{};
    double XNORM{};
    double C1_s[600];
    FArr<double, 2> C1(C1_s, 3, MAXCEN);
    double XMIN_s[3];
    FArr<double, 1> XMIN(XMIN_s, 3);
    double XMAX_s[3];
    FArr<double, 1> XMAX(XMAX_s, 3);
    double XX_s[3];
    FArr<double, 1> XX(XX_s, 3);
    double XORB_s[1000];
    FArr<double, 1> XORB(XORB_s, 1000);
    double CORB_s[1350];
    FArr<double, 1> CORB(CORB_s, MAXBFN);
    double SUM2{};
    static const char FMT_100[] = "(/,\" DENSITY CUBE FILE HEADERS\",/)";
    static const char FMT_101[] = "(I4,4F12.6)";
    static const char FMT_102[] = "(1X,A40)";
    static const char FMT_113[] = "(' Spin Density')";
    static const char FMT_114[] = "(' Density for single VB group')";
    static const char FMT_115[] = "(' Total Density')";
    static const char FMT_104[] = "(10I4)";
    static const char FMT_105[] = "(6E13.5)";
    static bool data_done_ = false;
    if (!data_done_) {
        data_done_ = true;
        TOANG = 0.52917724924e0;
        ZERO = 0.0e00;
    }
    K = 0;
    if (LFIRST) {
        {
            Out iow_(IOUTVB, FMT_100, nullptr);
        }
    }
    {
        Out iow_(JMOL, FMT_102, nullptr);
        iow_ << TITLE;
    }
    if (NO == 1) {
        {
            Out iow_(JMOL, FMT_113, nullptr);
        }
    }
    if (NO == 2) {
        {
            Out iow_(JMOL, FMT_114, nullptr);
        }
    }
    if (NO == 3) {
        {
            Out iow_(JMOL, FMT_115, nullptr);
        }
    }
    for (I_ = 1; I_ <= NATOM; ++I_) {
        for (J = 1; J <= 3; ++J) {
            C1(J, I_) = XYZ(J, I_) / TOANG;
        }
    }
    for (J = 1; J <= 3; ++J) {
        XMIN(J) = 1.0e8;
        XMAX(J) = -1.0e8;
        for (I_ = 1; I_ <= NATOM; ++I_) {
            if (C1(J, I_) < XMIN(J)) XMIN(J) = C1(J, I_);
            if (C1(J, I_) > XMAX(J)) XMAX(J) = C1(J, I_);
        }
        XMAX(J) = XMAX(J) + 6.0e0;
        XMIN(J) = XMIN(J) - 6.0e0;
        XX(J) = (XMAX(J) - XMIN(J)) / (NP - 1);
    }
    N = -NATOM;
    {
        Out iow_(JMOL, FMT_101, nullptr);
        iow_ << N;
        { i64 hi394_ = 3;
        for (K = 1; K <= hi394_; ++K) {
            iow_ << XMIN(K);
        }
        }
    }
    if (LFIRST) {
        {
            Out iow_(IOUTVB, FMT_101, nullptr);
            iow_ << N;
            { i64 hi395_ = 3;
            for (K = 1; K <= hi395_; ++K) {
                iow_ << XMIN(K);
            }
            }
        }
    }
    {
        Out iow_(JMOL, FMT_101, nullptr);
        iow_ << NP;
        iow_ << XX(1);
        iow_ << ZERO;
        iow_ << ZERO;
    }
    {
        Out iow_(JMOL, FMT_101, nullptr);
        iow_ << NP;
        iow_ << ZERO;
        iow_ << XX(2);
        iow_ << ZERO;
    }
    {
        Out iow_(JMOL, FMT_101, nullptr);
        iow_ << NP;
        iow_ << ZERO;
        iow_ << ZERO;
        iow_ << XX(3);
    }
    if (LFIRST) {
        {
            Out iow_(IOUTVB, FMT_101, nullptr);
            iow_ << NP;
            iow_ << XX(1);
            iow_ << ZERO;
            iow_ << ZERO;
        }
        {
            Out iow_(IOUTVB, FMT_101, nullptr);
            iow_ << NP;
            iow_ << ZERO;
            iow_ << XX(2);
            iow_ << ZERO;
        }
        {
            Out iow_(IOUTVB, FMT_101, nullptr);
            iow_ << NP;
            iow_ << ZERO;
            iow_ << ZERO;
            iow_ << XX(3);
        }
    }
    for (I_ = 1; I_ <= NATOM; ++I_) {
        {
            Out iow_(JMOL, FMT_101, nullptr);
            iow_ << NATNUM(I_);
            iow_ << ATMCHG(I_);
            { i64 hi396_ = 3;
            for (J = 1; J <= hi396_; ++J) {
                iow_ << C1(J, I_);
            }
            }
        }
        if (LFIRST) {
            {
                Out iow_(IOUTVB, FMT_101, nullptr);
                iow_ << NATNUM(I_);
                iow_ << ATMCHG(I_);
                { i64 hi397_ = 3;
                for (J = 1; J <= hi397_; ++J) {
                    iow_ << C1(J, I_);
                }
                }
            }
        }
    }
    NVB = 1;
    {
        Out iow_(JMOL, FMT_104, nullptr);
        iow_ << NVB;
        iow_ << KVB;
    }
    if (LFIRST) {
        {
            Out iow_(IOUTVB, FMT_104, nullptr);
            iow_ << NVB;
            iow_ << KVB;
        }
    }
    if (LFIRST) {
        {
            Out iow_(IOUTVB, nullptr, nullptr);
        }
    }
    if (NO == 1) {
        {
            Out iow_(IOUTVB, lit("(/,\" SPIN DENSITY CUBE\")"), nullptr);
        }
    }
    if (NO == 2) {
        {
            Out iow_(IOUTVB, lit("(/,\" DENSITY CUBE FOR GROUP\",I2)"), nullptr);
            iow_ << KVB;
        }
    }
    if (NO == 3) {
        {
            Out iow_(IOUTVB, lit("(/,\" TOTAL DENSITY CUBE\")"), nullptr);
        }
    }
    if (NO == 4) {
        {
            Out iow_(IOUTVB, lit("(/,            \" GAMESS DENSITY CUBE (USUALLY HF)\")"), nullptr);
        }
    }
    XNORM = 0.0e0;
    { const i64 hi398_ = NP;
      for (I1 = 1; I1 <= hi398_; ++I1) {
        X = XMIN(1) + (I1 - 1) * XX(1);
        { const i64 hi399_ = NP;
          for (I2 = 1; I2 <= hi399_; ++I2) {
            Y = XMIN(2) + (I2 - 1) * XX(2);
            { const i64 hi400_ = NP;
              for (I3 = 1; I3 <= hi400_; ++I3) {
                Z = XMIN(3) + (I3 - 1) * XX(3);
                { const i64 hi401_ = NBASIS;
                  for (I_ = 1; I_ <= hi401_; ++I_) {
                    SUM = 0.0e0;
                    J = MCT(I_);
                    K = J + MT(I_) - 1;
                    ORBPT(SUM, C1.ptr(), C.ptr(), XE.ptr(), X, Y, Z, JT.ptr(), IT.ptr(), J, K);
                    CORB(I_) = SUM;
                }
                }
                SUM = 0.0e0;
                SUM2 = 0.0e0;
                K = 0;
                for (I_ = 1; I_ <= NBASIS; ++I_) {
                    for (J = 1; J <= I_; ++J) {
                        SUM = SUM + CORB(I_) * D(K + J) * CORB(J);
                    }
                    SUM2 = SUM2 + CORB(I_) * D(K + I_) * CORB(I_);
                    K = K + I_;
                }
                SUM = 2.0e0 * SUM - SUM2;
                XORB(I3) = SUM;
                XNORM = XNORM + SUM;
            }
            }
            {
                Out iow_(JMOL, FMT_105, nullptr);
                { i64 hi402_ = NP;
                for (L = 1; L <= hi402_; ++L) {
                    iow_ << XORB(L);
                }
                }
            }
        }
        }
    }
    }
    XNORM = XNORM * (XX(1) * XX(2) * XX(3));
    {
        Out iow_(IOUTVB, lit("(/,\" NORMALIZATION FROM DENSITY IS:\",F10.5,\" FOR\",I4,\" ELECTRONS AND\",I4, \" POINTS\")"), nullptr);
        iow_ << XNORM;
        iow_ << NOEL;
        iow_ << NP;
    }
    if (f_abs(XNORM / NOEL - 1.0e0) > 2.0e-2) {
        {
            Out iow_(IOUTVB, lit("(\" NORMALIZATION SUGGESTS YOU NEED MORE CUBE POINTS,\",/  \" BUT VALUE WITH INNER CORE ELECTRONS CAN BE TOO LOW.\")"), nullptr);
        }
    }
    return;
}

void PUNCHS(double* __restrict__ RWRK_p, i64& __restrict__ LNAOBAS, i64& __restrict__ LLAOBAS, i64& __restrict__ NBASIS) {
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    FArr<double, 1> RWRK(RWRK_p, Dim(1, 0));
    i64 NBA2{};
    i64 JMOL{};
    i64 I_{};
    char INPFILE_s[64];
    FStr INPFILE(INPFILE_s, 64);
    INPFILE.fill();
    static const char FMT_101[] = "(5F12.6)";
    static const char FMT_102[] = "(/,' PUNCHING OVERLAP MATRIX FOR $PUNCHS')";
    READ1E(&RWRK(LNAOBAS), &RWRK(LLAOBAS));
    NBA2 = (NBASIS * NBASIS + NBASIS) / 2;
    JMOL = 97;
    INPFILE.assign(cat(sub(FSTR, 1, LENFIL), lit(".ovl")));
    f_open(JMOL, OpenSpec().file(INPFILE).status(lit("UNKNOWN")).access(lit("SEQUENTIAL")).form(lit("FORMATTED")));
    {
        Out iow_(IOUTVB, FMT_102, nullptr);
    }
    {
        Out iow_(JMOL, FMT_101, nullptr);
        { i64 hi403_ = NBA2;
        for (I_ = 1; I_ <= hi403_; ++I_) {
            iow_ << RWRK(LNAOBAS + I_ - 1);
        }
        }
    }
    f_close(JMOL, FStr());
    return;
}

void READVEC(i64& __restrict__ NBASIS, double* __restrict__ BASIS_p, i64& __restrict__ IOUNIT, i64& __restrict__ IOENGI, char* VBOLAB_p) {
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    FArr<double, 1> BASIS(BASIS_p, Dim(1, 0));
    CArr<1> VBOLAB(VBOLAB_p, 8, 1000);
    i64 I_{};
    i64 J{};
    i64 K{};
    i64 IOK{};
    i64 NORB{};
    double XX_s[1000];
    FArr<double, 1> XX(XX_s, 1000);
    static char VBRECORD_s[6];
    FStr VBRECORD(VBRECORD_s, 6);
    char RECORD_s[80];
    FStr RECORD(RECORD_s, 80);
    RECORD.fill();
    char FILEGUESS_s[64];
    FStr FILEGUESS(FILEGUESS_s, 64);
    FILEGUESS.fill();
    static const char FMT_2[] = "(A80)";
    static const char FMT_3[] = "(5X,5E15.8)";
    static bool data_done_ = false;
    if (!data_done_) {
        data_done_ = true;
        VBRECORD.assign(lit("VB2000"));
    }
    IOCtl io_;
    GETIOUNIT(lit("IOENGI  "), IOENGI);
    f_rewind(IOENGI);
    LOCTOR(IOENGI, lit("$READVEC").p, lv<i64>(8), IOK, lv<i64>(0));
    if (IOK == 0) return;
    io_ = IOCtl();
    {
        In ior_(IOENGI, nullptr, &io_);
        ior_ >> FILEGUESS;
    }
    if (io_.end) goto L5;
    if (io_.err) goto L5;
    io_ = IOCtl();
    {
        In ior_(IOENGI, nullptr, &io_);
        ior_ >> NORB;
    }
    if (io_.end) goto L6;
    if (io_.err) goto L6;
    {
        Out iow_(IOUTVB, lit("(\" IN READVEC READING \",A64,/,\" NORB =\",I4)"), nullptr);
        iow_ << FILEGUESS;
        iow_ << NORB;
    }
    f_open(IOUNIT, OpenSpec().file(FILEGUESS).status(lit("OLD")));
    f_rewind(IOUNIT);
    L1:;
    {
        In ior_(IOUNIT, FMT_2, nullptr);
        ior_ >> RECORD;
    }
    if ((fcmp(sub(RECORD, 1, 6), VBRECORD) != 0)) goto L1;
    {
        In ior_(IOUNIT, FMT_2, nullptr);
        ior_ >> RECORD;
    }
    K = 1;
    for (I_ = 1; I_ <= NORB; ++I_) {
        {
            In ior_(IOUNIT, FMT_3, nullptr);
            { i64 hi404_ = NBASIS;
            for (J = 1; J <= hi404_; ++J) {
                ior_ >> XX(J);
            }
            }
        }
        for (J = 1; J <= NBASIS; ++J) {
            BASIS(K) = XX(J);
            K = K + 1;
        }
    }
    for (K = 1; K <= NBASIS; ++K) {
        VBOLAB(K).assign(lit("       "));
    }
    {
        Out iow_(IOUTVB, lit("(\" INITIAL GUESS READ FROM VEC FILE: \",A64)"), nullptr);
        iow_ << FILEGUESS;
    }
    f_close(IOUNIT, FStr());
    return;
    L5:;
    {
        Out iow_(IOUTVB, lit("(\" ERROR IN READVEC FILE\",/)"), nullptr);
    }
    L6:;
    {
        Out iow_(IOUTVB, lit("(\" ERROR IN READVEC NORB\",/)"), nullptr);
    }
    ABRTVB();
    return;
}

void CHKINPUT(i64& __restrict__ IOENGI) {
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    i64 M1{};
    i64 M2{};
    i64 I_{};
    i64 J{};
    i64 N{};
    char RECORD_s[80];
    FStr RECORD(RECORD_s, 80);
    RECORD.fill();
    static char DOLLAR_s[1];
    FStr DOLLAR(DOLLAR_s, 1);
    char CH_s[1];
    FStr CH(CH_s, 1);
    CH.fill();
    static char SPACE_s[1];
    FStr SPACE(SPACE_s, 1);
    static char HASH_s[1];
    FStr HASH(HASH_s, 1);
    char COM1_s[950];
    CArr<1> COM1(COM1_s, 10, 95);
    char COM2_s[96];
    CArr<1> COM2(COM2_s, 8, 12);
    static char XEND_s[3];
    FStr XEND(XEND_s, 3);
    static const char FMT_3[] = "(' CHECKING COMMANDS: ',A20,' MAY BE INCORRECT')";
    static bool data_done_ = false;
    if (!data_done_) {
        data_done_ = true;
        DOLLAR.assign(lit("$"));
        HASH.assign(lit("#"));
        XEND.assign(lit("END"));
        SPACE.assign(lit(" "));
    }
    IOCtl io_;
    GETCOM(COM1.ptr(), COM2.ptr(), M1, M2);
    f_rewind(IOENGI);
    I_ = 0;
    L1:;
    io_ = IOCtl();
    {
        In ior_(IOENGI, lit("(A80)"), &io_);
        ior_ >> RECORD;
    }
    if (io_.end) goto L2;
    N = 0;
    L4:;
    N = N + 1;
    if (N == 81) goto L1;
    io_ = IOCtl();
    {
        In ior_(sub(RECORD, N, N), lit("(A5)"), &io_);
        ior_ >> CH;
    }
    if (io_.end) goto L1;
    if (io_.err) goto L1;
    if ((fcmp(CH, HASH) == 0)) goto L5;
    if ((fcmp(CH, DOLLAR) != 0)) goto L4;
    if ((fcmp(sub(RECORD, N + 1, N + 1), SPACE) == 0)) goto L4;
    if ((fcmp(sub(RECORD, N + 1, N + 3), XEND) == 0)) return;
    for (J = 1; J <= M1; ++J) {
        if ((fcmp(sub(RECORD, N + 1, N + 10), COM1(J)) == 0)) goto L5;
    }
    for (J = 1; J <= M2; ++J) {
        if ((fcmp(sub(RECORD, N + 3, N + 10), COM2(J)) == 0)) goto L5;
    }
    {
        Out iow_(IOUTVB, FMT_3, nullptr);
        iow_ << sub(RECORD, 1, 20);
    }
    L5:;
    I_ = I_ + 1;
    goto L1;
    L2:;
    f_rewind(IOENGI);
    return;
}

void GETCOM(char* COM1_p, char* COM2_p, i64& __restrict__ M1, i64& __restrict__ M2) {
    CArr<1> COM1(COM1_p, 10, 95);
    CArr<1> COM2(COM2_p, 8, 12);
    COM1(1).assign(lit("ECONV     "));
    COM1(2).assign(lit("MACROITER "));
    COM1(3).assign(lit("VECONLY   "));
    COM1(4).assign(lit("VECMOS    "));
    COM1(5).assign(lit("VECLMOS   "));
    COM1(6).assign(lit("VECINIT   "));
    COM1(7).assign(lit("GENCTL    "));
    COM1(8).assign(lit("GRPDIM    "));
    COM1(9).assign(lit("VBGA      "));
    COM1(10).assign(lit("VBGROUPASS"));
    COM1(11).assign(lit("LMOGRPMODI"));
    COM1(12).assign(lit("ROTATION  "));
    COM1(13).assign(lit("NOTROT    "));
    COM1(14).assign(lit("FULLHESS  "));
    COM1(15).assign(lit("DAMPROT   "));
    COM1(16).assign(lit("VBSCF     "));
    COM1(17).assign(lit("HESSCONST "));
    COM1(18).assign(lit("BRILLMASK "));
    COM1(19).assign(lit("CMAXCUT   "));
    COM1(20).assign(lit("NOLOCVBO  "));
    COM1(21).assign(lit("LMODISTORT"));
    COM1(22).assign(lit("WRITEGUESS"));
    COM1(23).assign(lit("READGUESS "));
    COM1(24).assign(lit("RESTARTFIL"));
    COM1(25).assign(lit("AOGROUP   "));
    COM1(26).assign(lit("REACTION  "));
    COM1(27).assign(lit("XYZREACTIO"));
    COM1(28).assign(lit("VBOLIBGEN "));
    COM1(29).assign(lit("CANONLP   "));
    COM1(30).assign(lit("PRINTHS   "));
    COM1(31).assign(lit("MOLPLT    "));
    COM1(32).assign(lit("PLTORB    "));
    COM1(33).assign(lit("CUBE      "));
    COM1(34).assign(lit("GRID      "));
    COM1(35).assign(lit("GENGRID   "));
    COM1(36).assign(lit("XYZFILE   "));
    COM1(37).assign(lit("MOLEKEL   "));
    COM1(38).assign(lit("MOLDEN    "));
    COM1(39).assign(lit("LSTVBOLIB "));
    COM1(40).assign(lit("DENSCUBE  "));
    COM1(41).assign(lit("PUNCHS    "));
    COM1(42).assign(lit("DPWEIGHT  "));
    COM1(43).assign(lit("WSTART    "));
    COM1(44).assign(lit("RESTARTMAP"));
    COM1(45).assign(lit("CANONPI   "));
    COM1(46).assign(lit("SPLITRATIO"));
    COM1(47).assign(lit("TRUDGECONS"));
    COM1(48).assign(lit("NEWLIB    "));
    COM1(49).assign(lit("CENTROID  "));
    COM1(50).assign(lit("LOCVBO    "));
    COM1(51).assign(lit("SPDEN     "));
    COM1(52).assign(lit("DIISSTART "));
    COM1(53).assign(lit("PRINTALL  "));
    COM1(54).assign(lit("HYBRID    "));
    COM1(55).assign(lit("FROZEN    "));
    COM1(56).assign(lit("CIONLY    "));
    COM1(57).assign(lit("NOBIAS    "));
    COM1(58).assign(lit("STRSYMM   "));
    COM1(59).assign(lit("NOVBPROP  "));
    COM1(60).assign(lit("SCVBSCF   "));
    COM1(61).assign(lit("MACROITERA"));
    COM1(62).assign(lit("LMOGRPMOD "));
    COM1(63).assign(lit("READMOS   "));
    COM1(64).assign(lit("HFCOREDAMP"));
    COM1(65).assign(lit("READVEC   "));
    COM1(66).assign(lit("PRINTNOS  "));
    COM1(67).assign(lit("DISCON    "));
    COM1(68).assign(lit("LDIAGVB   "));
    COM1(69).assign(lit("ERCTL     "));
    COM1(70).assign(lit("NOATMLWD  "));
    COM1(71).assign(lit("SFACTOR   "));
    COM1(72).assign(lit("LINE      "));
    COM1(73).assign(lit("ALLAOS    "));
    COM1(74).assign(lit("CHAPRT    "));
    COM1(75).assign(lit("LMOTRAN   "));
    COM1(76).assign(lit("LPTVIR    "));
    COM1(77).assign(lit("OLDLOWDIN "));
    COM1(78).assign(lit("WOX       "));
    COM1(79).assign(lit("VBOSYM    "));
    COM1(80).assign(lit("LPIMO     "));
    COM1(81).assign(lit("DIAGHESS  "));
    COM1(82).assign(lit("PIORB     "));
    COM1(83).assign(lit("PRINTDENS "));
    COM1(84).assign(lit("READMOLDEN"));
    COM1(85).assign(lit("SKIGMSHF  "));
    COM1(86).assign(lit("MEMORY    "));
    COM1(87).assign(lit("VB2000    "));
    COM1(88).assign(lit("LMOLIBGEN "));
    COM1(89).assign(lit("GPFEP     "));
    COM1(90).assign(lit("GPFDPDEBUG"));
    COM1(91).assign(lit("GPFDP     "));
    COM1(92).assign(lit("LMOSPLIT  "));
    COM1(93).assign(lit("CHAPRT    "));
    COM1(94).assign(lit("          "));
    COM1(95).assign(lit("          "));
    COM2(1).assign(lit("VBORB   "));
    COM2(2).assign(lit("VBSCF   "));
    COM2(3).assign(lit("VBSTR   "));
    COM2(4).assign(lit("LENHANCE"));
    COM2(5).assign(lit("PIVBO   "));
    COM2(6).assign(lit("ROOT    "));
    COM2(7).assign(lit("PIDIR   "));
    COM2(8).assign(lit("IONICITY"));
    COM2(9).assign(lit("SENIORIT"));
    COM2(10).assign(lit("SYMORB  "));
    COM2(11).assign(lit("STRSYMM "));
    COM2(12).assign(lit("        "));
    M1 = 93;
    M2 = 11;
    return;
}

void STOPNAN(double& __restrict__ X) {
    static double ZERO{};
    static bool data_done_ = false;
    if (!data_done_) {
        data_done_ = true;
        ZERO = 0.0e0;
    }
    if (!(X <= ZERO) && !(X >= ZERO)) {
        {
            Out iow_(6, nullptr, nullptr);
            iow_ << lit("STOP ON ");
            iow_ << X;
        }
        ABRTVB();
    }
    return;
}
