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

// Eigenvalue solvers (EISPACK)
// Translated from vb2000-so.f by tools/f2cpp (direct translation, Fortran names and
// semantics preserved).  Routines: GIVEIS, EPSLON, IMTQLV, JACORD, TINVTB, TQL2, TRBK3B, TRED3B, SWAP
#include "vb2000_decl.hpp"

void GIVEIS(i64& __restrict__ N, i64& __restrict__ NVECT, i64& __restrict__ NV, double* __restrict__ A_p, double* __restrict__ B_p, i64* __restrict__ INDB_p, double* __restrict__ ROOT_p, double* __restrict__ VECT_p, i64& __restrict__ IERR) {
    FArr<double, 1> A(A_p, Dim(1, 0));
    FArr<double, 2> B(B_p, N, 8);
    FArr<i64, 1> INDB(INDB_p, N);
    FArr<double, 1> ROOT(ROOT_p, N);
    FArr<double, 2> VECT(VECT_p, NV, NVECT);
    static double ONE{};
    static double ZERO{};
    i64 I_{};
    i64 J{};
    static bool data_done_ = false;
    if (!data_done_) {
        data_done_ = true;
        ONE = 1.0e+00;
        ZERO = 0.0e+00;
    }
    TRED3B(N, lv<i64>((N * N + N) / 2), A.ptr(), &B(1, 1), &B(1, 2), &B(1, 3));
    IMTQLV(N, &B(1, 1), &B(1, 2), &B(1, 3), ROOT.ptr(), INDB.ptr(), IERR, &B(1, 4));
    if (IERR != 0) return;
    if (NVECT <= 0) return;
    TINVTB(NV, N, &B(1, 1), &B(1, 2), &B(1, 3), NVECT, ROOT.ptr(), INDB.ptr(), VECT.ptr(), IERR, &B(1, 4), &B(1, 5), &B(1, 6), &B(1, 7), &B(1, 8));
    if (IERR == 0) goto L160;
    if (NVECT != N) return;
    for (I_ = 1; I_ <= NVECT; ++I_) {
        for (J = 1; J <= N; ++J) {
            VECT(I_, J) = ZERO;
        }
        VECT(I_, I_) = ONE;
    }
    TQL2(NV, N, &B(1, 1), &B(1, 2), VECT.ptr(), IERR);
    for (I_ = 1; I_ <= NVECT; ++I_) {
        ROOT(I_) = B(I_, 1);
    }
    if (IERR != 0) return;
    L160:;
    TRBK3B(NV, N, lv<i64>((N * N + N) / 2), A.ptr(), NVECT, VECT.ptr());
    return;
}

double EPSLON(double& __restrict__ X) {
    constexpr double ZERO = 0.0e+00;
    constexpr double ONE = 1.0e+00;
    constexpr double THREE = 3.0e+00;
    constexpr double FOUR = 4.0e+00;
    double A{};
    double B{};
    double C{};
    double EPS{};
    double result_{};
    A = FOUR / THREE;
    L10:;
    B = A - ONE;
    C = B + B + B;
    EPS = f_abs(C - ONE);
    if (EPS == ZERO) goto L10;
    result_ = EPS * f_abs(X);
    return result_;
    return result_;
}

void IMTQLV(i64& __restrict__ N, double* __restrict__ D_p, double* __restrict__ E_p, double* __restrict__ E2_p, double* __restrict__ W_p, i64* __restrict__ IND_p, i64& __restrict__ IERR, double* __restrict__ RV1_p) {
    FArr<double, 1> D(D_p, N);
    FArr<double, 1> E(E_p, N);
    FArr<double, 1> E2(E2_p, N);
    FArr<double, 1> W(W_p, N);
    FArr<i64, 1> IND(IND_p, N);
    FArr<double, 1> RV1(RV1_p, N);
    i64 TAG{};
    double MACHEP{};
    i64 K{};
    i64 I_{};
    i64 L{};
    i64 J{};
    i64 M{};
    double P{};
    double G{};
    double R{};
    double S{};
    double C{};
    i64 MML{};
    i64 II{};
    double F{};
    double B{};
    MACHEP = f_pow(2.0e+00, (-50));
    IERR = 0;
    K = 0;
    TAG = 0;
    for (I_ = 1; I_ <= N; ++I_) {
        W(I_) = D(I_);
        if (I_ != 1) RV1(I_ - 1) = E(I_);
    }
    E2(1) = 0.0e+00;
    RV1(N) = 0.0e+00;
    for (L = 1; L <= N; ++L) {
        J = 0;
        L120:;
        for (M = L; M <= N; ++M) {
            if (M == N) goto L160;
            if (f_abs(RV1(M)) <= MACHEP * (f_abs(W(M)) + f_abs(W(M + 1)))) goto L160;
            if (E2(M + 1) == 0.0e+00) goto L180;
        }
        L160:;
        if (M <= K) goto L200;
        if (M != N) E2(M + 1) = 0.0e+00;
        L180:;
        K = M;
        TAG = TAG + 1;
        L200:;
        P = W(L);
        if (M == L) goto L280;
        if (J == 30) goto L380;
        J = J + 1;
        G = (W(L + 1) - P) / (2.0e+00 * RV1(L));
        R = std::sqrt(G * G + 1.0e+00);
        G = W(M) - P + RV1(L) / (G + f_sign(R, G));
        S = 1.0e+00;
        C = 1.0e+00;
        P = 0.0e+00;
        MML = M - L;
        for (II = 1; II <= MML; ++II) {
            I_ = M - II;
            F = S * RV1(I_);
            B = C * RV1(I_);
            if (f_abs(F) < f_abs(G)) goto L220;
            C = G / F;
            R = std::sqrt(C * C + 1.0e+00);
            RV1(I_ + 1) = F * R;
            S = 1.0e+00 / R;
            C = C * S;
            goto L240;
            L220:;
            S = F / G;
            R = std::sqrt(S * S + 1.0e+00);
            RV1(I_ + 1) = G * R;
            C = 1.0e+00 / R;
            S = S * C;
            L240:;
            G = W(I_ + 1) - P;
            R = (W(I_) - G) * S + 2.0e+00 * C * B;
            P = S * R;
            W(I_ + 1) = G + P;
            G = C * R - B;
        }
        W(L) = W(L) - P;
        RV1(L) = G;
        RV1(M) = 0.0e+00;
        goto L120;
        L280:;
        if (L == 1) goto L320;
        for (II = 2; II <= L; ++II) {
            I_ = L + 2 - II;
            if (P >= W(I_ - 1)) goto L340;
            W(I_) = W(I_ - 1);
            IND(I_) = IND(I_ - 1);
        }
        L320:;
        I_ = 1;
        L340:;
        W(I_) = P;
        IND(I_) = TAG;
    }
    goto L400;
    L380:;
    IERR = L;
    L400:;
    return;
}

void JACORD(double* __restrict__ VEC_p, double* __restrict__ EIG_p, i64& __restrict__ N, i64& __restrict__ LDVEC) {
    FArr<double, 2> VEC(VEC_p, LDVEC, N);
    FArr<double, 1> EIG(EIG_p, N);
    i64 I_{};
    i64 JJ{};
    i64 J{};
    double T{};
    for (I_ = 1; I_ <= N; ++I_) {
        JJ = I_;
        for (J = I_; J <= N; ++J) {
            if (EIG(J) < EIG(JJ)) JJ = J;
        }
        if (JJ == I_) goto L290;
        T = EIG(JJ);
        EIG(JJ) = EIG(I_);
        EIG(I_) = T;
        for (J = 1; J <= N; ++J) {
            T = VEC(J, JJ);
            VEC(J, JJ) = VEC(J, I_);
            VEC(J, I_) = T;
        }
        L290:;
    }
    return;
}

void TINVTB(i64& __restrict__ NM, i64& __restrict__ N, double* __restrict__ D_p, double* __restrict__ E_p, double* __restrict__ E2_p, i64& __restrict__ M, double* __restrict__ W_p, i64* __restrict__ IND_p, double* __restrict__ Z_p, i64& __restrict__ IERR, double* __restrict__ RV1_p, double* __restrict__ RV2_p, double* __restrict__ RV3_p, double* __restrict__ RV4_p, double* __restrict__ RV6_p) {
    FArr<double, 1> D(D_p, N);
    FArr<double, 1> E(E_p, N);
    FArr<double, 1> E2(E2_p, N);
    FArr<double, 1> W(W_p, M);
    FArr<i64, 1> IND(IND_p, M);
    FArr<double, 2> Z(Z_p, NM, M);
    FArr<double, 1> RV1(RV1_p, N);
    FArr<double, 1> RV2(RV2_p, N);
    FArr<double, 1> RV3(RV3_p, N);
    FArr<double, 1> RV4(RV4_p, N);
    FArr<double, 1> RV6(RV6_p, N);
    double MACHEP{};
    double NORM{};
    i64 P{};
    i64 Q{};
    i64 R{};
    i64 S{};
    i64 TAG{};
    i64 GROUP{};
    double ORDER{};
    double XU{};
    double UK{};
    double X0{};
    double U{};
    double EPS2{};
    double EPS3{};
    double EPS4{};
    i64 IP{};
    i64 IQMP{};
    i64 ITS{};
    double X1{};
    i64 I_{};
    double V{};
    i64 II{};
    i64 J{};
    i64 JJ{};
    MACHEP = f_pow(2.0e+00, (-50));
    IERR = 0;
    if (M == 0) goto L680;
    TAG = 0;
    ORDER = 1.0e+00 - E2(1);
    XU = 0.0e+00;
    UK = 0.0e+00;
    X0 = 0.0e+00;
    U = 0.0e+00;
    EPS2 = 0.0e+00;
    EPS3 = 0.0e+00;
    EPS4 = 0.0e+00;
    GROUP = 0;
    Q = 0;
    L100:;
    P = Q + 1;
    IP = P + 1;
    for (Q = P; Q <= N; ++Q) {
        if (Q == N) goto L140;
        if (E2(Q + 1) == 0.0e+00) goto L140;
    }
    L140:;
    TAG = TAG + 1;
    IQMP = Q - P + 1;
    S = 0;
    { const i64 hi522_ = M;
      for (R = 1; R <= hi522_; ++R) {
        if (IND(R) != TAG) goto L660;
        ITS = 1;
        X1 = W(R);
        if (S != 0) goto L220;
        XU = 1.0e+00;
        if (P != Q) goto L160;
        RV6(P) = 1.0e+00;
        goto L600;
        L160:;
        NORM = f_abs(D(P));
        for (I_ = IP; I_ <= Q; ++I_) {
            NORM = NORM + f_abs(D(I_)) + f_abs(E(I_));
        }
        EPS2 = 1.0e-03 * NORM;
        EPS3 = MACHEP * NORM;
        UK = IQMP;
        EPS4 = UK * EPS3;
        UK = EPS4 / std::sqrt(UK);
        S = P;
        L200:;
        GROUP = 0;
        goto L240;
        L220:;
        if (f_abs(X1 - X0) >= EPS2) goto L200;
        GROUP = GROUP + 1;
        if (ORDER * (X1 - X0) <= 0.0e+00) X1 = X0 + ORDER * EPS3;
        L240:;
        V = 0.0e+00;
        for (I_ = P; I_ <= Q; ++I_) {
            RV6(I_) = UK;
            if (I_ == P) goto L280;
            if (f_abs(E(I_)) < f_abs(U)) goto L260;
            XU = U / E(I_);
            RV4(I_) = XU;
            RV1(I_ - 1) = E(I_);
            RV2(I_ - 1) = D(I_) - X1;
            RV3(I_ - 1) = 0.0e+00;
            if (I_ != Q) RV3(I_ - 1) = E(I_ + 1);
            U = V - XU * RV2(I_ - 1);
            V = -(XU * RV3(I_ - 1));
            goto L300;
            L260:;
            XU = E(I_) / U;
            RV4(I_) = XU;
            RV1(I_ - 1) = U;
            RV2(I_ - 1) = V;
            RV3(I_ - 1) = 0.0e+00;
            L280:;
            U = D(I_) - X1 - XU * V;
            if (I_ != Q) V = E(I_ + 1);
            L300:;
        }
        if (U == 0.0e+00) U = EPS3;
        RV1(Q) = U;
        RV2(Q) = 0.0e+00;
        RV3(Q) = 0.0e+00;
        L320:;
        for (II = P; II <= Q; ++II) {
            I_ = P + Q - II;
            RV6(I_) = (RV6(I_) - U * RV2(I_) - V * RV3(I_)) / RV1(I_);
            V = U;
            U = RV6(I_);
        }
        if (GROUP == 0) goto L400;
        J = R;
        for (JJ = 1; JJ <= GROUP; ++JJ) {
            L360:;
            J = J - 1;
            if (IND(J) != TAG) goto L360;
            XU = DDOT(IQMP, &RV6(P), lv<i64>(1), &Z(P, J), lv<i64>(1));
            DAXPY(IQMP, lv<double>(-XU), &Z(P, J), lv<i64>(1), &RV6(P), lv<i64>(1));
        }
        L400:;
        NORM = 0.0e+00;
        for (I_ = P; I_ <= Q; ++I_) {
            NORM = NORM + f_abs(RV6(I_));
        }
        if (NORM >= 1.0e+00) goto L560;
        if (ITS == 5) goto L540;
        if (NORM != 0.0e+00) goto L440;
        RV6(S) = EPS4;
        S = S + 1;
        if (S > Q) S = P;
        goto L480;
        L440:;
        XU = EPS4 / NORM;
        for (I_ = P; I_ <= Q; ++I_) {
            RV6(I_) = RV6(I_) * XU;
        }
        L480:;
        for (I_ = IP; I_ <= Q; ++I_) {
            U = RV6(I_);
            if (RV1(I_ - 1) != E(I_)) goto L500;
            U = RV6(I_ - 1);
            RV6(I_ - 1) = RV6(I_);
            L500:;
            RV6(I_) = U - RV4(I_) * RV6(I_ - 1);
        }
        ITS = ITS + 1;
        goto L320;
        L540:;
        IERR = -R;
        XU = 0.0e+00;
        goto L600;
        L560:;
        U = 0.0e+00;
        for (I_ = P; I_ <= Q; ++I_) {
            RV6(I_) = RV6(I_) / NORM;
            U = U + f_pow(RV6(I_), 2);
        }
        XU = 1.0e+00 / std::sqrt(U);
        L600:;
        for (I_ = 1; I_ <= N; ++I_) {
            Z(I_, R) = 0.0e+00;
        }
        for (I_ = P; I_ <= Q; ++I_) {
            Z(I_, R) = RV6(I_) * XU;
        }
        X0 = X1;
        L660:;
    }
    }
    if (Q < N) goto L100;
    L680:;
    return;
}

void TQL2(i64& __restrict__ NM, i64& __restrict__ N, double* __restrict__ D_p, double* __restrict__ E_p, double* __restrict__ Z_p, i64& __restrict__ IERR) {
    FArr<double, 1> D(D_p, N);
    FArr<double, 1> E(E_p, N);
    FArr<double, 2> Z(Z_p, NM, N);
    double MACHEP{};
    i64 I_{};
    double F{};
    double B{};
    i64 L{};
    i64 J{};
    double H{};
    i64 M{};
    i64 L1{};
    double G{};
    double P{};
    double R{};
    double C{};
    double S{};
    i64 MML{};
    i64 II{};
    i64 K{};
    MACHEP = f_pow(2.0e+00, (-50));
    IERR = 0;
    if (N == 1) goto L400;
    for (I_ = 2; I_ <= N; ++I_) {
        E(I_ - 1) = E(I_);
    }
    F = 0.0e+00;
    B = 0.0e+00;
    E(N) = 0.0e+00;
    { const i64 hi523_ = N;
      for (L = 1; L <= hi523_; ++L) {
        J = 0;
        H = MACHEP * (f_abs(D(L)) + f_abs(E(L)));
        if (B < H) B = H;
        for (M = L; M <= N; ++M) {
            if (f_abs(E(M)) <= B) goto L140;
        }
        L140:;
        if (M == L) goto L280;
        L160:;
        if (J == 30) goto L380;
        J = J + 1;
        L1 = L + 1;
        G = D(L);
        P = (D(L1) - G) / (2.0e+00 * E(L));
        R = std::sqrt(P * P + 1.0e+00);
        D(L) = E(L) / (P + f_sign(R, P));
        H = G - D(L);
        for (I_ = L1; I_ <= N; ++I_) {
            D(I_) = D(I_) - H;
        }
        F = F + H;
        P = D(M);
        C = 1.0e+00;
        S = 0.0e+00;
        MML = M - L;
        for (II = 1; II <= MML; ++II) {
            I_ = M - II;
            G = C * E(I_);
            H = C * P;
            if (f_abs(P) < f_abs(E(I_))) goto L200;
            C = E(I_) / P;
            R = std::sqrt(C * C + 1.0e+00);
            E(I_ + 1) = S * P * R;
            S = C / R;
            C = 1.0e+00 / R;
            goto L220;
            L200:;
            C = P / E(I_);
            R = std::sqrt(C * C + 1.0e+00);
            E(I_ + 1) = S * E(I_) * R;
            S = 1.0e+00 / R;
            C = C * S;
            L220:;
            P = C * D(I_) - S * G;
            D(I_ + 1) = H + S * (C * G + S * D(I_));
            DROT(N, &Z(1, I_ + 1), lv<i64>(1), &Z(1, I_), lv<i64>(1), C, S);
        }
        E(L) = S * P;
        D(L) = C * P;
        if (f_abs(E(L)) > B) goto L160;
        L280:;
        D(L) = D(L) + F;
    }
    }
    { const i64 hi524_ = N;
      for (II = 2; II <= hi524_; ++II) {
        I_ = II - 1;
        K = I_;
        P = D(I_);
        for (J = II; J <= N; ++J) {
            if (D(J) >= P) goto L320;
            K = J;
            P = D(J);
            L320:;
        }
        if (K == I_) goto L360;
        D(K) = D(I_);
        D(I_) = P;
        DSWAP(N, &Z(1, I_), lv<i64>(1), &Z(1, K), lv<i64>(1));
        L360:;
    }
    }
    goto L400;
    L380:;
    IERR = L;
    L400:;
    return;
}

void TRBK3B(i64& __restrict__ NM, i64& __restrict__ N, i64& __restrict__ NV, double* __restrict__ A_p, i64& __restrict__ M, double* __restrict__ Z_p) {
    FArr<double, 1> A(A_p, NV);
    FArr<double, 2> Z(Z_p, NM, M);
    i64 I_{};
    i64 L{};
    i64 IZ{};
    i64 IK{};
    double H{};
    i64 J{};
    double S{};
    if (M == 0) goto L140;
    if (N == 1) goto L140;
    { const i64 hi525_ = N;
      for (I_ = 2; I_ <= hi525_; ++I_) {
        L = I_ - 1;
        IZ = (I_ * L) / 2;
        IK = IZ + I_;
        H = A(IK);
        if (H == 0.0e+00) goto L120;
        { const i64 hi526_ = M;
          for (J = 1; J <= hi526_; ++J) {
            S = -DDOT(L, &A(IZ + 1), lv<i64>(1), &Z(1, J), lv<i64>(1));
            S = (S / H) / H;
            DAXPY(L, S, &A(IZ + 1), lv<i64>(1), &Z(1, J), lv<i64>(1));
        }
        }
        L120:;
    }
    }
    L140:;
    return;
}

void TRED3B(i64& __restrict__ N, i64& __restrict__ NV, double* __restrict__ A_p, double* __restrict__ D_p, double* __restrict__ E_p, double* __restrict__ E2_p) {
    FArr<double, 1> A(A_p, NV);
    FArr<double, 1> D(D_p, N);
    FArr<double, 1> E(E_p, N);
    FArr<double, 1> E2(E2_p, N);
    i64 II{};
    i64 I_{};
    i64 L{};
    i64 IZ{};
    double H{};
    double SCALE{};
    i64 K{};
    double F{};
    double G{};
    i64 JK{};
    i64 J{};
    i64 JM1{};
    double DT{};
    double HH{};
    for (II = 1; II <= N; ++II) {
        I_ = N + 1 - II;
        L = I_ - 1;
        IZ = (I_ * L) / 2;
        H = 0.0e+00;
        SCALE = 0.0e+00;
        if (L < 1) goto L120;
        for (K = 1; K <= L; ++K) {
            IZ = IZ + 1;
            D(K) = A(IZ);
            SCALE = SCALE + f_abs(D(K));
        }
        if (SCALE != 0.0e+00) goto L140;
        L120:;
        E(I_) = 0.0e+00;
        E2(I_) = 0.0e+00;
        goto L280;
        L140:;
        for (K = 1; K <= L; ++K) {
            D(K) = D(K) / SCALE;
            H = H + D(K) * D(K);
        }
        E2(I_) = SCALE * SCALE * H;
        F = D(L);
        G = -f_sign(std::sqrt(H), F);
        E(I_) = SCALE * G;
        H = H - F * G;
        D(L) = F - G;
        A(IZ) = SCALE * D(L);
        if (L == 1) goto L280;
        F = 0.0e+00;
        JK = 1;
        for (J = 1; J <= L; ++J) {
            JM1 = J - 1;
            DT = D(J);
            G = 0.0e+00;
            if (JM1 == 0) goto L200;
            for (K = 1; K <= JM1; ++K) {
                E(K) = E(K) + DT * A(JK);
                G = G + D(K) * A(JK);
                JK = JK + 1;
            }
            L200:;
            E(J) = G + A(JK) * DT;
            JK = JK + 1;
        }
        F = 0.0e+00;
        for (J = 1; J <= L; ++J) {
            E(J) = E(J) / H;
            F = F + E(J) * D(J);
        }
        HH = F / (H + H);
        JK = 0;
        for (J = 1; J <= L; ++J) {
            F = D(J);
            G = E(J) - HH * F;
            E(J) = G;
            for (K = 1; K <= J; ++K) {
                JK = JK + 1;
                A(JK) = A(JK) - F * E(K) - G * D(K);
            }
        }
        L280:;
        D(I_) = A(IZ + 1);
        A(IZ + 1) = SCALE * std::sqrt(H);
    }
    return;
}

void SWAP(i64& __restrict__ I_, i64& __restrict__ J) {
    i64 L{};
    L = I_;
    I_ = J;
    J = L;
}
