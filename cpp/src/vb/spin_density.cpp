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

// Spin density
// Translated from vb2000.f by tools/f2cpp (direct translation, Fortran names and
// semantics preserved).  Routines: SPDEN, PERINI, PERGEN0, DLAMD0, FINDALLGRAPH, SPDATM
#include "vb2000_decl.hpp"

void SPDEN(i64& __restrict__ N, i64& __restrict__ NS, i64& __restrict__ NSTR, double* __restrict__ S_p, i64& __restrict__ NORB, i64* __restrict__ NVBSTR_p, double* __restrict__ CSTR_p, double* __restrict__ SDMATR_p) {
    FArr<i64, 1> NFAC0(cb_NFACT.NFAC0, 20);
    FArr<i64, 1> NFACX(cb_NFACT.NFAC, 20);
    FArr<double, 1> S(S_p, Dim(1, 0));
    FArr<i64, 2> NVBSTR(NVBSTR_p, N, NSTR);
    FArr<double, 1> CSTR(CSTR_p, NSTR);
    FArr<double, 1> SDMATR(SDMATR_p, Dim(1, 0));
    i64 NA_s[20];
    FArr<i64, 1> NA(NA_s, 20);
    i64 NB_s[20];
    FArr<i64, 1> NB(NB_s, 20);
    i64 NGRAPH_s[120];
    FArr<i64, 2> NGRAPH(NGRAPH_s, 3, 40);
    i64 NG2_s[40];
    FArr<i64, 1> NG2(NG2_s, 40);
    i64 NG3_s[40];
    FArr<i64, 1> NG3(NG3_s, 40);
    i64 I_{};
    double SUM{};
    double SDSUM{};
    i64 N10{};
    i64 NFAC10{};
    i64 IDX0{};
    i64 IDX{};
    double D11{};
    i64 IA{};
    i64 IB{};
    double PROD{};
    i64 K{};
    i64 NAK{};
    i64 NBK{};
    i64 NABK{};
    i64 J{};
    i64 IJ{};
    if (NORB * (NORB + 1) / 2 > 33334L) ABORT0(lit("SPDEN00001"));
    for (I_ = 1; I_ <= NORB * (NORB + 1) / 2; ++I_) {
        SDMATR(I_) = 0.0e0;
    }
    PERINI(N);
    for (I_ = 1; I_ <= 20; ++I_) {
        NA(I_) = I_;
    }
    SUM = 0.0e0;
    SDSUM = 0.0e0;
    N10 = N;
    if (N > 10) {
        N10 = 10;
    }
    NFAC10 = 1;
    for (I_ = 11; I_ <= N; ++I_) {
        NFAC10 = NFAC10 * I_;
    }
    for (IDX0 = 1; IDX0 <= NFAC10; ++IDX0) {
        { const i64 hi378_ = NFACX(N10);
          for (IDX = 1; IDX <= hi378_; ++IDX) {
            for (I_ = 1; I_ <= N; ++I_) {
                NB(I_) = I_;
            }
            PERGEN0(N, IDX0, IDX, NB.ptr());
            DLAMD0(N, NS, NA.ptr(), NB.ptr(), D11, NGRAPH.ptr());
            for (I_ = 1; I_ <= N; ++I_) {
                NG2(I_) = NGRAPH(2, NB(I_));
                NG3(I_) = NGRAPH(3, NB(I_));
            }
            for (IA = 1; IA <= NSTR; ++IA) {
                for (IB = 1; IB <= IA; ++IB) {
                    PROD = D11 * CSTR(IA) * CSTR(IB);
                    if (IA != IB) PROD = PROD + PROD;
                    for (K = 1; K <= N; ++K) {
                        NAK = NVBSTR(K, IA);
                        NBK = NVBSTR(NB(K), IB);
                        if (NAK >= NBK) {
                            NABK = NAK * (NAK - 1) / 2 + NBK;
                        } else {
                            NABK = NBK * (NBK - 1) / 2 + NAK;
                        }
                        PROD = PROD * S(NABK);
                    }
                    SUM = SUM + PROD;
                    for (K = 1; K <= N; ++K) {
                        if (NG2(K) == 1) {
                            SDSUM = SDSUM + PROD * double(NG3(K));
                        }
                    }
                    for (K = 1; K <= N; ++K) {
                        NAK = NVBSTR(K, IA);
                        NBK = NVBSTR(NB(K), IB);
                        if (NAK >= NBK) {
                            NABK = NAK * (NAK - 1) / 2 + NBK;
                        } else {
                            NABK = NBK * (NBK - 1) / 2 + NAK;
                        }
                        if (f_abs(S(NABK)) > 0.00000001e0 && NG2(K) == 1) {
                            SDMATR(NABK) = SDMATR(NABK) + double(NG3(K)) * PROD / S(NABK);
                        }
                    }
                }
            }
        }
        }
    }
    SDSUM = SDSUM / SUM;
    SDSUM = 0.0e0;
    for (I_ = 1; I_ <= NORB; ++I_) {
        for (J = 1; J <= I_; ++J) {
            IJ = I_ * (I_ - 1) / 2 + J;
            SDSUM = SDSUM + SDMATR(IJ) * S(IJ);
            if (I_ != J) SDMATR(IJ) = SDMATR(IJ) * 0.5e0;
        }
    }
    SDSUM = SDSUM / SUM;
    return;
}

void PERINI(i64& __restrict__ N) {
    FArr<i64, 1> NFAC0(cb_NFACT.NFAC0, 20);
    FArr<i64, 1> NFAC(cb_NFACT.NFAC, 20);
    i64 I_{};
    if (N > 20) ABORT0(lit("PERINI0001"));
    NFAC(1) = 1;
    for (I_ = 2; I_ <= 12; ++I_) {
        NFAC(I_) = NFAC(I_ - 1) * I_;
    }
    NFAC0(10) = 1;
    for (I_ = 11; I_ <= 16; ++I_) {
        NFAC0(I_) = I_ * NFAC0(I_ - 1);
    }
    return;
}

void PERGEN0(i64& __restrict__ N, i64& __restrict__ IDX0, i64& __restrict__ IDX1, i64* __restrict__ NPER_p) {
    FArr<i64, 1> NFAC0(cb_NFACT.NFAC0, 20);
    FArr<i64, 1> NFACX(cb_NFACT.NFAC, 20);
    FArr<i64, 1> NPER(NPER_p, Dim(1, 0));
    i64 NP_s[20];
    FArr<i64, 1> NP(NP_s, 20);
    i64 N0{};
    i64 NREM{};
    i64 I_{};
    i64 NTMP{};
    N0 = 0;
    if (N > 10) N0 = N - 10;
    NREM = IDX0;
    for (I_ = 1; I_ <= N0; ++I_) {
        NP(I_) = (NREM - 1) / NFAC0(N - I_) + 1;
        NREM = NREM - NFAC0(N - I_) * (NP(I_) - 1);
    }
    NREM = IDX1;
    for (I_ = N0 + 1; I_ <= N - 1; ++I_) {
        NP(I_) = (NREM - 1) / NFACX(N - I_) + 1;
        NREM = NREM - NFACX(N - I_) * (NP(I_) - 1);
    }
    NP(N) = NREM;
    for (I_ = 1; I_ <= N; ++I_) {
        NTMP = NPER(I_);
        NPER(I_) = NPER(I_ - 1 + NP(I_));
        NPER(I_ - 1 + NP(I_)) = NTMP;
    }
    return;
}

void DLAMD0(i64& __restrict__ N, i64& __restrict__ K, i64* __restrict__ MA_p, i64* __restrict__ MB_p, double& __restrict__ D11, i64* __restrict__ NGRAPH_p) {
    constexpr i64 NOR = 40;
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    FArr<i64, 1> MA(MA_p, N);
    FArr<i64, 1> MB(MB_p, N);
    FArr<i64, 2> NGRAPH(NGRAPH_p, 3, 40);
    i64 IA_s[60];
    FArr<i64, 1> IA(IA_s, 60);
    i64 IB_s[60];
    FArr<i64, 1> IB(IB_s, 60);
    i64 NA_s[60];
    FArr<i64, 1> NA(NA_s, 60);
    i64 NB_s[60];
    FArr<i64, 1> NB(NB_s, 60);
    static i64 NPART_s[40];
    FArr<i64, 1> NPART(NPART_s, NOR);
    i64 NTEMP_s[40];
    FArr<i64, 1> NTEMP(NTEMP_s, NOR);
    i64 NFRAG{};
    i64 NSIZE{};
    double FACTOR{};
    i64 M{};
    i64 L{};
    i64 L2{};
    i64 LOOPS1{};
    i64 LOOPS2{};
    i64 NCC{};
    i64 I_{};
    i64 NI{};
    i64 NT{};
    i64 ILEFT{};
    i64 IRIGHT{};
    i64 NPIANT{};
    i64 NTA{};
    i64 IBA{};
    static bool data_done_ = false;
    if (!data_done_) {
        data_done_ = true;
        NPART.at0(0) = 2;
        NPART.at0(1) = 1;
        NPART.at0(2) = 4;
        NPART.at0(3) = 3;
        NPART.at0(4) = 6;
        NPART.at0(5) = 5;
        NPART.at0(6) = 8;
        NPART.at0(7) = 7;
        NPART.at0(8) = 10;
        NPART.at0(9) = 9;
        NPART.at0(10) = 12;
        NPART.at0(11) = 11;
        NPART.at0(12) = 14;
        NPART.at0(13) = 13;
        NPART.at0(14) = 16;
        NPART.at0(15) = 15;
        NPART.at0(16) = 18;
        NPART.at0(17) = 17;
        NPART.at0(18) = 20;
        NPART.at0(19) = 19;
        NPART.at0(20) = 22;
        NPART.at0(21) = 21;
        NPART.at0(22) = 24;
        NPART.at0(23) = 23;
        NPART.at0(24) = 26;
        NPART.at0(25) = 25;
        NPART.at0(26) = 28;
        NPART.at0(27) = 27;
        NPART.at0(28) = 30;
        NPART.at0(29) = 29;
        NPART.at0(30) = 32;
        NPART.at0(31) = 31;
        NPART.at0(32) = 34;
        NPART.at0(33) = 33;
        NPART.at0(34) = 36;
        NPART.at0(35) = 35;
        NPART.at0(36) = 38;
        NPART.at0(37) = 37;
        NPART.at0(38) = 40;
        NPART.at0(39) = 39;
    }
    NFRAG = 0;
    NSIZE = 0;
    FACTOR = 1.0e0;
    M = (N - K) / 2;
    L = M + K;
    L2 = L * 2;
    LOOPS1 = 0;
    LOOPS2 = 0;
    NCC = 0;
    for (I_ = 1; I_ <= K; ++I_) {
        NA(I_ + I_ - 1) = MA(N - K + I_);
        NB(I_ + I_ - 1) = MB(N - K + I_);
        NA(I_ + I_) = NOR + I_;
        NB(I_ + I_) = NOR + I_;
        IA(NA(I_ + I_ - 1)) = I_ + I_ - 1;
        IB(NB(I_ + I_ - 1)) = I_ + I_ - 1;
        IA(NA(I_ + I_)) = I_ + I_;
        IB(NB(I_ + I_)) = I_ + I_;
    }
    for (I_ = K + 1; I_ <= N; ++I_) {
        NA(K + I_) = MA(I_ - K);
        NB(K + I_) = MB(I_ - K);
        IA(NA(K + I_)) = K + I_;
        IB(NB(K + I_)) = K + I_;
    }
    L200:;
    for (I_ = 1; I_ <= L2; ++I_) {
        if (NA(I_) == 0) goto L300;
        NI = NA(I_);
        NT = NA(I_);
        goto L400;
        L300:;
    }
    goto L900;
    L400:;
    ILEFT = 0;
    IRIGHT = 0;
    L500:;
    NCC = NCC + 1;
    if (NT > NOR) ILEFT = 1;
    NSIZE = NSIZE + 1;
    NTEMP(NSIZE) = NA(IA(NT));
    NA(IA(NT)) = 0;
    NPIANT = NPART(IA(NT));
    NTA = NA(NPIANT);
    if (NTA > NOR) IRIGHT = 1;
    if (ILEFT * IRIGHT != 0) {
        D11 = 0.0e0;
        FACTOR = 0.0e0;
    }
    NSIZE = NSIZE + 1;
    NTEMP(NSIZE) = NA(NPIANT);
    NA(NPIANT) = 0;
    IBA = IB(NTA);
    NT = NB(NPART(IBA));
    if (NT == 0 || NCC > 100) {
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit("WRONG DATA IN DLAMBDA ROUTINE");
        }
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            for (i64 k_ = 0; k_ < MA.size(); ++k_) iow_ << MA.at0(k_);
        }
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            for (i64 k_ = 0; k_ < MB.size(); ++k_) iow_ << MB.at0(k_);
        }
        ABRTVB();
    }
    if (NT == NI) {
        if (ILEFT + IRIGHT > 0) {
            FINDALLGRAPH(NFRAG, NTEMP.ptr(), NSIZE, NGRAPH.ptr());
            LOOPS2 = LOOPS2 + 1;
            NSIZE = 0;
        } else {
            LOOPS1 = LOOPS1 + 1;
            FINDALLGRAPH(NFRAG, NTEMP.ptr(), NSIZE, NGRAPH.ptr());
            NSIZE = 0;
        }
        goto L200;
    } else {
        goto L500;
    }
    L900:;
    D11 = FACTOR * f_pow((-1), (LOOPS2 + LOOPS1 + L)) / f_pow((2.0e0), (M - LOOPS1));
    return;
}

void FINDALLGRAPH(i64& __restrict__ NFRAG, i64* __restrict__ NTEMP_p, i64& __restrict__ NSIZE, i64* __restrict__ NGRAPH_p) {
    constexpr i64 NOR = 40;
    FArr<i64, 1> NTEMP(NTEMP_p, Dim(1, 0));
    FArr<i64, 2> NGRAPH(NGRAPH_p, 3, Dim(1, 0));
    i64 NA_s[40];
    FArr<i64, 1> NA(NA_s, 40);
    i64 NCT{};
    i64 ICHAIN{};
    i64 I_{};
    i64 NX{};
    i64 IEO{};
    i64 IFAC{};
    i64 J{};
    NCT = 0;
    NA(1) = 0;
    ICHAIN = 0;
    for (I_ = 1; I_ <= NSIZE; ++I_) {
        if (NTEMP(I_) > NOR) {
            ICHAIN = 1;
        }
    }
    if (ICHAIN == 0) {
        NFRAG = NFRAG + 1;
        for (I_ = 1; I_ <= NSIZE; ++I_) {
            NGRAPH(1, NTEMP(I_)) = NFRAG;
            NGRAPH(2, NTEMP(I_)) = 2;
            NGRAPH(3, NTEMP(I_)) = 0;
        }
        return;
    }
    L100:;
    if (NTEMP(1) <= NOR) {
        NCT = NCT + 1;
        NX = NTEMP(1);
        for (I_ = 2; I_ <= NSIZE; ++I_) {
            NTEMP(I_ - 1) = NTEMP(I_);
        }
        NTEMP(NSIZE) = NX;
    }
    if (NTEMP(1) <= NOR && NCT < NSIZE) goto L100;
    NX = 0;
    for (I_ = 1; I_ <= NSIZE; ++I_) {
        if (NTEMP(I_) > NOR) {
            if (NX > 0) {
                IEO = NX - 2 * (NX / 2);
                IFAC = -1;
                for (J = 1; J <= NX; ++J) {
                    IFAC = -IFAC;
                    NGRAPH(1, NA(J)) = NFRAG;
                    NGRAPH(2, NA(J)) = IEO;
                    NGRAPH(3, NA(J)) = IFAC;
                }
            }
            NFRAG = NFRAG + 1;
            NX = 0;
        } else if (NTEMP(I_) <= NOR) {
            NX = NX + 1;
            NA(NX) = NTEMP(I_);
        }
    }
    if (NX > 0) {
        IEO = NX - 2 * (NX / 2);
        IFAC = -1;
        for (J = 1; J <= NX; ++J) {
            IFAC = -IFAC;
            NGRAPH(1, NA(J)) = NFRAG;
            NGRAPH(2, NA(J)) = IEO;
            NGRAPH(3, NA(J)) = IFAC;
        }
    }
    return;
}

void SPDATM(double* __restrict__ SDM_p, double* __restrict__ W_p) {
    constexpr i64 MAXCEN = 200;
    constexpr i64 MAXBFN = 1350;
    i64& IDENS = cb_DCUBE.IDENS;
    lgc& LDENS = cb_DCUBE.LDENS;
    lgc& LTOT = cb_DCUBE.LTOT;
    lgc& LGRP = cb_DCUBE.LGRP;
    lgc& LSD = cb_DCUBE.LSD;
    lgc& LGMS = cb_DCUBE.LGMS;
    lgc& LPRT = cb_DCUBE.LPRT;
    FStr DENFILE(cb_DCUBE2.DENFILE, 64);
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    i64& NATOM = cb_GENINF.NATOM;
    i64& NELE = cb_GENINF.NELE;
    i64& NSPIN = cb_GENINF.NSPIN;
    i64& NBASIS = cb_GENINF.NBASIS;
    FArr<i64, 1> NATNUM(cb_GENINF.NATNUM, MAXCEN);
    FArr<i64, 1> NATBAS(cb_GENINF.NATBAS, MAXCEN);
    double& ENREP = cb_GENINF.ENREP;
    FArr<double, 2> XYZ(cb_GENINF.XYZ, 3, MAXCEN);
    CArr<1> BFLABE(cb_GENINF.BFLABE, 12, MAXBFN);
    FStr BASNAME(cb_GENINF.BASNAME, 20);
    FArr<double, 1> SDM(SDM_p, Dim(1, 0));
    FArr<double, 1> W(W_p, Dim(1, 0));
    double SDATOM_s[200];
    FArr<double, 1> SDATOM(SDATOM_s, MAXCEN);
    i64 NBAS2A_s[4000];
    FArr<i64, 1> NBAS2A(NBAS2A_s, 4000);
    i64 MT{};
    i64 MMS{};
    i64 MMH{};
    i64 I_{};
    i64 IC{};
    i64 J{};
    i64 II{};
    i64 JJ{};
    double FACTOR{};
    double SDSUM{};
    static const char FMT_1000[] = "(/1X,\"SPIN DENSITY ON ATOMS\",/1X,\"---------------------\")";
    static const char FMT_1100[] = "(1X,\"ATOM      DENSITY\",/)";
    static const char FMT_1200[] = "(1X,I4,1X,F12.5)";
    static const char FMT_1300[] = "(1X,\"---------------------\",/)";
    MT = NBASIS;
    MMS = 1;
    MMH = MMS + NBASIS * (NBASIS + 1) / 2;
    READ1E(&W(MMS), &W(MMH));
    for (I_ = 1; I_ <= NATOM; ++I_) {
        SDATOM(I_) = 0.0e0;
    }
    IC = 0;
    for (I_ = 1; I_ <= NATOM; ++I_) {
        for (J = 1; J <= NATBAS(I_); ++J) {
            IC = IC + 1;
            NBAS2A(IC) = I_;
        }
    }
    IC = 0;
    for (I_ = 1; I_ <= NBASIS; ++I_) {
        II = NBAS2A(I_);
        for (J = 1; J <= I_; ++J) {
            JJ = NBAS2A(J);
            FACTOR = 1.0e0;
            if (I_ == J) FACTOR = 0.5e0;
            IC = IC + 1;
            SDATOM(II) = SDATOM(II) + SDM(IC) * W(MMS - 1 + IC) * FACTOR;
            SDATOM(JJ) = SDATOM(JJ) + SDM(IC) * W(MMS - 1 + IC) * FACTOR;
        }
    }
    if (LSD) {
        f_open(IDENS, OpenSpec().file(DENFILE).status(lit("UNKNOWN")).form(lit("UNFORMATTED")));
        {
            UOut iow_(IDENS, -1, nullptr);
            { i64 hi379_ = IC;
            for (I_ = 1; I_ <= hi379_; ++I_) {
                iow_ << SDM(I_);
            }
            }
        }
        f_close(IDENS, FStr());
    }
    {
        Out iow_(IOUTVB, FMT_1000, nullptr);
    }
    {
        Out iow_(IOUTVB, FMT_1100, nullptr);
    }
    SDSUM = 0.0e0;
    for (I_ = 1; I_ <= NATOM; ++I_) {
        SDSUM = SDSUM + SDATOM(I_);
        {
            Out iow_(IOUTVB, FMT_1200, nullptr);
            iow_ << I_;
            iow_ << SDATOM(I_);
        }
    }
    {
        Out iow_(IOUTVB, nullptr, nullptr);
    }
    {
        Out iow_(IOUTVB, FMT_1300, nullptr);
    }
    return;
}
