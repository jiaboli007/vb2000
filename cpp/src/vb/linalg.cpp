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

// Small linear algebra utilities
// Translated from vb2000.f by tools/f2cpp (direct translation, Fortran names and
// semantics preserved).  Routines: MATSYM, MATSYM2, CPYVEC, MATMUL2, MATRAN, MATRAN1, MATRAN2, MALTID, MALTSQ, IJKLGX, IJKL01, DIAG, RORDER, SHELL, EG, REDUCVB2K, REBAC1
#include "vb2000_decl.hpp"

void MATSYM(i64& __restrict__ M, i64& __restrict__ N, double* __restrict__ A_p, double* __restrict__ B_p, double* __restrict__ C_p) {
    FArr<double, 1> A(A_p, Dim(1, 0));
    FArr<double, 2> B(B_p, M, N);
    FArr<double, 2> C(C_p, M, N);
    i64 I_{};
    i64 J{};
    double SUM{};
    i64 IAJ{};
    i64 K{};
    i64 IAK{};
    for (I_ = 1; I_ <= N; ++I_) {
        for (J = 1; J <= M; ++J) {
            SUM = 0.0e0;
            IAJ = J * (J - 1) / 2;
            for (K = 1; K <= J; ++K) {
                SUM = SUM + A(IAJ + K) * B(K, I_);
            }
            IAK = J * (J + 3) / 2;
            for (K = J + 1; K <= M; ++K) {
                SUM = SUM + A(IAK) * B(K, I_);
                IAK = IAK + K;
            }
            C(J, I_) = SUM;
        }
    }
    return;
}

void MATSYM2(i64& __restrict__ M, i64& __restrict__ N, double* __restrict__ A_p, double* __restrict__ B_p, double* __restrict__ C_p) {
    FArr<double, 1> A(A_p, Dim(1, 0));
    FArr<double, 2> B(B_p, N, M);
    FArr<double, 2> C(C_p, M, N);
    i64 I_{};
    i64 J{};
    double SUM{};
    i64 IAJ{};
    i64 K{};
    i64 IAK{};
    for (I_ = 1; I_ <= N; ++I_) {
        for (J = 1; J <= M; ++J) {
            SUM = 0.0e0;
            IAJ = J * (J - 1) / 2;
            for (K = 1; K <= J; ++K) {
                SUM = SUM + A(IAJ + K) * B(I_, K);
            }
            IAK = J * (J + 3) / 2;
            for (K = J + 1; K <= M; ++K) {
                SUM = SUM + A(IAK) * B(I_, K);
                IAK = IAK + K;
            }
            C(J, I_) = SUM;
        }
    }
    return;
}

void CPYVEC(i64& __restrict__ N, double* __restrict__ A_p, double* __restrict__ B_p) {
    FArr<double, 1> A(A_p, N);
    FArr<double, 1> B(B_p, N);
    i64 I_{};
    for (I_ = 1; I_ <= N; ++I_) {
        B(I_) = A(I_);
    }
    return;
}

void MATMUL2(i64& __restrict__ M, i64& __restrict__ L, i64& __restrict__ N, double* __restrict__ A_p, double* __restrict__ B_p, double* __restrict__ C_p) {
    FArr<double, 2> A(A_p, M, L);
    FArr<double, 2> B(B_p, L, N);
    FArr<double, 2> C(C_p, M, N);
    i64 I_{};
    i64 J{};
    double SUM{};
    i64 K{};
    for (I_ = 1; I_ <= N; ++I_) {
        for (J = 1; J <= M; ++J) {
            SUM = 0.0e0;
            for (K = 1; K <= L; ++K) {
                SUM = SUM + A(J, K) * B(K, I_);
            }
            C(J, I_) = SUM;
        }
    }
    return;
}

void MATRAN(i64& __restrict__ M, i64& __restrict__ N, double* __restrict__ A_p, double* __restrict__ W_p, double* __restrict__ B_p, double* __restrict__ C_p) {
    FArr<double, 2> A(A_p, M, N);
    FArr<double, 2> W(W_p, M, N);
    FArr<double, 1> B(B_p, Dim(1, 0));
    FArr<double, 1> C(C_p, Dim(1, 0));
    i64 IJ{};
    i64 I_{};
    i64 J{};
    double SUM{};
    i64 K{};
    MATSYM(M, N, B.ptr(), A.ptr(), W.ptr());
    IJ = 0;
    for (I_ = 1; I_ <= N; ++I_) {
        for (J = 1; J <= I_; ++J) {
            SUM = 0.0e0;
            IJ = IJ + 1;
            for (K = 1; K <= M; ++K) {
                SUM = SUM + A(K, I_) * W(K, J);
            }
            C(IJ) = SUM;
        }
    }
    return;
}

void MATRAN1(i64& __restrict__ M, i64& __restrict__ N, double* __restrict__ A_p, double* __restrict__ W_p, double* __restrict__ B_p, double* __restrict__ C_p) {
    FArr<double, 2> A(A_p, N, M);
    FArr<double, 2> W(W_p, M, N);
    FArr<double, 1> B(B_p, Dim(1, 0));
    FArr<double, 1> C(C_p, Dim(1, 0));
    i64 IJ{};
    i64 I_{};
    i64 J{};
    double SUM{};
    i64 K{};
    MATSYM2(M, N, B.ptr(), A.ptr(), W.ptr());
    IJ = 0;
    for (I_ = 1; I_ <= N; ++I_) {
        for (J = 1; J <= I_; ++J) {
            SUM = 0.0e0;
            IJ = IJ + 1;
            for (K = 1; K <= M; ++K) {
                SUM = SUM + A(I_, K) * W(K, J);
            }
            C(IJ) = SUM;
        }
    }
    return;
}

void MATRAN2(i64& __restrict__ M, i64& __restrict__ N, double* __restrict__ A_p, double* __restrict__ W_p, double* __restrict__ B_p, double* __restrict__ C_p, i64& __restrict__ IFLAG) {
    FArr<double, 2> A(A_p, N, M);
    FArr<double, 2> W(W_p, M, N);
    FArr<double, 1> B(B_p, Dim(1, 0));
    FArr<double, 1> C(C_p, Dim(1, 0));
    double F1{};
    double F2{};
    i64 IJ{};
    i64 I_{};
    i64 J{};
    double SUM{};
    i64 K{};
    if (IFLAG == 0) {
        F1 = 0.0e0;
        F2 = 1.0e0;
    } else if (IFLAG == 1) {
        F1 = 1.0e0;
        F2 = 1.0e0;
    } else if (IFLAG == -1) {
        F1 = 1.0e0;
        F2 = -1.0e0;
    }
    MATSYM2(M, N, B.ptr(), A.ptr(), W.ptr());
    IJ = 0;
    for (I_ = 1; I_ <= N; ++I_) {
        for (J = 1; J <= I_; ++J) {
            SUM = 0.0e0;
            IJ = IJ + 1;
            for (K = 1; K <= M; ++K) {
                SUM = SUM + A(I_, K) * W(K, J);
            }
            C(IJ) = F1 * C(IJ) + F2 * SUM;
        }
    }
    return;
}

void MALTID(i64& __restrict__ M, double* __restrict__ D1_p, double* __restrict__ DC1_p, double* __restrict__ V_p) {
    FArr<double, 2> D1(D1_p, M, M);
    FArr<double, 1> DC1(DC1_p, M);
    FArr<double, 1> V(V_p, M);
    i64 I_{};
    i64 J{};
    for (I_ = 1; I_ <= M; ++I_) {
        DC1(I_) = 0.0e0;
        for (J = 1; J <= M; ++J) {
            DC1(I_) = D1(J, I_) * V(J) + DC1(I_);
        }
    }
    return;
}

void MALTSQ(i64& __restrict__ M, i64& __restrict__ MSQ, double* __restrict__ DSQ_p, double* __restrict__ DC1_p, double* __restrict__ V_p) {
    FArr<double, 1> DSQ(DSQ_p, MSQ);
    FArr<double, 1> DC1(DC1_p, M);
    FArr<double, 1> V(V_p, M);
    i64 I_{};
    i64 IAI{};
    i64 J{};
    i64 IAJ{};
    for (I_ = 1; I_ <= M; ++I_) {
        DC1(I_) = 0.0e0;
        IAI = I_ * (I_ - 1) / 2;
        for (J = 1; J <= I_; ++J) {
            DC1(I_) = DSQ(IAI + J) * V(J) + DC1(I_);
        }
        IAJ = I_ * (I_ + 3) / 2;
        for (J = I_ + 1; J <= M; ++J) {
            DC1(I_) = DSQ(IAJ) * V(J) + DC1(I_);
            IAJ = IAJ + J;
        }
    }
    return;
}

i64 IJKLGX(i64& __restrict__ I_, i64& __restrict__ J, i64& __restrict__ K, i64& __restrict__ L) {
    FArr<i64, 1> ID(cb_IDD.ID, 100000L);
    i64 result_{};
    i64 IJ{};
    i64 KL{};
    IJ = IJ01(I_, J);
    KL = IJ01(K, L);
    if (IJ >= KL) {
        result_ = ID(IJ) + KL;
    } else {
        result_ = ID(KL) + IJ;
    }
    return result_;
    return result_;
}

i64 IJKL01(i64& __restrict__ I_, i64& __restrict__ J, i64& __restrict__ K, i64& __restrict__ L) {
    FArr<i64, 1> IA(cb_IAA.IA, 100000L);
    i64 result_{};
    i64 IJ{};
    i64 KL{};
    if (I_ > J) {
        IJ = IA(I_) + J;
    } else {
        IJ = IA(J) + I_;
    }
    if (K > L) {
        KL = IA(K) + L;
    } else {
        KL = IA(L) + K;
    }
    if (IJ > KL) {
        result_ = IA(IJ) + KL;
    } else {
        result_ = IA(KL) + IJ;
    }
    return result_;
    return result_;
}

void DIAG(double* __restrict__ A_p, double* __restrict__ U_p, double* __restrict__ E_p, i64& __restrict__ N, i64& __restrict__ NDIM) {
    FArr<double, 2> A(A_p, NDIM, NDIM);
    FArr<double, 2> U(U_p, NDIM, NDIM);
    FArr<double, 1> E(E_p, NDIM);
    static double ZER{};
    static double ONE{};
    static double TWO{};
    static double FOR{};
    static double EPS{};
    i64 J{};
    i64 I_{};
    double AMAX{};
    i64 JUP{};
    double AII{};
    double AJJ{};
    double AOD{};
    double ASQ{};
    double DIFFR{};
    double SIGN{};
    double TDEN{};
    double TAN{};
    double C{};
    double S{};
    i64 K{};
    double XJ{};
    static bool data_done_ = false;
    if (!data_done_) {
        data_done_ = true;
        ZER = 0.0e00;
        ONE = 1.0e00;
        TWO = 2.0e00;
        FOR = 4.0e00;
        EPS = 1.0e-30;
    }
    for (J = 1; J <= NDIM; ++J) {
        for (I_ = 1; I_ <= NDIM; ++I_) {
            U(I_, J) = ZER;
        }
        U(J, J) = ONE;
    }
    L10:;
    AMAX = ZER;
    for (I_ = 2; I_ <= N; ++I_) {
        JUP = I_ - 1;
        for (J = 1; J <= JUP; ++J) {
            AII = A(I_, I_);
            AJJ = A(J, J);
            AOD = A(I_, J);
            ASQ = AOD * AOD;
            if (ASQ <= AMAX) goto L23;
            AMAX = ASQ;
            L23:;
            if (ASQ <= EPS) goto L11;
            DIFFR = AII - AJJ;
            if (DIFFR >= 0.0e0) goto L15;
            SIGN = -TWO;
            DIFFR = -DIFFR;
            goto L16;
            L15:;
            SIGN = TWO;
            L16:;
            TDEN = DIFFR + std::sqrt(DIFFR * DIFFR + FOR * ASQ);
            TAN = SIGN * AOD / TDEN;
            C = ONE / (std::sqrt(ONE + TAN * TAN));
            S = C * TAN;
            for (K = 1; K <= N; ++K) {
                XJ = C * U(K, J) - S * U(K, I_);
                U(K, I_) = S * U(K, J) + C * U(K, I_);
                U(K, J) = XJ;
                if (K == J) goto L24;
                if (K == I_) goto L24;
                XJ = C * A(K, J) - S * A(K, I_);
                A(K, I_) = S * A(K, J) + C * A(K, I_);
                A(K, J) = XJ;
                A(I_, K) = A(K, I_);
                A(J, K) = A(K, J);
                L24:;
            }
            A(I_, I_) = C * C * AII + S * S * AJJ + TWO * S * C * AOD;
            A(I_, J) = ZER;
            A(J, J) = C * C * AJJ + S * S * AII - TWO * S * C * AOD;
            A(J, I_) = ZER;
            L11:;
        }
    }
    if (AMAX > EPS) goto L10;
    for (I_ = 1; I_ <= N; ++I_) {
        E(I_) = A(I_, I_);
    }
    RORDER(U.ptr(), A.ptr(), E.ptr(), N, NDIM);
    return;
}

void RORDER(double* __restrict__ C_p, double* __restrict__ PW_p, double* __restrict__ E_p, i64& __restrict__ N, i64& __restrict__ NDIM) {
    FArr<double, 2> C(C_p, NDIM, N);
    FArr<double, 2> PW(PW_p, NDIM, N);
    FArr<double, 1> E(E_p, Dim(1, 0));
    i64 IN_s[5000];
    FArr<i64, 1> IN(IN_s, 5000);
    i64 I_{};
    i64 II{};
    i64 J{};
    if (N <= 0) return;
    SHELL(E.ptr(), IN.ptr(), N);
    for (I_ = 1; I_ <= N; ++I_) {
        II = IN(I_);
        for (J = 1; J <= NDIM; ++J) {
            PW(J, I_) = C(J, II);
        }
    }
    for (I_ = 1; I_ <= N; ++I_) {
        for (J = 1; J <= NDIM; ++J) {
            C(J, I_) = PW(J, I_);
        }
    }
    return;
}

void SHELL(double* __restrict__ X_p, i64* __restrict__ IN_p, i64& __restrict__ N) {
    FArr<double, 1> X(X_p, N);
    FArr<i64, 1> IN(IN_p, N);
    i64 I_{};
    i64 J{};
    i64 NMJ{};
    i64 IFLAG{};
    i64 L{};
    double TX{};
    i64 IX{};
    if (N <= 0) return;
    for (I_ = 1; I_ <= N; ++I_) {
        IN(I_) = I_;
    }
    J = N;
    L5:;
    if (J == 1) goto L20;
    J = J / 2;
    NMJ = N - J;
    L8:;
    IFLAG = 0;
    for (I_ = 1; I_ <= NMJ; ++I_) {
        L = I_ + J;
        if (X(I_) <= X(L)) goto L10;
        TX = X(I_);
        IX = IN(I_);
        X(I_) = X(L);
        X(L) = TX;
        IN(I_) = IN(L);
        IN(L) = IX;
        IFLAG = 1;
        L10:;
    }
    if (IFLAG == 1) goto L8;
    goto L5;
    L20:;
    return;
}

void EG(i64& __restrict__ N, double* __restrict__ A_p, double* __restrict__ B_p, double* __restrict__ D_p, double* __restrict__ V_p, double* __restrict__ W_p) {
    FArr<double, 2> A(A_p, N, N);
    FArr<double, 2> B(B_p, N, N);
    FArr<double, 1> D(D_p, N);
    FArr<double, 2> V(V_p, N, N);
    FArr<double, 1> W(W_p, Dim(1, 0));
    double DL_s[5000];
    FArr<double, 1> DL(DL_s, 5000);
    i64 IN_s[5000];
    FArr<i64, 1> IN(IN_s, 5000);
    i64 NWA{};
    i64 NWK{};
    i64 I_{};
    i64 J{};
    i64 IJ{};
    i64 IERR{};
    i64 II{};
    NWA = 1;
    NWK = NWA + N * (N + 1) / 2;
    REDUCVB2K(N, A.ptr(), B.ptr(), DL.ptr());
    for (I_ = 1; I_ <= N; ++I_) {
        for (J = I_; J <= N; ++J) {
            A(I_, J) = A(J, I_);
        }
    }
    IJ = 0;
    for (I_ = 1; I_ <= N; ++I_) {
        for (J = 1; J <= I_; ++J) {
            IJ = IJ + 1;
            W(IJ) = A(J, I_);
        }
    }
    GIVEIS(N, N, N, &W(NWA), &W(NWK), IN.ptr(), D.ptr(), V.ptr(), IERR);
    REBAC1(N, N, B.ptr(), DL.ptr(), V.ptr());
    SHELL(D.ptr(), IN.ptr(), N);
    for (I_ = 1; I_ <= N; ++I_) {
        II = IN(I_);
        for (J = 1; J <= N; ++J) {
            B(J, I_) = V(J, II);
        }
    }
    for (I_ = 1; I_ <= N; ++I_) {
        for (J = 1; J <= N; ++J) {
            V(J, I_) = B(J, I_);
        }
    }
    if (N == 1) {
        V(1, 1) = 1.0e0 / std::sqrt(B(1, 1));
    }
    return;
}

void REDUCVB2K(i64& __restrict__ N, double* __restrict__ A_p, double* __restrict__ B_p, double* __restrict__ DL_p) {
    FArr<double, 2> A(A_p, N, N);
    FArr<double, 2> B(B_p, N, N);
    FArr<double, 1> DL(DL_p, N);
    i64 I_{};
    i64 J{};
    double X{};
    i64 K{};
    for (I_ = 1; I_ <= N; ++I_) {
        for (J = I_; J <= N; ++J) {
            X = B(I_, J);
            for (K = 1; K <= I_ - 1; ++K) {
                X = X - B(I_, K) * B(J, K);
            }
            if (I_ == J) {
                DL(I_) = std::sqrt(X);
            } else {
                B(J, I_) = X / DL(I_);
            }
        }
    }
    for (I_ = 1; I_ <= N; ++I_) {
        for (J = I_; J <= N; ++J) {
            X = A(I_, J);
            for (K = 1; K <= I_ - 1; ++K) {
                X = X - B(I_, K) * A(J, K);
            }
            A(J, I_) = X / DL(I_);
        }
    }
    for (J = 1; J <= N; ++J) {
        for (I_ = J; I_ <= N; ++I_) {
            X = A(I_, J);
            for (K = J; K <= I_ - 1; ++K) {
                X = X - A(K, J) * B(I_, K);
            }
            for (K = 1; K <= J - 1; ++K) {
                X = X - A(J, K) * B(I_, K);
            }
            A(I_, J) = X / DL(I_);
        }
    }
    return;
}

void REBAC1(i64& __restrict__ N, i64& __restrict__ M, double* __restrict__ B_p, double* __restrict__ DL_p, double* __restrict__ Z_p) {
    FArr<double, 2> B(B_p, N, N);
    FArr<double, 1> DL(DL_p, N);
    FArr<double, 2> Z(Z_p, N, M);
    i64 J{};
    i64 I1{};
    i64 I_{};
    double X{};
    i64 I2{};
    i64 K{};
    for (J = 1; J <= M; ++J) {
        for (I1 = 1; I1 <= N; ++I1) {
            I_ = N - I1 + 1;
            X = Z(I_, J);
            I2 = I_ + 1;
            for (K = I2; K <= N; ++K) {
                X = X - B(K, I_) * Z(K, J);
            }
            Z(I_, J) = X / DL(I_);
        }
    }
    return;
}
