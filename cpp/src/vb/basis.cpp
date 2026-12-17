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

// Basis transformations, DIIS
// Translated from vb2000.f by tools/f2cpp (direct translation, Fortran names and
// semantics preserved).  Routines: BASTRN, ORTHTE, INIBAS, VBONORM, RNCSTR, VBDIISINIT, VBDIIS, DIAGHER
#include "vb2000_decl.hpp"

#include <algorithm>
#include <vector>

void BASTRN(i64& __restrict__ NBASIS, i64& __restrict__ NSUB, i64* __restrict__ MLORBIT_p, i64* __restrict__ MNORBIT_p, double* __restrict__ BASIS_p, double* __restrict__ S_p, i64& __restrict__ MSIZE, double* __restrict__ BASLAO_p, double* __restrict__ BASNOC_p, i64* __restrict__ NONADD_p) {
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    FArr<i64, 1> MLORBIT(MLORBIT_p, Dim(1, 0));
    FArr<i64, 1> MNORBIT(MNORBIT_p, Dim(1, 0));
    FArr<double, 2> BASIS(BASIS_p, NBASIS, Dim(1, 0));
    FArr<double, 1> S(S_p, Dim(1, 0));
    std::vector<double> scratch;
    FArr<double, 1> W;
    FArr<double, 1> BASLAO(BASLAO_p, Dim(1, 0));
    FArr<double, 1> BASNOC(BASNOC_p, Dim(1, 0));
    FArr<i64, 1> NONADD(NONADD_p, Dim(1, 0));
    i64 NORBIT{};
    i64 I_{};
    i64 NSS{};
    i64 NSA{};
    i64 NV{};
    i64 NW{};
    i64 NWK{};
    i64 MSIZEA{};
    i64 II{};
    i64 J{};
    i64 NORBITX{};
    i64 K{};
    i64 NB{};
    i64 MK{};
    i64 MX{};
    double OERROR{};
    NORBIT = 0;
    for (I_ = 1; I_ <= NSUB; ++I_) {
        NORBIT = NORBIT + MLORBIT(I_);
    }
    NSS = 1;
    NSA = NSS + NBASIS * NBASIS;
    NV = NSA + NBASIS * NBASIS;
    NW = NV + NBASIS * NBASIS;
    NWK = NW + NBASIS * NBASIS;
    MSIZEA = MSIZE - NWK + 1;
    if (NSA - NSS > MSIZE) ABORT0(lit("BASTRN01  "));
    // Overlap copy, orbital and work matrices, and the BASLOW work area.
    scratch.assign(static_cast<size_t>(NWK - 1 + NBASIS * NBASIS), 0.0);
    W = FArr<double, 1>(scratch.data(), Dim(1, 0));
    std::vector<double> overlap_storage(static_cast<size_t>(NSA - NSS));
    FArr<double, 1> overlap(overlap_storage.data(), NSA - NSS);
    for (I_ = 1; I_ <= NBASIS; ++I_) {
        II = NSS - 1 + (I_ - 1) * NBASIS;
        for (J = 1; J <= NBASIS; ++J) {
            overlap(II + J) = S(IJ00(I_, J));
        }
    }
    SETNORB2(NBASIS, NSUB, MLORBIT.ptr(), MNORBIT.ptr(), BASIS.ptr(), overlap.ptr(), &W(NV), &W(NW));
    NORBIT = 1;
    NORBITX = 1;
    { const i64 hi269_ = NSUB;
      for (K = 1; K <= hi269_; ++K) {
        NB = (NORBITX - 1) * NBASIS + NV;
        MK = MLORBIT(K);
        MX = MNORBIT(K);
        BASLOW(NBASIS, MK, MX, overlap.ptr(), &BASIS(1, NORBIT), &W(NB), &W(NW), &W(NWK), MSIZEA, &BASNOC(NONADD(K)));
        NORBIT = NORBIT + MK;
        NORBITX = NORBITX + MX;
    }
    }
    for (I_ = 1; I_ <= NBASIS * NBASIS; ++I_) {
        II = 1 + (I_ - 1) / NBASIS;
        J = I_ - (II - 1) * NBASIS;
        BASLAO(I_) = W(NV - 1 + I_);
    }
    ORTHTE(NBASIS, NBASIS, BASLAO.ptr(), overlap.ptr(), OERROR, lv<i64>(0));
    if (OERROR > 0.000001e0) {
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit("WARNING: ORTHOGONALITY ERROR B =");
            iow_ << OERROR;
        }
    }
    return;
}

void ORTHTE(i64& __restrict__ NBASIS, i64& __restrict__ NTORB, double* __restrict__ BASIS_p, double* __restrict__ S_p, double& __restrict__ OERROR, i64& __restrict__ IFLAG) {
    FArr<double, 2> BASIS(BASIS_p, NBASIS, NTORB);
    FArr<double, 1> S(S_p, Dim(1, 0));
    i64 I_{};
    i64 J{};
    double SUM{};
    i64 K{};
    i64 L{};
    i64 KL{};
    OERROR = 0.0e0;
    for (I_ = 2; I_ <= NTORB; ++I_) {
        for (J = 1; J <= I_ - 1; ++J) {
            SUM = 0.0e0;
            for (K = 1; K <= NBASIS; ++K) {
                for (L = 1; L <= NBASIS; ++L) {
                    KL = (L - 1) * NBASIS + K;
                    if (IFLAG == 1) KL = IJ00(K, L);
                    SUM = SUM + S(KL) * BASIS(K, I_) * BASIS(L, J);
                }
            }
            OERROR = OERROR + f_abs(SUM);
        }
    }
    return;
}

void INIBAS(i64& __restrict__ NBASIS, i64& __restrict__ NSUB, i64* __restrict__ MLORBIT_p, i64* __restrict__ MNORBIT_p, i64* __restrict__ METHOD_p, i64& __restrict__ NBALL, double* __restrict__ BASIS_p, double* __restrict__ S_p, double* __restrict__ V_p, double* __restrict__ W_p, double* __restrict__ CNORM_p) {
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    FArr<i64, 1> MLORBIT(MLORBIT_p, Dim(1, 0));
    FArr<i64, 1> MNORBIT(MNORBIT_p, Dim(1, 0));
    FArr<i64, 1> METHOD(METHOD_p, Dim(1, 0));
    FArr<double, 2> BASIS(BASIS_p, NBASIS, Dim(1, 0));
    FArr<double, 1> S(S_p, Dim(1, 0));
    FArr<double, 2> V(V_p, NBASIS, Dim(1, 0));
    FArr<double, 1> W(W_p, Dim(1, 0));
    FArr<double, 1> CNORM(CNORM_p, Dim(1, 0));
    i64 NORBIT{};
    i64 NORBITX{};
    i64 I_{};
    i64 NVIR{};
    i64 NOB{};
    i64 NSS{};
    i64 NSA{};
    i64 NV{};
    i64 NW{};
    i64 NWK{};
    i64 NW1{};
    i64 II{};
    i64 J{};
    i64 NORBITXX{};
    i64 IERR{};
    i64 IJ{};
    i64 K{};
    i64 NB{};
    i64 MK{};
    i64 MX{};
    double SUM{};
    i64 IIX{};
    i64 INBA{};
    NORBIT = 0;
    NORBITX = 0;
    for (I_ = 1; I_ <= NSUB; ++I_) {
        NORBIT = NORBIT + MLORBIT(I_);
        NORBITX = NORBITX + MNORBIT(I_);
    }
    NVIR = NBALL - NORBITX;
    NOB = NORBITX + 1;
    NSS = 1;
    NSA = NSS + NBASIS * NBASIS;
    NV = NSA + NBASIS * NBASIS;
    NW = NV + NBASIS * NBASIS;
    NWK = NW + NBASIS * NBASIS;
    NW1 = NSA;
    for (I_ = 1; I_ <= NBASIS; ++I_) {
        II = (I_ - 1) * NBASIS;
        for (J = 1; J <= NBASIS; ++J) {
            W(II + J) = S(IJ00(I_, J));
        }
    }
    NORBITXX = NORBITX;
    if (METHOD(NSUB) > 10) NORBITXX = NORBITX - MLORBIT(NSUB);
    if (NVIR > 0) {
        ORTHAB(NBASIS, NORBITXX, NVIR, &W(NSS), V.ptr(), &V(1, NOB), &W(NW1));
    }
    LOWD(NBASIS, NORBITXX, &W(NSS), V.ptr(), &W(NSA), &W(NV), &W(NW), IERR);
    if (IERR == 1) {
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit("ERROR in LOWD IN INIBAS01");
        }
    }
    for (I_ = 1; I_ <= NORBITX; ++I_) {
        for (J = 1; J <= NBASIS; ++J) {
            IJ = (I_ - 1) * NBASIS + J - 1;
            V(J, I_) = W(NV + IJ);
        }
    }
    NORBIT = 1;
    NORBITX = 1;
    { const i64 hi270_ = NSUB;
      for (K = 1; K <= hi270_; ++K) {
        NB = (NORBITX - 1) * NBASIS + NV;
        MK = MLORBIT(K);
        MX = MNORBIT(K);
        if (METHOD(K) == 1) {
            CPYVEC(lv<i64>(MK * NBASIS), &W(NB), &BASIS(1, NORBIT));
        } else if (METHOD(K) > 10) {
            CPYVEC(lv<i64>(MK * NBASIS), &BASIS(1, NORBIT), &W(NB));
        } else {
            PROJEC(NBASIS, MK, MX, &W(NSS), &BASIS(1, NORBIT), &W(NB), &W(NW), &W(NWK));
        }
        NORBIT = NORBIT + MLORBIT(K);
        NORBITX = NORBITX + MNORBIT(K);
    }
    }
    for (I_ = 1; I_ <= NVIR; ++I_) {
        for (J = 1; J <= NBASIS; ++J) {
            BASIS(J, NORBIT + I_ - 1) = V(J, NORBITX + I_ - 1);
        }
    }
    for (K = 1; K <= NORBIT - 1; ++K) {
        SUM = 0.0e0;
        for (I_ = 1; I_ <= NBASIS; ++I_) {
            for (J = 1; J <= NBASIS; ++J) {
                SUM = SUM + BASIS(I_, K) * S(IJ00(I_, J)) * BASIS(J, K);
            }
        }
        SUM = std::sqrt(SUM);
        CNORM(K) = SUM;
        for (I_ = 1; I_ <= NBASIS; ++I_) {
            BASIS(I_, K) = BASIS(I_, K) / SUM;
        }
    }
    LOWD(NBASIS, NVIR, &W(NSS), &BASIS(1, NORBIT), &W(NSA), &W(NV), &W(NW), IERR);
    if (IERR == 1) ABORT0(lit("INIBAS02  "));
    for (I_ = 1; I_ <= NVIR; ++I_) {
        II = (NORBIT + I_ - 1);
        IIX = (NORBITX + I_ - 1);
        INBA = (I_ - 1) * NBASIS;
        for (J = 1; J <= NBASIS; ++J) {
            BASIS(J, II) = W(NV - 1 + INBA + J);
            V(J, IIX) = W(NV - 1 + INBA + J);
        }
    }
    return;
}

void VBONORM(i64& __restrict__ NBASIS, i64& __restrict__ MLORBIT, double* __restrict__ BASIS_p, double* __restrict__ S_p, double* __restrict__ CNORM_p) {
    FArr<double, 2> BASIS(BASIS_p, NBASIS, Dim(1, 0));
    FArr<double, 1> S(S_p, Dim(1, 0));
    FArr<double, 1> CNORM(CNORM_p, Dim(1, 0));
    i64 K{};
    double SUM{};
    i64 I_{};
    i64 J{};
    for (K = 1; K <= MLORBIT; ++K) {
        SUM = 0.0e0;
        for (I_ = 1; I_ <= NBASIS; ++I_) {
            for (J = 1; J <= NBASIS; ++J) {
                SUM = SUM + BASIS(I_, K) * S(IJ00(I_, J)) * BASIS(J, K);
            }
        }
        SUM = std::sqrt(SUM);
        CNORM(K) = SUM;
        for (I_ = 1; I_ <= NBASIS; ++I_) {
            BASIS(I_, K) = BASIS(I_, K) / SUM;
        }
    }
    return;
}

void RNCSTR(i64& __restrict__ NSTR, double* __restrict__ CSTR_p, double* __restrict__ XFACTOR_p, double* __restrict__ CNORM_p, i64& __restrict__ N, i64* __restrict__ NPHI_p) {
    FArr<double, 1> CSTR(CSTR_p, NSTR);
    FArr<double, 1> XFACTOR(XFACTOR_p, NSTR);
    FArr<double, 1> CNORM(CNORM_p, Dim(1, 0));
    FArr<i64, 2> NPHI(NPHI_p, N, Dim(1, 0));
    i64 I_{};
    double FACTOR{};
    i64 J{};
    for (I_ = 1; I_ <= NSTR; ++I_) {
        FACTOR = 1.0e0;
        for (J = 1; J <= N; ++J) {
            FACTOR = FACTOR * CNORM(NPHI(J, I_));
        }
        XFACTOR(I_) = FACTOR;
        CSTR(I_) = CSTR(I_) * FACTOR;
    }
    return;
}

void VBDIISINIT(i64& __restrict__ NDIISM, i64& __restrict__ NDIISTART, double* __restrict__ SS_p, i64& __restrict__ MSQ) {
    FArr<double, 1> VBOS(cb_VBODIIS.VBOS, 40000L);
    FArr<double, 1> VBODIIS(cb_VBODIIS.VBODIIS, 100000L);
    FArr<double, 1> ERRDIIS(cb_VBODIIS.ERRDIIS, 100000L);
    i64& NDIISMAX = cb_VBODIIS.NDIISMAX;
    i64& NDIIS = cb_VBODIIS.NDIIS;
    i64& NDIISS = cb_VBODIIS.NDIISS;
    i64& JUNK = cb_VBODIIS.JUNK;
    FArr<double, 1> SS(SS_p, Dim(1, 0));
    i64 I_{};
    if (MSQ > 40000L) {
        {
            Out iow_(6, nullptr, nullptr);
            iow_ << lit("NDIISM,NDIISTART,MSQ");
            iow_ << NDIISM;
            iow_ << NDIISTART;
            iow_ << MSQ;
        }
        ABORT0(lit("VBDIISINIT"));
    }
    for (I_ = 1; I_ <= MSQ; ++I_) {
        VBOS(I_) = SS(I_);
    }
    NDIISMAX = NDIISM;
    NDIISS = NDIISTART;
    NDIIS = 0;
    return;
}

void VBDIIS(i64& __restrict__ N, i64& __restrict__ L, i64& __restrict__ M, i64& __restrict__ NBRIL, i64* __restrict__ INDX_p, double* __restrict__ B_p, double* __restrict__ BASIS0_p, double* __restrict__ BASIS_p, double* __restrict__ ORBLOC_p, double* __restrict__ DEV_p, double* __restrict__ C_p, double& __restrict__ CMAX, double* __restrict__ CNORM_p) {
    FArr<double, 1> VBOS(cb_VBODIIS.VBOS, 40000L);
    FArr<double, 1> VBODIIS(cb_VBODIIS.VBODIIS, 100000L);
    FArr<double, 1> ERRDIIS(cb_VBODIIS.ERRDIIS, 100000L);
    i64& NDIISMAX = cb_VBODIIS.NDIISMAX;
    i64& NDIIS = cb_VBODIIS.NDIIS;
    i64& NDIISS = cb_VBODIIS.NDIISS;
    i64& JUNK = cb_VBODIIS.JUNK;
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    FArr<i64, 2> INDX(INDX_p, 2, NBRIL);
    FArr<double, 2> B(B_p, L, N);
    FArr<double, 1> BASIS0(BASIS0_p, Dim(1, 0));
    FArr<double, 2> BASIS(BASIS_p, M, L);
    FArr<double, 2> ORBLOC(ORBLOC_p, L, L);
    FArr<double, 1> DEV(DEV_p, Dim(1, 0));
    FArr<double, 1> C(C_p, NBRIL);
    FArr<double, 1> CNORM(CNORM_p, Dim(1, 0));
    double EM_s[1000];
    FArr<double, 1> EM(EM_s, 1000);
    double CX_s[100];
    FArr<double, 1> CX(CX_s, 100);
    double C0_s[100];
    FArr<double, 1> C0(C0_s, 100);
    static double ER_s[10000];
    FArr<double, 1> ER(ER_s, 10000);
    i64 NDIIX{};
    i64 I_{};
    i64 J{};
    i64 IJ{};
    i64 NORB{};
    i64 NBAS{};
    i64 IDIIS{};
    double CABS{};
    i64 II{};
    i64 JJ{};
    double FACTX{};
    double SUM{};
    i64 K{};
    i64 JI{};
    i64 IK{};
    i64 KI{};
    i64 NVEC{};
    i64 NFC{};
    i64 KIJ{};
    i64 JK{};
    double FACTOR2{};
    if (NBRIL > 10000) ABORT0(lit("VBDIIS0001"));
    NDIIS = NDIIS + 1;
    NDIIX = NDIIS;
    CX(1) = 1.0e0;
    if (NDIIS > NDIISMAX) NDIIX = NDIISMAX;
    if (NDIIX * L * N > 100000L) {
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit("OUT OF THE SCRATCH SPACE FOR DIIS");
        }
        ABORT0(lit("VBDIIS0002"));
    }
    if (NDIIS > NDIISMAX) {
        for (I_ = 2; I_ <= NDIISMAX; ++I_) {
            for (J = 1; J <= L * N; ++J) {
                IJ = (I_ - 1) * L * N + J;
                VBODIIS(IJ - L * N) = VBODIIS(IJ);
                ERRDIIS(IJ - L * N) = ERRDIIS(IJ);
            }
        }
    }
    for (I_ = 1; I_ <= N; ++I_) {
        for (J = 1; J <= L; ++J) {
            B(J, I_) = 0.0e0;
        }
    }
    for (I_ = 1; I_ <= NBRIL; ++I_) {
        NORB = INDX(1, I_);
        NBAS = INDX(2, I_);
        B(NBAS, NORB) = DEV(I_);
    }
    MATMUL2(L, L, N, ORBLOC.ptr(), B.ptr(), ER.ptr());
    IDIIS = (NDIIX - 1) * L * N;
    for (I_ = 1; I_ <= N; ++I_) {
        for (J = 1; J <= L; ++J) {
            IJ = (I_ - 1) * L + J;
            ERRDIIS(IDIIS + IJ) = ER(IJ);
        }
    }
    for (I_ = 1; I_ <= N; ++I_) {
        for (J = 1; J <= L; ++J) {
            B(J, I_) = 0.0e0;
        }
    }
    for (I_ = 1; I_ <= NBRIL; ++I_) {
        if (f_abs(C(I_)) > CMAX) CMAX = f_abs(C(I_));
        NORB = INDX(1, I_);
        NBAS = INDX(2, I_);
        B(NBAS, NORB) = C(I_);
    }
    MATMUL2(L, L, N, ORBLOC.ptr(), B.ptr(), ER.ptr());
    CMAX = 0.0e0;
    IDIIS = (NDIIX - 1) * L * N;
    for (I_ = 1; I_ <= N; ++I_) {
        for (J = 1; J <= L; ++J) {
            IJ = (I_ - 1) * L + J;
            CABS = f_abs(ER(IJ));
            if (CABS > CMAX) CMAX = CABS;
            VBODIIS(IDIIS + IJ) = ORBLOC(J, I_);
            ORBLOC(J, I_) = ORBLOC(J, I_) + ER(IJ);
        }
    }
    for (I_ = 1; I_ <= N; ++I_) {
        CNORM(I_) = 1.0e0;
    }
    if (NDIIS < NDIISS) goto L1001;
    for (I_ = 1; I_ <= NDIIX; ++I_) {
        II = (I_ - 1) * L * N;
        for (J = 1; J <= I_; ++J) {
            JJ = (J - 1) * L * N;
            FACTX = 1.0e0;
            if (I_ == J) FACTX = 1.02e0;
            SUM = 0.0e0;
            for (K = 1; K <= L * N; ++K) {
                SUM = SUM + ERRDIIS(II + K) * ERRDIIS(JJ + K);
            }
            IJ = (I_ - 1) * (NDIIX + 1) + J;
            JI = (J - 1) * (NDIIX + 1) + I_;
            EM(IJ) = FACTX * SUM;
            EM(JI) = FACTX * SUM;
        }
    }
    for (K = 1; K <= NDIIX; ++K) {
        C0(K) = 0.0e0;
        IK = NDIIX * (NDIIX + 1) + K;
        KI = (K - 1) * (NDIIX + 1) + NDIIX + 1;
        EM(IK) = -1.0e0;
        EM(KI) = -1.0e0;
    }
    EM((NDIIX + 1) * (NDIIX + 1)) = 0.0e0;
    C0(NDIIX + 1) = -1.0e0;
    for (I_ = 1; I_ <= NDIIX + 1; ++I_) {
        II = (I_ - 1) * (NDIIX + 1);
    }
    NVEC = 1;
    GAUSSE(lv<i64>(NDIIX + 1), EM.ptr(), C0.ptr(), NFC, NVEC);
    SOLVEA(lv<i64>(NDIIX + 1), EM.ptr(), C0.ptr(), CX.ptr(), NVEC);
    for (I_ = 1; I_ <= N; ++I_) {
        for (J = 1; J <= L; ++J) {
            SUM = 0.0e0;
            for (K = 1; K <= NDIIX; ++K) {
                KIJ = (K - 1) * L * N + (I_ - 1) * L + J;
                SUM = SUM + VBODIIS(KIJ) * CX(K);
            }
            ORBLOC(J, I_) = SUM;
        }
    }
    L1001:;
    MATMUL2(M, L, N, BASIS0.ptr(), ORBLOC.ptr(), BASIS.ptr());
    for (I_ = 1; I_ <= N; ++I_) {
        SUM = 0.0e0;
        JK = 0;
        for (J = 1; J <= L; ++J) {
            for (K = 1; K <= J; ++K) {
                JK = JK + 1;
                FACTOR2 = 2.0e0;
                if (J == K) FACTOR2 = 1.0e0;
                SUM = SUM + FACTOR2 * ORBLOC(J, I_) * VBOS(JK) * ORBLOC(K, I_);
            }
        }
        CNORM(I_) = 1.0e0 / std::sqrt(SUM);
        for (J = 1; J <= L; ++J) {
            ORBLOC(J, I_) = ORBLOC(J, I_) * CNORM(I_);
        }
        for (J = 1; J <= M; ++J) {
            BASIS(J, I_) = BASIS(J, I_) * CNORM(I_);
        }
    }
    return;
}

void DIAGHER(double* __restrict__ HESS_p, i64& __restrict__ NDIM, double* __restrict__ DEV_p, double& __restrict__ SEIG, double* __restrict__ W_p, i64& __restrict__ IFIX, lgc& __restrict__ DIAGHESS) {
    constexpr double EPSABS = 2.0e-1;
    FArr<double, 1> HESS(HESS_p, Dim(1, 0));
    FArr<double, 1> DEV(DEV_p, Dim(1, 0));
    FArr<double, 1> W(W_p, Dim(1, 0));
    i64 IWRK_s[5000];
    FArr<i64, 1> IWRK(IWRK_s, 5000);
    double E_s[5000];
    FArr<double, 1> E(E_s, 5000);
    i64 NDIM2{};
    i64 NVK{};
    i64 NWK{};
    double G{};
    i64 I_{};
    i64 II{};
    i64 J{};
    i64 IJ{};
    i64 IERR{};
    double SMALLESTE{};
    double SABSEIG{};
    double EABS{};
    double EICIJ{};
    i64 JJ{};
    i64 K{};
    if (NDIM <= 0) return;
    if (NDIM > 5000) ABORT0(lit("DIAGHE0001"));
    NDIM2 = NDIM * NDIM + 1;
    NVK = 1;
    NWK = NDIM2 + NVK;
    G = 0.0e0;
    for (I_ = 1; I_ <= NDIM; ++I_) {
        II = I_ * (I_ - 1) / 2;
        G = G + DEV(I_) * DEV(I_);
        for (J = 1; J <= NDIM; ++J) {
            IJ = (I_ - 1) * NDIM + J;
            W(IJ) = HESS(IJ00(I_, J));
            if (DIAGHESS && I_ != J) W(IJ) = 0.0e0;
        }
    }
    G = std::sqrt(G);
    GIVEIS(NDIM, NDIM, NDIM, HESS.ptr(), &W(NWK), IWRK.ptr(), E.ptr(), &W(NVK), IERR);
    SEIG = E(1);
    for (I_ = 1; I_ <= NDIM * (NDIM + 1) / 2; ++I_) {
        HESS(I_) = 0.0e0;
    }
    SMALLESTE = EPSABS * G;
    SABSEIG = f_abs(E(1));
    for (I_ = 1; I_ <= NDIM; ++I_) {
        EABS = f_abs(E(I_));
        if (EABS < SMALLESTE) EABS = SMALLESTE;
        if (IFIX == 0) EABS = E(I_);
        if (f_abs(E(I_)) < SABSEIG) SABSEIG = f_abs(E(I_));
        II = (I_ - 1) * NDIM;
        for (J = 1; J <= NDIM; ++J) {
            EICIJ = EABS * W(II + J);
            JJ = J * (J - 1) / 2;
            for (K = 1; K <= J; ++K) {
                HESS(JJ + K) = HESS(JJ + K) + EICIJ * W(II + K);
            }
        }
    }
    return;
}
