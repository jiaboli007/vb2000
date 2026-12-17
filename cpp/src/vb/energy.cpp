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

// Density matrices, energy and Hessian building blocks
// Translated from vb2000.f by tools/f2cpp (direct translation, Fortran names and
// semantics preserved).  Routines: DMTRAN, M4TRAN, DENFACA, TENERGY, ONETENE, HF2EENE, HMTRACE, TRACE2E, HESSTE, MIXGIJ, MIXHFK, MIXVIR, HESSGAB, HESSVIR
#include "vb2000_decl.hpp"

#include <algorithm>
#include <cstring>
#include <vector>

void DMTRAN(i64& __restrict__ NSUB, i64* __restrict__ MLORBIT_p, i64* __restrict__ MNORBIT_p, i64* __restrict__ MELE_p, i64* __restrict__ METHOD_p, double* __restrict__ DM1NON_p, double* __restrict__ DM2NON_p, double* __restrict__ DM1LOW_p, double* __restrict__ DM2LOW_p, double* __restrict__ BASNOC_p, i64& __restrict__ MSIZE, i64* __restrict__ NOND1D_p, i64* __restrict__ LOWD1D_p, i64* __restrict__ NONADD_p, i64* __restrict__ NOND2D_p, i64* __restrict__ LOWD2D_p) {
    constexpr i64 MAXDIM = 200;
    FArr<i64, 1> MLORBIT(MLORBIT_p, Dim(1, 0));
    FArr<i64, 1> MNORBIT(MNORBIT_p, Dim(1, 0));
    FArr<i64, 1> MELE(MELE_p, Dim(1, 0));
    FArr<i64, 1> METHOD(METHOD_p, Dim(1, 0));
    FArr<double, 1> DM1NON(DM1NON_p, Dim(1, 0));
    FArr<double, 1> DM2NON(DM2NON_p, Dim(1, 0));
    FArr<double, 1> DM1LOW(DM1LOW_p, Dim(1, 0));
    FArr<double, 1> DM2LOW(DM2LOW_p, Dim(1, 0));
    FArr<double, 1> BASNOC(BASNOC_p, Dim(1, 0));
    FArr<i64, 1> NOND1D(NOND1D_p, Dim(1, 0));
    FArr<i64, 1> LOWD1D(LOWD1D_p, Dim(1, 0));
    FArr<i64, 1> NONADD(NONADD_p, Dim(1, 0));
    FArr<i64, 1> NOND2D(NOND2D_p, Dim(1, 0));
    FArr<i64, 1> LOWD2D(LOWD2D_p, Dim(1, 0));
    static double TEMPX_s[40000];
    FArr<double, 1> TEMPX(TEMPX_s, MAXDIM * MAXDIM);
    i64 KK{};
    i64 LDIM{};
    i64 NDIM{};
    i64 NSQ{};
    i64 NSQ2{};
    i64 IJ{};
    i64 I_{};
    i64 I2{};
    i64 IJKL{};
    i64 MPP{};
    i64 II{};
    i64 J{};
    i64 IJ2{};
    i64 IIJJ{};
    double FACTOR{};
    std::vector<double> transform_work;
    { const i64 hi25_ = NSUB;
      for (KK = 1; KK <= hi25_; ++KK) {
        LDIM = MLORBIT(KK);
        NDIM = MNORBIT(KK);
        if (f_pow(NDIM, 3) + NDIM * NDIM > MSIZE) ABORT0(lit("DMTRAN01  "));
        NSQ = NDIM * (NDIM + 1) / 2;
        NSQ2 = NSQ * (NSQ + 1) / 2;
        if (METHOD(KK) > 1 && NDIM == MELE(KK) / 2) {
            for (IJ = 1; IJ <= NSQ; ++IJ) {
                DM1LOW(LOWD1D(KK) - 1 + IJ) = 0.0e0;
            }
            for (I_ = 1; I_ <= NDIM; ++I_) {
                I2 = I_ * (I_ + 1) / 2;
                DM1LOW(LOWD1D(KK) - 1 + I2) = 2.0e0;
            }
        } else {
            const i64 work_size = LDIM * NDIM;
            if (work_size > MSIZE) ABORT0(lit("DMTRAN01  "));
            transform_work.resize(static_cast<size_t>(work_size));
            MATRAN1(LDIM, NDIM, &BASNOC(NONADD(KK)), transform_work.data(), &DM1NON(NOND1D(KK)), &DM1LOW(LOWD1D(KK)));
        }
        if (METHOD(KK) > 1) {
            for (IJKL = 1; IJKL <= NSQ2; ++IJKL) {
                DM2LOW(LOWD2D(KK) - 1 + IJKL) = 0.0e0;
            }
            MPP = f_pow(LDIM, 3);
            if (LDIM > MAXDIM) ABORT0(lit("DMTRAN0001"));
            if (NDIM == MELE(KK) / 2) {
                for (I_ = 1; I_ <= NDIM; ++I_) {
                    II = I_ * (I_ - 1) / 2;
                    I2 = I_ * (I_ + 1) / 2;
                    for (J = 1; J <= I_; ++J) {
                        IJ = II + J;
                        IJ2 = IJ * (IJ + 1) / 2;
                        IIJJ = I2 * (I2 - 1) / 2 + J * (J + 1) / 2;
                        FACTOR = -2.0e0;
                        if (I_ == J) FACTOR = 1.0e0;
                        DM2LOW(LOWD2D(KK) - 1 + IJ2) = FACTOR;
                        if (I_ != J) DM2LOW(LOWD2D(KK) - 1 + IIJJ) = 4.0e0;
                    }
                }
            } else {
                if (MPP < 1) ABORT0(lit("DMTRAN01  "));
                const i64 work_size = std::max(LDIM * (LDIM * (LDIM + 1) / 2), MPP - 1 + LDIM * LDIM);
                if (work_size > MSIZE) ABORT0(lit("DMTRAN01  "));
                transform_work.resize(static_cast<size_t>(work_size));
                M4TRAN(LDIM, NDIM, &BASNOC(NONADD(KK)), transform_work.data(), transform_work.data() + MPP - 1, &DM2NON(NOND2D(KK)), &DM2LOW(LOWD2D(KK)), TEMPX.ptr());
            }
        }
    }
    }
    return;
}

void M4TRAN(i64& __restrict__ LDIM, i64& __restrict__ NDIM, double* __restrict__ BASIS_p, double* __restrict__ W_p, double* __restrict__ P_p, double* __restrict__ DENOLD_p, double* __restrict__ DENNEW_p, double* __restrict__ BASISX_p) {
    constexpr i64 MAXDIM = 200;
    constexpr i64 MAXDIM2 = MAXDIM * (MAXDIM + 1) / 2;
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    FArr<double, 2> BASIS(BASIS_p, NDIM, LDIM);
    FArr<double, 1> W(W_p, Dim(1, 0));
    FArr<double, 2> P(P_p, LDIM, LDIM);
    FArr<double, 1> DENOLD(DENOLD_p, Dim(1, 0));
    FArr<double, 1> DENNEW(DENNEW_p, Dim(1, 0));
    FArr<double, 2> BASISX(BASISX_p, LDIM, LDIM);
    static double PSQ_s[20100];
    FArr<double, 1> PSQ(PSQ_s, MAXDIM2);
    double V_s[1000];
    FArr<double, 1> V(V_s, 1000);
    double DC1_s[1000];
    FArr<double, 1> DC1(DC1_s, 1000);
    i64 I_{};
    i64 J{};
    i64 M{};
    i64 MSQ{};
    i64 L{};
    i64 K{};
    i64 IJ{};
    i64 IAIJ{};
    i64 K1{};
    i64 IAK1{};
    i64 LL{};
    double XX{};
    i64 KK{};
    i64 KX{};
    i64 K1JJ{};
    i64 K2{};
    i64 IAK2{};
    i64 MMM{};
    i64 II{};
    i64 IJKL{};
    if (NDIM > MAXDIM || LDIM > MAXDIM) {
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit("NDIM OR LDIM OF VB GROUP > ");
            iow_ << MAXDIM;
        }
        ABORT0(lit("M4TRAN01  "));
    }
    for (I_ = 1; I_ <= LDIM; ++I_) {
        for (J = 1; J <= NDIM; ++J) {
            BASISX(J, I_) = BASIS(J, I_);
        }
        for (J = NDIM + 1; J <= LDIM; ++J) {
            BASISX(J, I_) = 0.0e0;
        }
    }
    DENFACA(LDIM, DENOLD.ptr(), lv<i64>(1));
    M = LDIM;
    MSQ = M * (M + 1) / 2;
    { const i64 hi26_ = M;
      for (L = 1; L <= hi26_; ++L) {
        for (K = 1; K <= M; ++K) {
            V(K) = BASISX(L, K);
        }
        { const i64 hi27_ = MSQ;
          for (IJ = 1; IJ <= hi27_; ++IJ) {
            IAIJ = IJ * (IJ - 1) / 2;
            for (K1 = 1; K1 <= IJ; ++K1) {
                PSQ(K1) = DENOLD(IAIJ + K1);
            }
            for (K1 = IJ + 1; K1 <= MSQ; ++K1) {
                IAK1 = K1 * (K1 - 1) / 2;
                PSQ(K1) = DENOLD(IAK1 + IJ);
            }
            MALTSQ(M, MSQ, PSQ.ptr(), DC1.ptr(), V.ptr());
            LL = L;
            for (K = LL; K <= M; ++K) {
                XX = 0.0e0;
                KK = K;
                for (KX = 1; KX <= M; ++KX) {
                    XX = XX + DC1(KX) * BASISX(KK, KX);
                }
                W((K - 1) * MSQ + IJ) = XX;
            }
        }
        }
        { const i64 hi28_ = M;
          for (K = LL; K <= hi28_; ++K) {
            KK = (K - 1) * MSQ;
            for (K1 = 1; K1 <= M; ++K1) {
                K1JJ = K1 * (K1 - 1) / 2 + KK;
                for (K2 = 1; K2 <= K1; ++K2) {
                    P(K2, K1) = W(K1JJ + K2);
                }
                K1JJ = K1 + KK;
                for (K2 = K1 + 1; K2 <= M; ++K2) {
                    IAK2 = K2 * (K2 - 1) / 2;
                    P(K2, K1) = W(IAK2 + K1JJ);
                }
            }
            { const i64 hi29_ = M;
              for (J = 1; J <= hi29_; ++J) {
                for (MMM = 1; MMM <= M; ++MMM) {
                    V(MMM) = BASISX(J, MMM);
                }
                MALTID(M, P.ptr(), DC1.ptr(), V.ptr());
                II = J;
                if (K > J) II = K;
                if (J < L) II = K + 1;
                for (I_ = II; I_ <= M; ++I_) {
                    XX = 0.0e0;
                    for (KX = 1; KX <= M; ++KX) {
                        XX = XX + DC1(KX) * BASISX(I_, KX);
                    }
                    IJKL = IJKL01(I_, J, K, L);
                    DENNEW(IJKL) = XX;
                }
            }
            }
        }
        }
    }
    }
    DENFACA(LDIM, DENNEW.ptr(), lv<i64>(0));
    DENFACA(LDIM, DENOLD.ptr(), lv<i64>(0));
    return;
}

void DENFACA(i64& __restrict__ NDIM, double* __restrict__ D2_p, i64& __restrict__ IDFACT) {
    FArr<double, 1> D2(D2_p, Dim(1, 0));
    i64 I_{};
    i64 J{};
    i64 IJ{};
    i64 K{};
    i64 LL{};
    i64 L{};
    i64 KL{};
    i64 IJKL{};
    double FACTOR{};
    for (I_ = 1; I_ <= NDIM; ++I_) {
        for (J = 1; J <= I_; ++J) {
            IJ = I_ * (I_ - 1) / 2 + J;
            for (K = 1; K <= I_; ++K) {
                LL = K;
                if (K == I_) LL = J;
                for (L = 1; L <= LL; ++L) {
                    KL = K * (K - 1) / 2 + L;
                    IJKL = IJ00(IJ, KL);
                    FACTOR = 1.0e0;
                    if (I_ != J) FACTOR = FACTOR * 2.0e0;
                    if (K != L) FACTOR = FACTOR * 2.0e0;
                    if (IJ != KL) FACTOR = FACTOR * 2.0e0;
                    if (IDFACT == 1) {
                        D2(IJKL) = D2(IJKL) / FACTOR;
                    } else {
                        D2(IJKL) = D2(IJKL) * FACTOR;
                    }
                }
            }
        }
    }
    return;
}

void TENERGY(i64& __restrict__ NBASIS, i64& __restrict__ NSUB, i64* __restrict__ MLORBIT_p, i64* __restrict__ METHOD_p, double* __restrict__ ORBLAO_p, double* __restrict__ RWRK_p, double* __restrict__ FKN_p, i64& __restrict__ NWSIZE, double* __restrict__ D2_p, double& __restrict__ ER, double& __restrict__ ENERGY) {
    i64& NAOBAS = cb_ROTADD.NAOBAS;
    i64& LAOBAS = cb_ROTADD.LAOBAS;
    i64& NOCBAS = cb_ROTADD.NOCBAS;
    i64& LOCBAS = cb_ROTADD.LOCBAS;
    i64& ND1STA = cb_ROTADD.ND1STA;
    i64& ND2STA = cb_ROTADD.ND2STA;
    i64& LD1STA = cb_ROTADD.LD1STA;
    i64& LD2STA = cb_ROTADD.LD2STA;
    i64& LGDMP = cb_ROTADD.LGDMP;
    FArr<i64, 1> N1DADD(cb_ROTADD.N1DADD, 100);
    FArr<i64, 1> N2DADD(cb_ROTADD.N2DADD, 100);
    FArr<i64, 1> NB1ADD(cb_ROTADD.NB1ADD, 100);
    FArr<i64, 1> NB2ADD(cb_ROTADD.NB2ADD, 100);
    i64& MEMWRK = cb_VB2MEM.MEMWRK;
    i64& MSCRATCH = cb_VB2MEM.MSCRATCH;
    i64& MHIGH = cb_VB2MEM.MHIGH;
    FArr<i64, 1> MLORBIT(MLORBIT_p, Dim(1, 0));
    FArr<i64, 1> METHOD(METHOD_p, Dim(1, 0));
    FArr<double, 1> ORBLAO(ORBLAO_p, Dim(1, 0));
    FArr<double, 1> RWRK(RWRK_p, Dim(1, 0));
    FArr<double, 1> FKN(FKN_p, Dim(1, 0));
    FArr<double, 1> D2(D2_p, Dim(1, 0));
    i64 MEMUSED{};
    i64 NBA2{};
    i64 NWNEED{};
    i64 IOTEMPA{};
    i64 IOTEMPB{};
    i64 LBUFF{};
    double ENEONE{};
    i64 IHF{};
    double HF2E{};
    i64 NOBADD1{};
    i64 IVBO2E{};
    i64 K{};
    i64 NORB{};
    i64 NORB2{};
    i64 NGSQ{};
    double TR{};
    MEMUSED = MSCRATCH - NWSIZE;
    NBA2 = NBASIS * (NBASIS + 1) / 2;
    NWNEED = NBA2 * NBASIS;
    MHIGH = f_max(MHIGH, MEMUSED + NWNEED);
    if (NWNEED >= NWSIZE) ABORT0(lit("TENERGY001"));
    ENERGY = ER;
    GETIOUNIT(lit("IOTEMPA "), IOTEMPA);
    GETIOUNIT(lit("IOTEMPB "), IOTEMPB);
    LBUFF = 4095;
    ONETENE(NBASIS, NSUB, MLORBIT.ptr(), RWRK.ptr(), NWSIZE, ENEONE);
    ENERGY = ENERGY + ENEONE;
    IHF = 0;
    HF2EENE(NBASIS, NSUB, MLORBIT.ptr(), METHOD.ptr(), RWRK.ptr(), FKN.ptr(), NWSIZE, HF2E, IHF);
    ENERGY = ENERGY + HF2E;
    NOBADD1 = 1;
    GETIOUNIT(lit("IVBO2E  "), IVBO2E);
    { const i64 hi30_ = NSUB;
      for (K = 1; K <= hi30_; ++K) {
        if (METHOD(K) != 1) {
            NORB = MLORBIT(K);
            NORB2 = NORB * (NORB + 1) / 2;
            NGSQ = NORB2 * (NORB2 + 1) / 2;
            MHIGH = f_max(MHIGH, MEMUSED + NGSQ);
            TRANP2E(NBASIS, NORB, lv<i64>(0), &ORBLAO(NOBADD1), NWSIZE, LBUFF, IOTEMPA, IOTEMPB);
            std::vector<double> integrals(static_cast<size_t>(NGSQ));
            GREAD(integrals.data(), NGSQ, LBUFF, IVBO2E);
            TRACE2E(NORB, &D2(N2DADD(K)), integrals.data(), TR);
            ENERGY = ENERGY + TR;
        }
        NOBADD1 = NOBADD1 + MLORBIT(K) * NBASIS;
    }
    }
    return;
}

void ONETENE(i64& __restrict__ NBASIS, i64& __restrict__ NSUB, i64* __restrict__ MLORBIT_p, double* __restrict__ RWRK_p, i64& __restrict__ NSIZE, double& __restrict__ ENEONE) {
    i64& NAOBAS = cb_ROTADD.NAOBAS;
    i64& LAOBAS = cb_ROTADD.LAOBAS;
    i64& NOCBAS = cb_ROTADD.NOCBAS;
    i64& LOCBAS = cb_ROTADD.LOCBAS;
    i64& ND1STA = cb_ROTADD.ND1STA;
    i64& ND2STA = cb_ROTADD.ND2STA;
    i64& LD1STA = cb_ROTADD.LD1STA;
    i64& LD2STA = cb_ROTADD.LD2STA;
    i64& LGDMP = cb_ROTADD.LGDMP;
    FArr<i64, 1> N1DADD(cb_ROTADD.N1DADD, 100);
    FArr<i64, 1> N2DADD(cb_ROTADD.N2DADD, 100);
    FArr<i64, 1> NB1ADD(cb_ROTADD.NB1ADD, 100);
    FArr<i64, 1> NB2ADD(cb_ROTADD.NB2ADD, 100);
    FArr<i64, 1> MLORBIT(MLORBIT_p, Dim(1, 0));
    i64 NBA2{};
    i64 NDEN{};
    i64 NHAM{};
    i64 NWK{};
    i64 NLAST{};
    i64 I_{};
    i64 NOBADD1{};
    i64 IFLAG{};
    i64 K{};
    NBA2 = NBASIS * (NBASIS + 1) / 2;
    NDEN = 1;
    NHAM = NDEN + NBA2;
    NWK = NHAM + NBA2;
    NLAST = NWK + NBASIS * NBASIS;
    if (NLAST >= NSIZE) ABORT0(lit("ONETENE001"));
    i64 orbital_words = 0;
    i64 transform_words = NBASIS * NBASIS;
    for (K = 1; K <= NSUB; ++K) {
        orbital_words += MLORBIT(K) * NBASIS;
        transform_words = std::max(transform_words, MLORBIT(K) * NBASIS);
    }
    const i64 work_words = NWK - 1 + transform_words;
    if (work_words > NSIZE) ABORT0(lit("ONETENE001"));
    std::vector<double> work_storage(static_cast<size_t>(work_words));
    FArr<double, 1> RWRK(RWRK_p, Dim(1, 0));
    FArr<double, 1> W(work_storage.data(), Dim(1, 0));
    for (I_ = 1; I_ <= NBA2; ++I_) {
        W(NDEN - 1 + I_) = 0.0e0;
    }
    NOBADD1 = NAOBAS;
    IFLAG = 1;
    { const i64 hi31_ = NSUB;
      for (K = 1; K <= hi31_; ++K) {
        MATRAN2(MLORBIT(K), NBASIS, &RWRK(NOBADD1), &W(NWK), &RWRK(ND1STA - 1 + N1DADD(K)), &W(NDEN), IFLAG);
        NOBADD1 = NOBADD1 + MLORBIT(K) * NBASIS;
    }
    }
    READ1E(&W(NWK), &W(NHAM));
    HMTRACE(NBASIS, &W(NHAM), &W(NDEN), ENEONE);
    return;
}

void HF2EENE(i64& __restrict__ NBASIS, i64& __restrict__ NSUB, i64* __restrict__ MLORBIT_p, i64* __restrict__ METHOD_p, double* __restrict__ RWRK_p, double* __restrict__ FKN_p, i64& __restrict__ NSIZE, double& __restrict__ ENERGY, i64& __restrict__ IHF) {
    i64& NAOBAS = cb_ROTADD.NAOBAS;
    i64& LAOBAS = cb_ROTADD.LAOBAS;
    i64& NOCBAS = cb_ROTADD.NOCBAS;
    i64& LOCBAS = cb_ROTADD.LOCBAS;
    i64& ND1STA = cb_ROTADD.ND1STA;
    i64& ND2STA = cb_ROTADD.ND2STA;
    i64& LD1STA = cb_ROTADD.LD1STA;
    i64& LD2STA = cb_ROTADD.LD2STA;
    i64& LGDMP = cb_ROTADD.LGDMP;
    FArr<i64, 1> N1DADD(cb_ROTADD.N1DADD, 100);
    FArr<i64, 1> N2DADD(cb_ROTADD.N2DADD, 100);
    FArr<i64, 1> NB1ADD(cb_ROTADD.NB1ADD, 100);
    FArr<i64, 1> NB2ADD(cb_ROTADD.NB2ADD, 100);
    FArr<i64, 1> MLORBIT(MLORBIT_p, Dim(1, 0));
    FArr<i64, 1> METHOD(METHOD_p, Dim(1, 0));
    FArr<double, 1> FKN(FKN_p, Dim(1, 0));
    i64 NBA2{};
    i64 NFK{};
    i64 NFKT{};
    i64 NDEN{};
    i64 NDENT{};
    i64 NWK{};
    i64 NWK2{};
    i64 I_{};
    i64 IFLAG{};
    i64 NOBADD1{};
    i64 K{};
    i64 NDENK{};
    i64 NHFORB{};
    i64 NDENADD{};
    i64 NADD{};
    i64 NDENJL{};
    i64 J{};
    i64 L{};
    i64 NHFMAT{};
    double TR{};
    i64 NFKK{};
    NBA2 = NBASIS * (NBASIS + 1) / 2;
    NFK = 1;
    NFKT = NFK + NBA2 * NSUB;
    NDEN = 1;
    NDENT = NDEN + NBA2 * NSUB;
    NWK = NDENT + NBA2;
    NWK2 = NWK + NBASIS * NBASIS;
    if (NWK2 >= NSIZE) ABORT0(lit("HF2EENE001"));
    i64 orbital_words = 0;
    i64 transform_words = NBASIS * NBASIS;
    i64 hf_orbitals = 0;
    for (K = 1; K <= NSUB; ++K) {
        orbital_words += MLORBIT(K) * NBASIS;
        transform_words = std::max(transform_words, MLORBIT(K) * NBASIS);
        if (IHF == 1 && METHOD(K) == 1) hf_orbitals += MLORBIT(K);
    }
    // Individual HF-orbital densities reuse the transformation tail.
    const i64 work_words = NWK - 1 + std::max(transform_words, hf_orbitals * NBA2);
    if (work_words > NSIZE) ABORT0(lit("HF2EENE001"));
    std::vector<double> work_storage(static_cast<size_t>(work_words));
    FArr<double, 1> RWRK(RWRK_p, Dim(1, 0));
    FArr<double, 1> W(work_storage.data(), Dim(1, 0));
    for (I_ = 1; I_ <= NBA2 * (NSUB + 1); ++I_) {
        W(NDEN - 1 + I_) = 0.0e0;
    }
    ENERGY = 0.0e0;
    IFLAG = 0;
    NOBADD1 = NAOBAS;
    { const i64 hi32_ = NSUB;
      for (K = 1; K <= hi32_; ++K) {
        NDENK = NDEN + (K - 1) * NBA2;
        MATRAN2(MLORBIT(K), NBASIS, &RWRK(NOBADD1), &W(NWK), &RWRK(ND1STA - 1 + N1DADD(K)), &W(NDENK), IFLAG);
        NOBADD1 = NOBADD1 + MLORBIT(K) * NBASIS;
    }
    }
    NHFORB = 0;
    if (IHF == 1) {
        NOBADD1 = NAOBAS;
        NDENADD = NDENT;
        for (K = 1; K <= NSUB; ++K) {
            if (METHOD(K) == 1) {
                for (I_ = 1; I_ <= MLORBIT(K); ++I_) {
                    NHFORB = NHFORB + 1;
                    NADD = NOBADD1 + (I_ - 1) * NBASIS - 1;
                    NDENADD = NDENADD + NBASIS * (NBASIS + 1) / 2;
                    NDENJL = NDENADD - 1;
                    for (J = 1; J <= NBASIS; ++J) {
                        for (L = 1; L <= J; ++L) {
                            NDENJL = NDENJL + 1;
                            W(NDENJL) = 2.0e0 * RWRK(NADD + J) * RWRK(NADD + L);
                        }
                    }
                }
            }
            NOBADD1 = NOBADD1 + MLORBIT(K) * NBASIS;
        }
    }
    for (K = 1; K <= NSUB; ++K) {
        NDENK = NDEN + (K - 1) * NBA2;
        for (J = 1; J <= NBA2; ++J) {
            W(NDENT - 1 + J) = W(NDENT - 1 + J) + W(NDENK - 1 + J);
        }
    }
    NHFMAT = NSUB + 1 + NHFORB;
    FKENGI(&FKN(NFK), &W(NDEN), NBASIS, NHFMAT);
    HMTRACE(NBASIS, &FKN(NFKT), &W(NDENT), TR);
    ENERGY = ENERGY + TR * 0.5e0;
    { const i64 hi33_ = NSUB;
      for (K = 1; K <= hi33_; ++K) {
        if (METHOD(K) != 1) {
            NDENK = NDEN + (K - 1) * NBA2;
            NFKK = NFK + (K - 1) * NBA2;
            HMTRACE(NBASIS, &FKN(NFKK), &W(NDENK), TR);
            ENERGY = ENERGY - TR * 0.5e0;
        }
    }
    }
    return;
}

void HMTRACE(i64& __restrict__ NBASIS, double* __restrict__ A_p, double* __restrict__ B_p, double& __restrict__ TR) {
    FArr<double, 1> A(A_p, Dim(1, 0));
    FArr<double, 1> B(B_p, Dim(1, 0));
    i64 NBA2{};
    i64 I_{};
    i64 II{};
    NBA2 = NBASIS * (NBASIS + 1) / 2;
    TR = 0.0e0;
    for (I_ = 1; I_ <= NBA2; ++I_) {
        TR = TR + A(I_) * B(I_) * 2.0e0;
    }
    for (I_ = 1; I_ <= NBASIS; ++I_) {
        II = I_ * (I_ + 1) / 2;
        TR = TR - A(II) * B(II);
    }
    return;
}

void TRACE2E(i64& __restrict__ NORB, double* __restrict__ D2_p, double* __restrict__ G_p, double& __restrict__ TR) {
    FArr<double, 1> D2(D2_p, Dim(1, 0));
    FArr<double, 1> G(G_p, Dim(1, 0));
    i64 I_{};
    i64 J{};
    i64 IJ{};
    i64 K{};
    i64 LL{};
    i64 L{};
    i64 KL{};
    i64 IJKL{};
    TR = 0.0e0;
    for (I_ = 1; I_ <= NORB; ++I_) {
        for (J = 1; J <= I_; ++J) {
            IJ = I_ * (I_ - 1) / 2 + J;
            for (K = 1; K <= I_; ++K) {
                LL = K;
                if (K == I_) LL = J;
                for (L = 1; L <= LL; ++L) {
                    KL = K * (K - 1) / 2 + L;
                    IJKL = IJ00(IJ, KL);
                    TR = TR + D2(IJKL) * G(IJKL);
                }
            }
        }
    }
    return;
}

void HESSTE(i64& __restrict__ NBASIS, i64& __restrict__ NOCB, double* __restrict__ DERV_p, double* __restrict__ HESS_p, i64& __restrict__ NDH2, double* __restrict__ RWRK_p, i64& __restrict__ NHFORB, double* __restrict__ FKN_p, double* __restrict__ ORBLAO_p, i64& __restrict__ NDH, i64* __restrict__ NOBACC_p, i64* __restrict__ NHESADD_p, double* __restrict__ D1_p, double* __restrict__ D2_p, i64& __restrict__ NWSIZE, i64* __restrict__ LD1ADD_p, i64* __restrict__ LD2ADD_p, double& __restrict__ ER, double& __restrict__ ENERGY, i64& __restrict__ MITER) {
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
    FArr<i64, 1> IA(cb_IAA.IA, 100000L);
    FArr<i64, 1> IB(cb_IBB.IB, 100000L);
    i64& MWINZ = cb_IBB.MWIN;
    i64& MBORZ = cb_IBB.MORBI;
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    i64& MEMWRK = cb_VB2MEM.MEMWRK;
    i64& MSCRATCH = cb_VB2MEM.MSCRATCH;
    i64& MHIGH = cb_VB2MEM.MHIGH;
    FArr<double, 1> DERV(DERV_p, Dim(1, 0));
    FArr<double, 1> HESS(HESS_p, Dim(1, 0));
    FArr<double, 1> RWRK(RWRK_p, Dim(1, 0));
    FArr<double, 1> FKN(FKN_p, Dim(1, 0));
    FArr<double, 1> ORBLAO(ORBLAO_p, Dim(1, 0));
    FArr<i64, 1> NOBACC(NOBACC_p, Dim(1, 0));
    FArr<i64, 1> NHESADD(NHESADD_p, Dim(1, 0));
    FArr<double, 1> D1(D1_p, Dim(1, 0));
    FArr<double, 1> D2(D2_p, Dim(1, 0));
    FArr<i64, 1> LD1ADD(LD1ADD_p, Dim(1, 0));
    FArr<i64, 1> LD2ADD(LD2ADD_p, Dim(1, 0));
    i64 NHFOADD_s[99];
    FArr<i64, 1> NHFOADD(NHFOADD_s, 99);
    lgc BLKHESS{};
    i64 MEMUSED{};
    i64 IOENGI{};
    i64 IOK{};
    i64 I_{};
    i64 NV{};
    i64 NSQ{};
    i64 MSQ{};
    i64 NGSQ{};
    i64 MGSQ{};
    i64 NMSQ{};
    i64 MMS{};
    i64 MMH{};
    i64 MMG{};
    i64 MBG{};
    i64 MB1{};
    i64 MB2{};
    i64 MB3{};
    i64 MB4{};
    i64 ITRAN{};
    i64 NBA2{};
    i64 MSCR1{};
    i64 MSCR2{};
    i64 MSCR3{};
    i64 NEED1{};
    i64 NEED2{};
    i64 MORENEED{};
    double E1HF2E{};
    double ENEONE{};
    double TIME1{};
    i64 IHF{};
    double HF2E{};
    double TIME2{};
    i64 NFK{};
    i64 NBAS2{};
    i64 J{};
    i64 IVBO2E{};
    i64 LBUFF{};
    double TIME{};
    i64 MSQ2{};
    i64 IOTEMPA{};
    i64 IOTEMPB{};
    i64 NWRK1{};
    i64 NFNT{};
    i64 M1{};
    i64 IJKL1{};
    i64 IJ{};
    i64 IG{};
    i64 JG{};
    i64 IJG{};
    i64 K{};
    i64 LL{};
    i64 L{};
    i64 KG{};
    i64 LG{};
    i64 KL{};
    i64 KLG{};
    i64 IJKLG{};
    i64 IJKL{};
    i64 NHGRP{};
    i64 NHDIM{};
    i64 MI{};
    i64 MJ{};
    i64 NDIMGRP{};
    i64 NHESTART{};
    i64 NFKI{};
    i64 NFKJ{};
    i64 L1{};
    i64 IOPTION{};
    i64 MTFKI1{};
    i64 MOFKI1{};
    BLKHESS = 1;
    MEMUSED = MSCRATCH - NWSIZE;
    GETIOUNIT(lit("IOENGI  "), IOENGI);
    LOCTOR(IOENGI, lit("$FULLHESS").p, lv<i64>(9), IOK, lv<i64>(0));
    if (IOK == 1) BLKHESS = 0;
    if (NDH == 0) return;
    for (I_ = 1; I_ <= NDH; ++I_) {
        DERV(I_) = 0.0e0;
    }
    for (I_ = 1; I_ <= NDH2; ++I_) {
        HESS(I_) = 0.0e0;
    }
    SETIND(NBASIS, NOCB);
    NV = IB(NBASIS + 1);
    NSQ = NOCB * (NOCB + 1) / 2;
    MSQ = NBASIS * (NBASIS + 1) / 2;
    NGSQ = NV * (NV + 1) / 2 + (MSQ - NV) * NSQ;
    MGSQ = IA(MSQ + 1);
    NMSQ = NBASIS * MSQ;
    MMS = 1;
    MMH = MMS + MSQ;
    MMG = MMH + MSQ;
    MBG = 1;
    MB1 = MBG + MGSQ;
    MB2 = MB1 + NBASIS * NBASIS;
    MB3 = MB2 + NMSQ;
    MB4 = MB3 + MSQ;
    ITRAN = 2;
    if (NBASIS > 360) goto L998;
    NBA2 = NBASIS * (NBASIS + 1) / 2;
    MSCR1 = f_pow(NBASIS, 3);
    MSCR2 = f_pow(NBASIS, 2) + IA(NBA2 + 1);
    MSCR3 = NGSQ + f_pow(NBASIS, 2);
    if (NWSIZE < MSCR1 || NWSIZE < MSCR3) {
        NEED1 = f_max(MSCR1, MSCR3) - NWSIZE;
        NEED2 = MSCR2 - NWSIZE;
        if (MB4 - NWSIZE > NEED2) NEED2 = MB4 - NWSIZE;
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit("You need at least ");
            iow_ << MSCRATCH + NEED1;
            iow_ << lit(" double words ");
        }
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit("Please use the $MEMORY keyword to specify at");
        }
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit(" least that amount of scratch memory.");
        }
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit("For more efficient 2E transformation you need");
        }
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit("at least ");
            iow_ << MSCRATCH + NEED2;
            iow_ << lit(" double words ");
        }
        ABORT0(lit("HESSTE0000"));
    }
    if (NWSIZE > MSCR2 && NWSIZE > MB4) {
        ITRAN = 1;
        MHIGH = f_max(MHIGH, MEMUSED + MB4);
    }
    L998:;
    if (ITRAN == 2) {
        MHIGH = MSCRATCH;
        MORENEED = MSCR2 - NWSIZE;
        if (MB4 - NWSIZE > MORENEED) MORENEED = MB4 - NWSIZE;
        if (MITER == 1) {
            {
                Out iow_(IOUTVB, nullptr, nullptr);
                iow_ << lit("DISK MODE FOR 2E TRANSFORMATION");
            }
            {
                Out iow_(IOUTVB, nullptr, nullptr);
                iow_ << lit("You need at least ");
                iow_ << MSCRATCH + MORENEED;
                iow_ << lit(" double words");
            }
            {
                Out iow_(IOUTVB, nullptr, nullptr);
                iow_ << lit("for more efficient 2E transformation. ");
            }
            if (KEY(15) == 1 && MNORBIT(NSUB) >= 30) {
                {
                    Out iow_(IOUTVB, lit("(\" SPHER group dimension\",I3,\" > 29 has bug.\")"), nullptr);
                    iow_ << MNORBIT(NSUB);
                }
                {
                    Out iow_(IOUTVB, lit("(\" Use memory as specified above for in-core transformation.\"  ,\" Aborting this run.\")"), nullptr);
                }
                ABRTVB();
            } else {
                {
                    Out iow_(IOUTVB, nullptr, nullptr);
                    iow_ << lit("Please use $MEMORY keyword to specify at least that");
                }
                {
                    Out iow_(IOUTVB, nullptr, nullptr);
                    iow_ << lit("amount of scratch space.");
                }
            }
        }
    }
    E1HF2E = ER;
    ONETENE(NBASIS, NSUB, MLORBIT.ptr(), RWRK.ptr(), NWSIZE, ENEONE);
    E1HF2E = E1HF2E + ENEONE;
    TIME1 = XCLOCK();
    IHF = 1;
    HF2EENE(NBASIS, NSUB, MLORBIT.ptr(), METHOD.ptr(), RWRK.ptr(), FKN.ptr(), NWSIZE, HF2E, IHF);
    E1HF2E = E1HF2E + HF2E;
    ENERGY = E1HF2E;
    TIME2 = XCLOCK();
    NFK = 1;
    NBAS2 = NBASIS * NBASIS;
    {
        const i64 work_size = 2 * NBAS2 - 1;
        if (work_size > NWSIZE) ABORT0(lit("HESSTE0000"));
        std::vector<double> fock_work(static_cast<size_t>(work_size));
        FArr<double, 1> transform(fock_work.data(), work_size);
        { const i64 hi34_ = NSUB + 1 + NHFORB;
          for (I_ = 1; I_ <= hi34_; ++I_) {
            MATRAN(NBASIS, NBASIS, ORBLAO.ptr(), &transform(NBAS2), &FKN(NFK), transform.ptr());
            for (J = 1; J <= MSQ; ++J) {
                FKN(NFK - 1 + J) = transform(J);
            }
            NFK = NFK + MSQ;
        }
        }
    }
    GETIOUNIT(lit("IVBO2E  "), IVBO2E);
    LBUFF = 4095;
    f_rewind(IVBO2E);
    {
        UOut iow_(IVBO2E, -1, nullptr);
    }
    {
        UOut iow_(IVBO2E, -1, nullptr);
    }
    TIME = XCLOCK();
    if (ITRAN == 1) {
        MSQ2 = MSQ * (MSQ + 1) / 2;
        const i64 work_size = std::max(MB4 - 1, MB2 - 1 + (NOCB + NVIR) * MSQ);
        if (work_size > NWSIZE) ABORT0(lit("HESSTE0000"));
        std::vector<double> incore_work(static_cast<size_t>(work_size));
        FArr<double, 1> transform(incore_work.data(), work_size);
        for (I_ = 1; I_ <= MSQ2; ++I_) {
            transform(MBG - 1 + I_) = 0.0e0;
        }
        READ2E(&transform(MBG));
        TRANN2E(NBASIS, NOCB, NVIR, &transform(MBG), ORBLAO.ptr(), &transform(MB1), &transform(MB2), &transform(MB3), LBUFF, IVBO2E);
    } else {
        GETIOUNIT(lit("IOTEMPA "), IOTEMPA);
        GETIOUNIT(lit("IOTEMPB "), IOTEMPB);
        NWRK1 = NWSIZE;
        TRANP2E(NBASIS, NOCB, NVIR, ORBLAO.ptr(), NWRK1, LBUFF, IOTEMPA, IOTEMPB);
    }
    TIME1 = XCLOCK();
    TIME = TIME1 - TIME;
    {
        const i64 work_size = 2 * MSQ + NBAS2;
        if (work_size > NWSIZE) ABORT0(lit("HESSTE0000"));
        std::vector<double> one_electron_work(static_cast<size_t>(work_size));
        FArr<double, 1> transform(one_electron_work.data(), work_size);
        READ1E(&transform(MMH), &transform(MMS));
        MATRAN(NBASIS, NBASIS, ORBLAO.ptr(), &transform(MMH + MSQ), &transform(MMS), &transform(MMH));
        NFNT = 1 + NSUB * MSQ;
        for (I_ = 1; I_ <= MSQ; ++I_) {
            FKN(NFNT - 1 + I_) = transform(MMH - 1 + I_) + FKN(NFNT - 1 + I_);
        }
    }
    if (NGSQ < 0 || MMG - 1 + NGSQ > NWSIZE) ABORT0(lit("HESSTE0000"));
    std::vector<double> integral_storage(static_cast<size_t>(NGSQ));
    GREAD(integral_storage.data(), NGSQ, LBUFF, IVBO2E);
    FArr<double, 1> integrals(integral_storage.data(), NGSQ);
    std::vector<double> effective_hamiltonian(static_cast<size_t>(MSQ));
    NHFOADD(1) = 0;
    for (M1 = 2; M1 <= NSUB; ++M1) {
        NHFOADD(M1) = NHFOADD(M1 - 1);
        if (METHOD(M1 - 1) == 1) {
            NHFOADD(M1) = NHFOADD(M1 - 1) + MNORBIT(M1 - 1);
        }
    }
    for (M1 = 1; M1 <= NSUB; ++M1) {
        if (METHOD(M1) != 1) {
            IJKL1 = LD2ADD(M1) - 1;
            for (I_ = 1; I_ <= MNORBIT(M1); ++I_) {
                for (J = 1; J <= I_; ++J) {
                    IJ = I_ * (I_ - 1) / 2 + J;
                    IG = I_ + NOBACC(M1);
                    JG = J + NOBACC(M1);
                    IJG = IJ00(IG, JG);
                    for (K = 1; K <= I_; ++K) {
                        LL = K;
                        if (K == I_) LL = J;
                        for (L = 1; L <= LL; ++L) {
                            KG = K + NOBACC(M1);
                            LG = L + NOBACC(M1);
                            KL = K * (K - 1) / 2 + L;
                            KLG = IJ00(KG, LG);
                            IJKLG = IJ00(IJG, KLG);
                            IJKL = IJKL1 + IJ00(IJ, KL);
                            ENERGY = ENERGY + D2(IJKL) * integrals(IJKLG);
                        }
                    }
                }
            }
        }
    }
    NHGRP = 0;
    NHDIM = 0;
    { const i64 hi35_ = NSUB - 1;
      for (MI = 1; MI <= hi35_; ++MI) {
        { const i64 hi36_ = NSUB;
          for (MJ = MI + 1; MJ <= hi36_; ++MJ) {
            if (NOTROT((MJ - 1) * (MJ - 2) / 2 + MI) != 0) goto L2;
            NDIMGRP = MNORBIT(MI) * MNORBIT(MJ);
            NHGRP = NHGRP + 1;
            NHESTART = NHESADD(NHGRP) + 1;
            NFKI = (MI - 1) * MSQ;
            NFKJ = (MJ - 1) * MSQ;
            NFNT = NSUB * MSQ;
            for (L1 = 1; L1 <= MSQ; ++L1) {
                effective_hamiltonian[static_cast<size_t>(L1 - 1)] = FKN(NFNT + L1) - FKN(NFKI + L1) - FKN(NFKJ + L1);
            }
            IOPTION = 1;
            if (METHOD(MI) == 1 && BLKHESS) {
                IOPTION = 0;
                MTFKI1 = NFKI + 1;
                MOFKI1 = (NSUB + 1 + NHFOADD(MI)) * MSQ + 1;
                MIXHFK(NBASIS, MNORBIT(MI), MNORBIT(MJ), METHOD(MI), METHOD(MJ), NOBACC(MI), NOBACC(MJ), effective_hamiltonian.data(), &D1(LD1ADD(MI)), &D1(LD1ADD(MJ)), &D2(LD2ADD(MI)), &D2(LD2ADD(MJ)), integrals.ptr(), IOPTION, &FKN(MTFKI1), &FKN(MOFKI1), &DERV(NHDIM + 1), &HESS(NHESTART));
            } else {
                MIXGIJ(MNORBIT(MI), MNORBIT(MJ), METHOD(MI), METHOD(MJ), NOBACC(MI), NOBACC(MJ), effective_hamiltonian.data(), &D1(LD1ADD(MI)), &D1(LD1ADD(MJ)), &D2(LD2ADD(MI)), &D2(LD2ADD(MJ)), integrals.ptr(), IOPTION, &DERV(NHDIM + 1), &HESS(NHESTART));
            }
            NHDIM = NHDIM + NDIMGRP;
            L2:;
        }
        }
    }
    }
    { const i64 hi37_ = NSUB;
      for (MI = 1; MI <= hi37_; ++MI) {
        if ((NOTROT(NSUB * (NSUB - 1) / 2 + MI) == 0) && METHOD(MI) != 1) {
            NHGRP = NHGRP + 1;
            NHESTART = NHESADD(NHGRP) + 1;
            NDIMGRP = MNORBIT(MI) * NVIR;
            NFKI = (MI - 1) * MSQ;
            NFNT = NSUB * MSQ;
            for (L1 = 1; L1 <= MSQ; ++L1) {
                effective_hamiltonian[static_cast<size_t>(L1 - 1)] = FKN(NFNT + L1) - FKN(NFKI + L1);
            }
            IOPTION = 1;
            MIXVIR(MNORBIT(MI), NVIR, METHOD(MI), NOBACC(MI), NOBACC(NSUB + 1), effective_hamiltonian.data(), &D1(LD1ADD(MI)), &D2(LD2ADD(MI)), integrals.ptr(), IOPTION, &DERV(NHDIM + 1), &HESS(NHESTART));
            NHDIM = NHDIM + NDIMGRP;
        }
    }
    }
    TIME2 = XCLOCK();
    TIME = TIME2 - TIME1;
    return;
}

void MIXGIJ(i64& __restrict__ MORBI, i64& __restrict__ MORBJ, i64& __restrict__ MTDI, i64& __restrict__ MTDJ, i64& __restrict__ NOBADDI, i64& __restrict__ NOBADDJ, double* __restrict__ HEFF_p, double* __restrict__ D1A_p, double* __restrict__ D1B_p, double* __restrict__ D2A_p, double* __restrict__ D2B_p, double* __restrict__ G_p, i64& __restrict__ IOPTION, double* __restrict__ DERV_p, double* __restrict__ HESS_p) {
    FArr<double, 1> HEFF(HEFF_p, Dim(1, 0));
    FArr<double, 1> D1A(D1A_p, Dim(1, 0));
    FArr<double, 1> D1B(D1B_p, Dim(1, 0));
    FArr<double, 1> D2A(D2A_p, Dim(1, 0));
    FArr<double, 1> D2B(D2B_p, Dim(1, 0));
    FArr<double, 1> G(G_p, Dim(1, 0));
    FArr<double, 1> DERV(DERV_p, Dim(1, 0));
    FArr<double, 1> HESS(HESS_p, Dim(1, 0));
    i64 IJKL4_s[4];
    FArr<i64, 1> IJKL4(IJKL4_s, 4);
    i64 IFLAG_s[4];
    FArr<i64, 1> IFLAG(IFLAG_s, 4);
    lgc BLKHESS{};
    lgc COMPHESS{};
    i64 I_{};
    i64 NDH1{};
    i64 NDH2{};
    double ETEMP{};
    i64 IJ{};
    i64 J{};
    i64 IG{};
    i64 JG{};
    i64 IJG{};
    double FAC{};
    double D1AIJ{};
    i64 IX1{};
    i64 IP{};
    i64 I2IP{};
    i64 IPX{};
    i64 IJX{};
    i64 IPP{};
    i64 IP2I{};
    i64 IX2{};
    i64 IPPX{};
    i64 IJHES{};
    i64 IJXX{};
    i64 JP{};
    i64 J2JP{};
    i64 JPX{};
    i64 JPP{};
    i64 JP2J{};
    i64 JPPX{};
    double D1BIJ{};
    i64 II{};
    i64 IIG{};
    i64 K{};
    i64 LL{};
    i64 KK{};
    i64 KG{};
    i64 KKG{};
    i64 L{};
    i64 LG{};
    i64 KL{};
    i64 KLG{};
    i64 IJKLG{};
    i64 IJKL{};
    double D2AIJKL{};
    i64 KP{};
    i64 KPX{};
    i64 K2KP{};
    i64 LP{};
    i64 LPX{};
    i64 L2LP{};
    double DDD{};
    double D2BIJKL{};
    double FACIJ{};
    i64 IKG{};
    i64 JLG{};
    i64 IKJLG{};
    double D1AB{};
    BLKHESS = 0;
    if (IOPTION == 0) BLKHESS = 1;
    for (I_ = 1; I_ <= MORBI * MORBJ; ++I_) {
        DERV(I_) = 0.0e0;
    }
    NDH1 = MORBI * MORBJ;
    NDH2 = NDH1 * (NDH1 + 1) / 2;
    for (I_ = 1; I_ <= NDH2; ++I_) {
        HESS(I_) = 0.0e0;
    }
    ETEMP = 0.0e0;
    IJ = 0;
    for (I_ = 1; I_ <= MORBI; ++I_) {
        for (J = 1; J <= I_; ++J) {
            IG = I_ + NOBADDI;
            JG = J + NOBADDI;
            IJ = IJ00(I_, J);
            IJG = IJ00(IG, JG);
            FAC = 1.0e0;
            if (I_ != J) FAC = 2.0e0;
            D1AIJ = D1A(IJ) * FAC;
            ETEMP = ETEMP + FAC * D1A(IJ) * HEFF(IJG);
            IX1 = I_;
            for (IP = 1; IP <= MORBJ; ++IP) {
                I2IP = (I_ - 1) * MORBJ + IP;
                IPX = NOBADDJ + IP;
                IJX = IJ00(IPX, JG);
                DERV(I2IP) = DERV(I2IP) + D1AIJ * HEFF(IJX);
                for (IPP = 1; IPP <= MORBI; ++IPP) {
                    IP2I = (IPP - 1) * MORBJ + IP;
                    IX2 = IPP;
                    COMPHESS = 1;
                    if (BLKHESS && IX1 != IX2) COMPHESS = 0;
                    if (IP2I >= I2IP && COMPHESS) {
                        IPPX = NOBADDI + IPP;
                        IJHES = IJ00(I2IP, IP2I);
                        IJXX = IJ00(IPPX, JG);
                        HESS(IJHES) = HESS(IJHES) - D1AIJ * HEFF(IJXX);
                    }
                }
                for (JP = 1; JP <= MORBJ; ++JP) {
                    J2JP = (J - 1) * MORBJ + JP;
                    IX2 = J;
                    COMPHESS = 1;
                    if (BLKHESS && IX1 != IX2) COMPHESS = 0;
                    if (J2JP >= I2IP && COMPHESS) {
                        JPX = NOBADDJ + JP;
                        IJXX = IJ00(IPX, JPX);
                        IJHES = IJ00(I2IP, J2JP);
                        HESS(IJHES) = HESS(IJHES) + D1AIJ * HEFF(IJXX);
                    }
                }
            }
            IX1 = J;
            for (JP = 1; JP <= MORBJ; ++JP) {
                J2JP = (J - 1) * MORBJ + JP;
                JPX = NOBADDJ + JP;
                IJX = IJ00(IG, JPX);
                DERV(J2JP) = DERV(J2JP) + D1AIJ * HEFF(IJX);
                for (IP = 1; IP <= MORBJ; ++IP) {
                    I2IP = (I_ - 1) * MORBJ + IP;
                    IX2 = I_;
                    COMPHESS = 1;
                    if (BLKHESS && IX1 != IX2) COMPHESS = 0;
                    if (I2IP >= J2JP && COMPHESS) {
                        IPX = NOBADDJ + IP;
                        IJXX = IJ00(IPX, JPX);
                        IJHES = IJ00(I2IP, J2JP);
                        HESS(IJHES) = HESS(IJHES) + D1AIJ * HEFF(IJXX);
                    }
                }
                for (JPP = 1; JPP <= MORBI; ++JPP) {
                    JP2J = (JPP - 1) * MORBJ + JP;
                    IX2 = JPP;
                    COMPHESS = 1;
                    if (BLKHESS && IX1 != IX2) COMPHESS = 0;
                    if (JP2J >= J2JP && COMPHESS) {
                        JPPX = NOBADDI + JPP;
                        IJHES = IJ00(J2JP, JP2J);
                        IJXX = IJ00(IG, JPPX);
                        HESS(IJHES) = HESS(IJHES) - D1AIJ * HEFF(IJXX);
                    }
                }
            }
        }
    }
    IJ = 0;
    for (I_ = 1; I_ <= MORBJ; ++I_) {
        for (J = 1; J <= I_; ++J) {
            IG = I_ + NOBADDJ;
            JG = J + NOBADDJ;
            IJ = IJ00(I_, J);
            IJG = IJ00(IG, JG);
            FAC = 1.0e0;
            if (I_ != J) FAC = 2.0e0;
            D1BIJ = D1B(IJ) * FAC;
            ETEMP = ETEMP + FAC * D1B(IJ) * HEFF(IJG);
            for (IP = 1; IP <= MORBI; ++IP) {
                I2IP = (IP - 1) * MORBJ + I_;
                IPX = NOBADDI + IP;
                IJX = IJ00(IPX, JG);
                DERV(I2IP) = DERV(I2IP) - D1BIJ * HEFF(IJX);
                IX1 = IP;
                for (IPP = 1; IPP <= MORBJ; ++IPP) {
                    IP2I = (IP - 1) * MORBJ + IPP;
                    IX2 = IP;
                    COMPHESS = 1;
                    if (BLKHESS && IX1 != IX2) COMPHESS = 0;
                    if (IP2I >= I2IP && COMPHESS) {
                        IPPX = NOBADDJ + IPP;
                        IJHES = IJ00(I2IP, IP2I);
                        IJXX = IJ00(IPPX, JG);
                        HESS(IJHES) = HESS(IJHES) - D1BIJ * HEFF(IJXX);
                    }
                }
                for (JP = 1; JP <= MORBI; ++JP) {
                    J2JP = (JP - 1) * MORBJ + J;
                    IX2 = JP;
                    COMPHESS = 1;
                    if (BLKHESS && IX1 != IX2) COMPHESS = 0;
                    if (J2JP >= I2IP && COMPHESS) {
                        JPX = NOBADDI + JP;
                        IJXX = IJ00(IPX, JPX);
                        IJHES = IJ00(I2IP, J2JP);
                        HESS(IJHES) = HESS(IJHES) + D1BIJ * HEFF(IJXX);
                    }
                }
            }
            for (JP = 1; JP <= MORBI; ++JP) {
                J2JP = (JP - 1) * MORBJ + J;
                JPX = NOBADDI + JP;
                IJX = IJ00(IG, JPX);
                DERV(J2JP) = DERV(J2JP) - D1BIJ * HEFF(IJX);
                IX1 = JP;
                for (IP = 1; IP <= MORBI; ++IP) {
                    I2IP = (IP - 1) * MORBJ + I_;
                    IX2 = IP;
                    COMPHESS = 1;
                    if (BLKHESS && IX1 != IX2) COMPHESS = 0;
                    if (I2IP >= J2JP && COMPHESS) {
                        IPX = NOBADDI + IP;
                        IJXX = IJ00(IPX, JPX);
                        IJHES = IJ00(I2IP, J2JP);
                        HESS(IJHES) = HESS(IJHES) + D1BIJ * HEFF(IJXX);
                    }
                }
                for (JPP = 1; JPP <= MORBJ; ++JPP) {
                    JP2J = (JP - 1) * MORBJ + JPP;
                    IX2 = JP;
                    COMPHESS = 1;
                    if (BLKHESS && IX1 != IX2) COMPHESS = 0;
                    if (JP2J >= J2JP && COMPHESS) {
                        JPPX = NOBADDJ + JPP;
                        IJHES = IJ00(J2JP, JP2J);
                        IJXX = IJ00(IG, JPPX);
                        HESS(IJHES) = HESS(IJHES) - D1BIJ * HEFF(IJXX);
                    }
                }
            }
        }
    }
    IFLAG(1) = 1;
    IFLAG(2) = 1;
    IFLAG(3) = 1;
    IFLAG(4) = 1;
    if (MTDI != 1) {
        { const i64 hi38_ = MORBI;
          for (I_ = 1; I_ <= hi38_; ++I_) {
            II = I_ * (I_ - 1) / 2;
            IG = I_ + NOBADDI;
            IIG = IG * (IG - 1) / 2;
            for (J = 1; J <= I_; ++J) {
                IJ = II + J;
                JG = J + NOBADDI;
                IJG = IIG + JG;
                for (K = 1; K <= I_; ++K) {
                    LL = K;
                    KK = K * (K - 1) / 2;
                    KG = K + NOBADDI;
                    KKG = KG * (KG - 1) / 2;
                    if (K == I_) LL = J;
                    for (L = 1; L <= LL; ++L) {
                        LG = L + NOBADDI;
                        KL = KK + L;
                        KLG = KKG + LG;
                        IJKLG = IJ00(IJG, KLG);
                        IJKL = IJ00(IJ, KL);
                        D2AIJKL = D2A(IJKL);
                        ETEMP = ETEMP + D2A(IJKL) * G(IJKLG);
                        IJKL4(1) = I_;
                        IJKL4(2) = J;
                        IJKL4(3) = K;
                        IJKL4(4) = L;
                        HESSGAB(MORBI, MORBJ, NOBADDI, NOBADDJ, D2AIJKL, IJKL4.ptr(), IFLAG.ptr(), IOPTION, HESS.ptr(), G.ptr());
                        KLG = IJ00(KG, LG);
                        for (IP = 1; IP <= MORBJ; ++IP) {
                            IPX = IP + NOBADDJ;
                            I2IP = (I_ - 1) * MORBJ + IP;
                            IJG = IJ00(IPX, JG);
                            IJKLG = IJ00(IJG, KLG);
                            DERV(I2IP) = DERV(I2IP) + D2A(IJKL) * G(IJKLG);
                        }
                        for (JP = 1; JP <= MORBJ; ++JP) {
                            JPX = JP + NOBADDJ;
                            J2JP = (J - 1) * MORBJ + JP;
                            IJG = IJ00(IG, JPX);
                            IJKLG = IJ00(IJG, KLG);
                            DERV(J2JP) = DERV(J2JP) + D2A(IJKL) * G(IJKLG);
                        }
                        IJG = IJ00(IG, JG);
                        for (KP = 1; KP <= MORBJ; ++KP) {
                            KPX = KP + NOBADDJ;
                            K2KP = (K - 1) * MORBJ + KP;
                            KLG = IJ00(KPX, LG);
                            IJKLG = IJ00(IJG, KLG);
                            DERV(K2KP) = DERV(K2KP) + D2A(IJKL) * G(IJKLG);
                        }
                        for (LP = 1; LP <= MORBJ; ++LP) {
                            LPX = LP + NOBADDJ;
                            L2LP = (L - 1) * MORBJ + LP;
                            KLG = IJ00(KG, LPX);
                            IJKLG = IJ00(IJG, KLG);
                            DERV(L2LP) = DERV(L2LP) + D2A(IJKL) * G(IJKLG);
                        }
                    }
                }
            }
        }
        }
    } else {
        { const i64 hi39_ = MORBI;
          for (I_ = 1; I_ <= hi39_; ++I_) {
            for (J = 1; J <= I_; ++J) {
                IJ = I_ * (I_ - 1) / 2 + J;
                IG = I_ + NOBADDI;
                JG = J + NOBADDI;
                IJG = IJ00(IG, JG);
                for (K = 1; K <= I_; ++K) {
                    LL = K;
                    if (K == I_) LL = J;
                    for (L = 1; L <= LL; ++L) {
                        KG = K + NOBADDI;
                        LG = L + NOBADDI;
                        KL = K * (K - 1) / 2 + L;
                        KLG = IJ00(KG, LG);
                        IJKLG = IJ00(IJG, KLG);
                        DDD = 0.0e0;
                        if (IJ == KL) {
                            DDD = 1.0e0;
                            if (I_ != J) DDD = -2.0e0;
                        } else if (I_ == J && K == L) {
                            DDD = 4.0e0;
                        }
                        if (f_abs(DDD) > 1.0e-10) {
                            ETEMP = ETEMP + DDD * G(IJKLG);
                            IJKL4(1) = I_;
                            IJKL4(2) = J;
                            IJKL4(3) = K;
                            IJKL4(4) = L;
                            HESSGAB(MORBI, MORBJ, NOBADDI, NOBADDJ, DDD, IJKL4.ptr(), IFLAG.ptr(), IOPTION, HESS.ptr(), G.ptr());
                            D2AIJKL = DDD;
                            KLG = IJ00(KG, LG);
                            for (IP = 1; IP <= MORBJ; ++IP) {
                                IPX = IP + NOBADDJ;
                                I2IP = (I_ - 1) * MORBJ + IP;
                                IJG = IJ00(IPX, JG);
                                IJKLG = IJ00(IJG, KLG);
                                DERV(I2IP) = DERV(I2IP) + D2AIJKL * G(IJKLG);
                            }
                            for (JP = 1; JP <= MORBJ; ++JP) {
                                JPX = JP + NOBADDJ;
                                J2JP = (J - 1) * MORBJ + JP;
                                IJG = IJ00(IG, JPX);
                                IJKLG = IJ00(IJG, KLG);
                                DERV(J2JP) = DERV(J2JP) + D2AIJKL * G(IJKLG);
                            }
                            IJG = IJ00(IG, JG);
                            for (KP = 1; KP <= MORBJ; ++KP) {
                                KPX = KP + NOBADDJ;
                                K2KP = (K - 1) * MORBJ + KP;
                                KLG = IJ00(KPX, LG);
                                IJKLG = IJ00(IJG, KLG);
                                DERV(K2KP) = DERV(K2KP) + D2AIJKL * G(IJKLG);
                            }
                            for (LP = 1; LP <= MORBJ; ++LP) {
                                LPX = LP + NOBADDJ;
                                L2LP = (L - 1) * MORBJ + LP;
                                KLG = IJ00(KG, LPX);
                                IJKLG = IJ00(IJG, KLG);
                                DERV(L2LP) = DERV(L2LP) + D2AIJKL * G(IJKLG);
                            }
                        }
                    }
                }
            }
        }
        }
    }
    IFLAG(1) = -1;
    IFLAG(2) = -1;
    IFLAG(3) = -1;
    IFLAG(4) = -1;
    if (MTDJ != 1) {
        { const i64 hi40_ = MORBJ;
          for (I_ = 1; I_ <= hi40_; ++I_) {
            for (J = 1; J <= I_; ++J) {
                IJ = I_ * (I_ - 1) / 2 + J;
                IG = I_ + NOBADDJ;
                JG = J + NOBADDJ;
                IJG = IJ00(IG, JG);
                for (K = 1; K <= I_; ++K) {
                    LL = K;
                    if (K == I_) LL = J;
                    for (L = 1; L <= LL; ++L) {
                        KG = K + NOBADDJ;
                        LG = L + NOBADDJ;
                        KL = K * (K - 1) / 2 + L;
                        KLG = IJ00(KG, LG);
                        IJKLG = IJ00(IJG, KLG);
                        IJKL = IJ00(IJ, KL);
                        D2BIJKL = D2B(IJKL);
                        ETEMP = ETEMP + D2B(IJKL) * G(IJKLG);
                        IJKL4(1) = I_;
                        IJKL4(2) = J;
                        IJKL4(3) = K;
                        IJKL4(4) = L;
                        HESSGAB(MORBI, MORBJ, NOBADDI, NOBADDJ, D2BIJKL, IJKL4.ptr(), IFLAG.ptr(), IOPTION, HESS.ptr(), G.ptr());
                        KLG = IJ00(KG, LG);
                        for (IP = 1; IP <= MORBI; ++IP) {
                            IPX = IP + NOBADDI;
                            I2IP = (IP - 1) * MORBJ + I_;
                            IJG = IJ00(IPX, JG);
                            IJKLG = IJ00(IJG, KLG);
                            DERV(I2IP) = DERV(I2IP) - D2B(IJKL) * G(IJKLG);
                        }
                        for (JP = 1; JP <= MORBI; ++JP) {
                            JPX = JP + NOBADDI;
                            J2JP = (JP - 1) * MORBJ + J;
                            IJG = IJ00(IG, JPX);
                            IJKLG = IJ00(IJG, KLG);
                            DERV(J2JP) = DERV(J2JP) - D2B(IJKL) * G(IJKLG);
                        }
                        IJG = IJ00(IG, JG);
                        for (KP = 1; KP <= MORBI; ++KP) {
                            KPX = KP + NOBADDI;
                            K2KP = (KP - 1) * MORBJ + K;
                            KLG = IJ00(KPX, LG);
                            IJKLG = IJ00(IJG, KLG);
                            DERV(K2KP) = DERV(K2KP) - D2B(IJKL) * G(IJKLG);
                        }
                        for (LP = 1; LP <= MORBI; ++LP) {
                            LPX = LP + NOBADDI;
                            L2LP = (LP - 1) * MORBJ + L;
                            KLG = IJ00(KG, LPX);
                            IJKLG = IJ00(IJG, KLG);
                            DERV(L2LP) = DERV(L2LP) - D2B(IJKL) * G(IJKLG);
                        }
                    }
                }
            }
        }
        }
    } else {
        { const i64 hi41_ = MORBJ;
          for (I_ = 1; I_ <= hi41_; ++I_) {
            for (J = 1; J <= I_; ++J) {
                IJ = I_ * (I_ - 1) / 2 + J;
                IG = I_ + NOBADDJ;
                JG = J + NOBADDJ;
                IJG = IJ00(IG, JG);
                for (K = 1; K <= I_; ++K) {
                    LL = K;
                    if (K == I_) LL = J;
                    for (L = 1; L <= LL; ++L) {
                        KG = K + NOBADDJ;
                        LG = L + NOBADDJ;
                        KL = K * (K - 1) / 2 + L;
                        KLG = IJ00(KG, LG);
                        IJKLG = IJ00(IJG, KLG);
                        DDD = 0.0e0;
                        if (IJ == KL) {
                            DDD = 1.0e0;
                            if (I_ != J) DDD = -2.0e0;
                        } else if (I_ == J && K == L) {
                            DDD = 4.0e0;
                        }
                        if (f_abs(DDD) > 1.0e-10) {
                            ETEMP = ETEMP + DDD * G(IJKLG);
                            IJKL4(1) = I_;
                            IJKL4(2) = J;
                            IJKL4(3) = K;
                            IJKL4(4) = L;
                            HESSGAB(MORBI, MORBJ, NOBADDI, NOBADDJ, DDD, IJKL4.ptr(), IFLAG.ptr(), IOPTION, HESS.ptr(), G.ptr());
                            D2BIJKL = DDD;
                            KLG = IJ00(KG, LG);
                            for (IP = 1; IP <= MORBI; ++IP) {
                                IPX = IP + NOBADDI;
                                I2IP = (IP - 1) * MORBJ + I_;
                                IJG = IJ00(IPX, JG);
                                IJKLG = IJ00(IJG, KLG);
                                DERV(I2IP) = DERV(I2IP) - D2BIJKL * G(IJKLG);
                            }
                            for (JP = 1; JP <= MORBI; ++JP) {
                                JPX = JP + NOBADDI;
                                J2JP = (JP - 1) * MORBJ + J;
                                IJG = IJ00(IG, JPX);
                                IJKLG = IJ00(IJG, KLG);
                                DERV(J2JP) = DERV(J2JP) - D2BIJKL * G(IJKLG);
                            }
                            IJG = IJ00(IG, JG);
                            for (KP = 1; KP <= MORBI; ++KP) {
                                KPX = KP + NOBADDI;
                                K2KP = (KP - 1) * MORBJ + K;
                                KLG = IJ00(KPX, LG);
                                IJKLG = IJ00(IJG, KLG);
                                DERV(K2KP) = DERV(K2KP) - D2BIJKL * G(IJKLG);
                            }
                            for (LP = 1; LP <= MORBI; ++LP) {
                                LPX = LP + NOBADDI;
                                L2LP = (LP - 1) * MORBJ + L;
                                KLG = IJ00(KG, LPX);
                                IJKLG = IJ00(IJG, KLG);
                                DERV(L2LP) = DERV(L2LP) - D2BIJKL * G(IJKLG);
                            }
                        }
                    }
                }
            }
        }
        }
    }
    IFLAG(1) = 1;
    IFLAG(2) = 1;
    IFLAG(3) = -1;
    IFLAG(4) = -1;
    { const i64 hi42_ = MORBI;
      for (I_ = 1; I_ <= hi42_; ++I_) {
        for (J = 1; J <= I_; ++J) {
            FACIJ = 2.0e0;
            if (I_ == J) FACIJ = 1.0e0;
            IJ = IJ00(I_, J);
            IG = I_ + NOBADDI;
            JG = J + NOBADDI;
            IJG = IJ00(IG, JG);
            { const i64 hi43_ = MORBJ;
              for (K = 1; K <= hi43_; ++K) {
                { const i64 hi44_ = MORBJ;
                  for (L = 1; L <= hi44_; ++L) {
                    KL = IJ00(K, L);
                    KG = K + NOBADDJ;
                    LG = L + NOBADDJ;
                    KLG = IJ00(KG, LG);
                    IJKLG = IJ00(IJG, KLG);
                    IKG = IJ00(IG, KG);
                    JLG = IJ00(JG, LG);
                    IKJLG = IJ00(IKG, JLG);
                    D1AB = D1A(IJ) * D1B(KL) * FACIJ;
                    ETEMP = ETEMP + D1AB * (G(IJKLG) - 0.5e0 * G(IKJLG));
                    IJKL4(1) = I_;
                    IJKL4(2) = J;
                    IJKL4(3) = K;
                    IJKL4(4) = L;
                    HESSGAB(MORBI, MORBJ, NOBADDI, NOBADDJ, D1AB, IJKL4.ptr(), IFLAG.ptr(), IOPTION, HESS.ptr(), G.ptr());
                    for (IP = 1; IP <= MORBJ; ++IP) {
                        IPX = IP + NOBADDJ;
                        I2IP = (I_ - 1) * MORBJ + IP;
                        IJG = IJ00(IPX, JG);
                        KLG = IJ00(KG, LG);
                        IKG = IJ00(IPX, KG);
                        JLG = IJ00(JG, LG);
                        IJKLG = IJ00(IJG, KLG);
                        IKJLG = IJ00(IKG, JLG);
                        DERV(I2IP) = DERV(I2IP) + D1AB * (G(IJKLG) - 0.5e0 * G(IKJLG));
                    }
                    for (JP = 1; JP <= MORBJ; ++JP) {
                        JPX = JP + NOBADDJ;
                        J2JP = (J - 1) * MORBJ + JP;
                        IJG = IJ00(IG, JPX);
                        KLG = IJ00(KG, LG);
                        IKG = IJ00(IG, KG);
                        JLG = IJ00(JPX, LG);
                        IJKLG = IJ00(IJG, KLG);
                        IKJLG = IJ00(IKG, JLG);
                        DERV(J2JP) = DERV(J2JP) + D1AB * (G(IJKLG) - 0.5e0 * G(IKJLG));
                    }
                    for (KP = 1; KP <= MORBI; ++KP) {
                        KPX = KP + NOBADDI;
                        K2KP = (KP - 1) * MORBJ + K;
                        IJG = IJ00(IG, JG);
                        KLG = IJ00(KPX, LG);
                        IKG = IJ00(IG, KPX);
                        JLG = IJ00(JG, LG);
                        IJKLG = IJ00(IJG, KLG);
                        IKJLG = IJ00(IKG, JLG);
                        DERV(K2KP) = DERV(K2KP) - D1AB * (G(IJKLG) - 0.5e0 * G(IKJLG));
                    }
                    for (LP = 1; LP <= MORBI; ++LP) {
                        LPX = LP + NOBADDI;
                        L2LP = (LP - 1) * MORBJ + L;
                        IJG = IJ00(IG, JG);
                        KLG = IJ00(KG, LPX);
                        IKG = IJ00(IG, KG);
                        JLG = IJ00(JG, LPX);
                        IJKLG = IJ00(IJG, KLG);
                        IKJLG = IJ00(IKG, JLG);
                        DERV(L2LP) = DERV(L2LP) - D1AB * (G(IJKLG) - 0.5e0 * G(IKJLG));
                    }
                }
                }
            }
            }
        }
    }
    }
    return;
}

void MIXHFK(i64& __restrict__ NBASIS, i64& __restrict__ MORBI, i64& __restrict__ MORBJ, i64& __restrict__ MTDI, i64& __restrict__ MTDJ, i64& __restrict__ NOBADDI, i64& __restrict__ NOBADDJ, double* __restrict__ HEFF_p, double* __restrict__ D1A_p, double* __restrict__ D1B_p, double* __restrict__ D2A_p, double* __restrict__ D2B_p, double* __restrict__ G_p, i64& __restrict__ IOPTION, double* __restrict__ FKN_p, double* __restrict__ FKMO_p, double* __restrict__ DERV_p, double* __restrict__ HESS_p) {
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    FArr<double, 1> HEFF(HEFF_p, Dim(1, 0));
    FArr<double, 1> D1A(D1A_p, Dim(1, 0));
    FArr<double, 1> D1B(D1B_p, Dim(1, 0));
    FArr<double, 1> D2A(D2A_p, Dim(1, 0));
    FArr<double, 1> D2B(D2B_p, Dim(1, 0));
    FArr<double, 1> G(G_p, Dim(1, 0));
    FArr<double, 1> FKN(FKN_p, Dim(1, 0));
    FArr<double, 1> FKMO(FKMO_p, Dim(1, 0));
    FArr<double, 1> DERV(DERV_p, Dim(1, 0));
    FArr<double, 1> HESS(HESS_p, Dim(1, 0));
    static double HESSX_s[10000];
    FArr<double, 1> HESSX(HESSX_s, 10000);
    i64 I_{};
    i64 NDH1{};
    i64 NDH2{};
    i64 NBA2{};
    double AAA{};
    i64 J{};
    i64 JJ{};
    double CDIFF{};
    i64 IH{};
    i64 IH1{};
    i64 II{};
    i64 MORBIX{};
    i64 MTDIX{};
    i64 NOBADDIX{};
    i64 K{};
    i64 L{};
    i64 KL{};
    i64 KLH{};
    if (MORBJ > 100) ABORT0(lit("MIXHFK0001"));
    for (I_ = 1; I_ <= MORBI * MORBJ; ++I_) {
        DERV(I_) = 0.0e0;
    }
    NDH1 = MORBI * MORBJ;
    NDH2 = NDH1 * (NDH1 + 1) / 2;
    for (I_ = 1; I_ <= NDH2; ++I_) {
        HESS(I_) = 0.0e0;
    }
    NBA2 = NBASIS * (NBASIS + 1) / 2;
    for (I_ = 1; I_ <= NBA2; ++I_) {
        HEFF(I_) = HEFF(I_) + FKN(I_);
    }
    for (I_ = 1; I_ <= NBA2; ++I_) {
        AAA = 0.0e0;
        for (J = 1; J <= MORBI; ++J) {
            JJ = (J - 1) * NBA2;
            AAA = AAA + FKMO(I_ + JJ);
        }
        CDIFF = f_abs(AAA - FKN(I_));
        if (CDIFF > 1.0e-7) {
            {
                Out iow_(IOUTVB, nullptr, nullptr);
                iow_ << lit("CDIFF =");
                iow_ << CDIFF;
            }
        }
    }
    { const i64 hi45_ = MORBI;
      for (I_ = 1; I_ <= hi45_; ++I_) {
        IH = (I_ - 1) * MORBJ;
        IH1 = IH + 1;
        II = (I_ - 1) * NBA2;
        for (J = 1; J <= NBA2; ++J) {
            HEFF(J) = HEFF(J) - FKMO(II + J);
        }
        MORBIX = 1;
        MTDIX = MTDI;
        NOBADDIX = NOBADDI + I_ - 1;
        MIXGIJ(MORBIX, MORBJ, MTDIX, MTDJ, NOBADDIX, NOBADDJ, HEFF.ptr(), D1A.ptr(), D1B.ptr(), D2A.ptr(), D2B.ptr(), G.ptr(), IOPTION, &DERV(IH1), HESSX.ptr());
        for (J = 1; J <= NBA2; ++J) {
            HEFF(J) = HEFF(J) + FKMO(II + J);
        }
        for (K = 1; K <= MORBJ; ++K) {
            for (L = 1; L <= K; ++L) {
                KL = IJ00(K, L);
                KLH = IJ00(lv<i64>(K + IH), lv<i64>(L + IH));
                HESS(KLH) = HESSX(KL);
            }
        }
    }
    }
    return;
}

void MIXVIR(i64& __restrict__ MORBI, i64& __restrict__ MORBJ, i64& __restrict__ MTDI, i64& __restrict__ NOBADDI, i64& __restrict__ NOBADDJ, double* __restrict__ HEFF_p, double* __restrict__ D1A_p, double* __restrict__ D2A_p, double* __restrict__ G_p, i64& __restrict__ IOPTION, double* __restrict__ DERV_p, double* __restrict__ HESS_p) {
    FArr<i64, 1> ID(cb_IDD.ID, 100000L);
    FArr<double, 1> HEFF(HEFF_p, Dim(1, 0));
    FArr<double, 1> D1A(D1A_p, Dim(1, 0));
    FArr<double, 1> D2A(D2A_p, Dim(1, 0));
    FArr<double, 1> G(G_p, Dim(1, 0));
    FArr<double, 1> DERV(DERV_p, Dim(1, 0));
    FArr<double, 1> HESS(HESS_p, Dim(1, 0));
    i64 IJKL4_s[4];
    FArr<i64, 1> IJKL4(IJKL4_s, 4);
    i64 IFLAG_s[4];
    FArr<i64, 1> IFLAG(IFLAG_s, 4);
    lgc BLKHESS{};
    lgc COMPHESS{};
    i64 I_{};
    i64 NDH1{};
    i64 NDH2{};
    i64 IJ{};
    i64 J{};
    i64 IG{};
    i64 JG{};
    i64 IJG{};
    double FAC{};
    double D1AIJ{};
    i64 IP{};
    i64 I2IP{};
    i64 IX1{};
    i64 IPX{};
    i64 IJX{};
    i64 IPP{};
    i64 IP2I{};
    i64 IX2{};
    i64 IPPX{};
    i64 IJHES{};
    i64 IJXX{};
    i64 JP{};
    i64 J2JP{};
    i64 JPX{};
    i64 JPP{};
    i64 JP2J{};
    i64 JPPX{};
    i64 II{};
    i64 IIG{};
    i64 K{};
    i64 LL{};
    i64 KK{};
    i64 KG{};
    i64 KKG{};
    i64 L{};
    i64 LG{};
    i64 KL{};
    i64 KLG{};
    i64 IJKLG{};
    i64 IJKL{};
    double D2AIJKL{};
    i64 KP{};
    i64 KPX{};
    i64 K2KP{};
    i64 LP{};
    i64 LPX{};
    i64 L2LP{};
    BLKHESS = 0;
    if (IOPTION == 0) BLKHESS = 1;
    for (I_ = 1; I_ <= MORBI * MORBJ; ++I_) {
        DERV(I_) = 0.0e0;
    }
    NDH1 = MORBI * MORBJ;
    NDH2 = NDH1 * (NDH1 + 1) / 2;
    for (I_ = 1; I_ <= NDH2; ++I_) {
        HESS(I_) = 0.0e0;
    }
    IJ = 0;
    for (I_ = 1; I_ <= MORBI; ++I_) {
        for (J = 1; J <= I_; ++J) {
            IG = I_ + NOBADDI;
            JG = J + NOBADDI;
            IJ = IJ + 1;
            IJG = IJ00(IG, JG);
            FAC = 1.0e0;
            if (I_ != J) FAC = 2.0e0;
            D1AIJ = D1A(IJ) * FAC;
            for (IP = 1; IP <= MORBJ; ++IP) {
                I2IP = (I_ - 1) * MORBJ + IP;
                IX1 = IP;
                IPX = NOBADDJ + IP;
                IJX = IJ00(IPX, JG);
                DERV(I2IP) = DERV(I2IP) + D1AIJ * HEFF(IJX);
                for (IPP = 1; IPP <= MORBI; ++IPP) {
                    IP2I = (IPP - 1) * MORBJ + IP;
                    IX2 = IP;
                    COMPHESS = 1;
                    if (BLKHESS && IX1 != IX2) COMPHESS = 0;
                    if (IP2I >= I2IP && COMPHESS) {
                        IPPX = NOBADDI + IPP;
                        IJHES = IJ00(I2IP, IP2I);
                        IJXX = IJ00(IPPX, JG);
                        HESS(IJHES) = HESS(IJHES) - D1AIJ * HEFF(IJXX);
                    }
                }
                for (JP = 1; JP <= MORBJ; ++JP) {
                    J2JP = (J - 1) * MORBJ + JP;
                    IX2 = JP;
                    COMPHESS = 1;
                    if (BLKHESS && IX1 != IX2) COMPHESS = 0;
                    if (J2JP >= I2IP && COMPHESS) {
                        JPX = NOBADDJ + JP;
                        IJXX = IJ00(IPX, JPX);
                        IJHES = IJ00(I2IP, J2JP);
                        HESS(IJHES) = HESS(IJHES) + D1AIJ * HEFF(IJXX);
                    }
                }
            }
            for (JP = 1; JP <= MORBJ; ++JP) {
                J2JP = (J - 1) * MORBJ + JP;
                IX1 = JP;
                JPX = NOBADDJ + JP;
                IJX = IJ00(IG, JPX);
                DERV(J2JP) = DERV(J2JP) + D1AIJ * HEFF(IJX);
                for (IP = 1; IP <= MORBJ; ++IP) {
                    I2IP = (I_ - 1) * MORBJ + IP;
                    IX2 = IP;
                    COMPHESS = 1;
                    if (BLKHESS && IX1 != IX2) COMPHESS = 0;
                    if (I2IP >= J2JP && COMPHESS) {
                        IPX = NOBADDJ + IP;
                        IJXX = IJ00(IPX, JPX);
                        IJHES = IJ00(I2IP, J2JP);
                        HESS(IJHES) = HESS(IJHES) + D1AIJ * HEFF(IJXX);
                    }
                }
                for (JPP = 1; JPP <= MORBI; ++JPP) {
                    JP2J = (JPP - 1) * MORBJ + JP;
                    IX2 = JP;
                    COMPHESS = 1;
                    if (BLKHESS && IX1 != IX2) COMPHESS = 0;
                    if (JP2J >= J2JP && COMPHESS) {
                        JPPX = NOBADDI + JPP;
                        IJHES = IJ00(J2JP, JP2J);
                        IJXX = IJ00(IG, JPPX);
                        HESS(IJHES) = HESS(IJHES) - D1AIJ * HEFF(IJXX);
                    }
                }
            }
        }
    }
    IFLAG(1) = 1;
    IFLAG(2) = 1;
    IFLAG(3) = 1;
    IFLAG(4) = 1;
    if (MTDI != 1) {
        { const i64 hi46_ = MORBI;
          for (I_ = 1; I_ <= hi46_; ++I_) {
            II = I_ * (I_ - 1) / 2;
            IG = I_ + NOBADDI;
            IIG = IG * (IG - 1) / 2;
            for (J = 1; J <= I_; ++J) {
                IJ = II + J;
                JG = J + NOBADDI;
                IJG = IIG + JG;
                for (K = 1; K <= I_; ++K) {
                    LL = K;
                    KK = K * (K - 1) / 2;
                    KG = K + NOBADDI;
                    KKG = KG * (KG - 1) / 2;
                    if (K == I_) LL = J;
                    for (L = 1; L <= LL; ++L) {
                        LG = L + NOBADDI;
                        KL = KK + L;
                        KLG = KKG + LG;
                        IJKLG = IJ00(IJG, KLG);
                        IJKL = IJ00(IJ, KL);
                        D2AIJKL = D2A(IJKL);
                        IJKL4(1) = I_;
                        IJKL4(2) = J;
                        IJKL4(3) = K;
                        IJKL4(4) = L;
                        HESSVIR(MORBI, MORBJ, NOBADDI, NOBADDJ, D2AIJKL, IJKL4.ptr(), IFLAG.ptr(), IOPTION, HESS.ptr(), G.ptr());
                        KLG = IJ00(KG, LG);
                        for (IP = 1; IP <= MORBJ; ++IP) {
                            IPX = IP + NOBADDJ;
                            I2IP = (I_ - 1) * MORBJ + IP;
                            IJG = IJ01(IPX, JG);
                            IJKLG = ID(IJG) + KLG;
                            DERV(I2IP) = DERV(I2IP) + D2A(IJKL) * G(IJKLG);
                        }
                        for (JP = 1; JP <= MORBJ; ++JP) {
                            JPX = JP + NOBADDJ;
                            J2JP = (J - 1) * MORBJ + JP;
                            IJG = IJ01(IG, JPX);
                            IJKLG = ID(IJG) + KLG;
                            DERV(J2JP) = DERV(J2JP) + D2A(IJKL) * G(IJKLG);
                        }
                        IJG = IJ00(IG, JG);
                        for (KP = 1; KP <= MORBJ; ++KP) {
                            KPX = KP + NOBADDJ;
                            K2KP = (K - 1) * MORBJ + KP;
                            KLG = IJ01(KPX, LG);
                            IJKLG = ID(KLG) + IJG;
                            DERV(K2KP) = DERV(K2KP) + D2A(IJKL) * G(IJKLG);
                        }
                        for (LP = 1; LP <= MORBJ; ++LP) {
                            LPX = LP + NOBADDJ;
                            L2LP = (L - 1) * MORBJ + LP;
                            KLG = IJ01(KG, LPX);
                            IJKLG = ID(KLG) + IJG;
                            DERV(L2LP) = DERV(L2LP) + D2A(IJKL) * G(IJKLG);
                        }
                    }
                }
            }
        }
        }
    } else {
        ABORT0(lit("MIXVIR0001"));
    }
    return;
}

void HESSGAB(i64& __restrict__ MORBI, i64& __restrict__ MORBJ, i64& __restrict__ NOBADDI, i64& __restrict__ NOBADDJ, double& __restrict__ D2AIJKL, i64* __restrict__ IJKL1_p, i64* __restrict__ IFLAG1_p, i64& __restrict__ IOPTION, double* __restrict__ HESS_p, double* __restrict__ G_p) {
    FArr<i64, 1> IJKL1(IJKL1_p, 4);
    FArr<i64, 1> IFLAG1(IFLAG1_p, 4);
    FArr<double, 1> HESS(HESS_p, Dim(1, 0));
    FArr<double, 1> G(G_p, Dim(1, 0));
    i64 IJKL2_s[4];
    FArr<i64, 1> IJKL2(IJKL2_s, 4);
    i64 IJKL3_s[4];
    FArr<i64, 1> IJKL3(IJKL3_s, 4);
    i64 IFLAG2_s[4];
    FArr<i64, 1> IFLAG2(IFLAG2_s, 4);
    i64 IFLAG3_s[4];
    FArr<i64, 1> IFLAG3(IFLAG3_s, 4);
    i64 IJKL4_s[4];
    FArr<i64, 1> IJKL4(IJKL4_s, 4);
    lgc BLKHESS{};
    lgc COMPHESS{};
    i64 JA{};
    i64 IX{};
    double FAC1{};
    i64 MORBX{};
    i64 IP{};
    i64 JH1{};
    i64 IX1{};
    i64 JB{};
    i64 MORBY{};
    double FAC2{};
    i64 JP{};
    i64 JH2{};
    i64 IX2{};
    i64 IJG{};
    i64 KLG{};
    i64 IJKLG{};
    i64 JH12{};
    i64 IKG{};
    i64 JLG{};
    i64 IKJLG{};
    BLKHESS = 0;
    if (IOPTION == 0) BLKHESS = 1;
    for (JA = 1; JA <= 4; ++JA) {
        for (IX = 1; IX <= 4; ++IX) {
            IFLAG2(IX) = IFLAG1(IX);
            IJKL2(IX) = IJKL1(IX);
        }
        IFLAG2(JA) = -IFLAG1(JA);
        if (IFLAG1(JA) == 1) {
            FAC1 = 1.0e0;
            MORBX = MORBJ;
        } else {
            MORBX = MORBI;
            FAC1 = -1.0e0;
        }
        for (IP = 1; IP <= MORBX; ++IP) {
            if (IFLAG1(JA) == 1) {
                JH1 = (IJKL1(JA) - 1) * MORBJ + IP;
                IX1 = IJKL1(JA);
            } else {
                JH1 = (IP - 1) * MORBJ + IJKL1(JA);
                IX1 = IP;
            }
            IJKL2(JA) = IP;
            for (JB = 1; JB <= 4; ++JB) {
                for (IX = 1; IX <= 4; ++IX) {
                    IJKL3(IX) = IJKL2(IX);
                    IFLAG3(IX) = IFLAG2(IX);
                }
                IFLAG3(JB) = -IFLAG2(JB);
                if (IFLAG2(JB) == 1) {
                    MORBY = MORBJ;
                    FAC2 = 1.0e0;
                } else {
                    MORBY = MORBI;
                    FAC2 = -1.0e0;
                }
                for (JP = 1; JP <= MORBY; ++JP) {
                    if (IFLAG2(JB) == 1) {
                        JH2 = (IJKL2(JB) - 1) * MORBJ + JP;
                        IX2 = IJKL2(JB);
                    } else {
                        JH2 = (JP - 1) * MORBJ + IJKL2(JB);
                        IX2 = JP;
                    }
                    COMPHESS = 1;
                    if (BLKHESS && IX1 != IX2) COMPHESS = 0;
                    if (JH2 >= JH1 && COMPHESS) {
                        IJKL3(JB) = JP;
                        for (IX = 1; IX <= 4; ++IX) {
                            if (IFLAG3(IX) == 1) {
                                IJKL4(IX) = IJKL3(IX) + NOBADDI;
                            } else {
                                IJKL4(IX) = IJKL3(IX) + NOBADDJ;
                            }
                        }
                        IJG = IJ00(IJKL4(1), IJKL4(2));
                        KLG = IJ00(IJKL4(3), IJKL4(4));
                        IJKLG = IJ00(IJG, KLG);
                        JH12 = IJ00(JH1, JH2);
                        HESS(JH12) = HESS(JH12) + D2AIJKL * FAC1 * FAC2 * G(IJKLG);
                        if (IFLAG1(2) != IFLAG1(3)) {
                            IKG = IJ00(IJKL4(1), IJKL4(4));
                            JLG = IJ00(IJKL4(2), IJKL4(3));
                            IKJLG = IJ00(IKG, JLG);
                            HESS(JH12) = HESS(JH12) - 0.5e0 * D2AIJKL * FAC1 * FAC2 * G(IKJLG);
                        }
                    }
                }
            }
        }
    }
    return;
}

void HESSVIR(i64& __restrict__ MORBI, i64& __restrict__ MORBJ, i64& __restrict__ NOBADDI, i64& __restrict__ NOBADDJ, double& __restrict__ D2AIJKL, i64* __restrict__ IJKL1_p, i64* __restrict__ IFLAG1_p, i64& __restrict__ IOPTION, double* __restrict__ HESS_p, double* __restrict__ G_p) {
    FArr<i64, 1> ID(cb_IDD.ID, 100000L);
    FArr<i64, 1> IJKL1(IJKL1_p, 4);
    FArr<i64, 1> IFLAG1(IFLAG1_p, 4);
    FArr<double, 1> HESS(HESS_p, Dim(1, 0));
    FArr<double, 1> G(G_p, Dim(1, 0));
    i64 IJKL2_s[4];
    FArr<i64, 1> IJKL2(IJKL2_s, 4);
    i64 IJKL3_s[4];
    FArr<i64, 1> IJKL3(IJKL3_s, 4);
    i64 IFLAG2_s[4];
    FArr<i64, 1> IFLAG2(IFLAG2_s, 4);
    i64 IFLAG3_s[4];
    FArr<i64, 1> IFLAG3(IFLAG3_s, 4);
    i64 IJKL4_s[4];
    FArr<i64, 1> IJKL4(IJKL4_s, 4);
    lgc BLKHESS{};
    lgc COMPHESS{};
    i64 JA{};
    i64 IX{};
    double FAC1{};
    i64 MORBX{};
    i64 IP{};
    i64 JH1{};
    i64 IX1{};
    i64 JB{};
    i64 MORBY{};
    double FAC2{};
    i64 JP{};
    i64 JH2{};
    i64 IX2{};
    i64 IJG{};
    i64 KLG{};
    i64 IJKLG{};
    i64 JH12{};
    BLKHESS = 0;
    if (IOPTION == 0) BLKHESS = 1;
    for (JA = 1; JA <= 4; ++JA) {
        for (IX = 1; IX <= 4; ++IX) {
            IFLAG2(IX) = IFLAG1(IX);
            IJKL2(IX) = IJKL1(IX);
        }
        IFLAG2(JA) = -IFLAG1(JA);
        FAC1 = 1.0e0;
        MORBX = MORBJ;
        for (IP = 1; IP <= MORBX; ++IP) {
            JH1 = (IJKL1(JA) - 1) * MORBJ + IP;
            IX1 = IP;
            IJKL2(JA) = IP;
            for (JB = 1; JB <= 4; ++JB) {
                for (IX = 1; IX <= 4; ++IX) {
                    IJKL3(IX) = IJKL2(IX);
                    IFLAG3(IX) = IFLAG2(IX);
                }
                IFLAG3(JB) = -IFLAG2(JB);
                if (IFLAG2(JB) == 1) {
                    MORBY = MORBJ;
                    FAC2 = 1.0e0;
                } else {
                    MORBY = MORBI;
                    FAC2 = -1.0e0;
                }
                for (JP = 1; JP <= MORBY; ++JP) {
                    if (IFLAG2(JB) == 1) {
                        JH2 = (IJKL2(JB) - 1) * MORBJ + JP;
                        IX2 = JP;
                    } else {
                        JH2 = (JP - 1) * MORBJ + IJKL2(JB);
                        IX2 = IJKL2(JB);
                    }
                    COMPHESS = 1;
                    if (BLKHESS && IX1 != IX2) COMPHESS = 0;
                    if (JH2 >= JH1 && COMPHESS) {
                        IJKL3(JB) = JP;
                        for (IX = 1; IX <= 4; ++IX) {
                            if (IFLAG3(IX) == 1) {
                                IJKL4(IX) = IJKL3(IX) + NOBADDI;
                            } else {
                                IJKL4(IX) = IJKL3(IX) + NOBADDJ;
                            }
                        }
                        IJG = IJ01(IJKL4(1), IJKL4(2));
                        KLG = IJ01(IJKL4(3), IJKL4(4));
                        if (IJG >= KLG) {
                            IJKLG = ID(IJG) + KLG;
                        } else {
                            IJKLG = ID(KLG) + IJG;
                        }
                        JH12 = IJ00(JH1, JH2);
                        HESS(JH12) = HESS(JH12) + D2AIJKL * FAC1 * FAC2 * G(IJKLG);
                    }
                }
            }
        }
    }
    return;
}
