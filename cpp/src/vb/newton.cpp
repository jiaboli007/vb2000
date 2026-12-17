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

// Newton-Raphson and linear solvers
// Translated from vb2000.f by tools/f2cpp (direct translation, Fortran names and
// semantics preserved).  Routines: NRDATER, NRDATE, NRGQT3, GAUSSE, SOLVEA, SOLVER, ERCHEK
#include "vb2000_decl.hpp"

void NRDATER(i64& __restrict__ N, double* __restrict__ DEV_p, double* __restrict__ HESS_p, double* __restrict__ ER_p, double& __restrict__ ERMAX, double& __restrict__ ERCTL, double* __restrict__ W_p, double& __restrict__ RDAMP, double& __restrict__ EPT) {
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    FArr<double, 1> DEV(DEV_p, Dim(1, 0));
    FArr<double, 1> HESS(HESS_p, Dim(1, 0));
    FArr<double, 1> ER(ER_p, Dim(1, 0));
    FArr<double, 1> W(W_p, Dim(1, 0));
    double DV1_s[5000];
    FArr<double, 1> DV1(DV1_s, 5000);
    double BETA{};
    double DEVM{};
    i64 J{};
    i64 I_{};
    i64 II{};
    i64 IJ{};
    i64 NVEC{};
    i64 NFC{};
    if (N > 5000) ABORT0(lit("NRDATER01 "));
    BETA = RDAMP;
    if (BETA <= 0.0e0) BETA = 1.0e-1;
    DEVM = 0.0e0;
    for (J = 1; J <= N; ++J) {
        DV1(J) = -DEV(J);
        if (f_abs(DEV(J)) > DEVM) DEVM = f_abs(DEV(J));
    }
    for (I_ = 1; I_ <= N; ++I_) {
        II = (I_ - 1) * N;
        for (J = 1; J <= N; ++J) {
            IJ = II + J;
            W(IJ) = HESS(IJ00(I_, J));
        }
    }
    NVEC = 1;
    GAUSSE(N, W.ptr(), DV1.ptr(), NFC, NVEC);
    if (NFC > 0) {
        L100:;
        BETA = BETA * 2.0e0;
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit("NEGATIVE EIG. OF HESS. NFC=");
            iow_ << NFC;
            iow_ << N;
            iow_ << BETA;
        }
        for (I_ = 1; I_ <= N; ++I_) {
            II = (I_ - 1) * N;
            for (J = 1; J <= N; ++J) {
                IJ = II + J;
                W(IJ) = HESS(IJ00(I_, J));
            }
        }
        for (J = 1; J <= N; ++J) {
            W((J - 1) * N + J) = HESS(IJ00(J, J)) + BETA;
        }
        GAUSSE(N, W.ptr(), DV1.ptr(), NFC, NVEC);
        if (NFC > 0) goto L100;
    }
    SOLVEA(N, W.ptr(), DV1.ptr(), ER.ptr(), NVEC);
    ERCHEK(N, ERMAX, ERCTL, ER.ptr());
    EPT = 0.0e0;
    for (I_ = 1; I_ <= N; ++I_) {
        EPT = EPT + DEV(I_) * ER(I_);
    }
    for (I_ = 1; I_ <= N; ++I_) {
        for (J = 1; J <= N; ++J) {
            EPT = EPT + 0.5e0 * ER(I_) * HESS(IJ00(I_, J)) * ER(J);
        }
    }
    return;
}

void NRDATE(i64& __restrict__ N, double* __restrict__ DEV_p, double* __restrict__ HESS_p, double* __restrict__ ER_p, double& __restrict__ ERMAX, double& __restrict__ ERCTL, double* __restrict__ W_p, double& __restrict__ RDAMP, double& __restrict__ SEIG, double& __restrict__ EPT, double& __restrict__ F1, double& __restrict__ F2) {
    FArr<double, 1> DEV(DEV_p, Dim(1, 0));
    FArr<double, 1> HESS(HESS_p, Dim(1, 0));
    FArr<double, 1> ER(ER_p, Dim(1, 0));
    FArr<double, 1> W(W_p, Dim(1, 0));
    double DV1_s[5000];
    FArr<double, 1> DV1(DV1_s, 5000);
    i64 IOENGI{};
    double HESSCONST{};
    i64 IOK{};
    double RAT{};
    double BETA{};
    double DEVM{};
    i64 J{};
    double RDEVM{};
    i64 I_{};
    i64 II{};
    i64 IJ{};
    i64 NVEC{};
    i64 NFC{};
    if (N > 5000) ABORT0(lit("NRDATE01  "));
    GETIOUNIT(lit("IOENGI  "), IOENGI);
    HESSCONST = 0.0e0;
    LOCTOR(IOENGI, lit("$HESSCONST").p, lv<i64>(10), IOK, lv<i64>(0));
    if (IOK == 1) {
        {
            In ior_(IOENGI, nullptr, nullptr);
            ior_ >> HESSCONST;
        }
    }
    if (f_abs(EPT) <= 1.0e-10) {
        RAT = 0.65e0;
    } else {
        RAT = (F2 - F1) / EPT;
    }
    if (RAT > 0.85e0) RDAMP = RDAMP / 2.00e0;
    if (RAT < 0.55e0) RDAMP = 3.0e0 * RDAMP;
    F1 = F2;
    BETA = RDAMP;
    DEVM = 0.0e0;
    for (J = 1; J <= N; ++J) {
        DV1(J) = -DEV(J);
        if (f_abs(DEV(J)) > DEVM) DEVM = f_abs(DEV(J));
    }
    RDEVM = DEVM / f_abs(SEIG);
    if (SEIG > 0.0e0 && RAT > 0.65e0 && RDEVM < 1.0e0) BETA = 0.0e0;
    if (HESSCONST > 0.0e0) BETA = HESSCONST;
    for (I_ = 1; I_ <= N; ++I_) {
        II = (I_ - 1) * N;
        for (J = 1; J <= N; ++J) {
            IJ = II + J;
            W(IJ) = HESS(IJ00(I_, J));
        }
    }
    for (J = 1; J <= N; ++J) {
        W((J - 1) * N + J) = HESS(IJ00(J, J)) + BETA;
    }
    NVEC = 1;
    GAUSSE(N, W.ptr(), DV1.ptr(), NFC, NVEC);
    SOLVEA(N, W.ptr(), DV1.ptr(), ER.ptr(), NVEC);
    ERCHEK(N, ERMAX, ERCTL, ER.ptr());
    EPT = 0.0e0;
    for (I_ = 1; I_ <= N; ++I_) {
        EPT = EPT + DEV(I_) * ER(I_);
    }
    for (I_ = 1; I_ <= N; ++I_) {
        for (J = 1; J <= N; ++J) {
            EPT = EPT + 0.5e0 * ER(I_) * HESS(IJ00(I_, J)) * ER(J);
        }
    }
    return;
}

void NRGQT3(i64& __restrict__ N, double* __restrict__ DEV_p, double* __restrict__ HESS_p, double* __restrict__ ER_p, double& __restrict__ ERMAX, double& __restrict__ ERCTL, double* __restrict__ W_p, double& __restrict__ RGQT, double& __restrict__ BGQT, double& __restrict__ SEIG, double& __restrict__ EPT, double& __restrict__ F1, double& __restrict__ F2) {
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    FArr<double, 1> DEV(DEV_p, Dim(1, 0));
    FArr<double, 1> HESS(HESS_p, Dim(1, 0));
    FArr<double, 1> ER(ER_p, Dim(1, 0));
    FArr<double, 1> W(W_p, Dim(1, 0));
    double DV1_s[5000];
    FArr<double, 1> DV1(DV1_s, 5000);
    double RAT{};
    double G{};
    double D{};
    i64 I_{};
    double ALPHA{};
    double BETA{};
    i64 J{};
    i64 II{};
    i64 IJ{};
    i64 NVEC{};
    i64 NFC{};
    if (N > 5000) ABORT0(lit("NRGQT01   "));
    {
        Out iow_(IOUTVB, nullptr, nullptr);
        iow_ << lit("NRGQT3 IS CALLED");
    }
    if (f_abs(EPT) <= 1.0e-10) {
        RAT = 0.65e0;
    } else {
        RAT = (F2 - F1) / EPT;
    }
    if (RAT > 0.90e0) RGQT = RGQT / 2.0e0;
    if (RAT < 0.60e0 || F2 - F1 > 0.0e0) RGQT = RGQT * 3.0e0;
    F1 = F2;
    G = 0.0e0;
    D = 0.0e0;
    for (I_ = 1; I_ <= N; ++I_) {
        G = G + DEV(I_) * DEV(I_);
        D = D + ER(I_) * ER(I_);
    }
    G = std::sqrt(G);
    ALPHA = RGQT * G;
    if (SEIG < 0.0e0) ALPHA = ALPHA + f_abs(SEIG);
    BETA = BGQT * BGQT - 1.0e0;
    for (J = 1; J <= N; ++J) {
        DV1(J) = -DEV(J);
    }
    for (I_ = 1; I_ <= N; ++I_) {
        II = (I_ - 1) * N;
        for (J = 1; J <= N; ++J) {
            IJ = II + J;
            if (f_abs(EPT) <= 1.0e-10) {
                W(IJ) = HESS(IJ00(I_, J));
            } else {
                W(IJ) = HESS(IJ00(I_, J)) + ALPHA * BETA * ER(I_) * ER(J) / D;
            }
        }
        W(II + I_) = W(II + I_) + ALPHA;
    }
    NVEC = 1;
    GAUSSE(N, W.ptr(), DV1.ptr(), NFC, NVEC);
    if (NFC > 0) {
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit("NEGATIVE EIG. OF HESS. NFC=");
            iow_ << NFC;
        }
        RGQT = RGQT * 10.0e0;
    }
    SOLVEA(N, W.ptr(), DV1.ptr(), ER.ptr(), NVEC);
    ERCHEK(N, ERMAX, ERCTL, ER.ptr());
    EPT = 0.0e0;
    for (I_ = 1; I_ <= N; ++I_) {
        EPT = EPT + DEV(I_) * ER(I_);
    }
    for (I_ = 1; I_ <= N; ++I_) {
        for (J = 1; J <= N; ++J) {
            EPT = EPT + 0.5e0 * ER(I_) * HESS(IJ00(I_, J)) * ER(J);
        }
    }
    return;
}

void GAUSSE(i64& __restrict__ N, double* __restrict__ A_p, double* __restrict__ V_p, i64& __restrict__ NFC, i64& __restrict__ M) {
    FArr<double, 2> A(A_p, N, N);
    FArr<double, 2> V(V_p, N, Dim(1, 0));
    i64 I_{};
    i64 J{};
    double EX{};
    i64 K{};
    NFC = 0;
    if (N <= 0) return;
    for (I_ = 1; I_ <= N - 1; ++I_) {
        if (A(I_, I_) <= 0.0e0) NFC = NFC + 1;
        for (J = I_ + 1; J <= N; ++J) {
            EX = A(J, I_) / A(I_, I_);
            A(J, I_) = 0.0e0;
            for (K = 1; K <= M; ++K) {
                V(J, K) = V(J, K) - V(I_, K) * EX;
            }
            for (K = I_ + 1; K <= N; ++K) {
                A(J, K) = A(J, K) - A(I_, K) * EX;
            }
        }
    }
    if (A(N, N) <= 0.0e0) NFC = NFC + 1;
    return;
}

void SOLVEA(i64& __restrict__ N, double* __restrict__ A_p, double* __restrict__ V_p, double* __restrict__ C_p, i64& __restrict__ M) {
    FArr<double, 2> A(A_p, N, N);
    FArr<double, 2> V(V_p, N, Dim(1, 0));
    FArr<double, 2> C(C_p, N, Dim(1, 0));
    i64 I_{};
    i64 J{};
    double SUM{};
    i64 K{};
    for (I_ = 1; I_ <= M; ++I_) {
        for (J = N; J >= 1; --J) {
            SUM = V(J, I_);
            for (K = J + 1; K <= N; ++K) {
                SUM = SUM - A(J, K) * C(K, I_);
            }
            C(J, I_) = SUM / A(J, J);
        }
    }
    return;
}

void SOLVER(i64& __restrict__ N, double* __restrict__ A_p, double* __restrict__ B_p, double* __restrict__ U_p, double* __restrict__ W_p, i64& __restrict__ M) {
    FArr<double, 2> A(A_p, N, N);
    FArr<double, 2> B(B_p, N, N);
    FArr<double, 2> U(U_p, N, N);
    FArr<double, 2> W(W_p, N, N);
    i64 I_{};
    i64 J{};
    i64 NFC{};
    for (I_ = 1; I_ <= N; ++I_) {
        for (J = 1; J <= N; ++J) {
            W(I_, J) = A(I_, J);
        }
        W(I_, I_) = W(I_, I_);
    }
    GAUSSE(N, W.ptr(), U.ptr(), NFC, M);
    SOLVEA(N, W.ptr(), U.ptr(), B.ptr(), M);
    return;
}

void ERCHEK(i64& __restrict__ N, double& __restrict__ ERMAX, double& __restrict__ ERCTL, double* __restrict__ ER_p) {
    FArr<double, 1> ER(ER_p, N);
    i64 I_{};
    double SCALE{};
    ERMAX = 0.0e0;
    for (I_ = 1; I_ <= N; ++I_) {
        if (ERMAX < f_abs(ER(I_))) ERMAX = f_abs(ER(I_));
    }
    if (ERMAX > ERCTL) {
        SCALE = ERCTL / ERMAX;
        for (I_ = 1; I_ <= N; ++I_) {
            ER(I_) = ER(I_) * SCALE;
        }
        ERMAX = ERCTL;
    }
    return;
}
