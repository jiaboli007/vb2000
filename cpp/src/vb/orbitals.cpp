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

// Orbital orthogonalisation and integral transformations
// Translated from vb2000.f by tools/f2cpp (direct translation, Fortran names and
// semantics preserved).  Routines: BASLOW, PROJEC, LOWD, SHALFMAT, GETSPH, COUNTNSP, ORTHAB, SETNORB, SETNORB2, SHMIDT, SHMIDT2, TRANN2E, TRAN1E, TRANP2E, TRANSP1, WRT2EP1, TRANSP2, WRT2EP2, TRANSP3, WRT2EP3, TRANSP4
#include "vb2000_decl.hpp"
#include <algorithm>
#include <vector>

void BASLOW(i64& __restrict__ NBASIS, i64& __restrict__ NA, i64& __restrict__ NB, double* __restrict__ S_p, double* __restrict__ A_p, double* __restrict__ B_p, double* __restrict__ C_p, double* __restrict__ W_p, i64& __restrict__ MSIZE, double* __restrict__ BASNOC_p) {
    FArr<double, 2> S(S_p, NBASIS, NBASIS);
    FArr<double, 2> A(A_p, NBASIS, NA);
    FArr<double, 2> B(B_p, NBASIS, NB);
    FArr<double, 2> C(C_p, NB, Dim(1, 0));
    FArr<double, 2> W(W_p, NB, Dim(1, 0));
    FArr<double, 1> BASNOC(BASNOC_p, Dim(1, 0));
    i64 I_{};
    i64 J{};
    if (MSIZE <= NBASIS * NBASIS) ABORT0(lit("BASLOW 001"));
    for (I_ = 1; I_ <= NB; ++I_) {
        for (J = 1; J <= NBASIS; ++J) {
            W(I_, J) = B(J, I_);
        }
    }
    MATMUL2(NB, NBASIS, NBASIS, W.ptr(), S.ptr(), C.ptr());
    MATMUL2(NB, NBASIS, NA, C.ptr(), A.ptr(), BASNOC.ptr());
    return;
}

void PROJEC(i64& __restrict__ NBASIS, i64& __restrict__ NA, i64& __restrict__ NB, double* __restrict__ S_p, double* __restrict__ A_p, double* __restrict__ B_p, double* __restrict__ C_p, double* __restrict__ W_p) {
    FArr<double, 2> S(S_p, NBASIS, NBASIS);
    FArr<double, 2> A(A_p, NBASIS, NA);
    FArr<double, 2> B(B_p, NBASIS, NB);
    FArr<double, 2> C(C_p, NBASIS, Dim(1, 0));
    FArr<double, 2> W(W_p, NB, Dim(1, 0));
    i64 I_{};
    i64 J{};
    for (I_ = 1; I_ <= NB; ++I_) {
        for (J = 1; J <= NBASIS; ++J) {
            W(I_, J) = B(J, I_);
        }
    }
    MATMUL2(NBASIS, NB, NBASIS, B.ptr(), W.ptr(), C.ptr());
    MATMUL2(NBASIS, NBASIS, NBASIS, C.ptr(), S.ptr(), W.ptr());
    MATMUL2(NBASIS, NBASIS, NA, W.ptr(), A.ptr(), C.ptr());
    for (I_ = 1; I_ <= NA; ++I_) {
        for (J = 1; J <= NBASIS; ++J) {
            A(J, I_) = C(J, I_);
        }
    }
    return;
}

void LOWD(i64& __restrict__ M, i64& __restrict__ NA, double* __restrict__ S0_p, double* __restrict__ A_p, double* __restrict__ SA_p, double* __restrict__ V_p, double* __restrict__ W_p, i64& __restrict__ IERR) {
    constexpr double EPS = -1.0e-12;
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    FArr<double, 2> S0(S0_p, M, M);
    FArr<double, 2> A(A_p, M, NA);
    FArr<double, 2> SA(SA_p, NA, NA);
    FArr<double, 2> V(V_p, NA, M);
    FArr<double, 2> W(W_p, M, Dim(1, 0));
    double D_s[5000];
    FArr<double, 1> D(D_s, 5000);
    i64 I_{};
    i64 J{};
    i64 K{};
    i64 KX{};
    double DK{};
    IERR = 0;
    if (M > 5000) {
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit("M.GT.5000");
        }
        IERR = 1;
        return;
    }
    if (NA == 1) {
        for (I_ = 1; I_ <= M; ++I_) {
            V(1, I_) = A(I_, 1);
        }
        return;
    }
    if (NA > M) {
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit("NA.GT.M");
            iow_ << NA;
            iow_ << M;
        }
        IERR = 1;
    }
    if (NA <= 0) return;
    for (I_ = 1; I_ <= M; ++I_) {
        for (J = 1; J <= NA; ++J) {
            V(J, I_) = A(I_, J);
        }
    }
    MATMUL2(M, M, NA, S0.ptr(), A.ptr(), W.ptr());
    MATMUL2(NA, M, NA, V.ptr(), W.ptr(), SA.ptr());
    DIAG(SA.ptr(), V.ptr(), D.ptr(), NA, NA);
    for (I_ = 1; I_ <= NA; ++I_) {
        for (J = 1; J <= NA; ++J) {
            SA(I_, J) = 0.0e0;
        }
    }
    for (K = 1; K <= NA; ++K) {
        if (D(K) <= EPS) {
            {
                Out iow_(IOUTVB, nullptr, nullptr);
                iow_ << lit("NA,K =");
                iow_ << NA;
                iow_ << K;
            }
            {
                Out iow_(IOUTVB, nullptr, nullptr);
                iow_ << lit("D(K)=");
                { i64 hi225_ = 10;
                for (KX = 1; KX <= hi225_; ++KX) {
                    iow_ << D(KX);
                }
                }
            }
            {
                Out iow_(IOUTVB, nullptr, nullptr);
                iow_ << lit("NEGATIVE EIGENVALUES OF S MATRIX D=");
                iow_ << D(K);
            }
            IERR = 1;
            return;
        }
        DK = 1.0e0 / std::sqrt(f_abs(D(K)));
        for (I_ = 1; I_ <= NA; ++I_) {
            for (J = 1; J <= NA; ++J) {
                SA(I_, J) = SA(I_, J) + V(I_, K) * V(J, K) * DK;
            }
        }
    }
    MATMUL2(M, NA, NA, A.ptr(), SA.ptr(), V.ptr());
    return;
}

void SHALFMAT(i64& __restrict__ M, double* __restrict__ S_p, double* __restrict__ SHM_p, double* __restrict__ SM_p, double* __restrict__ W_p, double* __restrict__ V_p) {
    constexpr double EPS = -1.0e-12;
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    FArr<double, 2> S(S_p, M, M);
    FArr<double, 2> SHM(SHM_p, M, M);
    FArr<double, 1> SM(SM_p, M);
    FArr<double, 2> W(W_p, M, M);
    FArr<double, 2> V(V_p, M, M);
    i64 I_{};
    i64 J{};
    i64 K{};
    double D_s[5000];
    FArr<double, 1> D(D_s, 5000);
    double DK{};
    if (M > 5000) ABORT0(lit("INVERSE01 "));
    if (M <= 0) return;
    for (I_ = 1; I_ <= M; ++I_) {
        for (J = 1; J <= M; ++J) {
            W(J, I_) = S(I_, J);
        }
    }
    DIAG(W.ptr(), V.ptr(), D.ptr(), M, M);
    { const i64 hi226_ = M;
      for (K = 1; K <= hi226_; ++K) {
        if (D(K) <= EPS) {
            {
                Out iow_(IOUTVB, nullptr, nullptr);
                iow_ << lit("M =");
                iow_ << M;
            }
            {
                Out iow_(IOUTVB, nullptr, nullptr);
                iow_ << lit("NEGATIVE EIGENVALUES OF S MATRIX D=");
                iow_ << D(K);
            }
            ABORT0(lit("SHALFMAT01"));
        }
    }
    }
    for (I_ = 1; I_ <= M; ++I_) {
        for (J = 1; J <= M; ++J) {
            SHM(I_, J) = 0.0e0;
        }
    }
    for (K = 1; K <= M; ++K) {
        DK = 1.0e0 / f_abs(D(K));
        for (I_ = 1; I_ <= M; ++I_) {
            for (J = 1; J <= M; ++J) {
                SHM(I_, J) = SHM(I_, J) + V(I_, K) * V(J, K) * DK;
            }
        }
    }
    for (K = 1; K <= M; ++K) {
        SM(K) = SHM(K, K);
    }
    for (I_ = 1; I_ <= M; ++I_) {
        for (J = 1; J <= M; ++J) {
            SHM(I_, J) = 0.0e0;
        }
    }
    for (K = 1; K <= M; ++K) {
        DK = std::sqrt(f_abs(D(K)));
        for (I_ = 1; I_ <= M; ++I_) {
            for (J = 1; J <= M; ++J) {
                SHM(I_, J) = SHM(I_, J) + V(I_, K) * V(J, K) * DK;
            }
        }
    }
    return;
}

void GETSPH(i64& __restrict__ M, char* BFLABE_p, double* __restrict__ S_p, double* __restrict__ BASSPH_p, double* __restrict__ BASNSH_p, double* __restrict__ W_p, i64& __restrict__ NSHBAS) {
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    CArr<1> BFLABE(BFLABE_p, 12, M);
    FArr<double, 2> S(S_p, M, M);
    FArr<double, 2> BASSPH(BASSPH_p, M, Dim(1, 0));
    FArr<double, 2> BASNSH(BASNSH_p, M, Dim(1, 0));
    FArr<double, 1> W(W_p, Dim(1, 0));
    char BTEMP_s[12];
    FStr BTEMP(BTEMP_s, 12);
    BTEMP.fill();
    double DCS_s[30];
    FArr<double, 2> DCS(DCS_s, 6, 5);
    double FCS_s[70];
    FArr<double, 2> FCS(FCS_s, 10, 7);
    double GCS_s[135];
    FArr<double, 2> GCS(GCS_s, 15, 9);
    double DENMF3{};
    double DENMF21{};
    double DENMG4{};
    double DENMG31{};
    double DENMG22{};
    double DENMG211{};
    i64 I_{};
    i64 J{};
    i64 MSPHHAR{};
    i64 K{};
    i64 MSHBAS{};
    i64 NB{};
    i64 IM{};
    static const char FMT_100[] = "(\" THE SPHER DIRECTIVE IS NOT SUPPORTED FOR h AND i \", \"BASIS FUNCTIONS\"/,\" USE THE GAUSSIAN/VB2000 VERSION, AS \", \"THIS IS MUCH MORE EFFICIENT\",/)";
    DENMF3 = 3.8729833462074170e0;
    DENMF21 = 1.7320508075688772e0;
    DENMG4 = 10.2469507659595980e0;
    DENMG31 = 3.8729833462074170e0;
    DENMG22 = 3.0000000000000000e0;
    DENMG211 = 1.7320508075688772e0;
    for (I_ = 1; I_ <= 5; ++I_) {
        for (J = 1; J <= 6; ++J) {
            DCS(J, I_) = 0.0e0;
        }
    }
    for (I_ = 1; I_ <= 7; ++I_) {
        for (J = 1; J <= 10; ++J) {
            FCS(J, I_) = 0.0e0;
        }
    }
    for (I_ = 1; I_ <= 9; ++I_) {
        for (J = 1; J <= 15; ++J) {
            GCS(J, I_) = 0.0e0;
        }
    }
    DCS(4, 1) = 1.0e0;
    DCS(5, 2) = 1.0e0;
    DCS(6, 3) = 1.0e0;
    DCS(1, 4) = -1.0e0;
    DCS(2, 4) = -1.0e0;
    DCS(3, 4) = 2.0e0;
    DCS(1, 5) = 1.0e0;
    DCS(2, 5) = -1.0e0;
    FCS(3, 1) = 2.0e0 * DENMF3;
    FCS(5, 1) = -(3.0e0 * DENMF21);
    FCS(7, 1) = -(3.0e0 * DENMF21);
    FCS(4, 2) = 3.0e0 * DENMF21;
    FCS(2, 2) = -DENMF3;
    FCS(6, 3) = -(3.0e0 * DENMF21);
    FCS(1, 3) = DENMF3;
    FCS(5, 4) = DENMF21;
    FCS(7, 4) = -DENMF21;
    FCS(10, 5) = 1.0e0;
    FCS(9, 6) = 4.0e0 * DENMF21;
    FCS(4, 6) = -DENMF21;
    FCS(2, 6) = -DENMF3;
    FCS(8, 7) = 4.0e0 * DENMF21;
    FCS(6, 7) = -DENMF21;
    FCS(1, 7) = -DENMF3;
    GCS(1, 1) = 3.0e0 * DENMG4;
    GCS(2, 1) = 3.0e0 * DENMG4;
    GCS(3, 1) = 8.0e0 * DENMG4;
    GCS(10, 1) = 6.0e0 * DENMG22;
    GCS(11, 1) = -(2.4e1 * DENMG22);
    GCS(12, 1) = -(2.4e1 * DENMG22);
    GCS(5, 2) = -(3.0e0 * DENMG31);
    GCS(8, 2) = 4.0e0 * DENMG31;
    GCS(14, 2) = -(3.0e0 * DENMG211);
    GCS(7, 3) = -(3.0e0 * DENMG31);
    GCS(9, 3) = 4.0e0 * DENMG31;
    GCS(13, 3) = -(3.0e0 * DENMG211);
    GCS(1, 4) = -DENMG4;
    GCS(2, 4) = DENMG4;
    GCS(11, 4) = 6.0e0 * DENMG22;
    GCS(12, 4) = -(6.0e0 * DENMG22);
    GCS(4, 5) = -DENMG31;
    GCS(6, 5) = -DENMG31;
    GCS(15, 5) = 6.0e0 * DENMG211;
    GCS(5, 6) = DENMG31;
    GCS(14, 6) = -(3.0e0 * DENMG211);
    GCS(7, 7) = DENMG31;
    GCS(13, 7) = -(3.0e0 * DENMG211);
    GCS(1, 8) = DENMG4;
    GCS(2, 8) = DENMG4;
    GCS(10, 8) = -(6.0e0 * DENMG22);
    GCS(4, 9) = DENMG31;
    GCS(6, 9) = -DENMG31;
    for (I_ = 1; I_ <= M; ++I_) {
        for (J = 1; J <= M; ++J) {
            BASSPH(J, I_) = 0.0e0;
        }
    }
    MSPHHAR = 0;
    { const i64 hi227_ = M;
      for (I_ = 1; I_ <= hi227_; ++I_) {
        BTEMP.assign(BFLABE(I_));
        if ((fcmp(sub(BTEMP, 10, 12), lit("  s")) == 0) || (fcmp(sub(BTEMP, 10, 12), lit("  x")) == 0) || (fcmp(sub(BTEMP, 10, 12), lit("  y")) == 0) || (fcmp(sub(BTEMP, 10, 12), lit("  z")) == 0)) {
            MSPHHAR = MSPHHAR + 1;
            BASSPH(I_, MSPHHAR) = 1.0e0;
        } else if ((fcmp(sub(BTEMP, 10, 12), lit(" xx")) == 0)) {
            MSPHHAR = MSPHHAR + 1;
            for (K = 1; K <= 6; ++K) {
                BASSPH(I_ + K - 1, MSPHHAR) = DCS(K, 1);
            }
        } else if ((fcmp(sub(BTEMP, 10, 12), lit(" yy")) == 0)) {
            MSPHHAR = MSPHHAR + 1;
            for (K = 1; K <= 6; ++K) {
                BASSPH(I_ + K - 2, MSPHHAR) = DCS(K, 2);
            }
        } else if ((fcmp(sub(BTEMP, 10, 12), lit(" zz")) == 0)) {
            MSPHHAR = MSPHHAR + 1;
            for (K = 1; K <= 6; ++K) {
                BASSPH(I_ + K - 3, MSPHHAR) = DCS(K, 3);
            }
        } else if ((fcmp(sub(BTEMP, 10, 12), lit(" xy")) == 0)) {
            MSPHHAR = MSPHHAR + 1;
            for (K = 1; K <= 6; ++K) {
                BASSPH(I_ + K - 4, MSPHHAR) = DCS(K, 4);
            }
        } else if ((fcmp(sub(BTEMP, 10, 12), lit(" xz")) == 0)) {
            MSPHHAR = MSPHHAR + 1;
            for (K = 1; K <= 6; ++K) {
                BASSPH(I_ + K - 5, MSPHHAR) = DCS(K, 5);
            }
        } else if ((fcmp(sub(BTEMP, 10, 12), lit(" yz")) == 0)) {
        } else if ((fcmp(sub(BTEMP, 9, 12), lit(" xxx")) == 0)) {
            MSPHHAR = MSPHHAR + 1;
            for (K = 1; K <= 10; ++K) {
                BASSPH(I_ + K - 1, MSPHHAR) = FCS(K, 1);
            }
        } else if ((fcmp(sub(BTEMP, 9, 12), lit(" yyy")) == 0)) {
            MSPHHAR = MSPHHAR + 1;
            for (K = 1; K <= 10; ++K) {
                BASSPH(I_ + K - 2, MSPHHAR) = FCS(K, 2);
            }
        } else if ((fcmp(sub(BTEMP, 9, 12), lit(" zzz")) == 0)) {
            MSPHHAR = MSPHHAR + 1;
            for (K = 1; K <= 10; ++K) {
                BASSPH(I_ + K - 3, MSPHHAR) = FCS(K, 3);
            }
        } else if ((fcmp(sub(BTEMP, 9, 12), lit(" xxy")) == 0)) {
            MSPHHAR = MSPHHAR + 1;
            for (K = 1; K <= 10; ++K) {
                BASSPH(I_ + K - 4, MSPHHAR) = FCS(K, 4);
            }
        } else if ((fcmp(sub(BTEMP, 9, 12), lit(" xxz")) == 0)) {
            MSPHHAR = MSPHHAR + 1;
            for (K = 1; K <= 10; ++K) {
                BASSPH(I_ + K - 5, MSPHHAR) = FCS(K, 5);
            }
        } else if ((fcmp(sub(BTEMP, 9, 12), lit(" yyx")) == 0)) {
            MSPHHAR = MSPHHAR + 1;
            for (K = 1; K <= 10; ++K) {
                BASSPH(I_ + K - 6, MSPHHAR) = FCS(K, 6);
            }
        } else if ((fcmp(sub(BTEMP, 9, 12), lit(" yyz")) == 0)) {
            MSPHHAR = MSPHHAR + 1;
            for (K = 1; K <= 10; ++K) {
                BASSPH(I_ + K - 7, MSPHHAR) = FCS(K, 7);
            }
        } else if ((fcmp(sub(BTEMP, 9, 12), lit(" zzx")) == 0) || (fcmp(sub(BTEMP, 9, 12), lit(" zzy")) == 0) || (fcmp(sub(BTEMP, 9, 12), lit(" xyz")) == 0)) {
        } else if ((fcmp(sub(BTEMP, 8, 12), lit(" xxxx")) == 0)) {
            MSPHHAR = MSPHHAR + 1;
            for (K = 1; K <= 15; ++K) {
                BASSPH(I_ + K - 1, MSPHHAR) = GCS(K, 1);
            }
        } else if ((fcmp(sub(BTEMP, 8, 12), lit(" yyyy")) == 0)) {
            MSPHHAR = MSPHHAR + 1;
            for (K = 1; K <= 15; ++K) {
                BASSPH(I_ + K - 2, MSPHHAR) = GCS(K, 2);
            }
        } else if ((fcmp(sub(BTEMP, 8, 12), lit(" zzzz")) == 0)) {
            MSPHHAR = MSPHHAR + 1;
            for (K = 1; K <= 15; ++K) {
                BASSPH(I_ + K - 3, MSPHHAR) = GCS(K, 3);
            }
        } else if ((fcmp(sub(BTEMP, 8, 12), lit(" xxxy")) == 0)) {
            MSPHHAR = MSPHHAR + 1;
            for (K = 1; K <= 15; ++K) {
                BASSPH(I_ + K - 4, MSPHHAR) = GCS(K, 4);
            }
        } else if ((fcmp(sub(BTEMP, 8, 12), lit(" xxxz")) == 0)) {
            MSPHHAR = MSPHHAR + 1;
            for (K = 1; K <= 15; ++K) {
                BASSPH(I_ + K - 5, MSPHHAR) = GCS(K, 5);
            }
        } else if ((fcmp(sub(BTEMP, 8, 12), lit(" yyyx")) == 0)) {
            MSPHHAR = MSPHHAR + 1;
            for (K = 1; K <= 15; ++K) {
                BASSPH(I_ + K - 6, MSPHHAR) = GCS(K, 6);
            }
        } else if ((fcmp(sub(BTEMP, 8, 12), lit(" yyyz")) == 0)) {
            MSPHHAR = MSPHHAR + 1;
            for (K = 1; K <= 15; ++K) {
                BASSPH(I_ + K - 7, MSPHHAR) = GCS(K, 7);
            }
        } else if ((fcmp(sub(BTEMP, 8, 12), lit(" zzzx")) == 0)) {
            MSPHHAR = MSPHHAR + 1;
            for (K = 1; K <= 15; ++K) {
                BASSPH(I_ + K - 8, MSPHHAR) = GCS(K, 8);
            }
        } else if ((fcmp(sub(BTEMP, 8, 12), lit(" zzzy")) == 0)) {
            MSPHHAR = MSPHHAR + 1;
            for (K = 1; K <= 15; ++K) {
                BASSPH(I_ + K - 9, MSPHHAR) = GCS(K, 9);
            }
        } else if ((fcmp(sub(BTEMP, 8, 12), lit(" xxyy")) == 0) || (fcmp(sub(BTEMP, 8, 12), lit(" xxzz")) == 0) || (fcmp(sub(BTEMP, 8, 12), lit(" yyzz")) == 0) || (fcmp(sub(BTEMP, 8, 12), lit(" xxyz")) == 0) || (fcmp(sub(BTEMP, 8, 12), lit(" yyxz")) == 0) || (fcmp(sub(BTEMP, 8, 12), lit(" zzxy")) == 0)) {
        } else if ((fcmp(sub(BTEMP, 8, 12), lit("xxxxx")) == 0) || (fcmp(sub(BTEMP, 8, 12), lit("   6x")) == 0)) {
            {
                Out iow_(IOUTVB, FMT_100, nullptr);
            }
            ABORT0(lit("GETSPH0001"));
        } else {
            MSPHHAR = MSPHHAR + 1;
            BASSPH(I_, MSPHHAR) = 1.0e0;
        }
    }
    }
    MSHBAS = MSPHHAR;
    SHMIDT2(M, MSHBAS, BASSPH.ptr(), S.ptr(), NB, W.ptr());
    if (MSHBAS != NB) ABORT0(lit("GETSPH0002"));
    NSHBAS = M - NB;
    for (I_ = 1; I_ <= MSHBAS; ++I_) {
        IM = (I_ - 1) * M;
        for (J = 1; J <= M; ++J) {
            BASSPH(J, I_) = W(IM + J);
        }
    }
    for (I_ = 1; I_ <= NSHBAS; ++I_) {
        for (J = 1; J <= M; ++J) {
            BASNSH(J, I_) = VBRAND(lv<i64>(0));
        }
    }
    ORTHAB(M, MSHBAS, NSHBAS, S.ptr(), BASSPH.ptr(), BASNSH.ptr(), W.ptr());
    SHMIDT2(M, NSHBAS, BASNSH.ptr(), S.ptr(), NB, W.ptr());
    for (I_ = 1; I_ <= NSHBAS; ++I_) {
        IM = (I_ - 1) * M;
        for (J = 1; J <= M; ++J) {
            BASNSH(J, I_) = W(IM + J);
        }
    }
    return;
}

void COUNTNSP(i64& __restrict__ M, char* BFLABE_p, i64& __restrict__ NSHBAS) {
    CArr<1> BFLABE(BFLABE_p, 12, M);
    char BTEMP_s[12];
    FStr BTEMP(BTEMP_s, 12);
    BTEMP.fill();
    i64 I_{};
    NSHBAS = 0;
    for (I_ = 1; I_ <= M; ++I_) {
        BTEMP.assign(BFLABE(I_));
        if ((fcmp(sub(BTEMP, 10, 12), lit(" xx")) == 0)) {
            NSHBAS = NSHBAS + 1;
        } else if ((fcmp(sub(BTEMP, 9, 12), lit(" xxx")) == 0)) {
            NSHBAS = NSHBAS + 3;
        } else if ((fcmp(sub(BTEMP, 8, 12), lit(" xxxx")) == 0)) {
            NSHBAS = NSHBAS + 6;
        }
    }
    return;
}

void ORTHAB(i64& __restrict__ M, i64& __restrict__ NA, i64& __restrict__ NB, double* __restrict__ S0_p, double* __restrict__ A_p, double* __restrict__ B_p, double* __restrict__ W_p) {
    FArr<double, 2> S0(S0_p, M, M);
    FArr<double, 2> A(A_p, M, Dim(1, 0));
    FArr<double, 2> B(B_p, M, Dim(1, 0));
    FArr<double, 2> W(W_p, M, M);
    double D_s[5000];
    FArr<double, 1> D(D_s, 5000);
    i64 I_{};
    i64 J{};
    i64 K{};
    double SUM{};
    if (M > 5000) ABORT0(lit("ORTHAB01  "));
    if (NA <= 0 || NB <= 0) return;
    for (I_ = 1; I_ <= NA; ++I_) {
        for (J = 1; J <= M; ++J) {
            W(J, I_) = A(J, I_);
        }
    }
    SHMIDT(M, NA, W.ptr(), S0.ptr());
    for (I_ = 1; I_ <= NB; ++I_) {
        for (J = 1; J <= M; ++J) {
            D(J) = 0.0e0;
            for (K = 1; K <= M; ++K) {
                D(J) = D(J) + S0(K, J) * B(K, I_);
            }
        }
        for (J = 1; J <= NA; ++J) {
            SUM = 0.0e0;
            for (K = 1; K <= M; ++K) {
                SUM = SUM + D(K) * W(K, J);
            }
            for (K = 1; K <= M; ++K) {
                B(K, I_) = B(K, I_) - SUM * W(K, J);
            }
        }
    }
    return;
}

void SETNORB(i64& __restrict__ M, i64& __restrict__ NSUB, i64* __restrict__ MLORBIT_p, i64* __restrict__ MNORBIT_p, double* __restrict__ BASIS_p, double* __restrict__ S0_p, double* __restrict__ B_p, double* __restrict__ W_p) {
    FArr<i64, 1> MLORBIT(MLORBIT_p, Dim(1, 0));
    FArr<i64, 1> MNORBIT(MNORBIT_p, Dim(1, 0));
    FArr<double, 2> BASIS(BASIS_p, M, Dim(1, 0));
    FArr<double, 2> S0(S0_p, M, M);
    FArr<double, 2> B(B_p, M, Dim(1, 0));
    FArr<double, 2> W(W_p, M, Dim(1, 0));
    i64 NAT{};
    i64 NBT{};
    i64 I_{};
    i64 NA{};
    i64 NB{};
    i64 J{};
    i64 K{};
    if (M > 5000) ABORT0(lit("SETNORB001"));
    NAT = 0;
    NBT = 0;
    { const i64 hi228_ = NSUB;
      for (I_ = 1; I_ <= hi228_; ++I_) {
        NA = MLORBIT(I_);
        SHMIDT2(M, NA, &BASIS(1, NAT + 1), S0.ptr(), NB, W.ptr());
        for (J = 1; J <= NB; ++J) {
            NBT = NBT + 1;
            for (K = 1; K <= M; ++K) {
                B(K, NBT) = W(K, J);
            }
        }
        NAT = NAT + MLORBIT(I_);
        MNORBIT(I_) = NB;
    }
    }
    return;
}

void SETNORB2(i64& __restrict__ M, i64& __restrict__ NSUB, i64* __restrict__ MLORBIT_p, i64* __restrict__ MNORBIT_p, double* __restrict__ BASIS_p, double* __restrict__ S0_p, double* __restrict__ B_p, double* __restrict__ W_p) {
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    FArr<i64, 1> MLORBIT(MLORBIT_p, Dim(1, 0));
    FArr<i64, 1> MNORBIT(MNORBIT_p, Dim(1, 0));
    FArr<double, 2> BASIS(BASIS_p, M, Dim(1, 0));
    FArr<double, 2> S0(S0_p, M, M);
    FArr<double, 2> B(B_p, M, Dim(1, 0));
    FArr<double, 2> W(W_p, M, Dim(1, 0));
    i64 NAT{};
    i64 NBT{};
    i64 I_{};
    i64 NA{};
    i64 NB{};
    i64 J{};
    i64 K{};
    i64 NVIR{};
    if (M > 5000) ABORT0(lit("SETNORB001"));
    NAT = 0;
    NBT = 0;
    { const i64 hi229_ = NSUB;
      for (I_ = 1; I_ <= hi229_; ++I_) {
        NA = MLORBIT(I_);
        SHMIDT2(M, NA, &BASIS(1, NAT + 1), S0.ptr(), NB, W.ptr());
        for (J = 1; J <= NB; ++J) {
            NBT = NBT + 1;
            for (K = 1; K <= M; ++K) {
                B(K, NBT) = W(K, J);
            }
        }
        NAT = NAT + MLORBIT(I_);
        if (MNORBIT(I_) != NB) {
            {
                Out iow_(IOUTVB, nullptr, nullptr);
                iow_ << lit("I, NB, MNORBIT =");
                iow_ << I_;
                iow_ << NB;
                iow_ << MNORBIT(I_);
            }
        }
    }
    }
    NVIR = M - NBT;
    MLORBIT(NSUB + 1) = NVIR;
    MNORBIT(NSUB + 1) = NVIR;
    NA = NVIR;
    if (NVIR < 1) goto L400;
    SHMIDT2(M, NA, &BASIS(1, NAT + 1), S0.ptr(), NB, W.ptr());
    for (J = 1; J <= NB; ++J) {
        NBT = NBT + 1;
        for (K = 1; K <= M; ++K) {
            B(K, NBT) = W(K, J);
        }
    }
    if (NB != NVIR) ABORT0(lit("SETNORB202"));
    L400:;
    return;
}

void SHMIDT(i64& __restrict__ M, i64& __restrict__ NA, double* __restrict__ A_p, double* __restrict__ S0_p) {
    constexpr double EPS = f_pow(10.0e0, (-10));
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    FArr<double, 2> A(A_p, M, Dim(1, 0));
    FArr<double, 2> S0(S0_p, M, M);
    double D_s[5000];
    FArr<double, 1> D(D_s, 5000);
    double SUM{};
    i64 L{};
    i64 K{};
    i64 I_{};
    i64 J{};
    if (M > 5000) ABORT0(lit("SCHMIDT01 "));
    if (NA <= 0) return;
    SUM = 0.0e0;
    for (L = 1; L <= M; ++L) {
        for (K = 1; K <= M; ++K) {
            SUM = SUM + A(K, 1) * S0(K, L) * A(L, 1);
        }
    }
    SUM = std::sqrt(SUM);
    for (I_ = 1; I_ <= M; ++I_) {
        A(I_, 1) = A(I_, 1) / SUM;
    }
    for (I_ = 2; I_ <= NA; ++I_) {
        for (J = 1; J <= M; ++J) {
            D(J) = 0.0e0;
            for (K = 1; K <= M; ++K) {
                D(J) = D(J) + S0(K, J) * A(K, I_);
            }
        }
        for (J = 1; J <= I_ - 1; ++J) {
            SUM = 0.0e0;
            for (K = 1; K <= M; ++K) {
                SUM = SUM + D(K) * A(K, J);
            }
            for (K = 1; K <= M; ++K) {
                A(K, I_) = A(K, I_) - SUM * A(K, J);
            }
        }
        SUM = 0.0e0;
        for (L = 1; L <= M; ++L) {
            for (K = 1; K <= M; ++K) {
                SUM = SUM + A(K, I_) * S0(K, L) * A(L, I_);
            }
        }
        SUM = std::sqrt(SUM);
        if (SUM < EPS) {
            {
                Out iow_(IOUTVB, nullptr, nullptr);
                iow_ << lit("WARNING: SUM<EPS in SCHMIDT");
            }
        }
        for (J = 1; J <= M; ++J) {
            A(J, I_) = A(J, I_) / SUM;
        }
    }
    return;
}

void SHMIDT2(i64& __restrict__ M, i64& __restrict__ NA, double* __restrict__ A_p, double* __restrict__ S0_p, i64& __restrict__ NB, double* __restrict__ B_p) {
    constexpr double EPS = 1.0e-8;
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    FArr<double, 2> A(A_p, M, Dim(1, 0));
    FArr<double, 2> S0(S0_p, M, M);
    FArr<double, 2> B(B_p, M, Dim(1, 0));
    double D_s[5000];
    FArr<double, 1> D(D_s, 5000);
    i64 I_{};
    i64 NB1{};
    i64 J{};
    i64 K{};
    double SUM{};
    i64 L{};
    if (M > 5000) ABORT0(lit("SCHMIDT01 "));
    if (NA <= 0) return;
    NB = 0;
    for (I_ = 1; I_ <= NA; ++I_) {
        NB1 = NB + 1;
        for (J = 1; J <= M; ++J) {
            D(J) = 0.0e0;
            B(J, NB1) = A(J, I_);
            for (K = 1; K <= M; ++K) {
                D(J) = D(J) + S0(K, J) * A(K, I_);
            }
        }
        for (J = 1; J <= NB; ++J) {
            SUM = 0.0e0;
            for (K = 1; K <= M; ++K) {
                SUM = SUM + D(K) * B(K, J);
            }
            for (K = 1; K <= M; ++K) {
                B(K, NB1) = B(K, NB1) - SUM * B(K, J);
            }
        }
        SUM = 0.0e0;
        for (L = 1; L <= M; ++L) {
            for (K = 1; K <= M; ++K) {
                SUM = SUM + B(K, NB1) * S0(K, L) * B(L, NB1);
            }
        }
        SUM = std::sqrt(SUM);
        if (SUM < EPS) {
            {
                Out iow_(IOUTVB, nullptr, nullptr);
                iow_ << lit("LINEAR DEPENDENT VECTOR IDENTIFIED");
            }
        } else {
            for (J = 1; J <= M; ++J) {
                B(J, NB1) = B(J, NB1) / SUM;
            }
            for (J = 1; J <= M; ++J) {
                D(J) = 0.0e0;
                for (K = 1; K <= M; ++K) {
                    D(J) = D(J) + S0(K, J) * B(K, NB1);
                }
            }
            for (J = 1; J <= NB; ++J) {
                SUM = 0.0e0;
                for (K = 1; K <= M; ++K) {
                    SUM = SUM + D(K) * B(K, J);
                }
                for (K = 1; K <= M; ++K) {
                    B(K, NB1) = B(K, NB1) - SUM * B(K, J);
                }
            }
            SUM = 0.0e0;
            for (L = 1; L <= M; ++L) {
                for (K = 1; K <= M; ++K) {
                    SUM = SUM + B(K, NB1) * S0(K, L) * B(L, NB1);
                }
            }
            SUM = std::sqrt(SUM);
            for (J = 1; J <= M; ++J) {
                B(J, NB1) = B(J, NB1) / SUM;
            }
            NB = NB1;
        }
    }
    return;
}

void TRANN2E(i64& __restrict__ M, i64& __restrict__ NA, i64& __restrict__ NB, double* __restrict__ G0_p, double* __restrict__ A_p, double* __restrict__ P_p, double* __restrict__ W_p, double* __restrict__ PSQ_p, i64& __restrict__ LBUFF, i64& __restrict__ IOUT2E) {
    constexpr i64 NEXTRA = 20;
    FArr<i64, 1> IA(cb_IAA.IA, 100000L);
    FArr<double, 1> G0(G0_p, Dim(1, 0));
    FArr<double, 2> A(A_p, M, M);
    FArr<double, 2> P(P_p, M, M);
    FArr<double, 1> W(W_p, Dim(1, 0));
    FArr<double, 1> PSQ(PSQ_p, Dim(1, 0));
    double DC1_s[2047];
    FArr<double, 1> DC1(DC1_s, 2047);
    static double GW_s[10000];
    FArr<double, 1> GW(GW_s, 10000);
    static i64 IJKLW_s[10000];
    FArr<i64, 1> IJKLW(IJKLW_s, 10000);
    i64 MSQ{};
    i64 NAB{};
    i64 IJKLS{};
    i64 L{};
    i64 IJ{};
    i64 IAIJ{};
    i64 K1{};
    i64 LL{};
    i64 K{};
    double XX{};
    i64 KK{};
    i64 KX{};
    i64 K1JJ{};
    i64 K2{};
    i64 J1{};
    i64 J2{};
    i64 J{};
    i64 II{};
    i64 I_{};
    i64 KKK{};
    MSQ = M * (M + 1) / 2;
    if (MSQ > 100000L || NA + NB > M + NEXTRA) ABORT0(lit("TRAN2E0001"));
    if (LBUFF > 4095) ABORT0(lit("TRAN2E0002"));
    NAB = NA + NB;
    IJKLS = 0;
    { const i64 hi230_ = NA;
      for (L = 1; L <= hi230_; ++L) {
        { const i64 hi231_ = MSQ;
          for (IJ = 1; IJ <= hi231_; ++IJ) {
            IAIJ = IA(IJ);
            for (K1 = 1; K1 <= IJ; ++K1) {
                PSQ(K1) = G0(IAIJ + K1);
            }
            for (K1 = IJ + 1; K1 <= MSQ; ++K1) {
                PSQ(K1) = G0(IA(K1) + IJ);
            }
            MALTSQ(M, MSQ, PSQ.ptr(), DC1.ptr(), &A(1, L));
            LL = L;
            for (K = LL; K <= NAB; ++K) {
                XX = 0.0e0;
                KK = K;
                for (KX = 1; KX <= M; ++KX) {
                    XX = XX + DC1(KX) * A(KX, KK);
                }
                W((K - 1) * IA(M + 1) + IJ) = XX;
            }
        }
        }
        for (K = LL; K <= NAB; ++K) {
            KK = (K - 1) * MSQ;
            for (K1 = 1; K1 <= M; ++K1) {
                K1JJ = IA(K1) + KK;
                for (K2 = 1; K2 <= K1; ++K2) {
                    P(K2, K1) = W(K1JJ + K2);
                }
                K1JJ = K1 + KK;
                for (K2 = K1 + 1; K2 <= M; ++K2) {
                    P(K2, K1) = W(IA(K2) + K1JJ);
                }
            }
            J1 = 1;
            J2 = NAB;
            if (K > NA) J2 = NA;
            for (J = J1; J <= J2; ++J) {
                MALTID(M, P.ptr(), DC1.ptr(), &A(1, J));
                II = J;
                if (K > J) II = K;
                if (J < L) II = K + 1;
                for (I_ = II; I_ <= NAB; ++I_) {
                    XX = 0.0e0;
                    for (KX = 1; KX <= M; ++KX) {
                        XX = XX + DC1(KX) * A(KX, I_);
                    }
                    IJKLS = IJKLS + 1;
                    IJKLW(IJKLS) = IJKLGX(I_, J, K, L);
                    GW(IJKLS) = XX;
                    if (IJKLS >= LBUFF) {
                        {
                            UOut iow_(IOUT2E, -1, nullptr);
                            { i64 hi232_ = LBUFF;
                            for (KKK = 1; KKK <= hi232_; ++KKK) {
                                iow_ << IJKLW(KKK);
                                iow_ << GW(KKK);
                            }
                            }
                        }
                        IJKLS = 0;
                    }
                }
            }
        }
    }
    }
    if (IJKLS != 0) {
        {
            UOut iow_(IOUT2E, -1, nullptr);
            { i64 hi233_ = IJKLS;
            for (KKK = 1; KKK <= hi233_; ++KKK) {
                iow_ << IJKLW(KKK);
                iow_ << GW(KKK);
            }
            }
        }
    }
    return;
}

void TRAN1E(i64& __restrict__ M, i64& __restrict__ NAB, double* __restrict__ S0_p, double* __restrict__ F0_p, double* __restrict__ A_p, double* __restrict__ P_p, double* __restrict__ W_p, double* __restrict__ PSQ_p, i64& __restrict__ IHFPO, i64& __restrict__ IOUT2E) {
    FArr<double, 1> S0(S0_p, Dim(1, 0));
    FArr<double, 1> F0(F0_p, Dim(1, 0));
    FArr<double, 1> A(A_p, Dim(1, 0));
    FArr<double, 1> P(P_p, Dim(1, 0));
    FArr<double, 1> W(W_p, Dim(1, 0));
    FArr<double, 1> PSQ(PSQ_p, Dim(1, 0));
    i64 MSQ{};
    i64 NSQ{};
    i64 I_{};
    MSQ = M * (M + 1) / 2;
    NSQ = NAB * (NAB + 1) / 2;
    if (IHFPO == 1) {
        FKENGI(W.ptr(), PSQ.ptr(), M, lv<i64>(1));
        for (I_ = 1; I_ <= MSQ; ++I_) {
            F0(I_) = W(I_) + F0(I_);
        }
    }
    MATRAN(M, NAB, A.ptr(), P.ptr(), F0.ptr(), W.ptr());
    for (I_ = 1; I_ <= NSQ; ++I_) {
        F0(I_) = W(I_);
    }
    MATRAN(M, NAB, A.ptr(), P.ptr(), S0.ptr(), W.ptr());
    for (I_ = 1; I_ <= NSQ; ++I_) {
        S0(I_) = W(I_);
    }
    {
        UOut iow_(IOUT2E, -1, nullptr);
        { i64 hi234_ = NSQ;
        for (I_ = 1; I_ <= hi234_; ++I_) {
            iow_ << S0(I_);
        }
        }
    }
    {
        UOut iow_(IOUT2E, -1, nullptr);
        { i64 hi235_ = NSQ;
        for (I_ = 1; I_ <= hi235_; ++I_) {
            iow_ << F0(I_);
        }
        }
    }
    return;
}

void TRANP2E(i64& __restrict__ NBASIS, i64& __restrict__ NORB, i64& __restrict__ NVIR, double* __restrict__ A_p, i64& __restrict__ NWRK, i64& __restrict__ LBUFF, i64& __restrict__ IOTEMPA, i64& __restrict__ IOTEMPB) {
    i64 IB_s[2000];
    FArr<i64, 1> IB(IB_s, 2000);
    static double GW_s[33334];
    FArr<double, 1> GW(GW_s, 33334L);
    static i64 IJKLW_s[33334];
    FArr<i64, 1> IJKLW(IJKLW_s, 33334L);
    i64 MSQ{};
    i64 I_{};
    i64 MORB{};
    i64 KLMX{};
    i64 NTINT{};
    i64 NWNEED{};
    i64 MINWRK{};
    i64 NGWRK{};
    i64 NG{};
    i64 NORBSTA{};
    i64 NORBSTA1{};
    i64 NGNB{};
    i64 NWORD{};
    i64 NSQ{};
    i64 NSQSTA{};
    i64 IVBO2E{};
    GW(1) = 0.0e0;
    IJKLW(1) = 0;
    if (NBASIS < 1 || NBASIS >= 2000 || NORB < 1 || NVIR < 0 ||
        NORB > 1999 || NVIR > 1999 - NORB) ABORT0(lit("TRANP2E001"));
    MSQ = NBASIS * (NBASIS + 1) / 2;
    for (I_ = 1; I_ <= NORB + 1; ++I_) {
        IB(I_) = I_ * (I_ - 1) / 2;
    }
    MORB = NORB + NVIR;
    for (I_ = NORB + 1; I_ <= MORB + 1; ++I_) {
        IB(I_) = IB(I_ - 1) + NORB;
    }
    KLMX = NORB * (NORB + 1) / 2 + NORB * NVIR;
    NTINT = KLMX * (KLMX + 1) / 2 + NORB * (NORB + 1) * NVIR * (NVIR + 1) / 4;
    NWNEED = f_max(NTINT, MSQ * NBASIS);
    if (NWNEED > NWRK) ABORT0(lit("TRANP2E000"));
    const i64 stage1 = std::min(NORB, NWRK / (NBASIS * MSQ)) * NBASIS * MSQ;
    const i64 stage2 = std::min(KLMX, NWRK / MSQ) * MSQ;
    const i64 stage3 = std::min(MORB, NWRK / (NBASIS * KLMX)) * NBASIS * KLMX;
    const i64 work_size = std::max({stage1, stage2, stage3, NTINT});
    std::vector<double> scratch(static_cast<size_t>(work_size));
    FArr<double, 2> A(A_p, NBASIS, NORB);
    FArr<double, 1> W(scratch.data(), work_size);
    MINWRK = NBASIS * MSQ;
    NGWRK = NWRK / MINWRK;
    NG = NGWRK;
    NORBSTA = 0;
    f_rewind(IOTEMPA);
    if (NGWRK < 1) ABORT0(lit("TRAN2E0002"));
    L10:;
    if (NORBSTA + NG > NORB) NG = NORB - NORBSTA;
    NORBSTA1 = NORBSTA + 1;
    NGNB = NG * NBASIS;
    TRANSP1(NBASIS, MSQ, NG, &A(1, NORBSTA1), W.ptr());
    WRT2EP1(NBASIS, MSQ, NGNB, NORBSTA, LBUFF, W.ptr(), IOTEMPA);
    NORBSTA = NORBSTA + NG;
    if (NORBSTA < NORB) goto L10;
    NWORD = 0;
    {
        UOut iow_(IOTEMPA, -1, nullptr);
        { i64 hi236_ = LBUFF;
        for (I_ = 1; I_ <= hi236_; ++I_) {
            iow_ << GW(I_);
        }
        }
        { i64 hi237_ = LBUFF * 2;
        for (I_ = 1; I_ <= hi237_; ++I_) {
            iow_ << IJKLW(I_);
        }
        }
        iow_ << NWORD;
    }
    MINWRK = MSQ;
    NGWRK = NWRK / MINWRK;
    NG = NGWRK;
    NSQ = IB(MORB + 1);
    NSQSTA = 0;
    f_rewind(IOTEMPA);
    f_rewind(IOTEMPB);
    if (NGWRK < 1) ABORT0(lit("TRAN2E0003"));
    L20:;
    if (NSQSTA + NG > NSQ) NG = NSQ - NSQSTA;
    TRANSP2(NBASIS, MORB, MSQ, IB.ptr(), NSQSTA, NG, A.ptr(), W.ptr(), LBUFF, IOTEMPA);
    WRT2EP2(MSQ, NG, NSQSTA, LBUFF, W.ptr(), IOTEMPB);
    NSQSTA = NSQSTA + NG;
    if (NSQSTA < NSQ) goto L20;
    NWORD = 0;
    {
        UOut iow_(IOTEMPB, -1, nullptr);
        { i64 hi238_ = LBUFF;
        for (I_ = 1; I_ <= hi238_; ++I_) {
            iow_ << GW(I_);
        }
        }
        { i64 hi239_ = LBUFF * 2;
        for (I_ = 1; I_ <= hi239_; ++I_) {
            iow_ << IJKLW(I_);
        }
        }
        iow_ << NWORD;
    }
    MINWRK = NBASIS * IB(MORB + 1);
    NGWRK = NWRK / MINWRK;
    NG = NGWRK;
    NORBSTA = 0;
    f_rewind(IOTEMPA);
    f_rewind(IOTEMPB);
    if (NGWRK < 1) ABORT0(lit("TRAN2E0004"));
    L30:;
    if (NORBSTA + NG > MORB) NG = MORB - NORBSTA;
    NORBSTA1 = NORBSTA + 1;
    TRANSP3(NBASIS, KLMX, NG, &A(1, NORBSTA1), W.ptr(), LBUFF, IOTEMPB);
    WRT2EP3(NBASIS, KLMX, NG, NORBSTA, LBUFF, W.ptr(), IOTEMPA);
    NORBSTA = NORBSTA + NG;
    if (NORBSTA < MORB) goto L30;
    NWORD = 0;
    {
        UOut iow_(IOTEMPA, -1, nullptr);
        { i64 hi240_ = LBUFF;
        for (I_ = 1; I_ <= hi240_; ++I_) {
            iow_ << GW(I_);
        }
        }
        { i64 hi241_ = LBUFF * 2;
        for (I_ = 1; I_ <= hi241_; ++I_) {
            iow_ << IJKLW(I_);
        }
        }
        iow_ << NWORD;
    }
    if (NTINT > NWRK) ABORT0(lit("TRAN2PX000"));
    GETIOUNIT(lit("IVBO2E  "), IVBO2E);
    f_rewind(IOTEMPA);
    f_rewind(IOTEMPB);
    f_rewind(IVBO2E);
    TRANSP4(NBASIS, NORB, MORB, A.ptr(), W.ptr(), NTINT, LBUFF, IOTEMPA);
    GWRTE(W.ptr(), NTINT, LBUFF, IVBO2E);
    return;
}

void TRANSP1(i64& __restrict__ NBASIS, i64& __restrict__ MSQ, i64& __restrict__ NG, double* __restrict__ C_p, double* __restrict__ W_p) {
    FArr<double, 2> C(C_p, NBASIS, NG);
    FArr<double, 2> W(W_p, MSQ, NBASIS * NG);
    i64 IAA_s[2000];
    FArr<i64, 1> IAA(IAA_s, 2000);
    static double GG_s[100000];
    FArr<double, 1> GG(GG_s, 100000L);
    static i64 II_s[100000];
    FArr<i64, 1> II(II_s, 100000L);
    static i64 JJ_s[100000];
    FArr<i64, 1> JJ(JJ_s, 100000L);
    static i64 KK_s[100000];
    FArr<i64, 1> KK(KK_s, 100000L);
    static i64 LL_s[100000];
    FArr<i64, 1> LL(LL_s, 100000L);
    i64 I_{};
    i64 J{};
    i64 NINT{};
    i64 IJKL{};
    i64 IA{};
    i64 JA{};
    i64 KA{};
    i64 LA{};
    double VAL{};
    i64 IJA{};
    i64 KLA{};
    i64 MM{};
    i64 IO{};
    for (I_ = 1; I_ <= NBASIS + 1; ++I_) {
        IAA(I_) = I_ * (I_ - 1) / 2;
    }
    vb2000::integralEngine().rewind2e();
    for (J = 1; J <= NBASIS * NG; ++J) {
        for (I_ = 1; I_ <= MSQ; ++I_) {
            W(I_, J) = 0.0e0;
        }
    }
    L10:;
    IJKLGG(GG.ptr(), II.ptr(), JJ.ptr(), KK.ptr(), LL.ptr(), NINT);
    for (IJKL = 1; IJKL <= NINT; ++IJKL) {
        IA = II(IJKL);
        JA = JJ(IJKL);
        KA = KK(IJKL);
        LA = LL(IJKL);
        VAL = GG(IJKL);
        IJA = IAA(IA) + JA;
        KLA = IAA(KA) + LA;
        MM = JA - NBASIS;
        for (IO = 1; IO <= NG; ++IO) {
            MM = MM + NBASIS;
            W(KLA, MM) = W(KLA, MM) + C(IA, IO) * VAL;
        }
        if (IA != JA) {
            MM = IA - NBASIS;
            for (IO = 1; IO <= NG; ++IO) {
                MM = MM + NBASIS;
                W(KLA, MM) = W(KLA, MM) + C(JA, IO) * VAL;
            }
        }
        if (IJA != KLA) {
            MM = LA - NBASIS;
            for (IO = 1; IO <= NG; ++IO) {
                MM = MM + NBASIS;
                W(IJA, MM) = W(IJA, MM) + C(KA, IO) * VAL;
            }
            if (KA != LA) {
                MM = KA - NBASIS;
                for (IO = 1; IO <= NG; ++IO) {
                    MM = MM + NBASIS;
                    W(IJA, MM) = W(IJA, MM) + C(LA, IO) * VAL;
                }
            }
        }
    }
    if (NINT != 0) goto L10;
    return;
}

void WRT2EP1(i64& __restrict__ NBASIS, i64& __restrict__ MSQ, i64& __restrict__ NGNB, i64& __restrict__ NORBSTA, i64& __restrict__ LBUFF, double* __restrict__ W_p, i64& __restrict__ IOTEMP) {
    FArr<double, 2> W(W_p, MSQ, NGNB);
    static double GW_s[33334];
    FArr<double, 1> GW(GW_s, 33334L);
    static i64 IJW_s[33334];
    FArr<i64, 1> IJW(IJW_s, 33334L);
    static i64 KLW_s[33334];
    FArr<i64, 1> KLW(KLW_s, 33334L);
    double EPS{};
    i64 NINT{};
    i64 J{};
    i64 I_{};
    i64 K{};
    EPS = 1.0e-10;
    if (LBUFF > 4095) ABORT0(lit("WRT2EP1002"));
    NINT = 0;
    for (J = 1; J <= NGNB; ++J) {
        for (I_ = 1; I_ <= MSQ; ++I_) {
            if (f_abs(W(I_, J)) > EPS) {
                NINT = NINT + 1;
                GW(NINT) = W(I_, J);
                IJW(NINT) = I_;
                KLW(NINT) = J + NORBSTA * NBASIS;
            }
            if (NINT >= LBUFF) {
                {
                    UOut iow_(IOTEMP, -1, nullptr);
                    { i64 hi242_ = LBUFF;
                    for (K = 1; K <= hi242_; ++K) {
                        iow_ << GW(K);
                    }
                    }
                    { i64 hi243_ = LBUFF;
                    for (K = 1; K <= hi243_; ++K) {
                        iow_ << IJW(K);
                    }
                    }
                    { i64 hi244_ = LBUFF;
                    for (K = 1; K <= hi244_; ++K) {
                        iow_ << KLW(K);
                    }
                    }
                    iow_ << NINT;
                }
                NINT = 0;
            }
        }
    }
    if (NINT > 0) {
        {
            UOut iow_(IOTEMP, -1, nullptr);
            { i64 hi245_ = LBUFF;
            for (K = 1; K <= hi245_; ++K) {
                iow_ << GW(K);
            }
            }
            { i64 hi246_ = LBUFF;
            for (K = 1; K <= hi246_; ++K) {
                iow_ << IJW(K);
            }
            }
            { i64 hi247_ = LBUFF;
            for (K = 1; K <= hi247_; ++K) {
                iow_ << KLW(K);
            }
            }
            iow_ << NINT;
        }
    }
    return;
}

void TRANSP2(i64& __restrict__ NBASIS, i64& __restrict__ MORB, i64& __restrict__ MSQ, i64* __restrict__ IB_p, i64& __restrict__ NSQSTA, i64& __restrict__ NG, double* __restrict__ C_p, double* __restrict__ W_p, i64& __restrict__ LBUFF, i64& __restrict__ IOTEMP) {
    FArr<i64, 1> IB(IB_p, Dim(1, 0));
    FArr<double, 2> C(C_p, NBASIS, Dim(1, 0));
    FArr<double, 2> W(W_p, MSQ, Dim(1, 0));
    static i64 IJW_s[33334];
    FArr<i64, 1> IJW(IJW_s, 33334L);
    static i64 KLW_s[33334];
    FArr<i64, 1> KLW(KLW_s, 33334L);
    static double GW_s[33334];
    FArr<double, 1> GW(GW_s, 33334L);
    static i64 IJTAB_s[200000];
    FArr<i64, 2> IJTAB(IJTAB_s, 2, 100000L);
    i64 IJMX{};
    i64 IJ{};
    i64 IA{};
    i64 JA{};
    i64 J{};
    i64 I_{};
    i64 K{};
    i64 NINT{};
    i64 IJKL{};
    i64 LO{};
    i64 KA{};
    i64 IJA{};
    double VAL{};
    i64 KO{};
    i64 KLO{};
    f_rewind(IOTEMP);
    IJMX = NBASIS * (NBASIS + 1) / 2;
    if (IJMX > 100000L) ABORT0(lit("TRANSP2001"));
    if (LBUFF > 4095) ABORT0(lit("TRANSP2001"));
    for (IJ = 1; IJ <= IJMX; ++IJ) {
        DECODEIJ(IJ, IA, JA);
        IJTAB(1, IJ) = IA;
        IJTAB(2, IJ) = JA;
    }
    for (J = 1; J <= NG; ++J) {
        for (I_ = 1; I_ <= MSQ; ++I_) {
            W(I_, J) = 0.0e0;
        }
    }
    L10:;
    {
        UIn ior_(IOTEMP, -1, nullptr);
        { i64 hi248_ = LBUFF;
        for (K = 1; K <= hi248_; ++K) {
            ior_ >> GW(K);
        }
        }
        { i64 hi249_ = LBUFF;
        for (K = 1; K <= hi249_; ++K) {
            ior_ >> IJW(K);
        }
        }
        { i64 hi250_ = LBUFF;
        for (K = 1; K <= hi250_; ++K) {
            ior_ >> KLW(K);
        }
        }
        ior_ >> NINT;
    }
    for (IJKL = 1; IJKL <= NINT; ++IJKL) {
        LO = (KLW(IJKL) - 1) / NBASIS + 1;
        KA = KLW(IJKL) - (LO - 1) * NBASIS;
        IJA = IJW(IJKL);
        VAL = GW(IJKL);
        IA = IJTAB(1, IJA);
        JA = IJTAB(2, IJA);
        for (KO = LO; KO <= MORB; ++KO) {
            KLO = IB(KO) + LO - NSQSTA;
            if (KLO <= NG && KLO > 0) {
                W(IJA, KLO) = W(IJA, KLO) + C(KA, KO) * VAL;
            }
        }
    }
    if (NINT > 0) goto L10;
    return;
}

void WRT2EP2(i64& __restrict__ MSQ, i64& __restrict__ NG, i64& __restrict__ NSQSTA, i64& __restrict__ LBUFF, double* __restrict__ W_p, i64& __restrict__ IOTEMP) {
    FArr<double, 2> W(W_p, MSQ, NG);
    static double GW_s[33334];
    FArr<double, 1> GW(GW_s, 33334L);
    static i64 IJW_s[33334];
    FArr<i64, 1> IJW(IJW_s, 33334L);
    static i64 KLW_s[33334];
    FArr<i64, 1> KLW(KLW_s, 33334L);
    double EPS{};
    i64 NINT{};
    i64 J{};
    i64 I_{};
    i64 K{};
    EPS = 1.0e-10;
    if (LBUFF > 4095) ABORT0(lit("WRT2E20002"));
    NINT = 0;
    for (J = 1; J <= NG; ++J) {
        for (I_ = 1; I_ <= MSQ; ++I_) {
            if (f_abs(W(I_, J)) > EPS) {
                NINT = NINT + 1;
                GW(NINT) = W(I_, J);
                IJW(NINT) = I_;
                KLW(NINT) = J + NSQSTA;
            }
            if (NINT >= LBUFF) {
                {
                    UOut iow_(IOTEMP, -1, nullptr);
                    { i64 hi251_ = LBUFF;
                    for (K = 1; K <= hi251_; ++K) {
                        iow_ << GW(K);
                    }
                    }
                    { i64 hi252_ = LBUFF;
                    for (K = 1; K <= hi252_; ++K) {
                        iow_ << IJW(K);
                    }
                    }
                    { i64 hi253_ = LBUFF;
                    for (K = 1; K <= hi253_; ++K) {
                        iow_ << KLW(K);
                    }
                    }
                    iow_ << NINT;
                }
                NINT = 0;
            }
        }
    }
    if (NINT > 0) {
        {
            UOut iow_(IOTEMP, -1, nullptr);
            { i64 hi254_ = LBUFF;
            for (K = 1; K <= hi254_; ++K) {
                iow_ << GW(K);
            }
            }
            { i64 hi255_ = LBUFF;
            for (K = 1; K <= hi255_; ++K) {
                iow_ << IJW(K);
            }
            }
            { i64 hi256_ = LBUFF;
            for (K = 1; K <= hi256_; ++K) {
                iow_ << KLW(K);
            }
            }
            iow_ << NINT;
        }
    }
    return;
}

void TRANSP3(i64& __restrict__ NBASIS, i64& __restrict__ KLMX, i64& __restrict__ NG, double* __restrict__ C_p, double* __restrict__ W_p, i64& __restrict__ LBUFF, i64& __restrict__ IOTEMP) {
    FArr<double, 2> C(C_p, NBASIS, Dim(1, 0));
    FArr<double, 2> W(W_p, NG * NBASIS, KLMX);
    static i64 IJW_s[33334];
    FArr<i64, 1> IJW(IJW_s, 33334L);
    static i64 KLW_s[33334];
    FArr<i64, 1> KLW(KLW_s, 33334L);
    static double GW_s[33334];
    FArr<double, 1> GW(GW_s, 33334L);
    static i64 IJTAB_s[200000];
    FArr<i64, 2> IJTAB(IJTAB_s, 2, 100000L);
    i64 MSQ{};
    i64 IJ{};
    i64 IA{};
    i64 JA{};
    i64 J{};
    i64 I_{};
    i64 K{};
    i64 NINT{};
    i64 IJKL{};
    i64 KLO{};
    i64 IJA{};
    double VAL{};
    i64 IAJO{};
    i64 JAJO{};
    i64 JO{};
    MSQ = NBASIS * (NBASIS + 1) / 2;
    f_rewind(IOTEMP);
    for (IJ = 1; IJ <= MSQ; ++IJ) {
        DECODEIJ(IJ, IA, JA);
        IJTAB(1, IJ) = IA;
        IJTAB(2, IJ) = JA;
    }
    if (MSQ > 100000L) ABORT0(lit("TRANSP3001"));
    if (LBUFF > 4095) ABORT0(lit("TRANSP3002"));
    for (J = 1; J <= KLMX; ++J) {
        for (I_ = 1; I_ <= NG * NBASIS; ++I_) {
            W(I_, J) = 0.0e0;
        }
    }
    L10:;
    {
        UIn ior_(IOTEMP, -1, nullptr);
        { i64 hi257_ = LBUFF;
        for (K = 1; K <= hi257_; ++K) {
            ior_ >> GW(K);
        }
        }
        { i64 hi258_ = LBUFF;
        for (K = 1; K <= hi258_; ++K) {
            ior_ >> IJW(K);
        }
        }
        { i64 hi259_ = LBUFF;
        for (K = 1; K <= hi259_; ++K) {
            ior_ >> KLW(K);
        }
        }
        ior_ >> NINT;
    }
    for (IJKL = 1; IJKL <= NINT; ++IJKL) {
        KLO = KLW(IJKL);
        IJA = IJW(IJKL);
        VAL = GW(IJKL);
        IA = IJTAB(1, IJA);
        JA = IJTAB(2, IJA);
        IAJO = IA - NBASIS;
        JAJO = JA - NBASIS;
        for (JO = 1; JO <= NG; ++JO) {
            IAJO = IAJO + NBASIS;
            W(IAJO, KLO) = W(IAJO, KLO) + C(JA, JO) * VAL;
            if (IA != JA) {
                JAJO = JAJO + NBASIS;
                W(JAJO, KLO) = W(JAJO, KLO) + C(IA, JO) * VAL;
            }
        }
    }
    if (NINT > 0) goto L10;
    return;
}

void WRT2EP3(i64& __restrict__ NBASIS, i64& __restrict__ KLMX, i64& __restrict__ NG, i64& __restrict__ NORBSTA, i64& __restrict__ LBUFF, double* __restrict__ W_p, i64& __restrict__ IOTEMP) {
    FArr<double, 2> W(W_p, NG * NBASIS, KLMX);
    static double GW_s[33334];
    FArr<double, 1> GW(GW_s, 33334L);
    static i64 IJW_s[33334];
    FArr<i64, 1> IJW(IJW_s, 33334L);
    static i64 KLW_s[33334];
    FArr<i64, 1> KLW(KLW_s, 33334L);
    double EPS{};
    i64 NINT{};
    i64 J{};
    i64 I_{};
    i64 K{};
    EPS = 1.0e-10;
    if (LBUFF > 4095) ABORT0(lit("WRT2E30002"));
    NINT = 0;
    for (J = 1; J <= KLMX; ++J) {
        for (I_ = 1; I_ <= NG * NBASIS; ++I_) {
            if (f_abs(W(I_, J)) > EPS) {
                NINT = NINT + 1;
                GW(NINT) = W(I_, J);
                KLW(NINT) = J;
                IJW(NINT) = I_ + NORBSTA * NBASIS;
            }
            if (NINT >= LBUFF) {
                {
                    UOut iow_(IOTEMP, -1, nullptr);
                    { i64 hi260_ = LBUFF;
                    for (K = 1; K <= hi260_; ++K) {
                        iow_ << GW(K);
                    }
                    }
                    { i64 hi261_ = LBUFF;
                    for (K = 1; K <= hi261_; ++K) {
                        iow_ << IJW(K);
                    }
                    }
                    { i64 hi262_ = LBUFF;
                    for (K = 1; K <= hi262_; ++K) {
                        iow_ << KLW(K);
                    }
                    }
                    iow_ << NINT;
                }
                NINT = 0;
            }
        }
    }
    if (NINT > 0) {
        {
            UOut iow_(IOTEMP, -1, nullptr);
            { i64 hi263_ = LBUFF;
            for (K = 1; K <= hi263_; ++K) {
                iow_ << GW(K);
            }
            }
            { i64 hi264_ = LBUFF;
            for (K = 1; K <= hi264_; ++K) {
                iow_ << IJW(K);
            }
            }
            { i64 hi265_ = LBUFF;
            for (K = 1; K <= hi265_; ++K) {
                iow_ << KLW(K);
            }
            }
            iow_ << NINT;
        }
    }
    return;
}

void TRANSP4(i64& __restrict__ NBASIS, i64& __restrict__ NORB, i64& __restrict__ MORB, double* __restrict__ C_p, double* __restrict__ W_p, i64& __restrict__ NTINT, i64& __restrict__ LBUFF, i64& __restrict__ IOTEMP) {
    FArr<double, 2> C(C_p, NBASIS, Dim(1, 0));
    FArr<double, 1> W(W_p, NTINT);
    static i64 IB_s[10000];
    FArr<i64, 1> IB(IB_s, 10000);
    static i64 MA_s[100000];
    FArr<i64, 1> MA(MA_s, 100000L);
    static i64 MB_s[100000];
    FArr<i64, 1> MB(MB_s, 100000L);
    static i64 IJW_s[33334];
    FArr<i64, 1> IJW(IJW_s, 33334L);
    static i64 KLW_s[33334];
    FArr<i64, 1> KLW(KLW_s, 33334L);
    static double GW_s[33334];
    FArr<double, 1> GW(GW_s, 33334L);
    i64 I_{};
    i64 KLN{};
    i64 IJN{};
    i64 K{};
    i64 NINT{};
    i64 IAJO{};
    i64 KLO{};
    double VAL{};
    i64 JO{};
    i64 IA{};
    i64 KO{};
    i64 LO{};
    i64 IO{};
    i64 IJO{};
    i64 IJKLO{};
    i64 IJX{};
    for (I_ = 1; I_ <= 10000; ++I_) {
        MA(I_) = I_ * (I_ - 1) / 2;
    }
    for (I_ = 1; I_ <= NORB; ++I_) {
        IB(I_) = I_ * (I_ - 1) / 2;
    }
    for (I_ = NORB + 1; I_ <= MORB + 1; ++I_) {
        IB(I_) = IB(I_ - 1) + NORB;
    }
    KLN = IB(NORB + 1);
    IJN = IB(MORB + 1);
    if (IJN > 100000L) ABORT0(lit("TRANS2P401"));
    for (I_ = 1; I_ <= IJN + 1; ++I_) {
        MB(I_) = I_ * (I_ - 1) / 2;
    }
    f_rewind(IOTEMP);
    if (LBUFF > 4095) ABORT0(lit("TRANS2P401"));
    for (I_ = 1; I_ <= NTINT; ++I_) {
        W(I_) = 0.0e0;
    }
    L10:;
    {
        UIn ior_(IOTEMP, -1, nullptr);
        { i64 hi266_ = LBUFF;
        for (K = 1; K <= hi266_; ++K) {
            ior_ >> GW(K);
        }
        }
        { i64 hi267_ = LBUFF;
        for (K = 1; K <= hi267_; ++K) {
            ior_ >> IJW(K);
        }
        }
        { i64 hi268_ = LBUFF;
        for (K = 1; K <= hi268_; ++K) {
            ior_ >> KLW(K);
        }
        }
        ior_ >> NINT;
    }
    for (I_ = 1; I_ <= NINT; ++I_) {
        IAJO = IJW(I_);
        KLO = KLW(I_);
        VAL = GW(I_);
        JO = (IAJO - 1) / NBASIS + 1;
        IA = IAJO - (JO - 1) * NBASIS;
        if (KLO <= KLN) {
            DECODEIJ(KLO, KO, LO);
        } else {
            KO = (KLO - KLN) / NORB + 1;
            LO = KLO - KLN - (KO - 1) * NORB;
            KO = KO + NORB;
        }
        if (KLO != (IB(KO) + LO)) ABORT0(lit("DECODEKLO0"));
        if (JO > NORB && KO > NORB) goto L100;
        for (IO = JO; IO <= MORB; ++IO) {
            if (JO <= NORB) {
                IJO = IB(IO) + JO;
                IJKLO = MA(IJO) + KLO;
            } else {
                IJX = (IO - NORB) * (IO - NORB - 1) / 2 + JO - NORB;
                IJO = IJN + IJX;
                IJKLO = MB(IJN + 1) + (IJX - 1) * KLN + KLO;
            }
            if (KLO <= IJO) W(IJKLO) = W(IJKLO) + C(IA, IO) * VAL;
        }
        L100:;
    }
    if (NINT > 0) goto L10;
    return;
}
