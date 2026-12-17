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

// VBO assignment, hybrids and localisation helpers
// Translated from vb2000.f by tools/f2cpp (direct translation, Fortran names and
// semantics preserved).  Routines: VBOLGN, LMOLGN, VBOLGNY, FKENGI, HYBRIDS, LOCALIZE, SINGVAL, MML1, DIAGX, ORDIN, SMINH, HTRAN, MATREC, HTRAN1, SMINX, ORTON, GUESS2
#include "vb2000_decl.hpp"

void VBOLGN(i64& __restrict__ NATOM, i64& __restrict__ NBASIS, i64* __restrict__ NATNUM_p, double* __restrict__ XYZ_p, i64* __restrict__ NATBAS_p, char* BFLABE_p, double* __restrict__ BASIS_p, i64& __restrict__ IOENGI) {
    FArr<i64, 1> NATNUM(NATNUM_p, Dim(1, 0));
    FArr<double, 2> XYZ(XYZ_p, 3, Dim(1, 0));
    FArr<i64, 1> NATBAS(NATBAS_p, Dim(1, 0));
    CArr<1> BFLABE(BFLABE_p, 12, Dim(1, 0));
    FArr<double, 2> BASIS(BASIS_p, NBASIS, Dim(1, 0));
    i64 IOPTION{};
    IOPTION = 1;
    VBOLGNY(NATOM, NBASIS, NATNUM.ptr(), XYZ.ptr(), NATBAS.ptr(), BFLABE.ptr(), BASIS.ptr(), IOENGI, IOPTION);
    return;
}

void LMOLGN(i64& __restrict__ NATOM, i64& __restrict__ NBASIS, i64* __restrict__ NATNUM_p, double* __restrict__ XYZ_p, i64* __restrict__ NATBAS_p, char* BFLABE_p, double* __restrict__ BASIS_p, i64& __restrict__ IOENGI) {
    FArr<i64, 1> NATNUM(NATNUM_p, Dim(1, 0));
    FArr<double, 2> XYZ(XYZ_p, 3, Dim(1, 0));
    FArr<i64, 1> NATBAS(NATBAS_p, Dim(1, 0));
    CArr<1> BFLABE(BFLABE_p, 12, Dim(1, 0));
    FArr<double, 2> BASIS(BASIS_p, NBASIS, Dim(1, 0));
    i64 IOPTION{};
    IOPTION = 2;
    VBOLGNY(NATOM, NBASIS, NATNUM.ptr(), XYZ.ptr(), NATBAS.ptr(), BFLABE.ptr(), BASIS.ptr(), IOENGI, IOPTION);
    return;
}

void VBOLGNY(i64& __restrict__ NATOM, i64& __restrict__ NBASIS, i64* __restrict__ NATNUM_p, double* __restrict__ XYZ_p, i64* __restrict__ NATBAS_p, char* BFLABE_p, double* __restrict__ BASIS_p, i64& __restrict__ IOENGI, i64& __restrict__ IOPTION) {
    FArr<i64, 1> NATNUM(NATNUM_p, Dim(1, 0));
    FArr<double, 2> XYZ(XYZ_p, 3, Dim(1, 0));
    FArr<i64, 1> NATBAS(NATBAS_p, Dim(1, 0));
    CArr<1> BFLABE(BFLABE_p, 12, Dim(1, 0));
    FArr<double, 2> BASIS(BASIS_p, NBASIS, Dim(1, 0));
    char VBONAME_s[80];
    FStr VBONAME(VBONAME_s, 80);
    VBONAME.fill();
    char BLANK_s[80];
    FStr BLANK(BLANK_s, 80);
    BLANK.fill();
    char BUFF_s[80];
    FStr BUFF(BUFF_s, 80);
    BUFF.fill();
    double V1_s[3];
    FArr<double, 1> V1(V1_s, 3);
    i64 NFA_s[100];
    FArr<i64, 1> NFA(NFA_s, 100);
    i64 LFA_s[100];
    FArr<i64, 1> LFA(LFA_s, 100);
    i64 NABSS_s[1000];
    FArr<i64, 1> NABSS(NABSS_s, 1000);
    i64 I_{};
    i64 IOVBOLIB{};
    i64 IOK{};
    i64 NEOCC{};
    i64 NFATOM{};
    i64 NAT1{};
    i64 NAT2{};
    i64 NVBO{};
    i64 J{};
    double SIGNMAX{};
    double CMAXX{};
    i64 JJ{};
    i64 II{};
    double CABS{};
    i64 IFLAG{};
    static const char FMT_1000[] = "(I3,3F10.5,I5)";
    IOCtl io_;
    sub(BLANK, 1, 40).assign(lit("                                        "));
    sub(BLANK, 41, 80).assign(lit("                                        "));
    NABSS(1) = 1;
    for (I_ = 2; I_ <= NATOM; ++I_) {
        NABSS(I_) = NABSS(I_ - 1) + NATBAS(I_ - 1);
    }
    NABSS(NATOM + 1) = NABSS(NATOM) + NATBAS(NATOM);
    GETIOUNIT(lit("IOVBOLIB"), IOVBOLIB);
    if (IOPTION == 1) {
        LOCTOR(IOENGI, lit("$VBOLIBGEN").p, lv<i64>(10), IOK, lv<i64>(0));
    } else {
        LOCTOR(IOENGI, lit("$LMOLIBGEN").p, lv<i64>(10), IOK, lv<i64>(0));
    }
    if (IOK == 0) return;
    L10:;
    io_ = IOCtl();
    {
        In ior_(IOENGI, lit("(A80)"), &io_);
        ior_ >> BUFF;
    }
    if (io_.end) goto L100;
    if (io_.err) goto L100;
    if ((fcmp(sub(BUFF, 1, 80), sub(BLANK, 1, 80)) == 0)) goto L100;
    io_ = IOCtl();
    {
        In ior_(sub(BUFF, 1, 80), nullptr, &io_);
        ior_ >> VBONAME;
        ior_ >> NEOCC;
    }
    if (io_.end) goto L100;
    if (io_.err) goto L100;
    if (IOPTION == 2 && NEOCC != 2) ABORT0(lit("VBOLGNY01 "));
    if ((fcmp(VBONAME, BLANK) == 0)) goto L100;
    NFATOM = 1;
    {
        In ior_(IOENGI, nullptr, nullptr);
        ior_ >> NAT1;
        ior_ >> NAT2;
    }
    NFA(1) = NAT1;
    LFA(1) = 0;
    {
        In ior_(IOENGI, nullptr, nullptr);
        ior_ >> NVBO;
    }
    if (NAT2 == 0) {
        {
            In ior_(IOENGI, nullptr, nullptr);
            { i64 hi320_ = 3;
            for (I_ = 1; I_ <= hi320_; ++I_) {
                ior_ >> V1(I_);
            }
            }
        }
    } else {
        V1(1) = XYZ(1, NAT2) - XYZ(1, NAT1);
        V1(2) = XYZ(2, NAT2) - XYZ(2, NAT1);
        V1(3) = XYZ(3, NAT2) - XYZ(3, NAT1);
    }
    {
        Out iow_(IOVBOLIB, lit("(1X,A20,I5)"), nullptr);
        iow_ << VBONAME;
        iow_ << NEOCC;
    }
    {
        Out iow_(IOVBOLIB, lit("(I3)"), nullptr);
        iow_ << NFATOM;
    }
    for (I_ = 1; I_ <= NFATOM; ++I_) {
        {
            Out iow_(IOVBOLIB, FMT_1000, nullptr);
            iow_ << NATNUM(NFA(I_));
            { i64 hi321_ = 3;
            for (J = 1; J <= hi321_; ++J) {
                iow_ << XYZ(J, NFA(I_));
            }
            }
            iow_ << LFA(I_);
        }
    }
    {
        Out iow_(IOVBOLIB, nullptr, nullptr);
    }
    {
        Out iow_(IOVBOLIB, lit("(I3)"), nullptr);
        iow_ << NFATOM;
    }
    {
        Out iow_(IOVBOLIB, lit("(20I3)"), nullptr);
        { i64 hi322_ = NFATOM;
        for (I_ = 1; I_ <= hi322_; ++I_) {
            iow_ << I_;
        }
        }
    }
    {
        Out iow_(IOVBOLIB, lit("(20I3)"), nullptr);
        { i64 hi323_ = NFATOM;
        for (I_ = 1; I_ <= hi323_; ++I_) {
            iow_ << NATBAS(NFA(I_));
        }
        }
    }
    SIGNMAX = 1.0e0;
    CMAXX = 0.0e0;
    JJ = 0;
    for (I_ = 1; I_ <= NFATOM; ++I_) {
        II = NFA(I_);
        for (J = NABSS(II); J <= NABSS(II + 1) - 1; ++J) {
            JJ = JJ + 1;
            if (CMAXX < f_abs(BASIS(J, NVBO))) {
                CMAXX = f_abs(BASIS(J, NVBO));
                SIGNMAX = BASIS(J, NVBO) / CMAXX;
            }
            CABS = f_abs(BASIS(J, NVBO));
            if (CABS < 0.002e0) BASIS(J, NVBO) = 0.0e0;
        }
    }
    JJ = 0;
    for (I_ = 1; I_ <= NFATOM; ++I_) {
        II = NFA(I_);
        for (J = NABSS(II); J <= NABSS(II + 1) - 1; ++J) {
            JJ = JJ + 1;
            {
                Out iow_(IOVBOLIB, lit("(I4,A12,F10.5)"), nullptr);
                iow_ << JJ;
                iow_ << BFLABE(J);
                iow_ << BASIS(J, NVBO) * SIGNMAX;
            }
        }
    }
    {
        Out iow_(IOVBOLIB, nullptr, nullptr);
    }
    VECNORM(V1.ptr(), IFLAG);
    {
        Out iow_(IOVBOLIB, lit("(3F10.5)"), nullptr);
        { i64 hi324_ = 3;
        for (J = 1; J <= hi324_; ++J) {
            iow_ << V1(J);
        }
        }
    }
    {
        Out iow_(IOVBOLIB, nullptr, nullptr);
    }
    goto L10;
    L100:;
    return;
}

void FKENGI(double* __restrict__ F_p, double* __restrict__ DEN_p, i64& __restrict__ NDIM, i64& __restrict__ NFK) {
    FArr<i64, 1> IA(cb_IAA.IA, 100000L);
    FArr<double, 1> F(F_p, Dim(1, 0));
    FArr<double, 1> DEN(DEN_p, Dim(1, 0));
    static i64 II_s[100000];
    FArr<i64, 1> II(II_s, 100000L);
    static i64 JJ_s[100000];
    FArr<i64, 1> JJ(JJ_s, 100000L);
    static i64 KK_s[100000];
    FArr<i64, 1> KK(KK_s, 100000L);
    static i64 LL_s[100000];
    FArr<i64, 1> LL(LL_s, 100000L);
    static double GG_s[100000];
    FArr<double, 1> GG(GG_s, 100000L);
    i64 NDSQ{};
    i64 I_{};
    i64 NREC{};
    i64 NINT{};
    i64 MM{};
    i64 J{};
    i64 K{};
    i64 L{};
    double VAL{};
    i64 NIJ{};
    i64 NKL{};
    i64 NIK{};
    i64 NIL{};
    i64 NJK{};
    i64 NJL{};
    double VAL2{};
    double VAL4{};
    i64 K2{};
    i64 NIJK2{};
    i64 NKLK2{};
    i64 NIKK2{};
    i64 NILK2{};
    i64 NJKK2{};
    i64 NJLK2{};
    i64 I2{};
    vb2000::integralEngine().rewind2e();
    if (NDIM > 2000) ABORT0(lit("FKENGI0001"));
    NDSQ = NDIM * (NDIM + 1) / 2;
    for (I_ = 1; I_ <= NDSQ * NFK; ++I_) {
        F(I_) = 0.0e0;
    }
    NREC = 0;
    L10:;
    IJKLGG(GG.ptr(), II.ptr(), JJ.ptr(), KK.ptr(), LL.ptr(), NINT);
    NREC = NREC + 1;
    for (MM = 1; MM <= NINT; ++MM) {
        I_ = II(MM);
        J = JJ(MM);
        K = KK(MM);
        L = LL(MM);
        VAL = GG(MM);
        if (I_ >= J) {
            NIJ = IA(I_) + J;
        } else {
            NIJ = IA(J) + I_;
        }
        if (K >= L) {
            NKL = IA(K) + L;
        } else {
            NKL = IA(L) + K;
        }
        if (I_ == J) VAL = VAL * 0.5e0;
        if (K == L) VAL = VAL * 0.5e0;
        if (NIJ == NKL) VAL = VAL * 0.5e0;
        NIK = IA(I_) + K;
        NIL = IA(I_) + L;
        NJK = IA(J) + K;
        NJL = IA(J) + L;
        if (I_ < K) NIK = IA(K) + I_;
        if (I_ < L) NIL = IA(L) + I_;
        if (J < K) NJK = IA(K) + J;
        if (J < L) NJL = IA(L) + J;
        VAL2 = VAL + VAL;
        VAL4 = VAL2 + VAL2;
        for (K = 1; K <= NFK; ++K) {
            K2 = (K - 1) * NDSQ;
            NIJK2 = NIJ + K2;
            NKLK2 = NKL + K2;
            NIKK2 = NIK + K2;
            NILK2 = NIL + K2;
            NJKK2 = NJK + K2;
            NJLK2 = NJL + K2;
            F(NIJK2) = F(NIJK2) + VAL4 * DEN(NKLK2);
            F(NKLK2) = F(NKLK2) + VAL4 * DEN(NIJK2);
            F(NIKK2) = F(NIKK2) - VAL * DEN(NJLK2);
            F(NILK2) = F(NILK2) - VAL * DEN(NJKK2);
            F(NJKK2) = F(NJKK2) - VAL * DEN(NILK2);
            F(NJLK2) = F(NJLK2) - VAL * DEN(NIKK2);
        }
    }
    if (NINT != 0) goto L10;
    for (I_ = 1; I_ <= NDSQ * NFK; ++I_) {
        F(I_) = F(I_) * 0.5e0;
    }
    for (I_ = 1; I_ <= NDIM; ++I_) {
        I2 = I_ * (I_ + 1) / 2;
        for (K = 1; K <= NFK; ++K) {
            K2 = (K - 1) * NDSQ;
            F(I2 + K2) = F(I2 + K2) + F(I2 + K2);
        }
    }
    return;
}

void HYBRIDS(double* __restrict__ SS_p, double* __restrict__ R_p, double* __restrict__ U_p, double* __restrict__ S_p, double* __restrict__ P_p, double* __restrict__ BIGU_p, double* __restrict__ SM_p, double* __restrict__ SP_p, double* __restrict__ W_p, i64& __restrict__ NATOMS, i64* __restrict__ NATBAS_p, i64& __restrict__ NBASIS) {
    FArr<double, 2> SS(SS_p, NBASIS, Dim(1, 0));
    FArr<double, 2> R(R_p, NBASIS, Dim(1, 0));
    FArr<double, 2> U(U_p, NBASIS, Dim(1, 0));
    FArr<double, 2> S(S_p, NBASIS, Dim(1, 0));
    FArr<double, 2> P(P_p, NBASIS, Dim(1, 0));
    FArr<double, 2> BIGU(BIGU_p, NBASIS, Dim(1, 0));
    FArr<double, 2> SM(SM_p, NBASIS, Dim(1, 0));
    FArr<double, 2> SP(SP_p, NBASIS, Dim(1, 0));
    FArr<double, 1> W(W_p, Dim(1, 0));
    FArr<i64, 1> NATBAS(NATBAS_p, Dim(1, 0));
    double E_s[1000];
    FArr<double, 1> E(E_s, 1000);
    i64 MAT_s[1000];
    FArr<i64, 1> MAT(MAT_s, 1000);
    i64 NOCC_s[1000];
    FArr<i64, 1> NOCC(NOCC_s, 1000);
    static double ZERO{};
    static double TWO{};
    static double HALF{};
    i64 IOTEMP{};
    i64 NWK1{};
    i64 NWK2{};
    i64 NWK3{};
    i64 NWK4{};
    i64 NWK5{};
    i64 NWK6{};
    i64 NWK7{};
    i64 NWK8{};
    i64 NAT{};
    i64 MBAS{};
    i64 I_{};
    i64 MB{};
    i64 NORB{};
    i64 NA{};
    i64 J{};
    double EXP{};
    double TR{};
    i64 NB{};
    i64 K{};
    i64 L{};
    static const char FMT_103[] = "(10f7.3)";
    static const char FMT_105[] = "('Trace of whole dm =',f12.8)";
    static bool data_done_ = false;
    if (!data_done_) {
        data_done_ = true;
        ZERO = 0.0e00;
        TWO = 2.0e00;
        HALF = 0.5e00;
    }
    GETIOUNIT(lit("IOTEMP  "), IOTEMP);
    {
        Out iow_(IOTEMP, nullptr, nullptr);
        iow_ << lit("U matrix is ");
    }
    MATREC(U.ptr(), NBASIS, NBASIS, NBASIS);
    NWK1 = 1;
    NWK2 = NWK1 + NBASIS * NBASIS;
    NWK3 = NWK2 + NBASIS * NBASIS;
    NWK4 = NWK3 + NBASIS * NBASIS;
    NWK5 = NWK4 + NBASIS * NBASIS;
    NWK6 = NWK5 + NBASIS * NBASIS;
    NWK7 = NWK6 + NBASIS * NBASIS;
    NWK8 = NWK7 + NBASIS * NBASIS;
    NAT = NATOMS;
    MBAS = NBASIS;
    for (I_ = 1; I_ <= NATOMS; ++I_) {
        MAT(I_) = NATBAS(I_);
    }
    MB = MBAS;
    NORB = 0;
    for (NA = 1; NA <= NAT; ++NA) {
        NOCC(NA) = 0;
    }
    for (I_ = 1; I_ <= MB; ++I_) {
        for (J = 1; J <= MB; ++J) {
            SM(I_, J) = SS(I_, J);
            U(I_, J) = ZERO;
        }
    }
    SMINX(SM.ptr(), U.ptr(), E.ptr(), MB, MB, HALF);
    for (I_ = 1; I_ <= MB; ++I_) {
        for (J = 1; J <= MB; ++J) {
            S(J, I_) = SS(J, I_);
        }
    }
    EXP = -HALF;
    SMINX(S.ptr(), U.ptr(), E.ptr(), MB, MB, EXP);
    MATREC(S.ptr(), MB, MB, MB);
    MATREC(R.ptr(), MB, MB, MB);
    HTRAN(R.ptr(), S.ptr(), E.ptr(), MB, MB);
    {
        Out iow_(IOTEMP, nullptr, nullptr);
        iow_ << lit("R matrix is ");
    }
    MATREC(R.ptr(), MB, MB, MB);
    for (J = 1; J <= MB; ++J) {
        for (I_ = 1; I_ <= MB; ++I_) {
            SP(I_, J) = S(I_, J);
            P(J, I_) = TWO * R(J, I_);
        }
    }
    {
        Out iow_(IOTEMP, nullptr, nullptr);
        iow_ << lit("P matrix is ");
    }
    MATREC(P.ptr(), MB, MB, MB);
    TR = ZERO;
    for (I_ = 1; I_ <= MB; ++I_) {
        TR = TR + P(I_, I_);
    }
    {
        Out iow_(IOTEMP, FMT_105, nullptr);
        iow_ << TR;
    }
    {
        Out iow_(IOTEMP, nullptr, nullptr);
        iow_ << lit("Call LOCALIZE to get local nat orbs");
    }
    LOCALIZE(MB, NORB, P.ptr(), U.ptr(), BIGU.ptr(), &W(NWK1), &W(NWK2), &W(NWK3), &W(NWK4), &W(NWK5), &W(NWK6), &W(NWK7), &W(NWK8), NAT, MAT.ptr(), NOCC.ptr());
    {
        Out iow_(IOTEMP, nullptr, nullptr);
        iow_ << lit("Call SINGVAL to get conventional ");
        iow_ << lit("(directed) hybrids");
    }
    SINGVAL(MB, P.ptr(), U.ptr(), BIGU.ptr(), &W(NWK1), &W(NWK2), &W(NWK3), &W(NWK4), &W(NWK5), &W(NWK6), &W(NWK7), &W(NWK8), NAT, MAT.ptr(), NOCC.ptr());
    {
        Out iow_(IOTEMP, nullptr, nullptr);
        iow_ << lit("MATRIX BIGU, FOR GLOBAL BASIS TO HYBRIDS, IS:");
    }
    NB = NORB;
    FLUSH(98);
    MATREC(BIGU.ptr(), MB, NB, MB);
    for (I_ = 1; I_ <= MB; ++I_) {
        for (J = 1; J <= MB; ++J) {
            S(J, I_) = SM(J, I_);
        }
    }
    for (I_ = 1; I_ <= MB; ++I_) {
        for (J = 1; J <= NB; ++J) {
            U(I_, J) = ZERO;
            for (K = 1; K <= MB; ++K) {
                U(I_, J) = U(I_, J) + S(I_, K) * BIGU(K, J);
            }
        }
    }
    for (I_ = 1; I_ <= MB; ++I_) {
        for (J = 1; J <= MB; ++J) {
            R(J, I_) = SS(J, I_);
        }
    }
    for (I_ = 1; I_ <= NB; ++I_) {
        for (J = 1; J <= NB; ++J) {
            S(I_, J) = ZERO;
            for (K = 1; K <= MB; ++K) {
                for (L = 1; L <= MB; ++L) {
                    S(I_, J) = S(I_, J) + U(K, I_) * R(K, L) * U(L, J);
                }
            }
        }
    }
    {
        Out iow_(IOTEMP, nullptr, nullptr);
        iow_ << lit("S for cols of bigu is -");
    }
    for (J = 1; J <= NB; ++J) {
        {
            Out iow_(IOTEMP, FMT_103, nullptr);
            { i64 hi325_ = NB;
            for (I_ = 1; I_ <= hi325_; ++I_) {
                iow_ << S(I_, J);
            }
            }
        }
    }
    SMINX(S.ptr(), R.ptr(), E.ptr(), NB, MB, lv<double>(-HALF));
    for (I_ = 1; I_ <= MB; ++I_) {
        for (J = 1; J <= NB; ++J) {
            BIGU(I_, J) = ZERO;
            for (K = 1; K <= NB; ++K) {
                BIGU(I_, J) = BIGU(I_, J) + U(I_, K) * S(K, J);
            }
        }
    }
    {
        Out iow_(IOTEMP, nullptr, nullptr);
        iow_ << lit("Referred to raw AOs, BIGU becomes -");
    }
    for (J = 1; J <= NB; ++J) {
        {
            Out iow_(IOTEMP, FMT_103, nullptr);
            { i64 hi326_ = MB;
            for (I_ = 1; I_ <= hi326_; ++I_) {
                iow_ << BIGU(I_, J);
            }
            }
        }
    }
    return;
}

void LOCALIZE(i64& __restrict__ MB, i64& __restrict__ NORB, double* __restrict__ P_p, double* __restrict__ U_p, double* __restrict__ BIGU_p, double* __restrict__ D_p, double* __restrict__ S_p, double* __restrict__ PNEW_p, double* __restrict__ U1_p, double* __restrict__ U2_p, double* __restrict__ D1_p, double* __restrict__ D2_p, double* __restrict__ P12_p, i64& __restrict__ NAT, i64* __restrict__ MAT_p, i64* __restrict__ NOCC_p) {
    FArr<i64, 1> KCLP(cb_INDICES.KCLP, 1000);
    FArr<i64, 1> KVAL(cb_INDICES.KVAL, 1000);
    FArr<i64, 1> MSTRT(cb_INDICES.MSTRT, 1000);
    FArr<i64, 1> NSTRT(cb_INDICES.NSTRT, 1000);
    FArr<double, 2> P(P_p, MB, Dim(1, 0));
    FArr<double, 2> U(U_p, MB, Dim(1, 0));
    FArr<double, 2> BIGU(BIGU_p, MB, Dim(1, 0));
    FArr<double, 2> D(D_p, MB, Dim(1, 0));
    FArr<double, 2> S(S_p, MB, Dim(1, 0));
    FArr<double, 2> PNEW(PNEW_p, MB, Dim(1, 0));
    FArr<double, 2> U1(U1_p, MB, Dim(1, 0));
    FArr<double, 2> U2(U2_p, MB, Dim(1, 0));
    FArr<double, 2> D1(D1_p, MB, Dim(1, 0));
    FArr<double, 2> D2(D2_p, MB, Dim(1, 0));
    FArr<double, 2> P12(P12_p, MB, Dim(1, 0));
    FArr<i64, 1> MAT(MAT_p, Dim(1, 0));
    FArr<i64, 1> NOCC(NOCC_p, Dim(1, 0));
    double E_s[1000];
    FArr<double, 1> E(E_s, 1000);
    double COL_s[1000];
    FArr<double, 1> COL(COL_s, 1000);
    static double ZERO{};
    static double THRESH{};
    i64 IOTEMP{};
    i64 NA{};
    i64 J{};
    i64 I_{};
    i64 MM{};
    i64 I1{};
    i64 J1{};
    i64 KC{};
    i64 KV{};
    i64 NAA{};
    i64 NN{};
    i64 NB{};
    i64 NA1{};
    i64 MM1{};
    i64 NN1{};
    i64 NA2{};
    i64 MM2{};
    i64 NN2{};
    i64 I2{};
    i64 J2{};
    i64 K{};
    i64 L{};
    i64 K1{};
    i64 L1{};
    double TR{};
    static const char FMT_100[] = "(10i6)";
    static const char FMT_137[] = "('On atom ',I2,1X, 'there are',I2,1X,'core and lp orbitals')";
    static const char FMT_138[] = "('and',I2,1X,'valence orbitals')";
    static const char FMT_101[] = "(10F7.3)";
    static const char FMT_105[] = "('Trace of whole dm =',f12.8)";
    static bool data_done_ = false;
    if (!data_done_) {
        data_done_ = true;
        ZERO = 0.0e00;
        THRESH = 0.3e00;
    }
    GETIOUNIT(lit("IOTEMP  "), IOTEMP);
    MSTRT(1) = 1;
    NA = 1;
    if (NA == 1) MSTRT(NA) = 1;
    for (NA = 2; NA <= NAT; ++NA) {
        MSTRT(NA) = MSTRT(NA - 1) + MAT(NA - 1);
    }
    for (J = 1; J <= MB; ++J) {
        for (I_ = 1; I_ <= MB; ++I_) {
            BIGU(I_, J) = ZERO;
        }
    }
    { const i64 hi327_ = NAT;
      for (NA = 1; NA <= hi327_; ++NA) {
        MM = MAT(NA);
        for (J = 1; J <= MM; ++J) {
            for (I_ = 1; I_ <= MM; ++I_) {
                I1 = MSTRT(NA) + I_ - 1;
                J1 = MSTRT(NA) + J - 1;
                D(I_, J) = P(I1, J1);
                S(I_, J) = D(I_, J);
                P(I1, J1) = ZERO;
            }
        }
        DIAGX(S.ptr(), U.ptr(), E.ptr(), MM, MB);
        ORDIN(S.ptr(), U.ptr(), E.ptr(), MM, MB);
        KC = 0;
        KV = 0;
        for (I_ = 1; I_ <= MM; ++I_) {
            if (E(I_) >= (1.8e00)) {
                KC = KC + 1;
                KCLP(NA) = I_;
            } else {
                if (E(I_) >= THRESH) {
                    KV = KV + 1;
                    KVAL(NA) = I_;
                }
            }
        }
        {
            Out iow_(IOTEMP, FMT_137, nullptr);
            iow_ << NA;
            iow_ << KCLP(NA);
        }
        {
            Out iow_(IOTEMP, FMT_138, nullptr);
            iow_ << KV;
        }
        NOCC(NA) = NOCC(NA) + KC + KV;
        NORB = NORB + NOCC(NA);
        NSTRT(1) = 1;
        NAA = 1;
        if (NAA == 1) NSTRT(NAA) = 1;
        for (NAA = 2; NAA <= NAT; ++NAA) {
            NSTRT(NAA) = NSTRT(NAA - 1) + NOCC(NAA - 1);
        }
        {
            Out iow_(IOTEMP, nullptr, nullptr);
            iow_ << lit("Orbitals (same order) are in cols of matrix below");
        }
        NN = NOCC(NA);
        for (I_ = 1; I_ <= MM; ++I_) {
            {
                Out iow_(IOTEMP, FMT_101, nullptr);
                { i64 hi328_ = NN;
                for (J = 1; J <= hi328_; ++J) {
                    iow_ << U(I_, J);
                }
                }
            }
        }
        HTRAN1(D.ptr(), U.ptr(), COL.ptr(), MM, NN, MB);
        for (I_ = 1; I_ <= NN; ++I_) {
            for (J = 1; J <= NN; ++J) {
                I1 = NSTRT(NA) + I_ - 1;
                J1 = NSTRT(NA) + J - 1;
                PNEW(I1, J1) = D(I_, J);
            }
        }
        for (I_ = 1; I_ <= MM; ++I_) {
            for (J = 1; J <= NN; ++J) {
                I1 = MSTRT(NA) + I_ - 1;
                J1 = NSTRT(NA) + J - 1;
                BIGU(I1, J1) = U(I_, J);
            }
        }
    }
    }
    NB = NORB;
    {
        Out iow_(IOTEMP, nullptr, nullptr);
        iow_ << lit("Block-diag form of new P is");
    }
    MATREC(PNEW.ptr(), NB, NB, MB);
    {
        Out iow_(IOTEMP, nullptr, nullptr);
        iow_ << lit("- and of BIGU is");
    }
    MATREC(BIGU.ptr(), MB, NB, MB);
    for (NA1 = 1; NA1 <= NAT; ++NA1) {
        MM1 = MAT(NA1);
        NN1 = NOCC(NA1);
        for (I_ = 1; I_ <= MM1; ++I_) {
            for (J = 1; J <= NN1; ++J) {
                I1 = MSTRT(NA1) + I_ - 1;
                J1 = NSTRT(NA1) + J - 1;
                U1(I_, J) = BIGU(I1, J1);
            }
        }
        for (NA2 = 1; NA2 <= NAT; ++NA2) {
            if (NA2 <= NA1) goto L31;
            if (NA1 == NAT) goto L30;
            MM2 = MAT(NA2);
            NN2 = NOCC(NA2);
            for (I_ = 1; I_ <= MM2; ++I_) {
                for (J = 1; J <= NN2; ++J) {
                    I2 = MSTRT(NA2) + I_ - 1;
                    J2 = NSTRT(NA2) + J - 1;
                    U2(I_, J) = BIGU(I2, J2);
                }
            }
            for (K = 1; K <= MM1; ++K) {
                for (L = 1; L <= MM2; ++L) {
                    K1 = MSTRT(NA1) + K - 1;
                    L1 = MSTRT(NA2) + L - 1;
                    P12(K, L) = P(K1, L1);
                }
            }
            for (I_ = 1; I_ <= MM1; ++I_) {
                for (J = 1; J <= MM2; ++J) {
                    D1(I_, J) = P12(I_, J);
                }
            }
            for (I_ = 1; I_ <= MM1; ++I_) {
                for (J = 1; J <= NN2; ++J) {
                    S(I_, J) = ZERO;
                    for (K = 1; K <= MM2; ++K) {
                        S(I_, J) = S(I_, J) + D1(I_, K) * U2(K, J);
                    }
                }
            }
            for (I_ = 1; I_ <= MM1; ++I_) {
                for (J = 1; J <= NN2; ++J) {
                    D1(I_, J) = S(I_, J);
                    S(I_, J) = ZERO;
                }
            }
            for (I_ = 1; I_ <= NN1; ++I_) {
                for (J = 1; J <= MM1; ++J) {
                    D2(I_, J) = U1(J, I_);
                }
            }
            for (I_ = 1; I_ <= NN1; ++I_) {
                for (J = 1; J <= NN2; ++J) {
                    S(I_, J) = ZERO;
                    for (K = 1; K <= MM1; ++K) {
                        S(I_, J) = S(I_, J) + D2(I_, K) * D1(K, J);
                    }
                }
            }
            for (K = 1; K <= NN1; ++K) {
                for (L = 1; L <= NN2; ++L) {
                    K1 = NSTRT(NA1) + K - 1;
                    L1 = NSTRT(NA2) + L - 1;
                    PNEW(K1, L1) = S(K, L);
                }
            }
            L31:;
        }
        L30:;
    }
    if (NA1 == NAT) goto L32;
    L32:;
    {
        Out iow_(IOTEMP, nullptr, nullptr);
        iow_ << lit("Complete pnew is -");
    }
    for (I_ = 1; I_ <= NB; ++I_) {
        for (J = 1; J <= I_; ++J) {
            PNEW(I_, J) = PNEW(J, I_);
            PNEW(J, I_) = PNEW(I_, J);
            P(I_, J) = PNEW(J, I_);
            P(J, I_) = PNEW(I_, J);
        }
    }
    MATREC(PNEW.ptr(), NB, NB, MB);
    {
        Out iow_(IOTEMP, nullptr, nullptr);
        iow_ << lit("Start indices for val orbs on atoms, are ");
    }
    {
        Out iow_(IOTEMP, FMT_100, nullptr);
        { i64 hi329_ = NAT;
        for (NA = 1; NA <= hi329_; ++NA) {
            iow_ << NSTRT(NA);
        }
        }
    }
    {
        Out iow_(IOTEMP, nullptr, nullptr);
        iow_ << lit("Numbers of val orbs on atoms, are ");
    }
    {
        Out iow_(IOTEMP, FMT_100, nullptr);
        { i64 hi330_ = NAT;
        for (NA = 1; NA <= hi330_; ++NA) {
            iow_ << KVAL(NA);
        }
        }
    }
    TR = ZERO;
    for (I_ = 1; I_ <= NB; ++I_) {
        TR = TR + PNEW(I_, I_);
        for (J = 1; J <= NB; ++J) {
            P(J, I_) = PNEW(J, I_);
        }
    }
    {
        Out iow_(IOTEMP, FMT_105, nullptr);
        iow_ << TR;
    }
    for (I_ = 1; I_ <= NB; ++I_) {
        for (J = 1; J <= MB; ++J) {
            U(J, I_) = BIGU(J, I_);
        }
    }
    return;
}

void SINGVAL(i64& __restrict__ MB, double* __restrict__ P_p, double* __restrict__ U_p, double* __restrict__ BIGU_p, double* __restrict__ X_p, double* __restrict__ S_p, double* __restrict__ U1_p, double* __restrict__ U2_p, double* __restrict__ P12_p, double* __restrict__ V1_p, double* __restrict__ V2_p, double* __restrict__ T_p, i64& __restrict__ NAT, i64* __restrict__ MAT_p, i64* __restrict__ NOCC_p) {
    FArr<i64, 1> KCLP(cb_INDICES.KCLP, 1000);
    FArr<i64, 1> KVAL(cb_INDICES.KVAL, 1000);
    FArr<i64, 1> MSTRT(cb_INDICES.MSTRT, 1000);
    FArr<i64, 1> NSTRT(cb_INDICES.NSTRT, 1000);
    FArr<double, 2> P(P_p, MB, Dim(1, 0));
    FArr<double, 2> U(U_p, MB, Dim(1, 0));
    FArr<double, 2> BIGU(BIGU_p, MB, Dim(1, 0));
    FArr<double, 2> X(X_p, MB, Dim(1, 0));
    FArr<double, 2> S(S_p, MB, Dim(1, 0));
    FArr<double, 2> U1(U1_p, MB, Dim(1, 0));
    FArr<double, 2> U2(U2_p, MB, Dim(1, 0));
    FArr<double, 2> P12(P12_p, MB, Dim(1, 0));
    FArr<double, 2> V1(V1_p, MB, Dim(1, 0));
    FArr<double, 2> V2(V2_p, MB, Dim(1, 0));
    FArr<double, 2> T(T_p, MB, Dim(1, 0));
    FArr<i64, 1> MAT(MAT_p, Dim(1, 0));
    FArr<i64, 1> NOCC(NOCC_p, Dim(1, 0));
    double E_s[1000];
    FArr<double, 1> E(E_s, 1000);
    double COL_s[1000];
    FArr<double, 1> COL(COL_s, 1000);
    static double ZERO{};
    static double ONE{};
    static double HALF{};
    static double ZZ{};
    i64 IOTEMP{};
    i64 NA1{};
    i64 NCLP{};
    i64 NBON{};
    i64 MM1{};
    i64 NN1{};
    i64 I_{};
    i64 J{};
    i64 I1{};
    i64 J1{};
    i64 NA2{};
    i64 MM2{};
    i64 NN2{};
    i64 I2{};
    i64 J2{};
    i64 K{};
    i64 L{};
    i64 K1{};
    i64 L1{};
    double SUM{};
    double COLJ{};
    double EI{};
    i64 NUM{};
    double DIFF{};
    i64 NU{};
    i64 NCOL{};
    static const char FMT_101[] = "(10f7.3)";
    static const char FMT_57[] = "('OFF-DIAG BLOCK OF P FOR NA1,NA2=',2I3)";
    static const char FMT_103[] = "(' NBON for this neighbour (NA2) =',I3)";
    static const char FMT_105[] = "(I3,'-column of V1 becomes', I3,'-col of X')";
    static bool data_done_ = false;
    if (!data_done_) {
        data_done_ = true;
        ZERO = 0.0e00;
        ONE = 1.0e00;
        HALF = 0.5e00;
        ZZ = 1.0e-05;
    }
    GETIOUNIT(lit("IOTEMP  "), IOTEMP);
    { const i64 hi331_ = NAT;
      for (NA1 = 1; NA1 <= hi331_; ++NA1) {
        NCLP = KCLP(NA1);
        NBON = 0;
        MM1 = MAT(NA1);
        NN1 = NOCC(NA1);
        for (I_ = 1; I_ <= MM1; ++I_) {
            for (J = 1; J <= NN1; ++J) {
                I1 = MSTRT(NA1) + I_ - 1;
                J1 = NSTRT(NA1) + J - 1;
                U(I_, J) = BIGU(I1, J1);
                U1(I_, J) = BIGU(I1, J1);
            }
        }
        { const i64 hi332_ = NAT;
          for (NA2 = 1; NA2 <= hi332_; ++NA2) {
            if (NA2 == NA1) goto L31;
            MM2 = MAT(NA2);
            NN2 = NOCC(NA2);
            for (I_ = 1; I_ <= MM2; ++I_) {
                for (J = 1; J <= NN2; ++J) {
                    I2 = MSTRT(NA2) + I_ - 1;
                    J2 = NSTRT(NA2) + J - 1;
                    U2(I_, J) = BIGU(I2, J2);
                }
            }
            for (K = 1; K <= NN1; ++K) {
                for (L = 1; L <= NN2; ++L) {
                    K1 = NSTRT(NA1) + K - 1;
                    L1 = NSTRT(NA2) + L - 1;
                    P12(K, L) = P(K1, L1);
                }
            }
            SUM = ZERO;
            for (I_ = 1; I_ <= NN1; ++I_) {
                for (J = 1; J <= NN2; ++J) {
                    SUM = SUM + P12(I_, J) * P12(I_, J);
                }
            }
            if (SUM < 1.0e-01) goto L31;
            {
                Out iow_(IOTEMP, FMT_57, nullptr);
                iow_ << NA1;
                iow_ << NA2;
            }
            for (I_ = 1; I_ <= NN1; ++I_) {
                {
                    Out iow_(IOTEMP, FMT_101, nullptr);
                    { i64 hi333_ = NN2;
                    for (J = 1; J <= hi333_; ++J) {
                        iow_ << P12(I_, J);
                    }
                    }
                }
            }
            for (I_ = 1; I_ <= NN1; ++I_) {
                for (J = 1; J <= NN2; ++J) {
                    S(I_, J) = P12(I_, J);
                }
            }
            for (I_ = 1; I_ <= NN1; ++I_) {
                for (J = 1; J <= NN1; ++J) {
                    X(I_, J) = ZERO;
                    for (K = 1; K <= NN2; ++K) {
                        X(I_, J) = X(I_, J) + S(I_, K) * P12(J, K);
                    }
                }
            }
            for (I_ = 1; I_ <= NN2; ++I_) {
                for (J = 1; J <= NN2; ++J) {
                    T(I_, J) = ZERO;
                    for (K = 1; K <= NN1; ++K) {
                        T(I_, J) = T(I_, J) + S(K, I_) * P12(K, J);
                    }
                }
            }
            DIAGX(X.ptr(), V1.ptr(), E.ptr(), NN1, MB);
            DIAGX(T.ptr(), V2.ptr(), COL.ptr(), NN2, MB);
            NBON = NBON + 1;
            J = 0;
            L35:;
            J = J + 1;
            COLJ = COL(J);
            if (COLJ < HALF) goto L35;
            I_ = 0;
            L36:;
            I_ = I_ + 1;
            EI = E(I_);
            if (EI < HALF) goto L36;
            NUM = I_;
            DIFF = f_abs(EI - COLJ);
            if (DIFF < ZZ) NU = NUM;
            for (I_ = 1; I_ <= NN1; ++I_) {
                COL(I_) = V1(I_, NU);
            }
            {
                Out iow_(IOTEMP, FMT_103, nullptr);
                iow_ << NBON;
            }
            NCOL = NCLP + NBON;
            {
                Out iow_(IOTEMP, FMT_105, nullptr);
                iow_ << NU;
                iow_ << NCOL;
            }
            for (I_ = 1; I_ <= NN1; ++I_) {
                for (J = 1; J <= NN1; ++J) {
                    X(I_, J) = ZERO;
                }
                X(I_, I_) = ONE;
            }
            for (I_ = 1; I_ <= NN1; ++I_) {
                X(I_, NCOL) = V1(I_, NU);
            }
            for (I_ = 1; I_ <= MM1; ++I_) {
                COL(I_) = ZERO;
                for (J = 1; J <= NN1; ++J) {
                    COL(I_) = COL(I_) + U1(I_, J) * X(J, NCOL);
                }
            }
            for (I_ = 1; I_ <= MM1; ++I_) {
                U(I_, NCOL) = COL(I_);
            }
            L31:;
        }
        }
        {
            Out iow_(IOTEMP, nullptr, nullptr);
            iow_ << lit("End of NA2 loop");
        }
        {
            Out iow_(IOTEMP, nullptr, nullptr);
            iow_ << lit("Modified U is");
        }
        for (I_ = 1; I_ <= MM1; ++I_) {
            {
                Out iow_(IOTEMP, FMT_101, nullptr);
                { i64 hi334_ = NN1;
                for (J = 1; J <= hi334_; ++J) {
                    iow_ << U(I_, J);
                }
                }
            }
        }
        ORTON(U.ptr(), T.ptr(), S.ptr(), E.ptr(), MM1, NN1, MB);
        {
            Out iow_(IOTEMP, nullptr, nullptr);
            iow_ << lit("After ORTON, U is");
        }
        for (I_ = 1; I_ <= MM1; ++I_) {
            {
                Out iow_(IOTEMP, FMT_101, nullptr);
                { i64 hi335_ = NN1;
                for (J = 1; J <= hi335_; ++J) {
                    iow_ << U(I_, J);
                }
                }
            }
        }
        for (I_ = 1; I_ <= MM1; ++I_) {
            for (J = 1; J <= NN1; ++J) {
                I1 = MSTRT(NA1) + I_ - 1;
                J1 = NSTRT(NA1) + J - 1;
                BIGU(I1, J1) = U(I_, J);
            }
        }
    }
    }
    {
        Out iow_(IOTEMP, nullptr, nullptr);
        iow_ << lit("End of NA1 loop - all atoms done");
    }
    return;
}

void MML1(double* __restrict__ V_p, double* __restrict__ R_p, double* __restrict__ COL_p, i64& __restrict__ M1, i64& __restrict__ M2, i64& __restrict__ M3, i64& __restrict__ NDIM) {
    FArr<double, 2> V(V_p, NDIM, NDIM);
    FArr<double, 2> R(R_p, NDIM, NDIM);
    FArr<double, 1> COL(COL_p, NDIM);
    static double ZER{};
    i64 J{};
    i64 I_{};
    double A{};
    i64 K{};
    static bool data_done_ = false;
    if (!data_done_) {
        data_done_ = true;
        ZER = 0.0e00;
    }
    for (J = 1; J <= M3; ++J) {
        for (I_ = 1; I_ <= M1; ++I_) {
            A = ZER;
            for (K = 1; K <= M2; ++K) {
                A = A + V(K, I_) * R(K, J);
            }
            COL(I_) = A;
        }
        for (I_ = 1; I_ <= M1; ++I_) {
            R(I_, J) = COL(I_);
        }
    }
    return;
}

void DIAGX(double* __restrict__ A_p, double* __restrict__ U_p, double* __restrict__ E_p, i64& __restrict__ N, i64& __restrict__ NDIM) {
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
        EPS = 1.0e-20;
    }
    for (J = 1; J <= N; ++J) {
        for (I_ = 1; I_ <= N; ++I_) {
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
    return;
}

void ORDIN(double* __restrict__ H_p, double* __restrict__ U_p, double* __restrict__ E_p, i64& __restrict__ M, i64& __restrict__ NDIM) {
    FArr<double, 2> H(H_p, NDIM, NDIM);
    FArr<double, 2> U(U_p, NDIM, NDIM);
    FArr<double, 1> E(E_p, NDIM);
    i64 K{};
    double ET{};
    i64 JT{};
    i64 J{};
    i64 I_{};
    for (K = 1; K <= M; ++K) {
        ET = E(K);
        JT = K;
        for (J = K; J <= M; ++J) {
            if (ET >= E(J)) goto L2;
            ET = E(J);
            JT = J;
            L2:;
        }
        E(JT) = E(K);
        E(K) = ET;
        for (I_ = 1; I_ <= M; ++I_) {
            H(I_, I_) = U(I_, JT);
            U(I_, JT) = U(I_, K);
            U(I_, K) = H(I_, I_);
        }
    }
    return;
}

void SMINH(double* __restrict__ S_p, double* __restrict__ U_p, double* __restrict__ E_p, i64& __restrict__ M, i64& __restrict__ NDIM) {
    FArr<double, 2> S(S_p, NDIM, NDIM);
    FArr<double, 2> U(U_p, NDIM, NDIM);
    FArr<double, 1> E(E_p, NDIM);
    i64 I_{};
    i64 J{};
    i64 K{};
    DIAG(S.ptr(), U.ptr(), E.ptr(), M, NDIM);
    for (I_ = 1; I_ <= M; ++I_) {
        E(I_) = 1.0e0 / std::sqrt(E(I_));
    }
    for (I_ = 1; I_ <= M; ++I_) {
        for (J = 1; J <= I_; ++J) {
            S(I_, J) = 0.0e0;
            for (K = 1; K <= M; ++K) {
                S(I_, J) = S(I_, J) + U(I_, K) * E(K) * U(J, K);
            }
            S(J, I_) = S(I_, J);
        }
    }
    return;
}

void HTRAN(double* __restrict__ H_p, double* __restrict__ V_p, double* __restrict__ COL_p, i64& __restrict__ N, i64& __restrict__ NDIM) {
    FArr<double, 2> H(H_p, NDIM, NDIM);
    FArr<double, 2> V(V_p, NDIM, NDIM);
    FArr<double, 1> COL(COL_p, NDIM);
    static double ZER{};
    i64 I_{};
    i64 J{};
    double A{};
    i64 K{};
    static bool data_done_ = false;
    if (!data_done_) {
        data_done_ = true;
        ZER = 0.0e0;
    }
    for (I_ = 1; I_ <= N; ++I_) {
        for (J = 1; J <= N; ++J) {
            A = ZER;
            for (K = 1; K <= N; ++K) {
                A = A + H(I_, K) * V(K, J);
            }
            COL(J) = A;
        }
        for (K = 1; K <= N; ++K) {
            H(I_, K) = COL(K);
        }
    }
    for (J = 1; J <= N; ++J) {
        for (I_ = 1; I_ <= N; ++I_) {
            A = ZER;
            for (K = 1; K <= N; ++K) {
                A = A + V(K, I_) * H(K, J);
            }
            COL(I_) = A;
        }
        for (K = 1; K <= N; ++K) {
            H(K, J) = COL(K);
        }
    }
    return;
}

void MATREC(double* __restrict__ A_p, i64& __restrict__ N1, i64& __restrict__ N2, i64& __restrict__ NDIM) {
    FArr<double, 2> A(A_p, NDIM, NDIM);
    i64 IOTEMP{};
    i64 KITE{};
    i64 LOW{};
    i64 II{};
    i64 I_{};
    static const char FMT_18[] = "(1H ,I2,2X,10(F7.3))";
    static const char FMT_19[] = "(1X/1H ,3x,10(4X,I3),//)";
    GETIOUNIT(lit("IOTEMP  "), IOTEMP);
    KITE = 0;
    L20:;
    LOW = KITE + 1;
    if (N2 >= (KITE + 10)) goto L25;
    KITE = KITE + (N2 - KITE);
    goto L27;
    L25:;
    KITE = KITE + 10;
    L27:;
    {
        Out iow_(IOTEMP, FMT_19, nullptr);
        { i64 hi336_ = KITE;
        for (II = LOW; II <= hi336_; ++II) {
            iow_ << II;
        }
        }
    }
    for (I_ = 1; I_ <= N1; ++I_) {
        {
            Out iow_(IOTEMP, FMT_18, nullptr);
            iow_ << I_;
            { i64 hi337_ = KITE;
            for (II = LOW; II <= hi337_; ++II) {
                iow_ << A(I_, II);
            }
            }
        }
    }
    if (N2 > KITE) goto L20;
    return;
}

void HTRAN1(double* __restrict__ H_p, double* __restrict__ V_p, double* __restrict__ COL_p, i64& __restrict__ M1, i64& __restrict__ M2, i64& __restrict__ NDIM) {
    FArr<double, 2> H(H_p, NDIM, NDIM);
    FArr<double, 2> V(V_p, NDIM, NDIM);
    FArr<double, 1> COL(COL_p, NDIM);
    static double ZER{};
    i64 I_{};
    i64 J{};
    double A{};
    i64 K{};
    static bool data_done_ = false;
    if (!data_done_) {
        data_done_ = true;
        ZER = 0.0e0;
    }
    for (I_ = 1; I_ <= M1; ++I_) {
        for (J = 1; J <= M2; ++J) {
            A = ZER;
            for (K = 1; K <= M1; ++K) {
                A = A + H(I_, K) * V(K, J);
            }
            COL(J) = A;
        }
        for (K = 1; K <= M2; ++K) {
            H(I_, K) = COL(K);
        }
    }
    for (J = 1; J <= M1; ++J) {
        for (I_ = 1; I_ <= M2; ++I_) {
            A = ZER;
            for (K = 1; K <= M1; ++K) {
                A = A + V(K, I_) * H(K, J);
            }
            COL(I_) = A;
        }
        for (K = 1; K <= M2; ++K) {
            H(K, J) = COL(K);
        }
    }
    return;
}

void SMINX(double* __restrict__ S_p, double* __restrict__ U_p, double* __restrict__ E_p, i64& __restrict__ M, i64& __restrict__ NDIM, double& __restrict__ EXP) {
    FArr<double, 2> S(S_p, NDIM, NDIM);
    FArr<double, 2> U(U_p, NDIM, NDIM);
    FArr<double, 1> E(E_p, NDIM);
    i64 I_{};
    i64 J{};
    i64 K{};
    DIAG(S.ptr(), U.ptr(), E.ptr(), M, NDIM);
    for (I_ = 1; I_ <= M; ++I_) {
        E(I_) = 1.0e0 / f_pow(E(I_), EXP);
    }
    for (I_ = 1; I_ <= M; ++I_) {
        for (J = 1; J <= I_; ++J) {
            S(I_, J) = 0.0e0;
            for (K = 1; K <= M; ++K) {
                S(I_, J) = S(I_, J) + U(I_, K) * E(K) * U(J, K);
            }
            S(J, I_) = S(I_, J);
        }
    }
    return;
}

void ORTON(double* __restrict__ U_p, double* __restrict__ W_p, double* __restrict__ S_p, double* __restrict__ E_p, i64& __restrict__ M, i64& __restrict__ N, i64& __restrict__ NDIM) {
    FArr<double, 2> U(U_p, NDIM, NDIM);
    FArr<double, 2> W(W_p, NDIM, NDIM);
    FArr<double, 2> S(S_p, NDIM, NDIM);
    FArr<double, 1> E(E_p, NDIM);
    static double ZERO{};
    i64 J{};
    i64 I_{};
    i64 K{};
    static bool data_done_ = false;
    if (!data_done_) {
        data_done_ = true;
        ZERO = 0.0e00;
    }
    for (J = 1; J <= N; ++J) {
        for (I_ = 1; I_ <= M; ++I_) {
            S(I_, J) = U(I_, J);
        }
    }
    MML1(S.ptr(), S.ptr(), E.ptr(), N, M, N, NDIM);
    SMINH(S.ptr(), W.ptr(), E.ptr(), N, NDIM);
    for (I_ = 1; I_ <= M; ++I_) {
        for (J = 1; J <= N; ++J) {
            W(I_, J) = U(I_, J);
        }
    }
    for (I_ = 1; I_ <= M; ++I_) {
        for (J = 1; J <= N; ++J) {
            U(I_, J) = ZERO;
            for (K = 1; K <= N; ++K) {
                U(I_, J) = U(I_, J) + W(I_, K) * S(K, J);
            }
        }
    }
    return;
}

void GUESS2(i64& __restrict__ NATOMS, i64* __restrict__ NATBAS_p, i64& __restrict__ NBASIS, double* __restrict__ BASIS_p, double* __restrict__ ST_p, double* __restrict__ W_p, i64& __restrict__ NELE) {
    constexpr i64 MAXCEN = 200;
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    FArr<i64, 1> NATBAS(NATBAS_p, MAXCEN);
    FArr<double, 2> BASIS(BASIS_p, NBASIS, Dim(1, 0));
    FArr<double, 1> ST(ST_p, Dim(1, 0));
    FArr<double, 1> W(W_p, Dim(1, 0));
    i64 IOTEMP{};
    i64 NOCC{};
    i64 NWKU{};
    i64 NWKR{};
    i64 NWKS{};
    i64 NWK1{};
    i64 NWK2{};
    i64 NWK3{};
    i64 NWK4{};
    i64 NWK5{};
    i64 NWK6{};
    i64 IJ{};
    i64 I_{};
    i64 II{};
    i64 J{};
    i64 JJ{};
    i64 NBAS2{};
    i64 K{};
    static const char FMT_1[] = "(5F12.5)";
    {
        Out iow_(IOUTVB, lit("(\" USING MCWEENY HYBRID METHOD\", \" DO NOT USE IONICITY CALCULATIONS WITH THIS METHOD\",/)"), nullptr);
    }
    GETIOUNIT(lit("IOTEMP  "), IOTEMP);
    f_open(IOTEMP, OpenSpec().file(LOCFILE).status(lit("UNKNOWN")));
    NOCC = NELE / 2;
    f_rewind(9);
    NWKU = 1;
    NWKR = NWKU + NBASIS * NBASIS;
    NWKS = NWKR + NBASIS * NBASIS;
    NWK1 = NWKS + NBASIS * NBASIS;
    NWK2 = NWK1 + NBASIS * NBASIS;
    NWK3 = NWK2 + NBASIS * NBASIS;
    NWK4 = NWK3 + NBASIS * NBASIS;
    NWK5 = NWK4 + NBASIS * NBASIS;
    NWK6 = NWK5 + NBASIS * NBASIS;
    IJ = 0;
    for (I_ = 1; I_ <= NBASIS; ++I_) {
        II = (I_ - 1) * NBASIS;
        for (J = 1; J <= I_; ++J) {
            JJ = (J - 1) * NBASIS;
            IJ = IJ + 1;
            W(NWKS + II + J - 1) = ST(IJ);
            W(NWKS + JJ + I_ - 1) = ST(IJ);
        }
    }
    NBAS2 = NBASIS * (NBASIS + 1) / 2;
    {
        Out iow_(IOTEMP, FMT_1, nullptr);
        { i64 hi338_ = NBAS2;
        for (I_ = 1; I_ <= hi338_; ++I_) {
            iow_ << ST(I_);
        }
        }
    }
    for (I_ = 1; I_ <= NBASIS * NBASIS; ++I_) {
        W(NWKR - 1 + I_) = 0.0e0;
    }
    for (I_ = 1; I_ <= NBASIS; ++I_) {
        II = (I_ - 1) * NBASIS;
        for (J = 1; J <= NBASIS; ++J) {
            W(NWKU + II + J - 1) = BASIS(J, I_);
        }
    }
    for (K = 1; K <= NOCC; ++K) {
        for (I_ = 1; I_ <= NBASIS; ++I_) {
            II = (I_ - 1) * NBASIS;
            for (J = 1; J <= NBASIS; ++J) {
                W(NWKR + II + J - 1) = W(NWKR + II + J - 1) + BASIS(I_, K) * BASIS(J, K);
            }
        }
    }
    HYBRIDS(&W(NWKS), &W(NWKR), &W(NWKU), &W(NWK1), &W(NWK2), &W(NWK3), &W(NWK4), &W(NWK5), &W(NWK6), NATOMS, NATBAS.ptr(), NBASIS);
    IJ = 0;
    for (I_ = 1; I_ <= NBASIS; ++I_) {
        for (J = 1; J <= NBASIS; ++J) {
            IJ = IJ + 1;
            BASIS(J, I_) = W(NWK3 - 1 + IJ);
        }
    }
    return;
}
