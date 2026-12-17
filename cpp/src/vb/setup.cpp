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

// Bond finding, ionicity and structure set-up
// Translated from vb2000.f by tools/f2cpp (direct translation, Fortran names and
// semantics preserved).  Routines: FINDNB, FINDBOD, FINDSTDL, LOCVBO, VBOTRK, COMBIN, SETION, CHKRUMER, LION, GOIONICITY, SETCASVB, GENSTR, SETSCVB, RUMERVB, SETVB
#include "vb2000_decl.hpp"

void FINDNB(i64& __restrict__ NATOM, i64* __restrict__ NATNUM_p, double* __restrict__ XYZ_p, i64* __restrict__ NBONDALIST_p, i64* __restrict__ NBONDTYPE_p) {
    FArr<i64, 1> NATNUM(NATNUM_p, Dim(1, 0));
    FArr<double, 2> XYZ(XYZ_p, 3, Dim(1, 0));
    FArr<i64, 2> NBONDALIST(NBONDALIST_p, 10, Dim(1, 0));
    FArr<i64, 2> NBONDTYPE(NBONDTYPE_p, 10, Dim(1, 0));
    static double ARADII_s[110];
    FArr<double, 1> ARADII(ARADII_s, 110);
    static double CARADII_s[330];
    FArr<double, 2> CARADII(CARADII_s, 3, 110);
    i64 I_{};
    i64 NBONDA{};
    i64 J{};
    double DIJ{};
    double DIJT{};
    i64 NATI{};
    i64 NATJ{};
    i64 NBOD{};
    static bool data_done_ = false;
    if (!data_done_) {
        data_done_ = true;
        ARADII.at0(0) = 0.3e0;
        ARADII.at0(1) = 1.5e0;
        ARADII.at0(2) = 1.0e0;
        ARADII.at0(3) = 1.06e0;
        ARADII.at0(4) = 0.88e0;
        ARADII.at0(5) = 0.77e0;
        ARADII.at0(6) = 0.70e0;
        ARADII.at0(7) = 0.66e0;
        ARADII.at0(8) = 0.64e0;
        ARADII.at0(9) = 1.50e0;
        ARADII.at0(10) = 1.0e0;
        ARADII.at0(11) = 1.40e0;
        ARADII.at0(12) = 1.26e0;
        ARADII.at0(13) = 1.17e0;
        ARADII.at0(14) = 1.10e0;
        ARADII.at0(15) = 1.04e0;
        ARADII.at0(16) = 0.99e0;
        ARADII.at0(17) = 1.20e0;
        ARADII.at0(18) = 1.20e0;
        ARADII.at0(19) = 1.20e0;
        ARADII.at0(20) = 1.20e0;
        ARADII.at0(21) = 1.20e0;
        ARADII.at0(22) = 1.20e0;
        ARADII.at0(23) = 1.20e0;
        ARADII.at0(24) = 1.20e0;
        ARADII.at0(25) = 1.20e0;
        ARADII.at0(26) = 1.20e0;
        ARADII.at0(27) = 1.20e0;
        ARADII.at0(28) = 1.20e0;
        ARADII.at0(29) = 1.20e0;
        ARADII.at0(30) = 1.20e0;
        ARADII.at0(31) = 1.20e0;
        ARADII.at0(32) = 1.20e0;
        ARADII.at0(33) = 1.20e0;
        ARADII.at0(34) = 1.20e0;
        ARADII.at0(35) = 1.20e0;
        ARADII.at0(36) = 1.20e0;
        ARADII.at0(37) = 1.20e0;
        ARADII.at0(38) = 1.20e0;
        ARADII.at0(39) = 1.20e0;
        ARADII.at0(40) = 1.20e0;
        ARADII.at0(41) = 1.20e0;
        ARADII.at0(42) = 1.20e0;
        ARADII.at0(43) = 1.20e0;
        ARADII.at0(44) = 1.20e0;
        ARADII.at0(45) = 1.20e0;
        ARADII.at0(46) = 1.20e0;
        ARADII.at0(47) = 1.20e0;
        ARADII.at0(48) = 1.20e0;
        ARADII.at0(49) = 1.20e0;
        ARADII.at0(50) = 1.20e0;
        ARADII.at0(51) = 1.20e0;
        ARADII.at0(52) = 1.20e0;
        ARADII.at0(53) = 1.20e0;
        ARADII.at0(54) = 1.20e0;
        ARADII.at0(55) = 1.20e0;
        ARADII.at0(56) = 1.20e0;
        ARADII.at0(57) = 1.20e0;
        ARADII.at0(58) = 1.20e0;
        ARADII.at0(59) = 1.20e0;
        ARADII.at0(60) = 1.20e0;
        ARADII.at0(61) = 1.20e0;
        ARADII.at0(62) = 1.20e0;
        ARADII.at0(63) = 1.20e0;
        ARADII.at0(64) = 1.20e0;
        ARADII.at0(65) = 1.20e0;
        ARADII.at0(66) = 1.20e0;
        ARADII.at0(67) = 1.20e0;
        ARADII.at0(68) = 1.20e0;
        ARADII.at0(69) = 1.20e0;
        ARADII.at0(70) = 1.20e0;
        ARADII.at0(71) = 1.20e0;
        ARADII.at0(72) = 1.20e0;
        ARADII.at0(73) = 1.20e0;
        ARADII.at0(74) = 1.20e0;
        ARADII.at0(75) = 1.20e0;
        ARADII.at0(76) = 1.20e0;
        ARADII.at0(77) = 1.20e0;
        ARADII.at0(78) = 1.20e0;
        ARADII.at0(79) = 1.20e0;
        ARADII.at0(80) = 1.20e0;
        ARADII.at0(81) = 1.20e0;
        ARADII.at0(82) = 1.20e0;
        ARADII.at0(83) = 1.20e0;
        ARADII.at0(84) = 1.20e0;
        ARADII.at0(85) = 1.20e0;
        ARADII.at0(86) = 1.20e0;
        ARADII.at0(87) = 1.20e0;
        ARADII.at0(88) = 1.20e0;
        ARADII.at0(89) = 1.20e0;
        ARADII.at0(90) = 1.20e0;
        ARADII.at0(91) = 1.20e0;
        ARADII.at0(92) = 1.20e0;
        ARADII.at0(93) = 1.20e0;
        ARADII.at0(94) = 1.20e0;
        ARADII.at0(95) = 1.20e0;
        ARADII.at0(96) = 1.20e0;
        ARADII.at0(97) = 1.20e0;
        ARADII.at0(98) = 1.20e0;
        ARADII.at0(99) = 1.20e0;
        ARADII.at0(100) = 1.20e0;
        ARADII.at0(101) = 1.20e0;
        ARADII.at0(102) = 1.20e0;
        ARADII.at0(103) = 1.20e0;
        ARADII.at0(104) = 1.20e0;
        ARADII.at0(105) = 1.20e0;
        ARADII.at0(106) = 1.20e0;
        ARADII.at0(107) = 1.20e0;
        ARADII.at0(108) = 1.20e0;
        ARADII.at0(109) = 1.20e0;
        for (i64 k_ = 0; k_ < 330; ++k_) CARADII.at0(k_) = 0.0e0;
    }
    CARADII(1, 1) = 0.30e0;
    CARADII(1, 5) = 0.81e0;
    CARADII(2, 5) = 0.71e0;
    CARADII(3, 5) = 0.64e0;
    CARADII(1, 6) = 0.772e0;
    CARADII(2, 6) = 0.667e0;
    CARADII(3, 6) = 0.603e0;
    CARADII(1, 7) = 0.74e0;
    CARADII(2, 7) = 0.62e0;
    CARADII(3, 7) = 0.55e0;
    CARADII(1, 8) = 0.74e0;
    CARADII(2, 8) = 0.62e0;
    CARADII(3, 8) = 0.55e0;
    CARADII(1, 9) = 0.72e0;
    CARADII(2, 9) = 0.60e0;
    CARADII(1, 14) = 1.17e0;
    CARADII(2, 14) = 1.07e0;
    CARADII(3, 14) = 1.00e0;
    CARADII(1, 15) = 1.10e0;
    CARADII(2, 15) = 1.00e0;
    CARADII(3, 15) = 0.93e0;
    CARADII(1, 16) = 1.04e0;
    CARADII(2, 16) = 0.94e0;
    CARADII(3, 16) = 0.87e0;
    CARADII(1, 17) = 0.99e0;
    CARADII(1, 17) = 0.89e0;
    { const i64 hi115_ = NATOM;
      for (I_ = 1; I_ <= hi115_; ++I_) {
        NBONDA = 0;
        { const i64 hi116_ = NATOM;
          for (J = 1; J <= hi116_; ++J) {
            DIJ = std::sqrt(f_pow((XYZ(1, I_) - XYZ(1, J)), 2) + f_pow((XYZ(2, I_) - XYZ(2, J)), 2) + f_pow((XYZ(3, I_) - XYZ(3, J)), 2));
            DIJT = (ARADII(NATNUM(I_)) + ARADII(NATNUM(J))) * 1.30e0;
            if (DIJ <= DIJT && I_ != J) {
                NBONDA = NBONDA + 1;
                NBONDALIST(NBONDA + 1, I_) = J;
                NATI = NATNUM(I_);
                NATJ = NATNUM(J);
                FINDBOD(NATI, NATJ, &CARADII(1, NATI), &CARADII(1, NATJ), DIJ, NBOD);
                NBONDTYPE(NBONDA + 1, I_) = NBOD;
            }
        }
        }
        NBONDALIST(1, I_) = NBONDA;
    }
    }
    return;
}

void FINDBOD(i64& __restrict__ NA1, i64& __restrict__ NA2, double* __restrict__ CR1_p, double* __restrict__ CR2_p, double& __restrict__ D12, i64& __restrict__ NBOD) {
    FArr<double, 1> CR1(CR1_p, 3);
    FArr<double, 1> CR2(CR2_p, 3);
    double R12_s[3];
    FArr<double, 1> R12(R12_s, 3);
    double RERR{};
    double RTMP{};
    FINDSTDL(NA1, NA2, CR1.ptr(), CR2.ptr(), R12.ptr());
    NBOD = 0;
    if (f_abs(R12(1)) < 1.0e-10) return;
    if (D12 > R12(1)) {
        NBOD = 1;
        return;
    }
    if (D12 < R12(3)) {
        NBOD = 3;
        return;
    }
    RERR = f_abs(D12 - R12(1)) / D12;
    NBOD = 1;
    RTMP = f_abs(D12 - R12(2)) / D12;
    if (RTMP < RERR) {
        RERR = RTMP;
        NBOD = 2;
    }
    RTMP = f_abs(D12 - R12(3)) / D12;
    if (RTMP < RERR) {
        RERR = RTMP;
        NBOD = 3;
    }
    if (NA1 == 6 && NA2 == 6 && f_abs(D12 - 1.40e0) < 0.01e0) NBOD = 4;
    return;
}

void FINDSTDL(i64& __restrict__ NA1, i64& __restrict__ NA2, double* __restrict__ CR1_p, double* __restrict__ CR2_p, double* __restrict__ R12_p) {
    FArr<double, 1> CR1(CR1_p, 3);
    FArr<double, 1> CR2(CR2_p, 3);
    FArr<double, 1> R12(R12_p, 3);
    i64 I_{};
    for (I_ = 1; I_ <= 3; ++I_) {
        R12(I_) = 0.0e0;
        if (CR1(I_) > 0.0e0 && CR2(I_) > 0.0e0) R12(I_) = CR1(I_) + CR2(I_);
    }
    if (NA1 == 6 && NA2 == 7) {
        R12(1) = 1.47e0;
        R12(3) = 1.155e0;
    }
    if (NA1 == 7 && NA2 == 6) {
        R12(1) = 1.47e0;
        R12(3) = 1.155e0;
    }
    if (NA1 == 6 && NA2 == 8) {
        R12(1) = 1.43e0;
        R12(2) = 1.23e0;
        R12(2) = 1.13e0;
    }
    if (NA1 == 8 && NA2 == 6) {
        R12(1) = 1.43e0;
        R12(2) = 1.23e0;
        R12(2) = 1.13e0;
    }
    return;
}

void LOCVBO(i64& __restrict__ NBASIS, double* __restrict__ BASIS_p, i64& __restrict__ NATOM, i64* __restrict__ NATBAS_p, i64& __restrict__ IOENGI, double* __restrict__ S_p, double* __restrict__ W_p) {
    FArr<double, 2> BASIS(BASIS_p, NBASIS, Dim(1, 0));
    FArr<i64, 1> NATBAS(NATBAS_p, Dim(1, 0));
    FArr<double, 1> S(S_p, Dim(1, 0));
    FArr<double, 1> W(W_p, Dim(1, 0));
    static i64 NABAS_s[10000];
    FArr<i64, 1> NABAS(NABAS_s, 10000);
    i64 NKATM_s[10];
    FArr<i64, 1> NKATM(NKATM_s, 10);
    i64 MAPVBO_s[20];
    FArr<i64, 1> MAPVBO(MAPVBO_s, 20);
    i64 MAPATM_s[1000];
    FArr<i64, 1> MAPATM(MAPATM_s, 1000);
    i64 LATOM_s[20];
    FArr<i64, 1> LATOM(LATOM_s, 20);
    i64 NT{};
    i64 I_{};
    i64 J{};
    i64 IOK{};
    i64 MODIFY{};
    i64 IDXVBO{};
    i64 NKEEPATM{};
    i64 LATOMS{};
    i64 NA{};
    i64 NATM{};
    i64 NAOS{};
    i64 K{};
    i64 NAOSB{};
    i64 KK{};
    i64 NATV{};
    i64 NSS{};
    i64 NSA{};
    i64 NV{};
    i64 NW{};
    i64 II{};
    i64 IERR{};
    NT = 0;
    { const i64 hi117_ = NATOM;
      for (I_ = 1; I_ <= hi117_; ++I_) {
        { const i64 hi118_ = NATBAS(I_);
          for (J = 1; J <= hi118_; ++J) {
            NT = NT + 1;
            if (NT > 10000) ABORT0(lit("LOCVBO01  "));
            NABAS(NT) = I_;
        }
        }
    }
    }
    for (I_ = 1; I_ <= NBASIS; ++I_) {
        MAPATM(I_) = 0;
    }
    LOCTOR(IOENGI, lit("$LOCVBO").p, lv<i64>(7), IOK, lv<i64>(0));
    if (IOK == 0) return;
    {
        In ior_(IOENGI, nullptr, nullptr);
        ior_ >> MODIFY;
    }
    for (I_ = 1; I_ <= MODIFY; ++I_) {
        {
            In ior_(IOENGI, nullptr, nullptr);
            ior_ >> IDXVBO;
            ior_ >> NKEEPATM;
            { i64 hi119_ = NKEEPATM;
            for (J = 1; J <= hi119_; ++J) {
                ior_ >> NKATM(J);
            }
            }
        }
        MAPATM(IDXVBO) = NKATM(1);
        VBOTRK(NBASIS, &BASIS(1, IDXVBO), NKEEPATM, NKATM.ptr(), NABAS.ptr());
    }
    LOCTOR(IOENGI, lit("$NOATMLWD").p, lv<i64>(9), IOK, lv<i64>(0));
    if (IOK == 1) return;
    LATOMS = NATOM;
    for (I_ = 1; I_ <= NATOM; ++I_) {
        LATOM(I_) = I_;
    }
    for (NA = 1; NA <= LATOMS; ++NA) {
        NATM = LATOM(NA);
        NAOS = 0;
        for (K = 1; K <= NBASIS; ++K) {
            if (MAPATM(K) == NATM) {
                NAOS = NAOS + 1;
                MAPVBO(NAOS) = K;
                NAOSB = (NAOS - 1) * NBASIS;
                KK = (K - 1) * NBASIS;
                for (J = 1; J <= NBASIS; ++J) {
                    W(J + NAOSB) = BASIS(J, K);
                }
            }
        }
        NATV = 1;
        NSS = NATV + NBASIS * NBASIS;
        NSA = NSS + NBASIS * NBASIS;
        NV = NSA + NBASIS * NBASIS;
        NW = NV + NBASIS * NBASIS;
        for (I_ = 1; I_ <= NBASIS; ++I_) {
            II = NSS - 1 + (I_ - 1) * NBASIS;
            for (J = 1; J <= NBASIS; ++J) {
                W(II + J) = S(IJ00(I_, J));
            }
        }
        LOWD(NBASIS, NAOS, &W(NSS), W.ptr(), &W(NSA), &W(NV), &W(NW), IERR);
        if (IERR == 1) ABORT0(lit("LOCVBO01  "));
        for (K = 1; K <= NAOS; ++K) {
            KK = NV - 1 + (K - 1) * NBASIS;
            NAOSB = (MAPVBO(K) - 1) * NBASIS;
            for (J = 1; J <= NBASIS; ++J) {
                BASIS(J, MAPVBO(K)) = W(KK + J);
            }
        }
    }
    return;
}

void VBOTRK(i64& __restrict__ NBASIS, double* __restrict__ V_p, i64& __restrict__ NKATMS, i64* __restrict__ NATMS_p, i64* __restrict__ NABAS_p) {
    FArr<double, 1> V(V_p, Dim(1, 0));
    FArr<i64, 1> NATMS(NATMS_p, Dim(1, 0));
    FArr<i64, 1> NABAS(NABAS_p, Dim(1, 0));
    i64 I_{};
    i64 IATM{};
    i64 KPATM{};
    i64 J{};
    for (I_ = 1; I_ <= NBASIS; ++I_) {
        IATM = NABAS(I_);
        KPATM = 0;
        for (J = 1; J <= NKATMS; ++J) {
            if (NATMS(J) == IATM) KPATM = 1;
        }
        if (KPATM != 1) V(I_) = 0.0e0;
    }
}

void COMBIN(i64& __restrict__ N, i64& __restrict__ M, i64* __restrict__ NB_p, i64& __restrict__ NM) {
    constexpr i64 MAXST1 = 120000L;
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    FArr<i64, 2> NB(NB_p, M + 1, Dim(1, 0));
    i64 ITEMP_s[100];
    FArr<i64, 1> ITEMP(ITEMP_s, 100);
    i64 I_{};
    i64 KNM{};
    i64 K{};
    i64 NLASTP{};
    i64 NILAST{};
    i64 J{};
    i64 L{};
    i64 NSHIFT{};
    i64 JJ{};
    NM = 0;
    if (M < N) return;
    NM = 1;
    NB(M + 1, 1) = M;
    for (I_ = 1; I_ <= N; ++I_) {
        KNM = NM;
        for (K = 1; K <= NM; ++K) {
            NLASTP = NB(M + 1, K);
            NILAST = NLASTP - N + I_;
            for (J = I_ + 1; J <= NILAST; ++J) {
                KNM = KNM + 1;
                for (L = 1; L <= M; ++L) {
                    ITEMP(L) = NB(L, K);
                }
                for (L = I_; L <= J - 1; ++L) {
                    ITEMP(M + L - I_ + 1) = NB(L, K);
                }
                NSHIFT = J - I_;
                for (L = J; L <= M + NSHIFT; ++L) {
                    ITEMP(L - NSHIFT) = ITEMP(L);
                }
                ITEMP(M + 1) = NB(M + 1, K) - NSHIFT;
                for (JJ = 1; JJ <= M + 1; ++JJ) {
                    NB(JJ, KNM) = ITEMP(JJ);
                }
            }
        }
        NM = KNM;
    }
    if ((M + 1) * NM >= MAXST1) SIZEABT(lv<i64>((M + 1) * NM), lv<i64>(MAXST1), lit("RUMER DATA  "), lit("MAXST1"), IOUTVB, lv<lgc>(1));
    return;
}

void SETION(i64& __restrict__ MELE, i64& __restrict__ NSTR, i64* __restrict__ NPHI_p, i64* __restrict__ NOB_p, double& __restrict__ EPS, i64& __restrict__ MAXIT, i64& __restrict__ NEWTON, i64& __restrict__ NOPT, i64& __restrict__ MLORBIT, i64& __restrict__ MITER, i64& __restrict__ MGRP, FStr FLAG, i64& __restrict__ NION, i64* __restrict__ INO_p) {
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    FArr<i64, 1> NPHI(NPHI_p, Dim(1, 0));
    FArr<i64, 1> NOB(NOB_p, Dim(1, 0));
    FArr<i64, 1> INO(INO_p, 20);
    i64 I_{};
    i64 II{};
    i64 I1{};
    i64 IOK{};
    i64 J{};
    i64 JSTR_s[100];
    FArr<i64, 1> JSTR(JSTR_s, 100);
    i64 K{};
    i64 NDB{};
    i64 NDD{};
    i64 IOENGI{};
    static const char FMT_1400[] = "(1X,I4,'        ',15(I4,I3))";
    static const char FMT_1500[] = "(1X,A8,\" VALUES ARE EPS =\",F11.8,\" AND MAXIT =\",I3)";
    static const char FMT_1501[] = "(\" $VBSCF VALUES ARE EPS =\",F11.8,\" AND MAXIT =\",I3)";
    static const char FMT_1300[] = "(/1X,'SYMBOLIC VB STRUCTURE(S) OF GROUP',I3,/       1X,'STR. NO.       RUMER PATTERN  ')";
    static const char FMT_1401[] = "(1X,20(I4,I3))";
    GETIOUNIT(lit("IOENGI  "), IOENGI);
    NSTR = 1;
    NDB = 0;
    if (MELE > MLORBIT) {
        NDB = MELE - MLORBIT;
        for (I_ = 1; I_ <= NDB; ++I_) {
            NPHI(I_ + I_ - 1) = I_;
            NPHI(I_ + I_) = I_;
        }
    }
    NDD = NDB * 2;
    for (I_ = NDD + 1; I_ <= MELE; ++I_) {
        NPHI(I_) = I_ - NDB;
    }
    NOPT = MLORBIT;
    for (I_ = 1; I_ <= MLORBIT; ++I_) {
        NOB(I_) = I_;
    }
    NEWTON = 1;
    EPS = 1.0e-3;
    MAXIT = 15;
    f_open(130, OpenSpec().file(LOCFILE).status(lit("UNKNOWN")).access(lit("SEQUENTIAL")).form(lit("FORMATTED")));
    f_rewind(130);
    {
        In ior_(130, lit("(I6)"), nullptr);
        ior_ >> NSTR;
    }
    II = 0;
    for (I_ = 1; I_ <= NSTR; ++I_) {
        {
            In ior_(130, FMT_1401, nullptr);
            { i64 hi120_ = MELE;
            for (J = 1; J <= hi120_; ++J) {
                ior_ >> JSTR(J);
            }
            }
        }
        for (K = 1; K <= NION; ++K) {
            if (LION(INO(K), JSTR.ptr(), MELE)) {
                II = II + 1;
                I1 = (II - 1) * MELE;
                for (J = 1; J <= MELE; ++J) {
                    NPHI(I1 + J) = JSTR(J);
                }
            }
        }
    }
    NSTR = II;
    f_close(130, FStr());
    if (MITER == 1) {
        {
            Out iow_(IOUTVB, FMT_1300, nullptr);
            iow_ << MGRP;
        }
        for (I_ = 1; I_ <= NSTR; ++I_) {
            I1 = (I_ - 1) * MELE;
            {
                Out iow_(IOUTVB, FMT_1400, nullptr);
                iow_ << I_;
                { i64 hi121_ = MELE;
                for (J = 1; J <= hi121_; ++J) {
                    iow_ << NPHI(I1 + J);
                }
                }
            }
        }
        {
            Out iow_(IOUTVB, nullptr, nullptr);
        }
        CHKRUMER(MGRP);
        FLUSH(IOUTVB);
    }
    sub(FLAG, 4, 8).assign(lit("VBSCF"));
    LOCTOR(IOENGI, FLAG.p, lv<i64>(8), IOK, lv<i64>(0));
    if (IOK == 1) {
        {
            In ior_(IOENGI, nullptr, nullptr);
            ior_ >> EPS;
            ior_ >> MAXIT;
        }
        if (MITER == 1) {
            {
                Out iow_(IOUTVB, FMT_1500, nullptr);
                iow_ << sub(FLAG, 1, 8);
                iow_ << EPS;
                iow_ << MAXIT;
            }
        }
    } else {
        LOCTOR(IOENGI, lit("$VBSCF").p, lv<i64>(6), IOK, lv<i64>(0));
        if (IOK == 1) {
            {
                In ior_(IOENGI, nullptr, nullptr);
                ior_ >> EPS;
                ior_ >> MAXIT;
            }
            if (MITER == 1) {
                {
                    Out iow_(IOUTVB, FMT_1501, nullptr);
                    iow_ << EPS;
                    iow_ << MAXIT;
                }
            }
        }
    }
    return;
}

void CHKRUMER(i64& __restrict__ MGRP) {
    constexpr i64 MAXBFN = 1350;
    constexpr i64 NEXTRA = 20;
    constexpr i64 MAXEXT = MAXBFN + NEXTRA;
    constexpr i64 MAXGRP = 49;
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
    FArr<double, 1> CSTR(cb_VBSTR.CSTR, 10000);
    FArr<i64, 1> NPHI(cb_VBSTR.NPHI, 100000L);
    i64& NSTR = cb_VBSTR.NSTR;
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    i64 IS_s[4000];
    FArr<i64, 2> IS(IS_s, 200, 20);
    i64 I_{};
    i64 II{};
    i64 I1{};
    i64 I2{};
    i64 J{};
    i64 K{};
    i64 MEL{};
    i64 NSPIN{};
    i64 NDOUB{};
    lgc LEQUAL{};
    MEL = MELE(MGRP);
    if (MEL > 30) {
        {
            Out iow_(IOUTVB, lit("(\" NO. OF ELECTRONS > 30 - ABORTING\")"), nullptr);
        }
        ABORT0(lit("ELECT-LIM "));
    }
    if (NSTR > 5000) {
        {
            Out iow_(IOUTVB, lit("(\" NO. OF STRUCTURES > 5000 - ABORTING\")"), nullptr);
        }
        ABORT0(lit("STRUC-LIM "));
    }
    NSPIN = MSPIN(MGRP);
    NDOUB = MEL - NSPIN;
    LEQUAL = 0;
    { const i64 hi122_ = NSTR;
      for (I_ = 1; I_ <= hi122_; ++I_) {
        I1 = (I_ - 1) * MEL;
        for (J = 1; J <= MEL; ++J) {
            IS(I_, J) = NPHI(I1 + J);
        }
        I1 = NDOUB - 1;
        for (J = 1; J <= I1; J += 2) {
            if (IS(I_, J) > IS(I_, J + 1)) SWAP(IS(I_, J + 1), IS(I_, J));
        }
        if (NSPIN <= 1) goto L3;
        for (J = NDOUB + 1; J <= MEL; ++J) {
            for (K = J; K <= MEL; ++K) {
                if (IS(I_, J) > IS(I_, K)) SWAP(IS(I_, K), IS(I_, J));
            }
        }
        L3:;
        I2 = NDOUB - 3;
        for (J = 1; J <= I2; J += 2) {
            for (K = J + 2; K <= I1; K += 2) {
                if (IS(I_, J) > IS(I_, K)) {
                    SWAP(IS(I_, K), IS(I_, J));
                    SWAP(IS(I_, K + 1), IS(I_, J + 1));
                }
            }
        }
        if (NSTR != 1) {
            for (II = 1; II <= I_ - 1; ++II) {
                for (J = 1; J <= MEL; ++J) {
                    if (IS(II, J) != IS(I_, J)) goto L1;
                }
                LEQUAL = 1;
                {
                    Out iow_(IOUTVB, lit("(\" EQUAL STRUCTURES:\",I4,\" AND\",I4)"), nullptr);
                    iow_ << I_;
                    iow_ << II;
                }
                L1:;
            }
        }
    }
    }
    if (LEQUAL) {
        {
            Out iow_(IOUTVB, lit("(\" YOU HAVE EQUAL STRUCTURES - ABORTING!!\")"), nullptr);
        }
        ABORT0(lit("DUPLSTRUCT"));
    }
}

lgc LION(i64& __restrict__ K, i64* __restrict__ JSTR_p, i64& __restrict__ MELE) {
    FArr<i64, 1> JSTR(JSTR_p, 100);
    i64 I_{};
    i64 II{};
    i64 J{};
    i64 M{};
    i64 N{};
    lgc result_{};
    result_ = 0;
    N = 0;
    M = MELE - 1;
    for (I_ = 1; I_ <= M; ++I_) {
        II = I_ + 1;
        for (J = II; J <= MELE; ++J) {
            if (JSTR(J) == JSTR(I_)) N = N + 1;
        }
    }
    if (N == K) result_ = 1;
    return result_;
    return result_;
}

void GOIONICITY(i64& __restrict__ MELE, i64& __restrict__ MSPIN, i64& __restrict__ MORB, FStr FLAG) {
    constexpr i64 MAXST1 = 120000L;
    FArr<double, 1> CSTR(cb_VBSTR.CSTR, 10000);
    FArr<i64, 1> NPHI(cb_VBSTR.NPHI, 100000L);
    i64& NSTR = cb_VBSTR.NSTR;
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    static i64 NA_s[120000];
    FArr<i64, 1> NA(NA_s, MAXST1);
    static i64 NB_s[120000];
    FArr<i64, 1> NB(NB_s, MAXST1);
    static i64 NC_s[120000];
    FArr<i64, 1> NC(NC_s, MAXST1);
    i64 INO_s[20];
    FArr<i64, 1> INO(INO_s, 20);
    i64 ISN_s[20];
    FArr<i64, 1> ISN(ISN_s, 20);
    lgc LION{};
    lgc LSN{};
    i64 I_{};
    i64 I1{};
    i64 J{};
    i64 IOK{};
    i64 IOKK{};
    i64 IOENGI{};
    i64 NION{};
    i64 NDMAX{};
    i64 NDMIN{};
    i64 ND{};
    i64 NRE{};
    i64 MND{};
    i64 NM1{};
    i64 NM2{};
    i64 NM3{};
    static const char FMT_1400[] = "(1X,20(I4,I3))";
    IOCtl io_;
    GETIOUNIT(lit("IOENGI  "), IOENGI);
    for (I_ = 1; I_ <= MORB; ++I_) {
        NA(I_) = I_;
        NB(I_) = I_;
        NC(I_) = I_;
    }
    LION = 0;
    LSN = 0;
    sub(FLAG, 4, 11).assign(lit("IONICITY"));
    LOCTOR(IOENGI, FLAG.p, lv<i64>(11), IOK, lv<i64>(0));
    if (IOK == 1) {
        io_ = IOCtl();
        {
            In ior_(IOENGI, nullptr, &io_);
            ior_ >> NION;
        }
        if (io_.end) goto L100;
        if (io_.err) goto L100;
        io_ = IOCtl();
        {
            In ior_(IOENGI, nullptr, &io_);
            { i64 hi123_ = NION;
            for (I_ = 1; I_ <= hi123_; ++I_) {
                ior_ >> INO(I_);
            }
            }
        }
        if (io_.err) goto L100;
        for (I_ = 1; I_ <= NION; ++I_) {
            ISN(I_) = MELE - 2 * INO(I_);
        }
        LION = 1;
    } else {
        sub(FLAG, 4, 12).assign(lit("SENIORITY"));
        {
            Out iow_(IOUTVB, lit("(\" FLAG = \",A12)"), nullptr);
            iow_ << sub(FLAG, 1, 12);
        }
        LOCTOR(IOENGI, FLAG.p, lv<i64>(12), IOKK, lv<i64>(0));
        if (IOKK == 1) {
            io_ = IOCtl();
            {
                In ior_(IOENGI, nullptr, &io_);
                ior_ >> NION;
            }
            if (io_.end) goto L100;
            if (io_.err) goto L100;
            io_ = IOCtl();
            {
                In ior_(IOENGI, nullptr, &io_);
                { i64 hi124_ = NION;
                for (I_ = 1; I_ <= hi124_; ++I_) {
                    ior_ >> ISN(I_);
                }
                }
            }
            if (io_.err) goto L100;
            for (I_ = 1; I_ <= NION; ++I_) {
                INO(I_) = (MELE - ISN(I_)) / 2;
            }
            LSN = 1;
        }
    }
    if (IOK == 0 && IOKK == 0) goto L100;
    if (LION) {
        {
            Out iow_(IOUTVB, lit("(\" Reading $IONICITY data\")"), nullptr);
        }
    }
    if (LSN) {
        {
            Out iow_(IOUTVB, lit("(\" Reading $SENIORITY data\")"), nullptr);
        }
    }
    {
        Out iow_(IOUTVB, lit("(\" No. of Structure Groups\",2X,I3)"), nullptr);
        iow_ << NION;
    }
    {
        Out iow_(IOUTVB, lit("(\" Ionicity Groups \",9X,10I3)"), nullptr);
        { i64 hi125_ = NION;
        for (I_ = 1; I_ <= hi125_; ++I_) {
            iow_ << INO(I_);
        }
        }
    }
    {
        Out iow_(IOUTVB, lit("(\" Seniority Nos   \",9X,10I3)"), nullptr);
        { i64 hi126_ = NION;
        for (I_ = 1; I_ <= hi126_; ++I_) {
            iow_ << ISN(I_);
        }
        }
    }
    NSTR = 0;
    if (MELE > MORB * 2) return;
    NDMAX = (MELE - MSPIN) / 2;
    NDMIN = MELE - MORB;
    if (NDMIN < 0) NDMIN = 0;
    for (ND = NDMIN; ND <= NDMAX; ++ND) {
        NRE = MELE - ND * 2;
        MND = MORB - ND;
        COMBIN(ND, MORB, NA.ptr(), NM1);
        COMBIN(NRE, MND, NB.ptr(), NM2);
        RUMERVB(NRE, MSPIN, NC.ptr(), lv<i64>(MAXST1), NM3);
        GENSTR(MELE, NPHI.ptr(), MORB, MND, NRE, ND, NA.ptr(), NB.ptr(), NC.ptr(), NM1, NM2, NM3, NSTR);
    }
    f_open(130, OpenSpec().file(LOCFILE).status(lit("UNKNOWN")).access(lit("SEQUENTIAL")).form(lit("FORMATTED")));
    f_rewind(130);
    {
        Out iow_(130, lit("(I6)"), nullptr);
        iow_ << NSTR;
    }
    for (I_ = 1; I_ <= NSTR; ++I_) {
        I1 = (I_ - 1) * MELE;
        {
            Out iow_(130, FMT_1400, nullptr);
            { i64 hi127_ = MELE;
            for (J = 1; J <= hi127_; ++J) {
                iow_ << NPHI(I1 + J);
            }
            }
        }
    }
    {
        Out iow_(IOUTVB, lit("(/,\" WRITING STRUCTURES FILE \",A64,/)"), nullptr);
        iow_ << LOCFILE;
    }
    f_close(130, FStr());
    return;
    L100:;
    ABORT0(lit("IONICITY01"));
}

void SETCASVB(i64& __restrict__ MELE, i64& __restrict__ MSPIN, i64& __restrict__ NSTR, i64* __restrict__ NPHI_p, i64& __restrict__ MORB, i64& __restrict__ MGRP, i64& __restrict__ LPRT) {
    constexpr i64 MAXST1 = 120000L;
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    FArr<i64, 1> NPHI(NPHI_p, Dim(1, 0));
    static i64 NA_s[120000];
    FArr<i64, 1> NA(NA_s, MAXST1);
    static i64 NB_s[120000];
    FArr<i64, 1> NB(NB_s, MAXST1);
    static i64 NC_s[120000];
    FArr<i64, 1> NC(NC_s, MAXST1);
    i64 I_{};
    i64 NDMAX{};
    i64 NDMIN{};
    i64 ND{};
    i64 NRE{};
    i64 MND{};
    i64 NM1{};
    i64 NM2{};
    i64 NM3{};
    i64 I1{};
    i64 J{};
    static const char FMT_1300[] = "(/1X,'SYMBOLIC VB STRUCTURE(S) OF GROUP',I3,/       1X,'STR. NO.       RUMER PATTERN  ')";
    static const char FMT_1400[] = "(1X,I5,'      ',20(I4,I3))";
    for (I_ = 1; I_ <= MORB; ++I_) {
        NA(I_) = I_;
        NB(I_) = I_;
        NC(I_) = I_;
    }
    NSTR = 0;
    if (MELE > MORB * 2) return;
    NDMAX = (MELE - MSPIN) / 2;
    NDMIN = MELE - MORB;
    if (NDMIN < 0) NDMIN = 0;
    for (ND = NDMIN; ND <= NDMAX; ++ND) {
        NRE = MELE - ND * 2;
        MND = MORB - ND;
        COMBIN(ND, MORB, NA.ptr(), NM1);
        COMBIN(NRE, MND, NB.ptr(), NM2);
        RUMERVB(NRE, MSPIN, NC.ptr(), lv<i64>(MAXST1), NM3);
        GENSTR(MELE, NPHI.ptr(), MORB, MND, NRE, ND, NA.ptr(), NB.ptr(), NC.ptr(), NM1, NM2, NM3, NSTR);
    }
    if (LPRT == 1) {
        {
            Out iow_(IOUTVB, FMT_1300, nullptr);
            iow_ << MGRP;
        }
        for (I_ = 1; I_ <= NSTR; ++I_) {
            I1 = (I_ - 1) * MELE;
            {
                Out iow_(IOUTVB, FMT_1400, nullptr);
                iow_ << I_;
                { i64 hi128_ = MELE;
                for (J = 1; J <= hi128_; ++J) {
                    iow_ << NPHI(I1 + J);
                }
                }
            }
        }
        {
            Out iow_(IOUTVB, nullptr, nullptr);
        }
        FLUSH(IOUTVB);
    }
    return;
}

void GENSTR(i64& __restrict__ MELE, i64* __restrict__ NPHI_p, i64& __restrict__ M, i64& __restrict__ MND, i64& __restrict__ NRE, i64& __restrict__ ND, i64* __restrict__ NA_p, i64* __restrict__ NB_p, i64* __restrict__ NC_p, i64& __restrict__ M1, i64& __restrict__ M2, i64& __restrict__ M3, i64& __restrict__ NSTR) {
    constexpr i64 MAXST1 = 120000L;
    FArr<i64, 2> NPHI(NPHI_p, MELE, Dim(1, 0));
    FArr<i64, 2> NA(NA_p, M + 1, Dim(1, 0));
    FArr<i64, 2> NB(NB_p, MND + 1, Dim(1, 0));
    FArr<i64, 2> NC(NC_p, NRE, Dim(1, 0));
    i64 NW1_s[1000];
    FArr<i64, 1> NW1(NW1_s, 1000);
    i64 NW2_s[1000];
    FArr<i64, 1> NW2(NW2_s, 1000);
    i64 I_{};
    i64 L{};
    i64 J{};
    i64 K{};
    { const i64 hi129_ = M1;
      for (I_ = 1; I_ <= hi129_; ++I_) {
        for (L = 1; L <= MND; ++L) {
            NW1(L) = NA(ND + L, I_);
        }
        { const i64 hi130_ = M2;
          for (J = 1; J <= hi130_; ++J) {
            for (L = 1; L <= NRE; ++L) {
                NW2(L) = NW1(NB(L, J));
            }
            { const i64 hi131_ = M3;
              for (K = 1; K <= hi131_; ++K) {
                NSTR = NSTR + 1;
                if (NSTR * MELE > MAXST1) {
                    {
                        Out iow_(6, nullptr, nullptr);
                        iow_ << lit("NSTR");
                        iow_ << NSTR;
                    }
                    {
                        Out iow_(6, nullptr, nullptr);
                        iow_ << lit("MELE");
                        iow_ << MELE;
                    }
                    {
                        Out iow_(6, nullptr, nullptr);
                        iow_ << lit("M1 M2 M3");
                        iow_ << M1;
                        iow_ << M2;
                        iow_ << M3;
                    }
                    ABORT0(lit("TOOMANYVB!"));
                }
                for (L = 1; L <= ND; ++L) {
                    NPHI(L + L - 1, NSTR) = NA(L, I_);
                    NPHI(L + L, NSTR) = NA(L, I_);
                }
                for (L = 1; L <= NRE; ++L) {
                    NPHI(ND * 2 + L, NSTR) = NW2(NC(L, K));
                }
            }
            }
        }
        }
    }
    }
    return;
}

void SETSCVB(i64& __restrict__ MELE, i64& __restrict__ MSPIN, i64& __restrict__ NSTR, i64* __restrict__ NPHI_p, i64* __restrict__ NOB_p, double& __restrict__ EPS, i64& __restrict__ MAXIT, i64& __restrict__ NEWTON, i64& __restrict__ NOPT, i64& __restrict__ MLORBIT, i64& __restrict__ MGRP, FStr FLAG, i64& __restrict__ LPRT) {
    constexpr i64 MAXST1 = 120000L;
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    FArr<i64, 1> NPHI(NPHI_p, Dim(1, 0));
    FArr<i64, 1> NOB(NOB_p, Dim(1, 0));
    static i64 NA_s[120000];
    FArr<i64, 1> NA(NA_s, MAXST1);
    static i64 NB_s[120000];
    FArr<i64, 1> NB(NB_s, MAXST1);
    static i64 NC_s[120000];
    FArr<i64, 1> NC(NC_s, MAXST1);
    i64 IOENGI{};
    i64 I_{};
    i64 NDMIN{};
    i64 ND{};
    i64 NRE{};
    i64 MND{};
    i64 NM1{};
    i64 NM2{};
    i64 NM3{};
    i64 I1{};
    i64 J{};
    double CTLVAL{};
    i64 INTVAL{};
    i64 IOK{};
    static const char FMT_1300[] = "(/1X,'SYMBOLIC VB STRUCTURE(S) OF GROUP',I3,/       1X,'STR. NO.       RUMER PATTERN  ')";
    static const char FMT_1400[] = "(1X,I4,'        ',15(I4,I3))";
    GETIOUNIT(lit("IOENGI  "), IOENGI);
    NOPT = MLORBIT;
    for (I_ = 1; I_ <= MLORBIT; ++I_) {
        NOB(I_) = I_;
    }
    NEWTON = 1;
    EPS = 1.0e-4;
    MAXIT = 15;
    for (I_ = 1; I_ <= MLORBIT; ++I_) {
        NA(I_) = I_;
        NB(I_) = I_;
        NC(I_) = I_;
    }
    NSTR = 0;
    if (MELE > MLORBIT * 2) return;
    NDMIN = MELE - MLORBIT;
    if (NDMIN < 0) NDMIN = 0;
    ND = NDMIN;
    NRE = MELE - ND * 2;
    MND = MLORBIT - ND;
    COMBIN(ND, MLORBIT, NA.ptr(), NM1);
    COMBIN(NRE, MND, NB.ptr(), NM2);
    RUMERVB(NRE, MSPIN, NC.ptr(), lv<i64>(MAXST1), NM3);
    GENSTR(MELE, NPHI.ptr(), MLORBIT, MND, NRE, ND, NA.ptr(), NB.ptr(), NC.ptr(), NM1, NM2, NM3, NSTR);
    if (LPRT == 1) {
        {
            Out iow_(IOUTVB, FMT_1300, nullptr);
            iow_ << MGRP;
        }
        for (I_ = 1; I_ <= NSTR; ++I_) {
            I1 = (I_ - 1) * MELE;
            {
                Out iow_(IOUTVB, FMT_1400, nullptr);
                iow_ << I_;
                { i64 hi132_ = MELE;
                for (J = 1; J <= hi132_; ++J) {
                    iow_ << NPHI(I1 + J);
                }
                }
            }
        }
        {
            Out iow_(IOUTVB, nullptr, nullptr);
        }
        FLUSH(IOUTVB);
        CHKRUMER(MGRP);
        FLUSH(IOUTVB);
    }
    GETCTLVAL(lit("LCIONLY   "), CTLVAL, INTVAL);
    if (MELE > 18 && INTVAL != 1) {
        {
            Out iow_(IOUTVB, lit("(\" SC NOT POSSIBLE FOR MORE THAN 12 ELECTRONS.\",/       \" HOWEVER, YOU MIGHT WANT TO TRY CIONLY\")"), nullptr);
        }
        ABORT0(lit("SETSCVB0001"));
    }
    LOCTOR(IOENGI, lit("$VBSCF").p, lv<i64>(6), IOK, lv<i64>(0));
    if (IOK == 1) {
        {
            In ior_(IOENGI, nullptr, nullptr);
            ior_ >> EPS;
            ior_ >> MAXIT;
        }
    }
    sub(FLAG, 4, 10).assign(lit("SCVBSCF"));
    LOCTOR(IOENGI, FLAG.p, lv<i64>(10), IOK, lv<i64>(0));
    if (IOK == 1) {
        {
            In ior_(IOENGI, nullptr, nullptr);
            ior_ >> EPS;
            ior_ >> MAXIT;
        }
    } else {
        LOCTOR(IOENGI, lit("$SCVBSCF").p, lv<i64>(8), IOK, lv<i64>(0));
        if (IOK == 1) {
            {
                In ior_(IOENGI, nullptr, nullptr);
                ior_ >> EPS;
                ior_ >> MAXIT;
            }
        }
    }
    return;
}

void RUMERVB(i64& __restrict__ N, i64& __restrict__ NS, i64* __restrict__ NTAB_p, i64& __restrict__ NW, i64& __restrict__ NRUM) {
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    FArr<i64, 2> NTAB(NTAB_p, N, Dim(1, 0));
    i64 NTAB0_s[100];
    FArr<i64, 1> NTAB0(NTAB0_s, 100);
    i64 I_{};
    i64 NWN{};
    i64 J{};
    i64 NH{};
    i64 NRUMER{};
    i64 NA{};
    i64 NB{};
    i64 K{};
    i64 L{};
    NRUM = 1;
    if (N <= 0) return;
    for (I_ = 1; I_ <= N; ++I_) {
        NTAB0(I_) = NTAB(I_, 1);
    }
    NWN = NW / N;
    for (I_ = 1; I_ <= NWN; ++I_) {
        for (J = 1; J <= N; ++J) {
            NTAB(J, I_) = 0;
        }
    }
    NTAB(1, 1) = 1;
    NH = (N + NS) / 2;
    { const i64 hi133_ = N;
      for (I_ = 2; I_ <= hi133_; ++I_) {
        NRUMER = NRUM;
        { const i64 hi134_ = NRUM;
          for (J = 1; J <= hi134_; ++J) {
            NA = 0;
            NB = 0;
            for (K = 1; K <= NH - NS; ++K) {
                if (NTAB(K + K - 1, J) != 0) NA = NA + 1;
                if (NTAB(K + K, J) != 0) NB = NB + 1;
            }
            for (K = N - NS + 1; K <= N; ++K) {
                if (NTAB(K, J) != 0) NA = NA + 1;
            }
            if (NA == NB) {
                NTAB(I_, J) = I_;
            } else {
                if (NA >= NH) {
                    NTAB(NB + NB + 2, J) = I_;
                } else if (NB >= NH - NS) {
                    NTAB(I_, J) = I_;
                } else {
                    NRUMER = NRUMER + 1;
                    if (NRUMER > NWN) {
                        {
                            Out iow_(IOUTVB, nullptr, nullptr);
                            iow_ << lit("TOO MANY RUMER PATTERNS, STOP");
                        }
                        ABRTVB();
                    }
                    for (L = 1; L <= N; ++L) {
                        NTAB(L, NRUMER) = NTAB(L, J);
                    }
                    NTAB(NB + NB + 2, J) = I_;
                    if (NA >= NH - NS) {
                        NTAB(NA + NH - NS + 1, NRUMER) = I_;
                    } else {
                        NTAB(NA + NA + 1, NRUMER) = I_;
                    }
                }
            }
        }
        }
        NRUM = NRUMER;
    }
    }
    for (I_ = 1; I_ <= NRUM; ++I_) {
        for (J = 1; J <= N; ++J) {
            NTAB(J, I_) = NTAB0(NTAB(J, I_));
        }
    }
    return;
}

void SETVB(i64& __restrict__ MELE, i64& __restrict__ NSTR, i64* __restrict__ NPHI_p, i64* __restrict__ NOB_p, double& __restrict__ EPS, i64& __restrict__ MAXIT, i64& __restrict__ NEWTON, i64& __restrict__ NOPT, i64& __restrict__ MLORBIT, i64& __restrict__ MITER, i64& __restrict__ MGRP, FStr FLAG) {
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    FArr<i64, 1> NPHI(NPHI_p, Dim(1, 0));
    FArr<i64, 1> NOB(NOB_p, Dim(1, 0));
    i64 IOENGI{};
    i64 NDB{};
    i64 I_{};
    i64 NDD{};
    i64 IOK{};
    i64 I1{};
    i64 J{};
    static const char FMT_1300[] = "(/1X,'SYMBOLIC VB STRUCTURE(S) OF GROUP',I3,/       1X,'STR. NO.       RUMER PATTERN  ')";
    static const char FMT_1400[] = "(1X,I4,'        ',15(I4,I3))";
    static const char FMT_1500[] = "(1X,A8,\" VALUES ARE EPS =\",F11.8,\" AND MAXIT =\",I3)";
    static const char FMT_1501[] = "(\" $VBSCF VALUES ARE EPS =\",F11.8,\" AND MAXIT =\",I3)";
    IOCtl io_;
    GETIOUNIT(lit("IOENGI  "), IOENGI);
    NSTR = 1;
    NDB = 0;
    if (MELE > MLORBIT) {
        NDB = MELE - MLORBIT;
        for (I_ = 1; I_ <= NDB; ++I_) {
            NPHI(I_ + I_ - 1) = I_;
            NPHI(I_ + I_) = I_;
        }
    }
    NDD = NDB * 2;
    for (I_ = NDD + 1; I_ <= MELE; ++I_) {
        NPHI(I_) = I_ - NDB;
    }
    NOPT = MLORBIT;
    for (I_ = 1; I_ <= MLORBIT; ++I_) {
        NOB(I_) = I_;
    }
    NEWTON = 1;
    EPS = 1.0e-3;
    MAXIT = 15;
    sub(FLAG, 4, 8).assign(lit("VBSTR"));
    LOCTOR(IOENGI, FLAG.p, lv<i64>(8), IOK, lv<i64>(0));
    if (IOK == 1) {
        io_ = IOCtl();
        {
            In ior_(IOENGI, nullptr, &io_);
            ior_ >> NSTR;
        }
        if (io_.err) goto L101;
        for (I_ = 1; I_ <= NSTR; ++I_) {
            I1 = (I_ - 1) * MELE;
            io_ = IOCtl();
            {
                In ior_(IOENGI, nullptr, &io_);
                { i64 hi135_ = MELE;
                for (J = 1; J <= hi135_; ++J) {
                    ior_ >> NPHI(I1 + J);
                }
                }
            }
            if (io_.end) goto L101;
            if (io_.err) goto L101;
        }
    }
    goto L102;
    L101:;
    {
        Out iow_(IOUTVB, nullptr, nullptr);
        iow_ << lit("INPUT ERROR IN VBSTR");
    }
    ABORT0(lit("SETVB00001"));
    L102:;
    if (MITER == 1) {
        {
            Out iow_(IOUTVB, FMT_1300, nullptr);
            iow_ << MGRP;
        }
        for (I_ = 1; I_ <= NSTR; ++I_) {
            I1 = (I_ - 1) * MELE;
            {
                Out iow_(IOUTVB, FMT_1400, nullptr);
                iow_ << I_;
                { i64 hi136_ = MELE;
                for (J = 1; J <= hi136_; ++J) {
                    iow_ << NPHI(I1 + J);
                }
                }
            }
        }
        {
            Out iow_(IOUTVB, nullptr, nullptr);
        }
        CHKRUMER(MGRP);
        FLUSH(IOUTVB);
    }
    sub(FLAG, 4, 8).assign(lit("VBSCF"));
    LOCTOR(IOENGI, FLAG.p, lv<i64>(8), IOK, lv<i64>(0));
    if (IOK == 1) {
        {
            In ior_(IOENGI, nullptr, nullptr);
            ior_ >> EPS;
            ior_ >> MAXIT;
        }
        if (MITER == 1) {
            {
                Out iow_(IOUTVB, FMT_1500, nullptr);
                iow_ << sub(FLAG, 1, 8);
                iow_ << EPS;
                iow_ << MAXIT;
            }
        }
    } else {
        LOCTOR(IOENGI, lit("$VBSCF").p, lv<i64>(6), IOK, lv<i64>(0));
        if (IOK == 1) {
            {
                In ior_(IOENGI, nullptr, nullptr);
                ior_ >> EPS;
                ior_ >> MAXIT;
            }
            if (MITER == 1) {
                {
                    Out iow_(IOUTVB, FMT_1501, nullptr);
                    iow_ << EPS;
                    iow_ << MAXIT;
                }
            }
        }
    }
    return;
}
