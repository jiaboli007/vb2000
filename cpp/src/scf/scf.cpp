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

// Hartree-Fock SCF
// Translated from vb2000-so.f by tools/f2cpp (direct translation, Fortran names and
// semantics preserved).  Routines: RHND1E, HFSCF, ORBPT
#include "vb2000_decl.hpp"

void RHND1E(i64& __restrict__ IAO1E, double* __restrict__ S_p, double* __restrict__ H_p) {
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    FArr<double, 1> S(S_p, Dim(1, 0));
    FArr<double, 1> H(H_p, Dim(1, 0));
    char FILE__s[64];
    FStr FILE_(FILE__s, 64);
    FILE_.fill();
    i64 MSQ{};
    i64 I_{};
    FILE_.assign(cat(cat(sub(FSTR, 1, LENFIL), lit(".")), FUNIT(1)));
    f_open(IAO1E, OpenSpec().file(FILE_).status(lit("UNKNOWN")).access(lit("SEQUENTIAL")).form(lit("UNFORMATTED")));
    {
        UIn ior_(IAO1E, -1, nullptr);
        ior_ >> MSQ;
    }
    {
        UIn ior_(IAO1E, -1, nullptr);
        { i64 hi504_ = MSQ;
        for (I_ = 1; I_ <= hi504_; ++I_) {
            ior_ >> S(I_);
        }
        }
    }
    {
        UIn ior_(IAO1E, -1, nullptr);
        { i64 hi505_ = MSQ;
        for (I_ = 1; I_ <= hi505_; ++I_) {
            ior_ >> H(I_);
        }
        }
    }
    f_close(IAO1E, FStr());
    return;
}

void HFSCF(i64& __restrict__ NE, i64& __restrict__ NS, double* __restrict__ S_p, double* __restrict__ H_p, double* __restrict__ C_p, double* __restrict__ F_p, double* __restrict__ P_p, double* __restrict__ PW_p, double* __restrict__ W_p, i64& __restrict__ NDIM, i64& __restrict__ IOHFORB, i64& __restrict__ ITMAX, double& __restrict__ ENERGY, double& __restrict__ ER, double* __restrict__ E_p, char* BFLABE_p) {
    constexpr double EPS = 0.00001e0;
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    FArr<double, 1> S(S_p, Dim(1, 0));
    FArr<double, 1> H(H_p, Dim(1, 0));
    FArr<double, 2> C(C_p, NDIM, NDIM);
    FArr<double, 1> F(F_p, Dim(1, 0));
    FArr<double, 1> P(P_p, Dim(1, 0));
    FArr<double, 1> PW(PW_p, Dim(1, 0));
    FArr<double, 1> W(W_p, Dim(1, 0));
    FArr<double, 1> E(E_p, Dim(1, 0));
    CArr<1> BFLABE(BFLABE_p, 12, Dim(1, 0));
    char DUMMY_s[12];
    FStr DUMMY(DUMMY_s, 12);
    DUMMY.fill();
    char FILE__s[64];
    FStr FILE_(FILE__s, 64);
    FILE_.fill();
    double OCC_s[5000];
    FArr<double, 1> OCC(OCC_s, 5000);
    i64 IOENGI{};
    double DAMP{};
    double EOLD{};
    i64 NOCC5V{};
    i64 NDIMSQ{};
    i64 I_{};
    i64 J{};
    i64 IJ{};
    double AE{};
    i64 II{};
    i64 NDOCC{};
    i64 NSOCC{};
    i64 NOCC{};
    i64 IOK{};
    i64 NOCCMD{};
    i64 K{};
    i64 ITER{};
    double SUME{};
    double DMAX{};
    double EDIFF{};
    i64 NWK{};
    static const char FMT_102[] = "(' Number of iter =    ',I3,', DMAX =  ',F20.12)";
    static const char FMT_103[] = "(' Final Hartree-Fock Energy =',4X,F22.12)";
    DUMMY.assign(lit("            "));
    GETIOUNIT(lit("IOENGI  "), IOENGI);
    DAMP = 0.7e0;
    EOLD = 0.0e0;
    NOCC5V = (NE + NS) / 2 + 5;
    if (NOCC5V > NDIM) NOCC5V = NDIM;
    NDIMSQ = NDIM * (NDIM + 1) / 2;
    for (I_ = 1; I_ <= NDIM; ++I_) {
        for (J = 1; J <= NDIM; ++J) {
            IJ = (I_ - 1) * NDIM + J;
            C(I_, J) = 0.0e0;
        }
    }
    AE = double(NE) / double(NDIM);
    for (I_ = 1; I_ <= NDIMSQ; ++I_) {
        P(I_) = 0.0e0;
    }
    for (I_ = 1; I_ <= NDIM; ++I_) {
        II = I_ * (I_ + 1) / 2;
        P(II) = AE;
    }
    NDOCC = (NE - NS) / 2;
    NSOCC = NS;
    NOCC = NDOCC + NSOCC;
    for (I_ = 1; I_ <= NDOCC; ++I_) {
        OCC(I_) = 2.0e0;
    }
    for (I_ = NDOCC + 1; I_ <= NDOCC + NSOCC; ++I_) {
        OCC(I_) = 1.0e0;
    }
    for (I_ = NDOCC + NSOCC + 1; I_ <= NDIM; ++I_) {
        OCC(I_) = 0.0e0;
    }
    LOCTOR(IOENGI, lit("$HFSCF").p, lv<i64>(6), IOK, lv<i64>(0));
    if (IOK == 1) {
        {
            In ior_(IOENGI, nullptr, nullptr);
            ior_ >> NOCC;
        }
        {
            In ior_(IOENGI, nullptr, nullptr);
            ior_ >> NOCCMD;
            { i64 hi506_ = NOCCMD;
            for (I_ = 1; I_ <= hi506_; ++I_) {
                ior_ >> K;
                ior_ >> OCC(K);
            }
            }
        }
    }
    ITER = 0;
    NDIMSQ = NDIM * (NDIM + 1) / 2;
    L100:;
    ITER = ITER + 1;
    ENERGY = ER;
    SUME = 0.0e0;
    if (ITER == 1) goto L101;
    for (I_ = 1; I_ <= NDIMSQ; ++I_) {
        P(I_) = 0.0e0;
    }
    for (K = 1; K <= NOCC; ++K) {
        for (I_ = 1; I_ <= NDIM; ++I_) {
            II = I_ * (I_ - 1) / 2;
            for (J = 1; J <= I_; ++J) {
                IJ = II + J;
                P(IJ) = P(IJ) + OCC(K) * C(I_, K) * C(J, K);
            }
        }
    }
    L101:;
    DMAX = 0.0e0;
    for (I_ = 1; I_ <= NDIMSQ; ++I_) {
        if (f_abs(P(I_) - PW(I_)) > DMAX) DMAX = f_abs(P(I_) - PW(I_));
        if (ITER > 1) P(I_) = PW(I_) + DAMP * (P(I_) - PW(I_));
    }
    FKENGI(F.ptr(), P.ptr(), NDIM, lv<i64>(1));
    for (I_ = 1; I_ <= NDIMSQ; ++I_) {
        F(I_) = F(I_) + H(I_);
    }
    for (I_ = 1; I_ <= NDIMSQ; ++I_) {
        ENERGY = ENERGY + P(I_) * (H(I_) + F(I_));
        SUME = SUME + P(I_) * S(I_);
    }
    for (I_ = 1; I_ <= NDIM; ++I_) {
        II = I_ * (I_ + 1) / 2;
        ENERGY = ENERGY - 5.0e-1 * P(II) * (H(II) + F(II));
        SUME = SUME - 5.0e-1 * P(II) * S(II);
    }
    EDIFF = ENERGY - EOLD;
    EOLD = ENERGY;
    if (EDIFF > 0.0e0) DAMP = DAMP * 0.70e0;
    if (EDIFF < 0.0e0) DAMP = DAMP / 0.95e0;
    if (DAMP > 1.0e0) DAMP = 1.0e0;
    if ((DMAX < EPS || ITER > ITMAX) && ITER > 1) goto L200;
    if (ITER >= ITMAX && DMAX > EPS) {
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit("UNCONVERGED AFTER");
            iow_ << ITER;
            iow_ << lit("ITERATIONS");
        }
    }
    IJ = 0;
    for (I_ = 1; I_ <= NDIM; ++I_) {
        for (J = 1; J <= NDIM; ++J) {
            IJ = IJ + 1;
            W(IJ) = F(IJ00(I_, J));
            PW(IJ) = S(IJ00(I_, J));
        }
    }
    NWK = NDIM * NDIM + 1;
    EG(NDIM, W.ptr(), PW.ptr(), E.ptr(), C.ptr(), &W(NWK));
    for (I_ = 1; I_ <= NDIMSQ; ++I_) {
        PW(I_) = P(I_);
    }
    goto L100;
    L200:;
    {
        Out iow_(IOUTVB, FMT_102, nullptr);
        iow_ << ITER;
        iow_ << DMAX;
    }
    {
        Out iow_(IOUTVB, FMT_103, nullptr);
        iow_ << ENERGY;
    }
    FILE_.assign(cat(cat(sub(FSTR, 1, LENFIL), lit(".")), FUNIT(3)));
    f_open(IOHFORB, OpenSpec().file(FILE_).status(lit("UNKNOWN")).access(lit("SEQUENTIAL")).form(lit("UNFORMATTED")));
    f_rewind(IOHFORB);
    {
        UOut iow_(IOHFORB, -1, nullptr);
        iow_ << NDIM;
        { i64 hi507_ = NDIM;
        for (I_ = 1; I_ <= hi507_; ++I_) {
            iow_ << 2;
        }
        }
    }
    {
        UOut iow_(IOHFORB, -1, nullptr);
        { i64 hi508_ = NDIM;
        for (J = 1; J <= hi508_; ++J) {
            iow_ << E(J);
        }
        }
    }
    {
        UOut iow_(IOHFORB, -1, nullptr);
        { i64 hi509_ = NDIM;
        for (I_ = 1; I_ <= hi509_; ++I_) {
            { i64 hi510_ = NDIM;
            for (J = 1; J <= hi510_; ++J) {
                iow_ << C(J, I_);
            }
            }
        }
        }
    }
    f_close(IOHFORB, FStr());
    MPRINT(C.ptr(), E.ptr(), NDIM, NOCC5V, lv<i64>(4), BFLABE.ptr(), DUMMY.p);
    return;
}

void ORBPT(double& __restrict__ SUM, double* __restrict__ C1_p, double* __restrict__ C2_p, double* __restrict__ XE_p, double& __restrict__ XX, double& __restrict__ YY, double& __restrict__ ZZ, i64* __restrict__ JT_p, i64* __restrict__ IT_p, i64& __restrict__ M, i64& __restrict__ N) {
    constexpr i64 MAXCEN = 200;
    constexpr i64 MAXEXP = 4400;
    FArr<double, 2> C1(C1_p, 3, MAXCEN);
    FArr<double, 1> C2(C2_p, MAXEXP);
    FArr<double, 1> XE(XE_p, MAXEXP);
    FArr<i64, 1> JT(JT_p, MAXEXP);
    FArr<i64, 1> IT(IT_p, MAXEXP);
    double R{};
    double R2{};
    double X{};
    double Y{};
    double Z{};
    double XTEMP{};
    double SS{};
    i64 J{};
    for (J = M; J <= N; ++J) {
        X = XX - C1(1, JT(J));
        Y = YY - C1(2, JT(J));
        Z = ZZ - C1(3, JT(J));
        R2 = X * X + Y * Y + Z * Z;
        R = std::sqrt(R2);
        XTEMP = std::exp(-(XE(J) * R * R));
        {
            auto sel511_ = IT(J);
            if (sel511_ == 1) {
                SS = C2(J);
            } else if (sel511_ == 2) {
                SS = C2(J) * X;
            } else if (sel511_ == 3) {
                SS = C2(J) * Y;
            } else if (sel511_ == 4) {
                SS = C2(J) * Z;
            } else if (sel511_ == 5) {
                SS = C2(J) * X * X;
            } else if (sel511_ == 6) {
                SS = C2(J) * Y * Y;
            } else if (sel511_ == 7) {
                SS = C2(J) * Z * Z;
            } else if (sel511_ == 8) {
                SS = C2(J) * X * Y;
            } else if (sel511_ == 9) {
                SS = C2(J) * X * Z;
            } else if (sel511_ == 10) {
                SS = C2(J) * Y * Z;
            }
        }
        SUM = SUM + SS * XTEMP;
    }
    return;
}
