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

// Matrix printing
// Translated from vb2000.f by tools/f2cpp (direct translation, Fortran names and
// semantics preserved).  Routines: MPRINTX, MONITER, MPRINT, MPRINT2, MPRINT3
#include "vb2000_decl.hpp"

void MPRINTX(double* __restrict__ A_p, i64& __restrict__ N) {
    FArr<double, 2> A(A_p, N, N);
    i64 I_{};
    i64 J{};
    static const char FMT_100[] = "(10F8.4)";
    for (I_ = 1; I_ <= N; ++I_) {
        {
            Out iow_(6, FMT_100, nullptr);
            { i64 hi278_ = N;
            for (J = 1; J <= hi278_; ++J) {
                iow_ << A(I_, J);
            }
            }
        }
    }
    return;
}

void MONITER(double* __restrict__ SS_p, double* __restrict__ SX_p, i64& __restrict__ N, i64& __restrict__ ITASK, i64& __restrict__ IFLAG) {
    FArr<double, 2> SS(SS_p, N, N);
    FArr<double, 2> SX(SX_p, N, N);
    i64 I_{};
    i64 J{};
    static const char FMT_100[] = "(10F8.4)";
    { const i64 hi279_ = N;
      for (I_ = 1; I_ <= hi279_; ++I_) {
        { const i64 hi280_ = N;
          for (J = 1; J <= hi280_; ++J) {
            if (SS(I_, J) != SX(I_, J)) {
                {
                    Out iow_(6, nullptr, nullptr);
                    iow_ << lit("IFLAG, ITASK");
                    iow_ << IFLAG;
                    iow_ << ITASK;
                    iow_ << SS(I_, J);
                    iow_ << SX(I_, J);
                }
                MPRINTX(SS.ptr(), N);
                {
                    Out iow_(6, nullptr, nullptr);
                    iow_ << lit("************************");
                }
                MPRINTX(SX.ptr(), N);
                f_stop();
                return;
            }
        }
        }
    }
    }
    return;
}

void MPRINT(double* __restrict__ A_p, double* __restrict__ E_p, i64& __restrict__ N, i64& __restrict__ M, i64& __restrict__ IFLAG, char* BFLABE_p, char* BONDLAB_p) {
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
    CArr<1> BFLABF(cb_GENINF.BFLABE, 12, MAXBFN);
    FStr BASNAME(cb_GENINF.BASNAME, 20);
    CArr<1> ATMSYM(cb_ATOMSY.ATMSYM, 2, 92);
    FArr<double, 2> A(A_p, N, M);
    FArr<double, 1> E(E_p, Dim(1, 0));
    CArr<1> BFLABE(BFLABE_p, 12, Dim(1, 0));
    CArr<1> BONDLAB(BONDLAB_p, 8, Dim(1, 0));
    char ATMSYM2_s[2];
    FStr ATMSYM2(ATMSYM2_s, 2);
    ATMSYM2.fill();
    static char DUMMY_s[2];
    FStr DUMMY(DUMMY_s, 2);
    char FSTR1_s[64];
    FStr FSTR1(FSTR1_s, 64);
    FSTR1.fill();
    i64 NPRT{};
    i64 NFIST{};
    i64 I_{};
    i64 NLAST{};
    i64 K{};
    i64 J{};
    static const char FMT_1700[] = "(/' Localized molecular orbitals by PM method'/1X,79(1H=))";
    static const char FMT_1750[] = "(/' Molecular orbitals by HF method'/1X,79(1H=))";
    static const char FMT_1755[] = "(/' Localized molecular orbitals and the bond labels'          /1X,79(1H=))";
    static const char FMT_1800[] = "(/' Mulliken population of localized molecular orbitals'/ 1X,79(1H=))";
    static const char FMT_1850[] = "(' Initial guess of orbitals'/1X,79(1H=))";
    static const char FMT_1900[] = "(1X,'E(a.u.)          ',6F10.3)";
    static const char FMT_1950[] = "(1X,'LMO#             ',6I10)";
    static const char FMT_1955[] = "(1X,'MO#              ',6I10)";
    static const char FMT_1956[] = "(1X,'ORBITAL#         ',6I10)";
    static const char FMT_1965[] = "(1X,'Bond Label       ',6A10)";
    static const char FMT_1970[] = "(1X,79(1H-)/)";
    static const char FMT_2000[] = "(1X,I3,8X,A2,4X,6F10.5)";
    static const char FMT_2100[] = "(1X,I3,A12,2X,6F10.5)";
    static const char FMT_5[] = "(/' HF Molecular orbitals from Molden file'/1X,79(1H=))";
    static bool data_done_ = false;
    if (!data_done_) {
        data_done_ = true;
        DUMMY.assign(lit("Bq"));
    }
    if (M <= 0) return;
    NPRT = (M + 5) / 6;
    if (IFLAG == 1) {
        {
            Out iow_(IOUTVB, FMT_1700, nullptr);
        }
    }
    if (IFLAG == 2) {
        {
            Out iow_(IOUTVB, FMT_1800, nullptr);
        }
    }
    if (IFLAG == 3) {
        {
            Out iow_(IOUTVB, FMT_1850, nullptr);
        }
    }
    if (IFLAG == 4) {
        {
            Out iow_(IOUTVB, FMT_1750, nullptr);
        }
    }
    if (IFLAG == 5) {
        {
            Out iow_(IOUTVB, FMT_1755, nullptr);
        }
    }
    if (IFLAG == 7) {
        {
            Out iow_(IOUTVB, FMT_5, nullptr);
        }
    }
    NFIST = 1;
    for (I_ = 1; I_ <= NPRT; ++I_) {
        NLAST = NFIST + 5;
        if (NLAST > M) NLAST = M;
        if (IFLAG == 1) {
            {
                Out iow_(IOUTVB, FMT_1950, nullptr);
                { i64 hi281_ = NLAST;
                for (K = NFIST; K <= hi281_; ++K) {
                    iow_ << K;
                }
                }
            }
        }
        if (IFLAG == 2) {
            {
                Out iow_(IOUTVB, FMT_1950, nullptr);
                { i64 hi282_ = NLAST;
                for (K = NFIST; K <= hi282_; ++K) {
                    iow_ << K;
                }
                }
            }
        }
        if (IFLAG == 3) {
            {
                Out iow_(IOUTVB, FMT_1956, nullptr);
                { i64 hi283_ = NLAST;
                for (K = NFIST; K <= hi283_; ++K) {
                    iow_ << K;
                }
                }
            }
        }
        if (IFLAG == 4 || IFLAG >= 6) {
            {
                Out iow_(IOUTVB, FMT_1955, nullptr);
                { i64 hi284_ = NLAST;
                for (K = NFIST; K <= hi284_; ++K) {
                    iow_ << K;
                }
                }
            }
        }
        if (IFLAG == 5) {
            {
                Out iow_(IOUTVB, FMT_1950, nullptr);
                { i64 hi285_ = NLAST;
                for (K = NFIST; K <= hi285_; ++K) {
                    iow_ << K;
                }
                }
            }
        }
        if (IFLAG == 1) {
            {
                Out iow_(IOUTVB, FMT_1900, nullptr);
                { i64 hi286_ = NLAST;
                for (K = NFIST; K <= hi286_; ++K) {
                    iow_ << E(K);
                }
                }
            }
        }
        if (IFLAG == 2) {
            {
                Out iow_(IOUTVB, FMT_1900, nullptr);
                { i64 hi287_ = NLAST;
                for (K = NFIST; K <= hi287_; ++K) {
                    iow_ << E(K);
                }
                }
            }
        }
        if (IFLAG == 4 || IFLAG >= 6) {
            {
                Out iow_(IOUTVB, FMT_1900, nullptr);
                { i64 hi288_ = NLAST;
                for (K = NFIST; K <= hi288_; ++K) {
                    iow_ << E(K);
                }
                }
            }
        }
        if (IFLAG == 5) {
            {
                Out iow_(IOUTVB, FMT_1900, nullptr);
                { i64 hi289_ = NLAST;
                for (K = NFIST; K <= hi289_; ++K) {
                    iow_ << E(K);
                }
                }
            }
        }
        if (IFLAG == 5) {
            {
                Out iow_(IOUTVB, FMT_1965, nullptr);
                { i64 hi290_ = NLAST;
                for (K = NFIST; K <= hi290_; ++K) {
                    iow_ << BONDLAB(K);
                }
                }
            }
        }
        if (IFLAG == 2) {
            {
                Out iow_(IOUTVB, FMT_1965, nullptr);
                { i64 hi291_ = NLAST;
                for (K = NFIST; K <= hi291_; ++K) {
                    iow_ << BONDLAB(K);
                }
                }
            }
        }
        if (IFLAG == 3) {
            {
                Out iow_(IOUTVB, FMT_1965, nullptr);
                { i64 hi292_ = NLAST;
                for (K = NFIST; K <= hi292_; ++K) {
                    iow_ << BONDLAB(K);
                }
                }
            }
        }
        {
            Out iow_(IOUTVB, FMT_1970, nullptr);
        }
        if (IFLAG == 2) {
            for (J = 1; J <= N; ++J) {
                ATMSYM2.assign(ATMSYM(NATNUM(J)));
                if (NATNUM(J) == 0) ATMSYM2.assign(DUMMY);
                {
                    Out iow_(IOUTVB, FMT_2000, nullptr);
                    iow_ << J;
                    iow_ << ATMSYM2;
                    { i64 hi293_ = NLAST;
                    for (K = NFIST; K <= hi293_; ++K) {
                        iow_ << A(J, K);
                    }
                    }
                }
            }
        } else {
            for (J = 1; J <= N; ++J) {
                {
                    Out iow_(IOUTVB, FMT_2100, nullptr);
                    iow_ << J;
                    iow_ << BFLABE(J);
                    { i64 hi294_ = NLAST;
                    for (K = NFIST; K <= hi294_; ++K) {
                        iow_ << A(J, K);
                    }
                    }
                }
            }
        }
        {
            Out iow_(IOUTVB, nullptr, nullptr);
        }
        NFIST = NLAST + 1;
    }
    if (IFLAG >= 3) GMSORB(A.ptr(), M, IFLAG, FSTR1, lv<i64>(1));
    FLUSH(IOUTVB);
    return;
}

void MPRINT2(i64& __restrict__ N, double* __restrict__ A_p, i64& __restrict__ IFLAG, i64& __restrict__ MGRP) {
    constexpr i64 NEXTRA = 20;
    constexpr i64 MAXBFN = 1350;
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
    FArr<double, 1> A(A_p, Dim(1, 0));
    i64 I_{};
    i64 J{};
    i64 K{};
    i64 JJ{};
    i64 NFIST{};
    i64 NLAST{};
    i64 NPRT{};
    i64 NLL{};
    double D_s[1000];
    FArr<double, 1> D(D_s, 1000);
    double W_s[5000];
    FArr<double, 1> W(W_s, 5000);
    double U_s[5000];
    FArr<double, 1> U(U_s, 5000);
    double E_s[70];
    FArr<double, 1> E(E_s, 70);
    static const char FMT_1000[] = "(/\" OVERLAP MATRIX OF VB ORBITALS FOR GROUP \",I3)";
    static const char FMT_1200[] = "(/2X,12I7)";
    static const char FMT_1300[] = "(1X,I3,12F7.4)";
    static const char FMT_1400[] = "(1X,3(1H=),12(A7))";
    static const char FMT_1500[] = "(/,\" EIGENVALUES OF OVERLAP MATRIX OF VB ORBITALS\",/,  \" ============================================\")";
    static const char FMT_1600[] = "(1X,6D14.4)";
    if (N <= 0) return;
    if (IFLAG == 1) {
        {
            Out iow_(IOUTVB, FMT_1000, nullptr);
            iow_ << MGRP;
        }
        for (I_ = 1; I_ <= N; ++I_) {
            D(I_) = 1.0e0 / std::sqrt(A(IJ00(I_, I_)));
        }
    }
    NPRT = (N + 11) / 12;
    NFIST = 1;
    for (I_ = 1; I_ <= NPRT; ++I_) {
        NLAST = NFIST + 11;
        if (NLAST > N) NLAST = N;
        {
            Out iow_(IOUTVB, FMT_1200, nullptr);
            { i64 hi295_ = NLAST;
            for (K = NFIST; K <= hi295_; ++K) {
                iow_ << K;
            }
            }
        }
        {
            Out iow_(IOUTVB, FMT_1400, nullptr);
            { i64 hi296_ = NLAST;
            for (K = NFIST; K <= hi296_; ++K) {
                iow_ << lit("=======");
            }
            }
        }
        for (J = NFIST; J <= N; ++J) {
            NLL = NLAST;
            if (NLL > J) NLL = J;
            {
                Out iow_(IOUTVB, FMT_1300, nullptr);
                iow_ << J;
                { i64 hi297_ = NLL;
                for (K = NFIST; K <= hi297_; ++K) {
                    iow_ << A(IJ00(J, K)) * D(J) * D(K);
                }
                }
            }
        }
        NFIST = NLAST + 1;
    }
    if (LPTALL != 1) return;
    for (J = 1; J <= N; ++J) {
        JJ = (J - 1) * N;
        for (K = 1; K <= N; ++K) {
            W(JJ + K) = A(IJ00(J, K)) * D(J) * D(K);
        }
    }
    DIAG(W.ptr(), U.ptr(), E.ptr(), N, N);
    {
        Out iow_(IOUTVB, FMT_1500, nullptr);
    }
    {
        Out iow_(IOUTVB, FMT_1600, nullptr);
        { i64 hi298_ = N;
        for (J = 1; J <= hi298_; ++J) {
            iow_ << E(J);
        }
        }
    }
    FLUSH(IOUTVB);
    return;
}

void MPRINT3(i64& __restrict__ N, double* __restrict__ S_p, double* __restrict__ H_p, i64& __restrict__ MGRP) {
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    FArr<double, 1> S(S_p, Dim(1, 0));
    FArr<double, 1> H(H_p, Dim(1, 0));
    double D_s[1000];
    FArr<double, 1> D(D_s, 1000);
    double W_s[5000];
    FArr<double, 1> W(W_s, 5000);
    double U_s[5000];
    FArr<double, 1> U(U_s, 5000);
    double E_s[70];
    FArr<double, 1> E(E_s, 70);
    i64 I_{};
    i64 NPRT{};
    i64 NFIST{};
    i64 NLAST{};
    i64 K{};
    i64 J{};
    i64 NLL{};
    i64 JJ{};
    static const char FMT_1100[] = "(//\" OVERLAP MATRIX OF VB STRUCTURES FOR GROUP \",I3)";
    static const char FMT_1110[] = "(//\" HAMILTONIAN MATRIX OF VB STRUCTURES FOR GROUP \",I3)";
    static const char FMT_1200[] = "(/2X,6I12)";
    static const char FMT_1300[] = "(1X,I3,6F12.6)";
    static const char FMT_1400[] = "(1X,3(1H=),6(A12))";
    static const char FMT_1500[] = "(//\" Normalization constants of VB structures\" \" - i.e. N in C(norm) = N C(unnorm)\",/         \" ========================================\")";
    static const char FMT_1502[] = "(/,\" EIGENVALUES OF OVERLAP MATRIX OF VB STRUCTURES\",/,         \" =============================================\")";
    static const char FMT_1600[] = "(1X,6D14.4)";
    if (N <= 0) return;
    {
        Out iow_(IOUTVB, FMT_1100, nullptr);
        iow_ << MGRP;
    }
    for (I_ = 1; I_ <= N; ++I_) {
        D(I_) = 1.0e0 / std::sqrt(S(IJ00(I_, I_)));
    }
    NPRT = (N + 5) / 6;
    NFIST = 1;
    for (I_ = 1; I_ <= NPRT; ++I_) {
        NLAST = NFIST + 5;
        if (NLAST > N) NLAST = N;
        {
            Out iow_(IOUTVB, FMT_1200, nullptr);
            { i64 hi299_ = NLAST;
            for (K = NFIST; K <= hi299_; ++K) {
                iow_ << K;
            }
            }
        }
        {
            Out iow_(IOUTVB, FMT_1400, nullptr);
            { i64 hi300_ = NLAST;
            for (K = NFIST; K <= hi300_; ++K) {
                iow_ << lit("============");
            }
            }
        }
        for (J = NFIST; J <= N; ++J) {
            NLL = NLAST;
            if (NLL > J) NLL = J;
            {
                Out iow_(IOUTVB, FMT_1300, nullptr);
                iow_ << J;
                { i64 hi301_ = NLL;
                for (K = NFIST; K <= hi301_; ++K) {
                    iow_ << S(IJ00(J, K)) * D(J) * D(K);
                }
                }
            }
        }
        NFIST = NLAST + 1;
    }
    for (J = 1; J <= N; ++J) {
        JJ = (J - 1) * N;
        for (K = 1; K <= N; ++K) {
            W(JJ + K) = S(IJ00(J, K)) * D(J) * D(K);
        }
    }
    DIAG(W.ptr(), U.ptr(), E.ptr(), N, N);
    {
        Out iow_(IOUTVB, FMT_1502, nullptr);
    }
    {
        Out iow_(IOUTVB, FMT_1600, nullptr);
        { i64 hi302_ = N;
        for (J = 1; J <= hi302_; ++J) {
            iow_ << E(J);
        }
        }
    }
    FLUSH(IOUTVB);
    {
        Out iow_(IOUTVB, FMT_1110, nullptr);
        iow_ << MGRP;
    }
    NFIST = 1;
    for (I_ = 1; I_ <= NPRT; ++I_) {
        NLAST = NFIST + 5;
        if (NLAST > N) NLAST = N;
        {
            Out iow_(IOUTVB, FMT_1200, nullptr);
            { i64 hi303_ = NLAST;
            for (K = NFIST; K <= hi303_; ++K) {
                iow_ << K;
            }
            }
        }
        {
            Out iow_(IOUTVB, FMT_1400, nullptr);
            { i64 hi304_ = NLAST;
            for (K = NFIST; K <= hi304_; ++K) {
                iow_ << lit("============");
            }
            }
        }
        for (J = NFIST; J <= N; ++J) {
            NLL = NLAST;
            if (NLL > J) NLL = J;
            {
                Out iow_(IOUTVB, FMT_1300, nullptr);
                iow_ << J;
                { i64 hi305_ = NLL;
                for (K = NFIST; K <= hi305_; ++K) {
                    iow_ << H(IJ00(J, K)) * D(J) * D(K);
                }
                }
            }
        }
        NFIST = NLAST + 1;
    }
    {
        Out iow_(IOUTVB, FMT_1500, nullptr);
    }
    {
        Out iow_(IOUTVB, lit("(8F10.6)"), nullptr);
        { i64 hi306_ = N;
        for (I_ = 1; I_ <= hi306_; ++I_) {
            iow_ << 1.0e0 / D(I_);
        }
        }
    }
    return;
}
