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

// BLAS level 1/2/3 subset
// Translated from vb2000-so.f by tools/f2cpp (direct translation, Fortran names and
// semantics preserved).  Routines: DSCAL, DSWAP, IDAMAX, DGEMV, DGEMM, DDOT, DAXPY, DCOPY, DNRM2, DROT, DROTG, DASUM
#include "vb2000_decl.hpp"

void DSCAL(i64& __restrict__ N, double& __restrict__ DA, double* __restrict__ DX_p, i64& __restrict__ INCX) {
    FArr<double, 1> DX(DX_p, Dim(1, 0));
    i64 NINCX{};
    i64 I_{};
    i64 M{};
    i64 MP1{};
    if (N <= 0) return;
    if (INCX == 1) goto L20;
    NINCX = N * INCX;
    { const i64 lo519_ = 1, hi519_ = NINCX, st519_ = INCX;
      i64 n519_ = f_dotrip(lo519_, hi519_, st519_);
      for (I_ = lo519_; n519_ > 0; --n519_, I_ += st519_) {
        DX(I_) = DA * DX(I_);
    }
    }
    return;
    L20:;
    M = f_mod(N, 5);
    if (M == 0) goto L40;
    for (I_ = 1; I_ <= M; ++I_) {
        DX(I_) = DA * DX(I_);
    }
    if (N < 5) return;
    L40:;
    MP1 = M + 1;
    for (I_ = MP1; I_ <= N; I_ += 5) {
        DX(I_) = DA * DX(I_);
        DX(I_ + 1) = DA * DX(I_ + 1);
        DX(I_ + 2) = DA * DX(I_ + 2);
        DX(I_ + 3) = DA * DX(I_ + 3);
        DX(I_ + 4) = DA * DX(I_ + 4);
    }
    return;
}

void DSWAP(i64& __restrict__ N, double* __restrict__ DX_p, i64& __restrict__ INCX, double* __restrict__ DY_p, i64& __restrict__ INCY) {
    FArr<double, 1> DX(DX_p, Dim(1, 0));
    FArr<double, 1> DY(DY_p, Dim(1, 0));
    i64 IX{};
    i64 IY{};
    i64 I_{};
    double DTEMP{};
    i64 M{};
    i64 MP1{};
    if (N <= 0) return;
    if (INCX == 1 && INCY == 1) goto L20;
    IX = 1;
    IY = 1;
    if (INCX < 0) IX = (-N + 1) * INCX + 1;
    if (INCY < 0) IY = (-N + 1) * INCY + 1;
    for (I_ = 1; I_ <= N; ++I_) {
        DTEMP = DX(IX);
        DX(IX) = DY(IY);
        DY(IY) = DTEMP;
        IX = IX + INCX;
        IY = IY + INCY;
    }
    return;
    L20:;
    M = f_mod(N, 3);
    if (M == 0) goto L40;
    for (I_ = 1; I_ <= M; ++I_) {
        DTEMP = DX(I_);
        DX(I_) = DY(I_);
        DY(I_) = DTEMP;
    }
    if (N < 3) return;
    L40:;
    MP1 = M + 1;
    for (I_ = MP1; I_ <= N; I_ += 3) {
        DTEMP = DX(I_);
        DX(I_) = DY(I_);
        DY(I_) = DTEMP;
        DTEMP = DX(I_ + 1);
        DX(I_ + 1) = DY(I_ + 1);
        DY(I_ + 1) = DTEMP;
        DTEMP = DX(I_ + 2);
        DX(I_ + 2) = DY(I_ + 2);
        DY(I_ + 2) = DTEMP;
    }
    return;
}

i64 IDAMAX(i64& __restrict__ N, double* __restrict__ DX_p, i64& __restrict__ INCX) {
    FArr<double, 1> DX(DX_p, Dim(1, 0));
    i64 result_{};
    i64 IX{};
    double RMAX{};
    i64 I_{};
    result_ = 0;
    if (N < 1) return result_;
    result_ = 1;
    if (N == 1) return result_;
    if (INCX == 1) goto L20;
    IX = 1;
    RMAX = f_abs(DX(1));
    IX = IX + INCX;
    for (I_ = 2; I_ <= N; ++I_) {
        if (f_abs(DX(IX)) <= RMAX) goto L5;
        result_ = I_;
        RMAX = f_abs(DX(IX));
        L5:;
        IX = IX + INCX;
    }
    return result_;
    L20:;
    RMAX = f_abs(DX(1));
    for (I_ = 2; I_ <= N; ++I_) {
        if (f_abs(DX(I_)) <= RMAX) goto L30;
        result_ = I_;
        RMAX = f_abs(DX(I_));
        L30:;
    }
    return result_;
    return result_;
}

void DGEMV(FStr FORMA, i64& __restrict__ M, i64& __restrict__ N, double& __restrict__ ALPHA, double* __restrict__ A_p, i64& __restrict__ LDA, double* __restrict__ X_p, i64& __restrict__ INCX, double& __restrict__ BETA, double* __restrict__ Y_p, i64& __restrict__ INCY) {
    constexpr double ZERO = 0.0e+00;
    constexpr double ONE = 1.0e+00;
    FArr<double, 2> A(A_p, LDA, Dim(1, 0));
    FArr<double, 1> X(X_p, Dim(1, 0));
    FArr<double, 1> Y(Y_p, Dim(1, 0));
    i64 LOCY{};
    i64 I_{};
    LOCY = 1;
    if ((fcmp(FORMA, lit("T")) == 0)) goto L200;
    if (ALPHA == ONE && BETA == ZERO) {
        for (I_ = 1; I_ <= M; ++I_) {
            Y(LOCY) = DDOT(N, &A(I_, 1), LDA, X.ptr(), INCX);
            LOCY = LOCY + INCY;
        }
    } else {
        for (I_ = 1; I_ <= M; ++I_) {
            Y(LOCY) = ALPHA * DDOT(N, &A(I_, 1), LDA, X.ptr(), INCX) + BETA * Y(LOCY);
            LOCY = LOCY + INCY;
        }
    }
    return;
    L200:;
    if (ALPHA == ONE && BETA == ZERO) {
        for (I_ = 1; I_ <= N; ++I_) {
            Y(LOCY) = DDOT(M, &A(1, I_), lv<i64>(1), X.ptr(), INCX);
            LOCY = LOCY + INCY;
        }
    } else {
        for (I_ = 1; I_ <= N; ++I_) {
            Y(LOCY) = ALPHA * DDOT(M, &A(1, I_), lv<i64>(1), X.ptr(), INCX) + BETA * Y(LOCY);
            LOCY = LOCY + INCY;
        }
    }
    return;
}

void DGEMM(FStr FORMA, FStr FORMB, i64& __restrict__ L, i64& __restrict__ N, i64& __restrict__ M, double& __restrict__ ALPHA, double* __restrict__ A_p, i64& __restrict__ LDA, double* __restrict__ B_p, i64& __restrict__ LDB, double& __restrict__ BETA, double* __restrict__ C_p, i64& __restrict__ LDC) {
    constexpr double ZERO = 0.0e+00;
    FArr<double, 1> A(A_p, LDA);
    FArr<double, 1> B(B_p, LDB);
    FArr<double, 1> C(C_p, LDC);
    i64 IL{};
    i64 IN{};
    double T{};
    i64 IM{};
    if ((fcmp(FORMA, lit("N")) == 0) && (fcmp(FORMB, lit("N")) == 0)) {
        for (IL = 1; IL <= L; ++IL) {
            for (IN = 1; IN <= N; ++IN) {
                T = ZERO;
                for (IM = 1; IM <= M; ++IM) {
                    T = T + A((IM - 1) * LDA + IL) * B((IN - 1) * LDB + IM);
                }
                C((IN - 1) * LDC + IL) = BETA * C((IN - 1) * LDC + IL) + ALPHA * T;
            }
        }
    } else if ((fcmp(FORMA, lit("T")) == 0) && (fcmp(FORMB, lit("N")) == 0)) {
        for (IL = 1; IL <= L; ++IL) {
            for (IN = 1; IN <= N; ++IN) {
                T = ZERO;
                for (IM = 1; IM <= M; ++IM) {
                    T = T + A((IL - 1) * LDA + IM) * B((IN - 1) * LDB + IM);
                }
                C((IN - 1) * LDC + IL) = BETA * C((IN - 1) * LDC + IL) + ALPHA * T;
            }
        }
    } else if ((fcmp(FORMA, lit("N")) == 0) && (fcmp(FORMB, lit("T")) == 0)) {
        for (IL = 1; IL <= L; ++IL) {
            for (IN = 1; IN <= N; ++IN) {
                T = ZERO;
                for (IM = 1; IM <= M; ++IM) {
                    T = T + A((IM - 1) * LDA + IL) * B((IM - 1) * LDB + IN);
                }
                C((IN - 1) * LDC + IL) = BETA * C((IN - 1) * LDC + IL) + ALPHA * T;
            }
        }
    } else {
        for (IL = 1; IL <= L; ++IL) {
            for (IN = 1; IN <= N; ++IN) {
                T = ZERO;
                for (IM = 1; IM <= M; ++IM) {
                    T = T + A((IL - 1) * LDA + IM) * B((IM - 1) * LDB + IN);
                }
                C((IN - 1) * LDC + IL) = BETA * C((IN - 1) * LDC + IL) + ALPHA * T;
            }
        }
    }
    return;
}

double DDOT(i64& __restrict__ N, double* __restrict__ DX_p, i64& __restrict__ INCX, double* __restrict__ DY_p, i64& __restrict__ INCY) {
    FArr<double, 1> DX(DX_p, Dim(1, 0));
    FArr<double, 1> DY(DY_p, Dim(1, 0));
    double result_{};
    double DTEMP{};
    i64 IX{};
    i64 IY{};
    i64 I_{};
    i64 M{};
    i64 MP1{};
    result_ = 0.0e+00;
    DTEMP = 0.0e+00;
    if (N <= 0) return result_;
    if (INCX == 1 && INCY == 1) goto L20;
    IX = 1;
    IY = 1;
    if (INCX < 0) IX = (-N + 1) * INCX + 1;
    if (INCY < 0) IY = (-N + 1) * INCY + 1;
    for (I_ = 1; I_ <= N; ++I_) {
        DTEMP = DTEMP + DX(IX) * DY(IY);
        IX = IX + INCX;
        IY = IY + INCY;
    }
    result_ = DTEMP;
    return result_;
    L20:;
    M = f_mod(N, 5);
    if (M == 0) goto L40;
    for (I_ = 1; I_ <= M; ++I_) {
        DTEMP = DTEMP + DX(I_) * DY(I_);
    }
    if (N < 5) goto L60;
    L40:;
    MP1 = M + 1;
    for (I_ = MP1; I_ <= N; I_ += 5) {
        DTEMP = DTEMP + DX(I_) * DY(I_) + DX(I_ + 1) * DY(I_ + 1) + DX(I_ + 2) * DY(I_ + 2) + DX(I_ + 3) * DY(I_ + 3) + DX(I_ + 4) * DY(I_ + 4);
    }
    L60:;
    result_ = DTEMP;
    return result_;
    return result_;
}

void DAXPY(i64& __restrict__ N, double& __restrict__ DA, double* __restrict__ DX_p, i64& __restrict__ INCX, double* __restrict__ DY_p, i64& __restrict__ INCY) {
    FArr<double, 1> DX(DX_p, Dim(1, 0));
    FArr<double, 1> DY(DY_p, Dim(1, 0));
    i64 IX{};
    i64 IY{};
    i64 I_{};
    i64 M{};
    i64 MP1{};
    if (N <= 0) return;
    if (DA == 0.0e+00) return;
    if (INCX == 1 && INCY == 1) goto L20;
    IX = 1;
    IY = 1;
    if (INCX < 0) IX = (-N + 1) * INCX + 1;
    if (INCY < 0) IY = (-N + 1) * INCY + 1;
    for (I_ = 1; I_ <= N; ++I_) {
        DY(IY) = DY(IY) + DA * DX(IX);
        IX = IX + INCX;
        IY = IY + INCY;
    }
    return;
    L20:;
    M = f_mod(N, 4);
    if (M == 0) goto L40;
    for (I_ = 1; I_ <= M; ++I_) {
        DY(I_) = DY(I_) + DA * DX(I_);
    }
    if (N < 4) return;
    L40:;
    MP1 = M + 1;
    for (I_ = MP1; I_ <= N; I_ += 4) {
        DY(I_) = DY(I_) + DA * DX(I_);
        DY(I_ + 1) = DY(I_ + 1) + DA * DX(I_ + 1);
        DY(I_ + 2) = DY(I_ + 2) + DA * DX(I_ + 2);
        DY(I_ + 3) = DY(I_ + 3) + DA * DX(I_ + 3);
    }
    return;
}

void DCOPY(i64& __restrict__ N, double* __restrict__ DX_p, i64& __restrict__ INCX, double* __restrict__ DY_p, i64& __restrict__ INCY) {
    FArr<double, 1> DX(DX_p, Dim(1, 0));
    FArr<double, 1> DY(DY_p, Dim(1, 0));
    i64 IX{};
    i64 IY{};
    i64 I_{};
    i64 M{};
    i64 MP1{};
    if (N <= 0) return;
    if (INCX == 1 && INCY == 1) goto L20;
    IX = 1;
    IY = 1;
    if (INCX < 0) IX = (-N + 1) * INCX + 1;
    if (INCY < 0) IY = (-N + 1) * INCY + 1;
    for (I_ = 1; I_ <= N; ++I_) {
        DY(IY) = DX(IX);
        IX = IX + INCX;
        IY = IY + INCY;
    }
    return;
    L20:;
    M = f_mod(N, 7);
    if (M == 0) goto L40;
    for (I_ = 1; I_ <= M; ++I_) {
        DY(I_) = DX(I_);
    }
    if (N < 7) return;
    L40:;
    MP1 = M + 1;
    for (I_ = MP1; I_ <= N; I_ += 7) {
        DY(I_) = DX(I_);
        DY(I_ + 1) = DX(I_ + 1);
        DY(I_ + 2) = DX(I_ + 2);
        DY(I_ + 3) = DX(I_ + 3);
        DY(I_ + 4) = DX(I_ + 4);
        DY(I_ + 5) = DX(I_ + 5);
        DY(I_ + 6) = DX(I_ + 6);
    }
    return;
}

double DNRM2(i64& __restrict__ N, double* __restrict__ X_p, i64& __restrict__ INCX) {
    constexpr double ONE = 1.0e+0;
    constexpr double ZERO = 0.0e+0;
    FArr<double, 1> X(X_p, Dim(1, 0));
    double ABSXI{};
    double NORM{};
    double SCALE{};
    double SSQ{};
    i64 IX{};
    double result_{};
    if (N < 1 || INCX < 1) {
        NORM = ZERO;
    } else if (N == 1) {
        NORM = f_abs(X(1));
    } else {
        SCALE = ZERO;
        SSQ = ONE;
        { const i64 lo520_ = 1, hi520_ = 1 + (N - 1) * INCX, st520_ = INCX;
          i64 n520_ = f_dotrip(lo520_, hi520_, st520_);
          for (IX = lo520_; n520_ > 0; --n520_, IX += st520_) {
            if (X(IX) != ZERO) {
                ABSXI = f_abs(X(IX));
                if (SCALE < ABSXI) {
                    SSQ = ONE + SSQ * f_pow((SCALE / ABSXI), 2);
                    SCALE = ABSXI;
                } else {
                    SSQ = SSQ + f_pow((ABSXI / SCALE), 2);
                }
            }
        }
        }
        NORM = SCALE * std::sqrt(SSQ);
    }
    result_ = NORM;
    return result_;
    return result_;
}

void DROT(i64& __restrict__ N, double* __restrict__ DX_p, i64& __restrict__ INCX, double* __restrict__ DY_p, i64& __restrict__ INCY, double& __restrict__ C, double& __restrict__ S) {
    FArr<double, 1> DX(DX_p, Dim(1, 0));
    FArr<double, 1> DY(DY_p, Dim(1, 0));
    i64 IX{};
    i64 IY{};
    i64 I_{};
    double DTEMP{};
    if (N <= 0) return;
    if (INCX == 1 && INCY == 1) goto L20;
    IX = 1;
    IY = 1;
    if (INCX < 0) IX = (-N + 1) * INCX + 1;
    if (INCY < 0) IY = (-N + 1) * INCY + 1;
    for (I_ = 1; I_ <= N; ++I_) {
        DTEMP = C * DX(IX) + S * DY(IY);
        DY(IY) = C * DY(IY) - S * DX(IX);
        DX(IX) = DTEMP;
        IX = IX + INCX;
        IY = IY + INCY;
    }
    return;
    L20:;
    for (I_ = 1; I_ <= N; ++I_) {
        DTEMP = C * DX(I_) + S * DY(I_);
        DY(I_) = C * DY(I_) - S * DX(I_);
        DX(I_) = DTEMP;
    }
    return;
}

void DROTG(double& __restrict__ DA, double& __restrict__ DB, double& __restrict__ C, double& __restrict__ S) {
    constexpr double ZERO = 0.0e+00;
    constexpr double ONE = 1.0e+00;
    double ROE{};
    double SCALE{};
    double R{};
    double Z{};
    ROE = DB;
    if (f_abs(DA) > f_abs(DB)) ROE = DA;
    SCALE = f_abs(DA) + f_abs(DB);
    if (SCALE != ZERO) goto L10;
    C = ONE;
    S = ZERO;
    R = ZERO;
    goto L20;
    L10:;
    R = SCALE * std::sqrt(f_pow((DA / SCALE), 2) + f_pow((DB / SCALE), 2));
    R = f_sign(ONE, ROE) * R;
    C = DA / R;
    S = DB / R;
    L20:;
    Z = ONE;
    if (f_abs(DA) > f_abs(DB)) Z = S;
    if (f_abs(DB) >= f_abs(DA) && C != ZERO) Z = ONE / C;
    DA = R;
    DB = Z;
    return;
}

double DASUM(i64& __restrict__ N, double* __restrict__ DX_p, i64& __restrict__ INCX) {
    FArr<double, 1> DX(DX_p, 1);
    double DTEMP{};
    i64 I_{};
    i64 M{};
    i64 MP1{};
    i64 NINCX{};
    double result_{};
    result_ = 0.0e+00;
    DTEMP = 0.0e+00;
    if (N <= 0) return result_;
    if (INCX == 1) goto L20;
    NINCX = N * INCX;
    { const i64 lo521_ = 1, hi521_ = NINCX, st521_ = INCX;
      i64 n521_ = f_dotrip(lo521_, hi521_, st521_);
      for (I_ = lo521_; n521_ > 0; --n521_, I_ += st521_) {
        DTEMP = DTEMP + f_abs(DX(I_));
    }
    }
    result_ = DTEMP;
    return result_;
    L20:;
    M = f_mod(N, 6);
    if (M == 0) goto L40;
    for (I_ = 1; I_ <= M; ++I_) {
        DTEMP = DTEMP + f_abs(DX(I_));
    }
    if (N < 6) goto L60;
    L40:;
    MP1 = M + 1;
    for (I_ = MP1; I_ <= N; I_ += 6) {
        DTEMP = DTEMP + f_abs(DX(I_)) + f_abs(DX(I_ + 1)) + f_abs(DX(I_ + 2)) + f_abs(DX(I_ + 3)) + f_abs(DX(I_ + 4)) + f_abs(DX(I_ + 5));
    }
    L60:;
    result_ = DTEMP;
    return result_;
    return result_;
}
