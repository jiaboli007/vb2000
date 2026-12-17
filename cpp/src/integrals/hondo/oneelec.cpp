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

// One-electron integrals
// Translated from vb2000ints.f by tools/f2cpp (direct translation, Fortran names and
// semantics preserved).  Routines: STVINT, FFUN, ROOTS, LIGEN, STANDV
#include "vb2000_decl.hpp"

void STVINT() {
    constexpr i64 MAXCEN = 200;
    constexpr i64 MAXN3 = 600;
    constexpr i64 MAXEXP = 4400;
    constexpr i64 MAXBFN = 1350;
    constexpr i64 MAXSHL = 500;
    constexpr i64 MAXBIG = 2 * MAXN3 * MAXN3 + 3 * MAXN3;
    constexpr i64 JNKBIG = MAXBIG - 14;
    double& XINT = *reinterpret_cast<double*>(cb_BIG + 0);
    double& YINT = *reinterpret_cast<double*>(cb_BIG + 8);
    double& ZINT = *reinterpret_cast<double*>(cb_BIG + 16);
    double& T = *reinterpret_cast<double*>(cb_BIG + 24);
    double& X0 = *reinterpret_cast<double*>(cb_BIG + 32);
    double& Y0 = *reinterpret_cast<double*>(cb_BIG + 40);
    double& Z0 = *reinterpret_cast<double*>(cb_BIG + 48);
    double& XI = *reinterpret_cast<double*>(cb_BIG + 56);
    double& YI = *reinterpret_cast<double*>(cb_BIG + 64);
    double& ZI = *reinterpret_cast<double*>(cb_BIG + 72);
    double& XJ = *reinterpret_cast<double*>(cb_BIG + 80);
    double& YJ = *reinterpret_cast<double*>(cb_BIG + 88);
    double& ZJ = *reinterpret_cast<double*>(cb_BIG + 96);
    i64& NI = *reinterpret_cast<i64*>(cb_BIG + 104);
    i64& NJ = *reinterpret_cast<i64*>(cb_BIG + 112);
    FArr<double, 1> YJUNK(reinterpret_cast<double*>(cb_BIG + 120), JNKBIG);
    FArr<double, 1> H(reinterpret_cast<double*>(cb_HERMIT + 0), 28);
    FArr<double, 1> W(reinterpret_cast<double*>(cb_WERMIT + 0), 28);
    static i64 MIN__s[7];
    FArr<i64, 1> MIN_(MIN__s, 7);
    static i64 MAX__s[7];
    FArr<i64, 1> MAX_(MAX__s, 7);
    static double ZERO{};
    static double ONE{};
    i64 NPTS{};
    i64 IMIN{};
    i64 IMAX{};
    i64 I_{};
    double PX{};
    double PY{};
    double PZ{};
    double DUM{};
    double PTX{};
    double PTY{};
    double PTZ{};
    double AX{};
    double AY{};
    double AZ{};
    double BX{};
    double BY{};
    double BZ{};
    static bool data_done_ = false;
    if (!data_done_) {
        data_done_ = true;
        MIN_.at0(0) = 1;
        MIN_.at0(1) = 2;
        MIN_.at0(2) = 4;
        MIN_.at0(3) = 7;
        MIN_.at0(4) = 11;
        MIN_.at0(5) = 16;
        MIN_.at0(6) = 22;
        MAX_.at0(0) = 1;
        MAX_.at0(1) = 3;
        MAX_.at0(2) = 6;
        MAX_.at0(3) = 10;
        MAX_.at0(4) = 15;
        MAX_.at0(5) = 21;
        MAX_.at0(6) = 28;
        ZERO = 0.0e0;
        ONE = 1.0e0;
    }
    XINT = ZERO;
    YINT = ZERO;
    ZINT = ZERO;
    NPTS = (NI + NJ) / 2;
    IMIN = MIN_(NPTS);
    IMAX = MAX_(NPTS);
    for (I_ = IMIN; I_ <= IMAX; ++I_) {
        PX = ONE;
        PY = ONE;
        PZ = ONE;
        DUM = H(I_) / T;
        PTX = DUM + X0;
        PTY = DUM + Y0;
        PTZ = DUM + Z0;
        AX = PTX - XI;
        AY = PTY - YI;
        AZ = PTZ - ZI;
        BX = PTX - XJ;
        BY = PTY - YJ;
        BZ = PTZ - ZJ;
        switch (NI) {
            case 1: goto L5;
            case 2: goto L15;
            case 3: goto L14;
            case 4: goto L4;
            case 5: goto L3;
            case 6: goto L2;
            case 7: goto L1;
            default: break;
        }
        L1:;
        PX = AX;
        PY = AY;
        PZ = AZ;
        L2:;
        PX = PX * AX;
        PY = PY * AY;
        PZ = PZ * AZ;
        L3:;
        PX = PX * AX;
        PY = PY * AY;
        PZ = PZ * AZ;
        L4:;
        PX = PX * AX;
        PY = PY * AY;
        PZ = PZ * AZ;
        L14:;
        PX = PX * AX;
        PY = PY * AY;
        PZ = PZ * AZ;
        L15:;
        PX = PX * AX;
        PY = PY * AY;
        PZ = PZ * AZ;
        L5:;
        switch (NJ) {
            case 1: goto L12;
            case 2: goto L11;
            case 3: goto L10;
            case 4: goto L9;
            case 5: goto L8;
            case 6: goto L7;
            case 7: goto L6;
            default: break;
        }
        L6:;
        PX = PX * BX;
        PY = PY * BY;
        PZ = PZ * BZ;
        L7:;
        PX = PX * BX;
        PY = PY * BY;
        PZ = PZ * BZ;
        L8:;
        PX = PX * BX;
        PY = PY * BY;
        PZ = PZ * BZ;
        L9:;
        PX = PX * BX;
        PY = PY * BY;
        PZ = PZ * BZ;
        L10:;
        PX = PX * BX;
        PY = PY * BY;
        PZ = PZ * BZ;
        L11:;
        PX = PX * BX;
        PY = PY * BY;
        PZ = PZ * BZ;
        L12:;
        DUM = W(I_);
        XINT = XINT + DUM * PX;
        YINT = YINT + DUM * PY;
        ZINT = ZINT + DUM * PZ;
    }
    return;
}

void FFUN(double& __restrict__ X, double* __restrict__ F_p, i64& __restrict__ NPT, double* __restrict__ DJI_p, i64* __restrict__ MADD_p) {
    FArr<double, 1> F(F_p, 60);
    FArr<double, 1> DJI(DJI_p, 60);
    FArr<i64, 1> MADD(MADD_p, 20);
    static double XMAX_s[20];
    FArr<double, 1> XMAX(XMAX_s, 20);
    i64 M{};
    double FACT{};
    double X2{};
    double XINV{};
    double F1{};
    double X3{};
    double X23{};
    i64 I_{};
    i64 J{};
    i64 K{};
    static bool data_done_ = false;
    if (!data_done_) {
        data_done_ = true;
        XMAX.at0(0) = 24.0e0;
        XMAX.at0(1) = 29.0e0;
        XMAX.at0(2) = 32.0e0;
        XMAX.at0(3) = 35.0e0;
        XMAX.at0(4) = 37.0e0;
        XMAX.at0(5) = 40.0e0;
        XMAX.at0(6) = 42.0e0;
        XMAX.at0(7) = 44.0e0;
        XMAX.at0(8) = 47.0e0;
        XMAX.at0(9) = 49.0e0;
        XMAX.at0(10) = 51.0e0;
        XMAX.at0(11) = 53.0e0;
        XMAX.at0(12) = 55.0e0;
        XMAX.at0(13) = 57.0e0;
        XMAX.at0(14) = 58.0e0;
        XMAX.at0(15) = 59.0e0;
        XMAX.at0(16) = 59.0e0;
        XMAX.at0(17) = 59.0e0;
        XMAX.at0(18) = 59.0e0;
        XMAX.at0(19) = 59.0e0;
    }
    M = NPT + NPT - 1;
    FACT = 4.8e0 + 0.4e0 * NPT;
    if (X < FACT) goto L120;
    X2 = 0.5e0 / X;
    XINV = X2 + X2;
    F1 = std::sqrt(1.5707963267949e0 * X2);
    if (X >= XMAX(M)) goto L90;
    X3 = std::exp(-X);
    if (X > 21.6e0) goto L30;
    if (X > 18.2e0) goto L40;
    if (X > (12.0e0 + 0.1e0 * NPT)) goto L20;
    if (X > (9.2e0 + 0.2e0 * NPT)) goto L10;
    F1 = F1 + ((((((4.6897511375022e-1 * XINV - 6.9955602298985e-1) * XINV + 5.3689283271887e-1) * XINV - 3.2883030418398e-1) * XINV + 2.4645596956002e-1) * XINV - 4.9984072848436e-1) * XINV - 3.1501078774085e-6) * X3;
    goto L50;
    L10:;
    F1 = (((-(1.8784686463512e-1 * XINV) + 2.2991849164985e-1) * XINV - 4.9893752514047e-1) * XINV - 2.1916512131607e-5) * X3 + F1;
    goto L50;
    L20:;
    F1 = ((1.9623264149430e-1 * XINV - 4.9695241464490e-1) * XINV - 6.0156581186481e-5) * X3 + F1;
    goto L50;
    L30:;
    F1 = F1 - X3 * X2;
    goto L50;
    L40:;
    F1 = F1 - X3 * X2 * (1.0e0 - X2);
    L50:;
    F(1) = F1;
    { auto t441_ = M;
      if (t441_ < 0) goto L80; else if (t441_ == 0) goto L80; else goto L60; }
    L60:;
    X23 = X2 * X3;
    for (I_ = 1; I_ <= M; ++I_) {
        F(I_ + 1) = F(I_) * X2 - X23;
        X2 = X2 + XINV;
    }
    L80:;
    return;
    L90:;
    F(1) = F1;
    { auto t442_ = M;
      if (t442_ < 0) goto L80; else if (t442_ == 0) goto L80; else goto L100; }
    L100:;
    for (I_ = 1; I_ <= M; ++I_) {
        F(I_ + 1) = F(I_) * X2;
        X2 = X2 + XINV;
    }
    return;
    L120:;
    { auto t443_ = X - 1.0e-10;
      if (t443_ < 0) goto L130; else if (t443_ == 0) goto L150; else goto L150; }
    L130:;
    J = M + 1;
    for (I_ = 1; I_ <= J; ++I_) {
        F(I_) = DJI(I_);
    }
    return;
    L150:;
    { auto t444_ = X - 1.0e-5;
      if (t444_ < 0) goto L160; else if (t444_ == 0) goto L180; else goto L180; }
    L160:;
    J = M + 1;
    for (I_ = 1; I_ <= J; ++I_) {
        F(I_) = DJI(I_) - X * DJI(I_ + 1);
    }
    return;
    L180:;
    X2 = X + X;
    I_ = X2 + MADD(M);
    J = I_;
    X3 = std::exp(-X);
    F(J + 1) = 0.0e0;
    for (K = 1; K <= I_; ++K) {
        F(J) = (F(J + 1) * X2 + X3) * DJI(J);
        J = J - 1;
    }
    return;
}

void ROOTS() {
    FArr<double, 1> WHI(reinterpret_cast<double*>(cb_RTDATA + 0), 15);
    FArr<double, 1> WLOW(reinterpret_cast<double*>(cb_RTDATA + 120), 15);
    FArr<double, 1> RHI(reinterpret_cast<double*>(cb_RTDATA + 240), 15);
    FArr<double, 1> RLOW(reinterpret_cast<double*>(cb_RTDATA + 360), 15);
    FArr<double, 1> RFAC(reinterpret_cast<double*>(cb_RTDATA + 480), 15);
    FArr<double, 1> AMPS(reinterpret_cast<double*>(cb_RTDATA + 600), 9);
    FArr<i64, 1> IPOINT(reinterpret_cast<i64*>(cb_RTDATA + 672), 9);
    FArr<i64, 1> MADD(reinterpret_cast<i64*>(cb_RTDATA + 744), 20);
    double& X = *reinterpret_cast<double*>(cb_RTWT + 0);
    FArr<double, 1> ROOT(reinterpret_cast<double*>(cb_RTWT + 8), 12);
    FArr<double, 1> WT(reinterpret_cast<double*>(cb_RTWT + 104), 12);
    i64& NPT = *reinterpret_cast<i64*>(cb_RTWT + 200);
    i64& NPT2 = *reinterpret_cast<i64*>(cb_RTWT + 208);
    FArr<double, 1> DJI(reinterpret_cast<double*>(cb_RTWT + 216), 60);
    lgc JUMP{};
    double F_s[60];
    FArr<double, 1> F(F_s, 60);
    double BETA_s[12];
    FArr<double, 1> BETA(BETA_s, 12);
    double GAMMA_s[12];
    FArr<double, 1> GAMMA(GAMMA_s, 12);
    double V_s[12];
    FArr<double, 1> V(V_s, 12);
    static double D_s[12];
    FArr<double, 1> D(D_s, 12);
    static i64 M1{};
    static i64 MS2{};
    static i64 M24{};
    static double EPS{};
    i64 MPRIME{};
    i64 MPRIM2{};
    i64 IFLAG{};
    double XMAX{};
    i64 IPT{};
    double A{};
    double A1{};
    i64 MM{};
    i64 IBAS{};
    i64 JBAS{};
    i64 MAX_{};
    i64 K{};
    double CFAC{};
    double AX{};
    double BET{};
    double GAM{};
    double R{};
    double EPSI{};
    double RRR{};
    i64 ICOUNT{};
    double TOP{};
    double DD{};
    double VV{};
    double SCALE{};
    i64 I_{};
    double RR{};
    static const char FMT_123[] = "(1X,'NO CONVERGENCE',F15.6,I6)";
    static bool data_done_ = false;
    if (!data_done_) {
        data_done_ = true;
        M1 = 1;
        MS2 = -2;
        M24 = 24;
        EPS = 1.0e-12;
        D(1) = 1.0e0;
    }
    NPT2 = NPT - 2;
    MPRIME = NPT + NPT - 1;
    MPRIM2 = MPRIME - 1;
    IFLAG = IPOINT(NPT);
    XMAX = AMPS(NPT);
    if (X > 1.0e-11) goto L30;
    for (IPT = 1; IPT <= NPT; ++IPT) {
        ROOT(IPT) = RLOW(IFLAG + IPT);
        WT(IPT) = WLOW(IFLAG + IPT);
    }
    goto L190;
    L30:;
    if (X >= XMAX) goto L170;
    FFUN(X, F.ptr(), NPT, DJI.ptr(), MADD.ptr());
    A = F(2) / F(1);
    if (NPT > M1) goto L50;
    ROOT(1) = A;
    WT(1) = F(1);
    goto L190;
    L50:;
    A1 = A;
    for (MM = 1; MM <= MPRIM2; ++MM) {
        F(MM + 24) = F(MM + 2) - A * F(MM + 1);
    }
    IBAS = 0;
    JBAS = M24;
    MAX_ = MPRIM2;
    for (K = 2; K <= NPT; ++K) {
        CFAC = F(JBAS + 1);
        AX = F(JBAS + 2) / CFAC;
        BET = A - AX;
        BETA(K - 1) = BET;
        A = AX;
        GAM = -(CFAC / F(IBAS + 1));
        GAMMA(K - 1) = GAM;
        if (K == NPT) goto L90;
        MAX_ = MAX_ + MS2;
        for (MM = 1; MM <= MAX_; ++MM) {
            F(IBAS + MM) = BET * F(JBAS + MM + 1) + GAM * F(IBAS + MM + 2) + F(JBAS + MM + 2);
        }
        IBAS = JBAS;
        JBAS = M24 - JBAS;
    }
    L90:;
    GAM = 0.0e0;
    for (K = 1; K <= NPT; ++K) {
        R = RLOW(IFLAG + K) / (RFAC(IFLAG + K) * X + 1.0e0);
        if (X > 17.0e0) R = RHI(IFLAG + K) / X;
        ROOT(K) = R;
        GAM = GAM + R;
    }
    EPSI = EPS * AX;
    for (MM = 1; MM <= NPT; ++MM) {
        RRR = ROOT(MM);
        R = RRR * AX / GAM;
        JUMP = 0;
        for (ICOUNT = 1; ICOUNT <= 50; ++ICOUNT) {
            V(1) = R - A1;
            TOP = R + BETA(1);
            DD = V(1) + TOP;
            D(2) = DD;
            VV = V(1) * TOP + GAMMA(1);
            { auto t445_ = NPT2;
              if (t445_ < 0) goto L130; else if (t445_ == 0) goto L130; else goto L110; }
            L110:;
            V(2) = VV;
            for (K = 3; K <= NPT; ++K) {
                TOP = R + BETA(K - 1);
                DD = TOP * DD + GAMMA(K - 1) * D(K - 2) + VV;
                D(K) = DD;
                VV = TOP * VV + GAMMA(K - 1) * V(K - 2);
                V(K) = VV;
            }
            L130:;
            SCALE = VV / DD;
            R = R - SCALE;
            if (JUMP) goto L150;
            if (f_abs(SCALE) < EPSI) JUMP = 1;
        }
        L150:;
        ROOT(MM) = R;
        WT(MM) = CFAC / (DD * V(NPT - 1));
        AX = AX - R;
        GAM = GAM - RRR;
    }
    goto L190;
    L170:;
    TOP = 1.0e0 / X;
    SCALE = std::sqrt(TOP);
    for (IPT = 1; IPT <= NPT; ++IPT) {
        ROOT(IPT) = RHI(IFLAG + IPT) * TOP;
        WT(IPT) = WHI(IFLAG + IPT) * SCALE;
    }
    L190:;
    for (I_ = 1; I_ <= NPT; ++I_) {
        RR = ROOT(I_);
        ROOT(I_) = RR / (1.0e0 - RR);
    }
    return;
}

void LIGEN(double* __restrict__ A_p, double* __restrict__ Q_p, double* __restrict__ E_p, i64* __restrict__ IKY_p, i64& __restrict__ N, i64& __restrict__ NDIM, i64& __restrict__ ITYPE, double& __restrict__ THRESH) {
    constexpr i64 MAXCEN = 200;
    constexpr i64 MAXN3 = 600;
    constexpr i64 MAXEXP = 4400;
    constexpr i64 MAXBFN = 1350;
    constexpr i64 MAXSHL = 500;
    constexpr i64 MAXSML = MAXCEN * MAXCEN + 40;
    constexpr i64 JNKSML = MAXSML - MAXBFN;
    FArr<double, 1> Y(reinterpret_cast<double*>(cb_SMALL + 0), MAXBFN);
    FArr<double, 1> XJNK(reinterpret_cast<double*>(cb_SMALL + 10800), JNKSML);
    FArr<double, 1> A(A_p, Dim(1, 0));
    FArr<double, 2> Q(Q_p, NDIM, N);
    FArr<double, 1> E(E_p, Dim(1, 0));
    FArr<i64, 1> IKY(IKY_p, Dim(1, 0));
    static double ZERO{};
    static double ONE{};
    static double HALF{};
    static double TENTH{};
    static i64 MS1{};
    static i64 M1{};
    i64 I_{};
    i64 J{};
    double TE{};
    i64 I1{};
    i64 IKYI{};
    double TEMP{};
    i64 IP1{};
    i64 ITEST{};
    i64 II{};
    i64 IR{};
    i64 IJ{};
    double VIJ{};
    double VII{};
    i64 J1{};
    i64 JP1{};
    i64 IKYJ{};
    i64 JJ{};
    double VJJ{};
    double TEM{};
    double COST{};
    double SINT{};
    i64 K{};
    i64 MIN_{};
    i64 JM{};
    double EM{};
    i64 MAX_{};
    static bool data_done_ = false;
    if (!data_done_) {
        data_done_ = true;
        ZERO = 0.0e0;
        ONE = 1.0e0;
        HALF = 0.5e0;
        TENTH = 0.1e0;
        MS1 = -1;
        M1 = 1;
    }
    for (I_ = 1; I_ <= N; ++I_) {
        for (J = 1; J <= N; ++J) {
            Q(I_, J) = ZERO;
        }
        Q(I_, I_) = ONE;
    }
    if (N == M1) goto L380;
    L30:;
    TE = ZERO;
    for (I_ = 2; I_ <= N; ++I_) {
        I1 = I_ + MS1;
        IKYI = IKY(I_);
        for (J = 1; J <= I1; ++J) {
            TEMP = f_abs(A(J + IKYI));
            if (TE < TEMP) TE = TEMP;
        }
    }
    if (TE < THRESH) goto L200;
    TE = TE * TENTH;
    for (I_ = 2; I_ <= N; ++I_) {
        I1 = I_ + MS1;
        IP1 = I_ + M1;
        IKYI = IKY(I_);
        ITEST = N - IP1;
        II = I_ + IKYI;
        for (IR = 1; IR <= N; ++IR) {
            Y(IR) = Q(IR, I_);
        }
        for (J = 1; J <= I1; ++J) {
            IJ = J + IKYI;
            VIJ = A(IJ);
            if (f_abs(VIJ) < TE) goto L170;
            VII = A(II) * HALF;
            J1 = J + MS1;
            JP1 = J + M1;
            IKYJ = IKY(J);
            JJ = J + IKYJ;
            VJJ = A(JJ) * HALF;
            TEMP = VII - VJJ;
            TEM = std::sqrt(TEMP * TEMP + VIJ * VIJ);
            { auto t446_ = TEMP;
              if (t446_ < 0) goto L60; else if (t446_ == 0) goto L70; else goto L70; }
            L60:;
            TEM = -TEM;
            L70:;
            COST = (TEMP + TEM) / VIJ;
            SINT = std::sqrt(ONE / (ONE + COST * COST));
            COST = COST * SINT;
            TEMP = VII + VJJ;
            A(II) = TEMP + TEM;
            A(JJ) = TEMP - TEM;
            A(IJ) = ZERO;
            { auto t447_ = J1;
              if (t447_ < 0) goto L100; else if (t447_ == 0) goto L100; else goto L80; }
            L80:;
            for (K = 1; K <= J1; ++K) {
                JJ = K + IKYJ;
                VIJ = A(K + IKYI);
                A(K + IKYI) = VIJ * COST + A(JJ) * SINT;
                A(JJ) = A(JJ) * COST - VIJ * SINT;
            }
            L100:;
            if (I1 < JP1) goto L120;
            for (K = JP1; K <= I1; ++K) {
                JJ = IKY(K) + J;
                VIJ = A(K + IKYI);
                A(K + IKYI) = VIJ * COST + A(JJ) * SINT;
                A(JJ) = A(JJ) * COST - VIJ * SINT;
            }
            L120:;
            { auto t448_ = ITEST;
              if (t448_ < 0) goto L150; else if (t448_ == 0) goto L130; else goto L130; }
            L130:;
            for (K = IP1; K <= N; ++K) {
                IJ = IKY(K) + I_;
                JJ = J + IKY(K);
                VIJ = A(IJ);
                A(IJ) = VIJ * COST + A(JJ) * SINT;
                A(JJ) = A(JJ) * COST - VIJ * SINT;
            }
            L150:;
            for (K = 1; K <= N; ++K) {
                VJJ = Q(K, J);
                Q(K, J) = VJJ * COST - Y(K) * SINT;
                Y(K) = Y(K) * COST + VJJ * SINT;
            }
            L170:;
        }
        for (IR = 1; IR <= N; ++IR) {
            Q(IR, I_) = Y(IR);
        }
    }
    goto L30;
    L200:;
    for (I_ = 1; I_ <= N; ++I_) {
        E(I_) = A(IKY(I_) + I_);
    }
    switch (ITYPE) {
        case 1: goto L210;
        case 2: goto L250;
        case 3: goto L370;
        default: break;
    }
    L210:;
    for (MIN_ = 1; MIN_ <= N; ++MIN_) {
        JM = MIN_;
        EM = E(MIN_);
        for (J = MIN_; J <= N; ++J) {
            if (E(J) >= EM) goto L220;
            EM = E(J);
            JM = J;
            L220:;
        }
        if (JM == MIN_) goto L240;
        TEMP = E(JM);
        E(JM) = E(MIN_);
        E(MIN_) = TEMP;
        for (J = 1; J <= N; ++J) {
            TEMP = Q(J, JM);
            Q(J, JM) = Q(J, MIN_);
            Q(J, MIN_) = TEMP;
        }
        L240:;
    }
    goto L370;
    L250:;
    for (MAX_ = 1; MAX_ <= N; ++MAX_) {
        JM = MAX_;
        EM = E(MAX_);
        for (J = MAX_; J <= N; ++J) {
            if (E(J) <= EM) goto L260;
            JM = J;
            EM = E(J);
            L260:;
        }
        if (JM == MAX_) goto L280;
        TEMP = E(JM);
        E(JM) = E(MAX_);
        E(MAX_) = TEMP;
        for (J = 1; J <= N; ++J) {
            TEMP = Q(J, JM);
            Q(J, JM) = Q(J, MAX_);
            Q(J, MAX_) = TEMP;
        }
        L280:;
    }
    L370:;
    return;
    L380:;
    E(1) = A(1);
    return;
}

void STANDV() {
    constexpr i64 MAXCEN = 200;
    constexpr i64 MAXN3 = 600;
    constexpr i64 MAXEXP = 4400;
    constexpr i64 MAXBFN = 1350;
    constexpr i64 MAXSHL = 500;
    constexpr i64 MAXNX = (MAXBFN * (MAXBFN + 1)) / 2;
    constexpr i64 MXBIGG = 3 * MAXNX + 1040;
    constexpr i64 JKBIGG = MXBIGG - 4096;
    constexpr i64 MXBIGK = MAXNX;
    constexpr i64 MAXBIG = 2 * MAXN3 * MAXN3 + 3 * MAXN3;
    constexpr i64 JNKBIG = MAXBIG - 1776;
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    double& EN = *reinterpret_cast<double*>(cb_SCFBLK + 0);
    double& ETOT = *reinterpret_cast<double*>(cb_SCFBLK + 8);
    double& EHF = *reinterpret_cast<double*>(cb_SCFBLK + 16);
    FArr<double, 1> SH1(reinterpret_cast<double*>(cb_SCFBLK + 24), 2);
    FArr<double, 1> SH2(reinterpret_cast<double*>(cb_SCFBLK + 40), 2);
    FArr<double, 1> GAP1(reinterpret_cast<double*>(cb_SCFBLK + 56), 2);
    FArr<double, 1> GAP2(reinterpret_cast<double*>(cb_SCFBLK + 72), 2);
    double& D12 = *reinterpret_cast<double*>(cb_SCFBLK + 88);
    double& D13 = *reinterpret_cast<double*>(cb_SCFBLK + 96);
    double& D23 = *reinterpret_cast<double*>(cb_SCFBLK + 104);
    double& CANA = *reinterpret_cast<double*>(cb_SCFBLK + 112);
    double& CANB = *reinterpret_cast<double*>(cb_SCFBLK + 120);
    double& CANC = *reinterpret_cast<double*>(cb_SCFBLK + 128);
    lgc& FIXED = *reinterpret_cast<lgc*>(cb_SCFBLK + 136);
    lgc& LEX = *reinterpret_cast<lgc*>(cb_SCFBLK + 144);
    lgc& LDAM12 = *reinterpret_cast<lgc*>(cb_SCFBLK + 152);
    lgc& LDAM13 = *reinterpret_cast<lgc*>(cb_SCFBLK + 160);
    lgc& LDAM23 = *reinterpret_cast<lgc*>(cb_SCFBLK + 168);
    lgc& LDIIS = *reinterpret_cast<lgc*>(cb_SCFBLK + 176);
    i64& NCYC = *reinterpret_cast<i64*>(cb_SCFBLK + 184);
    i64& ISCHM = *reinterpret_cast<i64*>(cb_SCFBLK + 192);
    i64& LOCK = *reinterpret_cast<i64*>(cb_SCFBLK + 200);
    i64& MAXIT = *reinterpret_cast<i64*>(cb_SCFBLK + 208);
    i64& NCONV = *reinterpret_cast<i64*>(cb_SCFBLK + 216);
    i64& LOKCYC = *reinterpret_cast<i64*>(cb_SCFBLK + 224);
    double& TSTART = *reinterpret_cast<double*>(cb_TIMEX + 0);
    double& TI = *reinterpret_cast<double*>(cb_TIMEX + 8);
    double& TX = *reinterpret_cast<double*>(cb_TIMEX + 16);
    double& TIM = *reinterpret_cast<double*>(cb_TIMEX + 24);
    double& TJUNK = *reinterpret_cast<double*>(cb_TIMEX + 32);
    double& TIMMAX = *reinterpret_cast<double*>(cb_TIMEX + 40);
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
    i64& LADAPT = *reinterpret_cast<i64*>(cb_OPTNS + 48);
    i64& LSKIP = *reinterpret_cast<i64*>(cb_OPTNS + 56);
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
    double& XX = *reinterpret_cast<double*>(cb_RTWT + 0);
    FArr<double, 1> U(reinterpret_cast<double*>(cb_RTWT + 8), 12);
    FArr<double, 1> W(reinterpret_cast<double*>(cb_RTWT + 104), 12);
    i64& NROOTS = *reinterpret_cast<i64*>(cb_RTWT + 200);
    i64& IJUNK = *reinterpret_cast<i64*>(cb_RTWT + 208);
    FArr<double, 1> ZJUNK(reinterpret_cast<double*>(cb_RTWT + 216), 60);
    i64& NAT = *reinterpret_cast<i64*>(cb_INFOA + 0);
    i64& ICH = *reinterpret_cast<i64*>(cb_INFOA + 8);
    i64& MUL = *reinterpret_cast<i64*>(cb_INFOA + 16);
    i64& NUM = *reinterpret_cast<i64*>(cb_INFOA + 24);
    i64& NNP = *reinterpret_cast<i64*>(cb_INFOA + 32);
    i64& NE = *reinterpret_cast<i64*>(cb_INFOA + 40);
    i64& NA = *reinterpret_cast<i64*>(cb_INFOA + 48);
    i64& NB = *reinterpret_cast<i64*>(cb_INFOA + 56);
    FArr<double, 1> ZAN(reinterpret_cast<double*>(cb_INFOA + 64), MAXCEN);
    FArr<double, 2> C(reinterpret_cast<double*>(cb_INFOA + 1664), 3, MAXCEN);
    i64& NVAR = *reinterpret_cast<i64*>(cb_INFOA + 6464);
    i64& NPAR = *reinterpret_cast<i64*>(cb_INFOA + 6472);
    i64& NVAL = *reinterpret_cast<i64*>(cb_INFOA + 6480);
    i64& NUQ = *reinterpret_cast<i64*>(cb_INFOA + 6488);
    double& CFR = *reinterpret_cast<double*>(cb_INFOA + 6496);
    double& CFA = *reinterpret_cast<double*>(cb_INFOA + 6504);
    FArr<i64, 1> KONTYP(reinterpret_cast<i64*>(cb_INFOA + 6512), MAXCEN);
    FArr<i64, 1> P1(reinterpret_cast<i64*>(cb_INFOA + 8112), MAXCEN);
    FArr<i64, 1> P2(reinterpret_cast<i64*>(cb_INFOA + 9712), MAXCEN);
    FArr<i64, 1> P3(reinterpret_cast<i64*>(cb_INFOA + 11312), MAXCEN);
    FArr<i64, 1> KR(reinterpret_cast<i64*>(cb_INFOA + 12912), MAXCEN);
    FArr<i64, 1> KA(reinterpret_cast<i64*>(cb_INFOA + 14512), MAXCEN);
    FArr<i64, 1> KB(reinterpret_cast<i64*>(cb_INFOA + 16112), MAXCEN);
    FArr<double, 1> PARVAL(reinterpret_cast<double*>(cb_INFOA + 17712), MAXN3);
    FArr<double, 1> ZZIN(reinterpret_cast<double*>(cb_INFOA + 22512), MAXCEN);
    FArr<double, 1> X(reinterpret_cast<double*>(cb_INFOA + 24112), MAXN3);
    CArr<1> ANAM((cb_INFOB + 0), 8, MAXCEN);
    CArr<1> BFLAB((cb_INFOB + 1600), 12, MAXBFN);
    CArr<1> PARNAM((cb_INFOB + 17800), 8, MAXN3);
    CArr<1> ATNAM((cb_INFOB + 22600), 8, MAXCEN);
    FArr<double, 1> EX(reinterpret_cast<double*>(cb_NSHEL + 0), MAXEXP);
    FArr<double, 1> CS(reinterpret_cast<double*>(cb_NSHEL + 35200), MAXEXP);
    FArr<double, 1> CP(reinterpret_cast<double*>(cb_NSHEL + 70400), MAXEXP);
    FArr<double, 1> CD(reinterpret_cast<double*>(cb_NSHEL + 105600), MAXEXP);
    FArr<i64, 1> KSTART(reinterpret_cast<i64*>(cb_NSHEL + 140800), MAXSHL);
    FArr<i64, 1> KATOM(reinterpret_cast<i64*>(cb_NSHEL + 144800), MAXSHL);
    FArr<i64, 1> KTYPE(reinterpret_cast<i64*>(cb_NSHEL + 148800), MAXSHL);
    FArr<i64, 1> KNG(reinterpret_cast<i64*>(cb_NSHEL + 152800), MAXSHL);
    FArr<i64, 1> KLOC(reinterpret_cast<i64*>(cb_NSHEL + 156800), MAXSHL);
    FArr<i64, 1> KMIN(reinterpret_cast<i64*>(cb_NSHEL + 160800), MAXSHL);
    FArr<i64, 1> KMAX(reinterpret_cast<i64*>(cb_NSHEL + 164800), MAXSHL);
    i64& NSHELL = *reinterpret_cast<i64*>(cb_NSHEL + 168800);
    i64& NSEL2 = *reinterpret_cast<i64*>(cb_NSHEL + 168808);
    i64& MAXQ = *reinterpret_cast<i64*>(cb_MAXLEN + 0);
    double& XINT = *reinterpret_cast<double*>(cb_BIG + 0);
    double& YINT = *reinterpret_cast<double*>(cb_BIG + 8);
    double& ZINT = *reinterpret_cast<double*>(cb_BIG + 16);
    double& T = *reinterpret_cast<double*>(cb_BIG + 24);
    double& X0 = *reinterpret_cast<double*>(cb_BIG + 32);
    double& Y0 = *reinterpret_cast<double*>(cb_BIG + 40);
    double& Z0 = *reinterpret_cast<double*>(cb_BIG + 48);
    double& XI = *reinterpret_cast<double*>(cb_BIG + 56);
    double& YI = *reinterpret_cast<double*>(cb_BIG + 64);
    double& ZI = *reinterpret_cast<double*>(cb_BIG + 72);
    double& XJ = *reinterpret_cast<double*>(cb_BIG + 80);
    double& YJ = *reinterpret_cast<double*>(cb_BIG + 88);
    double& ZJ = *reinterpret_cast<double*>(cb_BIG + 96);
    i64& NI = *reinterpret_cast<i64*>(cb_BIG + 104);
    i64& NJ = *reinterpret_cast<i64*>(cb_BIG + 112);
    FArr<double, 1> S(reinterpret_cast<double*>(cb_BIG + 120), 36);
    FArr<double, 1> G(reinterpret_cast<double*>(cb_BIG + 408), 36);
    FArr<double, 1> FT(reinterpret_cast<double*>(cb_BIG + 696), 36);
    FArr<double, 1> DIJ(reinterpret_cast<double*>(cb_BIG + 984), 400);
    FArr<double, 1> XIN(reinterpret_cast<double*>(cb_BIG + 4184), 400);
    FArr<double, 1> YIN(reinterpret_cast<double*>(cb_BIG + 7384), 400);
    FArr<double, 1> ZIN(reinterpret_cast<double*>(cb_BIG + 10584), 400);
    FArr<i64, 1> IJX(reinterpret_cast<i64*>(cb_BIG + 13784), 36);
    FArr<i64, 1> IJY(reinterpret_cast<i64*>(cb_BIG + 14072), 36);
    FArr<i64, 1> IJZ(reinterpret_cast<i64*>(cb_BIG + 14360), 36);
    FArr<double, 1> QJNK(reinterpret_cast<double*>(cb_BIG + 14648), JNKBIG);
    FArr<double, 1> Q(reinterpret_cast<double*>(cb_BIGG + 0), MXBIGG);
    lgc IANDJ{};
    lgc OUT{};
    lgc NORM{};
    lgc DOUBLE{};
    char FILE__s[64];
    FStr FILE_(FILE__s, 64);
    FILE_.fill();
    static double ZERO{};
    static double PT5{};
    static double TWO{};
    static double THREE{};
    static double FIVE{};
    static double SEVEN{};
    static double ONE{};
    static double PI212{};
    i64 IBLOK{};
    i64 II1{};
    i64 II2{};
    i64 NWORD{};
    double TOLA{};
    i64 I_{};
    i64 II{};
    i64 I1{};
    i64 I2{};
    i64 LIT{};
    i64 MINI{};
    i64 MAXI{};
    i64 LOCI{};
    i64 JJ{};
    double CUTOFF{};
    double TOL{};
    i64 J{};
    i64 J1{};
    i64 J2{};
    i64 LJT{};
    i64 MINJ{};
    i64 MAXJ{};
    i64 LOCJ{};
    double RR{};
    i64 IJ{};
    i64 MAX_{};
    i64 JGMAX{};
    i64 IG{};
    double AI{};
    double ARRI{};
    double AXI{};
    double AYI{};
    double AZI{};
    double CSI{};
    double CPI{};
    double CDI{};
    i64 JG{};
    double AJ{};
    double AA{};
    double AAINV{};
    double DUM{};
    double FAC{};
    double CSJ{};
    double CPJ{};
    double CDJ{};
    double AX{};
    double AY{};
    double AZ{};
    double TINV{};
    double T1{};
    double T2{};
    i64 IN{};
    i64 JN{};
    i64 N{};
    i64 NX{};
    i64 NY{};
    i64 NZ{};
    double YZ{};
    double DUM1{};
    double AAX{};
    double AAY{};
    double AAZ{};
    i64 IC{};
    double ZNUC{};
    double CX{};
    double CY{};
    double CZ{};
    i64 MM{};
    i64 K{};
    double UU{};
    double WW{};
    double TT{};
    double FACTOR{};
    i64 NN{};
    i64 LI{};
    i64 LJ{};
    double ENUC{};
    i64 IAO1E{};
    i64 NUMSQ{};
    static const char FMT_10[] = "(//,10X,20(1H*),//,10X,'1 ELECTRON INTEGRALS', //,10X,20(1H*))";
    static const char FMT_420[] = "(1H ,/,' ....... END OF ONE-ELECTRON INTEGRALS ......',//)";
    static const char FMT_430[] = "(//1X,'INSUFFICIENT TIME TO CONTINUE, RESTART')";
    static bool data_done_ = false;
    if (!data_done_) {
        data_done_ = true;
        ZERO = 0.0e0;
        PT5 = 0.5e0;
        TWO = 2.0e0;
        THREE = 3.0e0;
        FIVE = 5.0e0;
        SEVEN = 7.0e0;
        ONE = 1.0e0;
        PI212 = 1.1283791670955e0;
    }
    if (NPRINT == 3) {
        {
            Out iow_(IW, FMT_10, nullptr);
        }
    }
    IBLOK = 0;
    II1 = 1 + NNP;
    II2 = II1 + NNP;
    if (II2 > MAXQ) HONDER(lv<i64>(999));
    NWORD = NNP;
    TOLA = 2.30258e0 * ITOL;
    OUT = NPRINT == 3;
    NORM = NORMF != 1 || NORMP != 1;
    for (I_ = 1; I_ <= NNP; ++I_) {
        Q(I_) = ZERO;
        Q(II1 + I_ - 1) = ZERO;
    }
    { const i64 hi449_ = NSHELL;
      for (II = 1; II <= hi449_; ++II) {
        I_ = KATOM(II);
        XI = C(1, I_);
        YI = C(2, I_);
        ZI = C(3, I_);
        I1 = KSTART(II);
        I2 = I1 + KNG(II) - 1;
        LIT = KTYPE(II);
        MINI = KMIN(II);
        MAXI = KMAX(II);
        LOCI = KLOC(II) - MINI;
        for (JJ = 1; JJ <= II; ++JJ) {
            CUTOFF = f_pow(10.0e0, (-ICUT));
            TOL = TOLA;
            J = KATOM(JJ);
            XJ = C(1, J);
            YJ = C(2, J);
            ZJ = C(3, J);
            J1 = KSTART(JJ);
            J2 = J1 + KNG(JJ) - 1;
            LJT = KTYPE(JJ);
            MINJ = KMIN(JJ);
            MAXJ = KMAX(JJ);
            LOCJ = KLOC(JJ) - MINJ;
            NROOTS = (LIT + LJT) / 2;
            RR = f_pow((XI - XJ), 2) + f_pow((YI - YJ), 2) + f_pow((ZI - ZJ), 2);
            IANDJ = II == JJ;
            INDXA(IJX.ptr(), IJY.ptr(), IJZ.ptr(), IJ, MINI, MAXI, MINJ, MAXJ, IANDJ, lv<i64>(4), lv<i64>(1), lv<i64>(1));
            IJ = 0;
            MAX_ = MAXJ;
            for (I_ = MINI; I_ <= MAXI; ++I_) {
                if (IANDJ) MAX_ = I_;
                for (J = MINJ; J <= MAX_; ++J) {
                    IJ = IJ + 1;
                    if (J > 1) goto L60;
                    FT(IJ) = THREE;
                    goto L90;
                    L60:;
                    if (J > 4) goto L70;
                    FT(IJ) = FIVE;
                    goto L90;
                    L70:;
                    FT(IJ) = SEVEN;
                    L90:;
                }
            }
            for (I_ = 1; I_ <= IJ; ++I_) {
                S(I_) = ZERO;
                G(I_) = ZERO;
            }
            JGMAX = J2;
            for (IG = I1; IG <= I2; ++IG) {
                AI = EX(IG);
                ARRI = AI * RR;
                AXI = AI * XI;
                AYI = AI * YI;
                AZI = AI * ZI;
                CSI = CS(IG);
                CPI = CP(IG);
                CDI = CD(IG);
                if (IANDJ) JGMAX = IG;
                for (JG = J1; JG <= JGMAX; ++JG) {
                    AJ = EX(JG);
                    AA = AI + AJ;
                    AAINV = ONE / AA;
                    DUM = AJ * ARRI * AAINV;
                    if (DUM > TOL) goto L270;
                    FAC = std::exp(-DUM);
                    CSJ = CS(JG) * FAC;
                    CPJ = CP(JG) * FAC;
                    CDJ = CD(JG) * FAC;
                    AX = (AXI + AJ * XJ) * AAINV;
                    AY = (AYI + AJ * YJ) * AAINV;
                    AZ = (AZI + AJ * ZJ) * AAINV;
                    DOUBLE = IANDJ && IG != JG;
                    DENFAN(DIJ.ptr(), CSI, CPI, CDI, CSJ, CPJ, CDJ, MINI, MAXI, MINJ, MAXJ, IANDJ, DOUBLE, NORM);
                    T = std::sqrt(AA);
                    TINV = ONE / T;
                    T1 = -(TWO * AJ * AJ * TINV);
                    T2 = -(PT5 * TINV);
                    X0 = AX;
                    Y0 = AY;
                    Z0 = AZ;
                    IN = -4;
                    for (I_ = 1; I_ <= LIT; ++I_) {
                        IN = IN + 4;
                        NI = I_;
                        for (J = 1; J <= LJT; ++J) {
                            JN = IN + J;
                            NJ = J;
                            STVINT();
                            XIN(JN) = XINT * TINV;
                            YIN(JN) = YINT * TINV;
                            ZIN(JN) = ZINT * TINV;
                            NJ = J + 2;
                            STVINT();
                            XIN(JN + 16) = XINT * T1;
                            YIN(JN + 16) = YINT * T1;
                            ZIN(JN + 16) = ZINT * T1;
                            NJ = J - 2;
                            if (NJ > 0) goto L120;
                            XINT = ZERO;
                            YINT = ZERO;
                            ZINT = ZERO;
                            goto L130;
                            L120:;
                            STVINT();
                            L130:;
                            N = (J - 1) * (J - 2);
                            DUM = float(N) * T2;
                            XIN(JN + 32) = XINT * DUM;
                            YIN(JN + 32) = YINT * DUM;
                            ZIN(JN + 32) = ZINT * DUM;
                        }
                    }
                    for (I_ = 1; I_ <= IJ; ++I_) {
                        NX = IJX(I_);
                        NY = IJY(I_);
                        NZ = IJZ(I_);
                        YZ = YIN(NY) * ZIN(NZ);
                        DUM = YZ * XIN(NX);
                        DUM1 = (XIN(NX + 16) + XIN(NX + 32)) * YZ + (YIN(NY + 16) + YIN(NY + 32)) * XIN(NX) * ZIN(NZ) + (ZIN(NZ + 16) + ZIN(NZ + 32)) * XIN(NX) * YIN(NY);
                        S(I_) = S(I_) + DIJ(I_) * DUM;
                        G(I_) = G(I_) + DIJ(I_) * (DUM * AJ * FT(I_) + DUM1);
                    }
                    DUM = PI212 / AA;
                    for (I_ = 1; I_ <= IJ; ++I_) {
                        DIJ(I_) = DIJ(I_) * DUM;
                    }
                    AAX = AA * AX;
                    AAY = AA * AY;
                    AAZ = AA * AZ;
                    { const i64 hi450_ = NAT;
                      for (IC = 1; IC <= hi450_; ++IC) {
                        ZNUC = -ZAN(IC);
                        CX = C(1, IC);
                        CY = C(2, IC);
                        CZ = C(3, IC);
                        XX = AA * (f_pow((AX - CX), 2) + f_pow((AY - CY), 2) + f_pow((AZ - CZ), 2));
                        ROOTS();
                        MM = 0;
                        { const i64 hi451_ = NROOTS;
                          for (K = 1; K <= hi451_; ++K) {
                            UU = AA * U(K);
                            WW = W(K) * ZNUC;
                            TT = AA + UU;
                            T = std::sqrt(TT);
                            TINV = ONE / TT;
                            X0 = (AAX + UU * CX) * TINV;
                            Y0 = (AAY + UU * CY) * TINV;
                            Z0 = (AAZ + UU * CZ) * TINV;
                            IN = -4 + MM;
                            for (I_ = 1; I_ <= LIT; ++I_) {
                                IN = IN + 4;
                                NI = I_;
                                for (J = 1; J <= LJT; ++J) {
                                    JN = IN + J;
                                    NJ = J;
                                    STVINT();
                                    XIN(JN) = XINT;
                                    YIN(JN) = YINT;
                                    ZIN(JN) = ZINT * WW;
                                }
                            }
                            MM = MM + 16;
                        }
                        }
                        for (I_ = 1; I_ <= IJ; ++I_) {
                            NX = IJX(I_);
                            NY = IJY(I_);
                            NZ = IJZ(I_);
                            DUM = ZERO;
                            MM = 0;
                            for (K = 1; K <= NROOTS; ++K) {
                                DUM = DUM + XIN(NX + MM) * YIN(NY + MM) * ZIN(NZ + MM);
                                MM = MM + 16;
                            }
                            FACTOR = DUM * DIJ(I_);
                            G(I_) = G(I_) + FACTOR;
                        }
                    }
                    }
                    L270:;
                }
            }
            MAX_ = MAXJ;
            NN = 0;
            for (I_ = MINI; I_ <= MAXI; ++I_) {
                LI = LOCI + I_;
                IN = (LI * (LI - 1)) / 2;
                if (IANDJ) MAX_ = I_;
                for (J = MINJ; J <= MAX_; ++J) {
                    LJ = LOCJ + J;
                    JN = LJ + IN;
                    NN = NN + 1;
                    Q(JN) = S(NN);
                    Q(II1 + JN - 1) = G(NN);
                    if (f_abs(S(NN)) < CUTOFF) Q(JN) = ZERO;
                    if (f_abs(G(NN)) < CUTOFF) Q(II1 + JN - 1) = ZERO;
                }
            }
        }
    }
    }
    SENUC(ENUC);
    FILE_.assign(cat(cat(sub(FSTR, 1, LENFIL), lit(".")), FUNIT(1)));
    GETIOUNIT(lit("IAO1E   "), IAO1E);
    f_open(IAO1E, OpenSpec().file(FILE_).status(lit("UNKNOWN")).access(lit("SEQUENTIAL")).form(lit("UNFORMATTED")));
    NUMSQ = NUM * (NUM + 1) / 2;
    f_rewind(IAO1E);
    {
        UOut iow_(IAO1E, -1, nullptr);
        iow_ << NUMSQ;
    }
    {
        UOut iow_(IAO1E, -1, nullptr);
        { i64 hi452_ = NUMSQ;
        for (I_ = 1; I_ <= hi452_; ++I_) {
            iow_ << Q(I_);
        }
        }
    }
    {
        UOut iow_(IAO1E, -1, nullptr);
        { i64 hi453_ = NUMSQ;
        for (I_ = 1; I_ <= hi453_; ++I_) {
            iow_ << Q(II1 - 1 + I_);
        }
        }
    }
    f_close(IAO1E, FStr());
    LDA(ISEX(5)) = NWORD;
    LDA(ISEX(6)) = NWORD;
    REVIND();
    if (NPRINT == -5) TIMIT(lv<i64>(3));
    if (NPRINT != -5) TIMIT(lv<i64>(1));
    if (TIM < TIMLIM) return;
    {
        Out iow_(IW, FMT_430, nullptr);
    }
    {
        Out iow_(6, FMT_430, nullptr);
    }
    f_stop();
}
