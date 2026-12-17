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

// Sector / direct-access file handling
// Translated from vb2000ints.f by tools/f2cpp (direct translation, Fortran names and
// semantics preserved).  Routines: SECINI, SECGET, SECSUM, REVIND, SECPUT, WHTPS, HONDER, WRT3M, READM, READQ, READS, WRT3, WRT3S, PRINT, MASTER, FMOVE, SEARCH, PUT, PUT2E, READQC, WRT3C, FMOVEC, PUTCX, GETCX, GET, VECSUM, SAXPY, ROPEN
#include "vb2000_decl.hpp"

void SECINI(i64& __restrict__ IBL, i64& __restrict__ NUM) {
    i64& NUM3 = *reinterpret_cast<i64*>(cb_SECTOR + 0);
    i64& IBLK3 = *reinterpret_cast<i64*>(cb_SECTOR + 8);
    FArr<i64, 1> IPOS(reinterpret_cast<i64*>(cb_SECTOR + 16), 24);
    FArr<i64, 1> ICLASS(reinterpret_cast<i64*>(cb_SECTOR + 208), 24);
    FArr<i64, 1> ILEN(reinterpret_cast<i64*>(cb_SECTOR + 400), 24);
    i64& MAXB = *reinterpret_cast<i64*>(cb_SECTOR + 592);
    i64& KBLKLA = *reinterpret_cast<i64*>(cb_SECTOR + 600);
    lgc& REVISE = *reinterpret_cast<lgc*>(cb_SECTOR + 608);
    static i64 M37{};
    i64 NW{};
    static bool data_done_ = false;
    if (!data_done_) {
        data_done_ = true;
        M37 = 37;
    }
    NUM3 = NUM;
    IBLK3 = IBL;
    SEARCH(IBLK3, NUM3);
    REVISE = 1;
    GET(reinterpret_cast<double*>(&IPOS(1)), NW, NUM3);
    if (NW != M37) HONDER(lv<i64>(61));
    return;
}

void SECGET(i64& __restrict__ MPOS, i64& __restrict__ MTYPE, i64& __restrict__ IBLOCK) {
    i64& NUM3 = *reinterpret_cast<i64*>(cb_SECTOR + 0);
    i64& IBLK3 = *reinterpret_cast<i64*>(cb_SECTOR + 8);
    FArr<i64, 1> IPOS(reinterpret_cast<i64*>(cb_SECTOR + 16), 24);
    FArr<i64, 1> ICLASS(reinterpret_cast<i64*>(cb_SECTOR + 208), 24);
    FArr<i64, 1> ILEN(reinterpret_cast<i64*>(cb_SECTOR + 400), 24);
    i64& MAXB = *reinterpret_cast<i64*>(cb_SECTOR + 592);
    i64& KBLKLA = *reinterpret_cast<i64*>(cb_SECTOR + 600);
    lgc& REVISE = *reinterpret_cast<lgc*>(cb_SECTOR + 608);
    static i64 M1{};
    static bool data_done_ = false;
    if (!data_done_) {
        data_done_ = true;
        M1 = 1;
    }
    if (MPOS < M1) HONDER(lv<i64>(63));
    if (IPOS(MPOS) < M1) HONDER(lv<i64>(64));
    if (MTYPE < M1) MTYPE = ICLASS(MPOS);
    if (ICLASS(MPOS) != MTYPE) HONDER(lv<i64>(65));
    IBLOCK = IPOS(MPOS) + IBLK3;
    return;
}

void SECSUM() {
    i64& NUM3 = *reinterpret_cast<i64*>(cb_SECTOR + 0);
    i64& IBLK3 = *reinterpret_cast<i64*>(cb_SECTOR + 8);
    FArr<i64, 1> IPOS(reinterpret_cast<i64*>(cb_SECTOR + 16), 24);
    FArr<i64, 1> ICLASS(reinterpret_cast<i64*>(cb_SECTOR + 208), 24);
    FArr<i64, 1> ILEN(reinterpret_cast<i64*>(cb_SECTOR + 400), 24);
    i64& MAXB = *reinterpret_cast<i64*>(cb_SECTOR + 592);
    i64& KBLKLA = *reinterpret_cast<i64*>(cb_SECTOR + 600);
    lgc& REVISE = *reinterpret_cast<lgc*>(cb_SECTOR + 608);
    CArr<1> IED((cb_DISCB + 0), 4, 256);
    i64 I_{};
    i64 M{};
    static const char FMT_30[] = "(//' *SUMMARY OF DUMPFILE ON ',A4,'AT BLOCK',I6/2H *,/' *CURRENT LENGTH=',I6,' BLOCKS'/2H *,/' *MAXIMUM LENGTH=',I6,' BLOCKS'/2H *,/' *SECTION TYPE BLOCK LENGTH')";
    static const char FMT_50[] = "(2H *,I7,I5,I6,I7)";
    {
        Out iow_(97, FMT_30, nullptr);
        iow_ << IED(NUM3);
        iow_ << IBLK3;
        iow_ << KBLKLA;
        iow_ << MAXB;
    }
    for (I_ = 1; I_ <= 24; ++I_) {
        { auto t405_ = IPOS(I_);
          if (t405_ < 0) goto L60; else if (t405_ == 0) goto L60; else goto L40; }
        L40:;
        M = IBLK3 + IPOS(I_);
        {
            Out iow_(97, FMT_50, nullptr);
            iow_ << I_;
            iow_ << ICLASS(I_);
            iow_ << M;
            iow_ << ILEN(I_);
        }
        L60:;
    }
    return;
}

void REVIND() {
    i64& NUM3 = *reinterpret_cast<i64*>(cb_SECTOR + 0);
    i64& IBLK3 = *reinterpret_cast<i64*>(cb_SECTOR + 8);
    FArr<i64, 1> IPOS(reinterpret_cast<i64*>(cb_SECTOR + 16), 24);
    FArr<i64, 1> ICLASS(reinterpret_cast<i64*>(cb_SECTOR + 208), 24);
    FArr<i64, 1> ILEN(reinterpret_cast<i64*>(cb_SECTOR + 400), 24);
    i64& MAXB = *reinterpret_cast<i64*>(cb_SECTOR + 592);
    i64& KBLKLA = *reinterpret_cast<i64*>(cb_SECTOR + 600);
    lgc& REVISE = *reinterpret_cast<lgc*>(cb_SECTOR + 608);
    static i64 M37{};
    static bool data_done_ = false;
    if (!data_done_) {
        data_done_ = true;
        M37 = 37;
    }
    if (REVISE) goto L70;
    SEARCH(IBLK3, NUM3);
    PUT(reinterpret_cast<double*>(&IPOS(1)), M37, NUM3);
    REVISE = 1;
    L70:;
    return;
}

void SECPUT(i64& __restrict__ MPOS, i64& __restrict__ MTYPE, i64& __restrict__ LENGTH, i64& __restrict__ IBLOCK) {
    i64& NUM3 = *reinterpret_cast<i64*>(cb_SECTOR + 0);
    i64& IBLK3 = *reinterpret_cast<i64*>(cb_SECTOR + 8);
    FArr<i64, 1> IPOS(reinterpret_cast<i64*>(cb_SECTOR + 16), 24);
    FArr<i64, 1> ICLASS(reinterpret_cast<i64*>(cb_SECTOR + 208), 24);
    FArr<i64, 1> ILEN(reinterpret_cast<i64*>(cb_SECTOR + 400), 24);
    i64& MAXB = *reinterpret_cast<i64*>(cb_SECTOR + 592);
    i64& KBLKLA = *reinterpret_cast<i64*>(cb_SECTOR + 600);
    lgc& REVISE = *reinterpret_cast<lgc*>(cb_SECTOR + 608);
    static i64 M1{};
    i64 M{};
    static bool data_done_ = false;
    if (!data_done_) {
        data_done_ = true;
        M1 = 1;
    }
    if (MPOS < M1) HONDER(lv<i64>(63));
    { auto t406_ = IPOS(MPOS);
      if (t406_ < 0) goto L90; else if (t406_ == 0) goto L90; else goto L100; }
    L90:;
    REVISE = 0;
    M = LENGTH + KBLKLA;
    if (M > MAXB) HONDER(lv<i64>(71));
    IBLOCK = KBLKLA + IBLK3;
    IPOS(MPOS) = KBLKLA;
    ICLASS(MPOS) = MTYPE;
    ILEN(MPOS) = LENGTH;
    KBLKLA = M;
    return;
    L100:;
    if (LENGTH > ILEN(MPOS)) HONDER(lv<i64>(72));
    if (MTYPE != ICLASS(MPOS)) REVISE = 0;
    ICLASS(MPOS) = MTYPE;
    IBLOCK = IPOS(MPOS) + IBLK3;
    return;
}

void WHTPS() {
    i64& IR = *reinterpret_cast<i64*>(cb_STREAM + 0);
    i64& IW = *reinterpret_cast<i64*>(cb_STREAM + 8);
    i64& ISEL = *reinterpret_cast<i64*>(cb_DISC + 0);
    i64& ISELR = *reinterpret_cast<i64*>(cb_DISC + 8);
    i64& ISELW = *reinterpret_cast<i64*>(cb_DISC + 16);
    i64& IREP = *reinterpret_cast<i64*>(cb_DISC + 24);
    i64& ICHEK = *reinterpret_cast<i64*>(cb_DISC + 32);
    FArr<i64, 1> IPOS(reinterpret_cast<i64*>(cb_DISC + 40), 16);
    FArr<i64, 1> IBLKSZ(reinterpret_cast<i64*>(cb_DISC + 168), 16);
    CArr<1> NAM((cb_DISCB + 0), 64, 16);
    char NAME_s[64];
    FStr NAME(NAME_s, 64);
    NAME.fill();
    i64 K{};
    i64 I_{};
    static const char FMT_40[] = "(/8X,'POSITIONED'/' DDNAME   AT BLOCK')";
    static const char FMT_70[] = "(1X,A40,8X,I5)";
    for (K = 1; K <= 16; ++K) {
        { auto t407_ = IPOS(K);
          if (t407_ < 0) goto L20; else if (t407_ == 0) goto L30; else goto L30; }
        L20:;
    }
    return;
    L30:;
    {
        Out iow_(IW, FMT_40, nullptr);
    }
    for (I_ = K; I_ <= 16; ++I_) {
        { auto t408_ = IPOS(I_);
          if (t408_ < 0) goto L60; else if (t408_ == 0) goto L50; else goto L50; }
        L50:;
        {
            Out iow_(IW, FMT_70, nullptr);
            iow_ << NAM(I_);
            iow_ << IPOS(I_);
        }
        L60:;
    }
    return;
}

void HONDER(i64& __restrict__ N) {
    i64& IR = *reinterpret_cast<i64*>(cb_STREAM + 0);
    i64& IW = *reinterpret_cast<i64*>(cb_STREAM + 8);
    i64& JREC = *reinterpret_cast<i64*>(cb_WORK + 0);
    i64& JUMP = *reinterpret_cast<i64*>(cb_WORK + 8);
    FArr<i64, 1> ISTRT(reinterpret_cast<i64*>(cb_WORK + 16), 40);
    FArr<i64, 1> INUMB(reinterpret_cast<i64*>(cb_WORK + 336), 40);
    i64& IWIDTH = *reinterpret_cast<i64*>(cb_WORK + 656);
    CArr<1> IA((cb_WORKB + 0), 1, 80);
    static char SPACE_s[1];
    FStr SPACE(SPACE_s, 1);
    static char Q_s[1];
    FStr Q(Q_s, 1);
    i64 K{};
    i64 I_{};
    static const char FMT_502[] = "(/1X,'------ HONDO error ',I4)";
    static const char FMT_501[] = "(' Current input line is')";
    static const char FMT_1[] = "(1X,80A1)";
    static const char FMT_1001[] = "(80A1)";
    static bool data_done_ = false;
    if (!data_done_) {
        data_done_ = true;
        SPACE.assign(lit(" "));
        Q.assign(lit("?"));
    }
    {
        Out iow_(IW, FMT_502, nullptr);
        iow_ << N;
    }
    {
        Out iow_(IW, FMT_501, nullptr);
    }
    {
        Out iow_(IW, FMT_1, nullptr);
        for (i64 k_ = 0; k_ < IA.size(); ++k_) iow_ << IA.at0(k_);
    }
    if (JREC == 0) K = 1;
    if (JREC > 0) K = ISTRT(JREC);
    if (JREC > JUMP) K = ISTRT(JUMP) + INUMB(JUMP) + 1;
    {
        Out iow_(IW, FMT_1001, nullptr);
        { i64 hi409_ = K;
        for (I_ = 1; I_ <= hi409_; ++I_) {
            iow_ << SPACE;
        }
        }
        iow_ << Q;
    }
    return;
}

void WRT3M(double* __restrict__ Q_p, i64& __restrict__ N, i64& __restrict__ M, i64& __restrict__ NMAX, i64& __restrict__ IBLK, i64& __restrict__ NUM3) {
    FArr<double, 1> A(reinterpret_cast<double*>(cb_BLKIN + 0), 511);
    FArr<double, 2> Q(Q_p, NMAX, M);
    static i64 M1{};
    static i64 M511{};
    i64 K{};
    i64 J{};
    i64 I_{};
    static bool data_done_ = false;
    if (!data_done_) {
        data_done_ = true;
        M1 = 1;
        M511 = 511;
    }
    {
        Out iow_(6, nullptr, nullptr);
        iow_ << lit("NUM3 = ");
        iow_ << NUM3;
    }
    SEARCH(IBLK, NUM3);
    K = M1;
    { const i64 hi410_ = M;
      for (J = 1; J <= hi410_; ++J) {
        { const i64 hi411_ = N;
          for (I_ = 1; I_ <= hi411_; ++I_) {
            A(K) = Q(I_, J);
            K = K + M1;
            if (K <= M511) goto L3;
            K = M1;
            PUT(A.ptr(), M511, NUM3);
            L3:;
        }
        }
    }
    }
    if (K > M1) PUT(A.ptr(), M511, NUM3);
    return;
}

void READM(double* __restrict__ Q_p, i64& __restrict__ N, i64& __restrict__ M, i64& __restrict__ NMAX, i64& __restrict__ IBLK, i64& __restrict__ NUM3) {
    FArr<double, 1> A(reinterpret_cast<double*>(cb_BLKIN + 0), 511);
    FArr<double, 2> Q(Q_p, NMAX, M);
    static i64 M1{};
    static i64 M511{};
    i64 NW{};
    i64 K{};
    i64 J{};
    i64 I_{};
    static bool data_done_ = false;
    if (!data_done_) {
        data_done_ = true;
        M1 = 1;
        M511 = 511;
    }
    SEARCH(IBLK, NUM3);
    GET(A.ptr(), NW, NUM3);
    K = M1;
    { const i64 hi412_ = M;
      for (J = 1; J <= hi412_; ++J) {
        { const i64 hi413_ = N;
          for (I_ = 1; I_ <= hi413_; ++I_) {
            Q(I_, J) = A(K);
            K = K + M1;
            if (K <= M511) goto L2;
            K = M1;
            GET(A.ptr(), NW, NUM3);
            L2:;
        }
        }
    }
    }
    return;
}

void READQ(double* __restrict__ Q_p, i64& __restrict__ NWORD, i64& __restrict__ IBLK, i64& __restrict__ NUM3) {
    FArr<double, 1> Q(Q_p, 1);
    i64 J{};
    i64 L{};
    SEARCH(IBLK, NUM3);
    J = 1;
    L10:;
    GET(&Q(J), L, NUM3);
    J = J + L;
    if (J <= NWORD) goto L10;
    return;
}

void READS(double* __restrict__ Q_p, i64& __restrict__ NWORD, i64& __restrict__ NUM3) {
    FArr<double, 1> Q(Q_p, 1);
    i64 J{};
    i64 L{};
    J = 1;
    L10:;
    GET(&Q(J), L, NUM3);
    J = J + L;
    if (J <= NWORD) goto L10;
    return;
}

void WRT3(double* __restrict__ Q_p, i64& __restrict__ NWORD, i64& __restrict__ IBLK, i64& __restrict__ NUM3) {
    FArr<double, 1> Q(Q_p, Dim(1, 0));
    i64 L{};
    i64 J{};
    i64 K{};
    SEARCH(IBLK, NUM3);
    L = 511;
    J = 1;
    K = NWORD;
    L10:;
    K = K - 511;
    { auto t414_ = K;
      if (t414_ < 0) goto L20; else if (t414_ == 0) goto L30; else goto L30; }
    L20:;
    L = K + 511;
    L30:;
    PUT(&Q(J), L, NUM3);
    J = J + 511;
    { auto t415_ = K;
      if (t415_ < 0) goto L40; else if (t415_ == 0) goto L40; else goto L10; }
    L40:;
    return;
}

void WRT3S(double* __restrict__ Q_p, i64& __restrict__ NWORD, i64& __restrict__ NUM3) {
    FArr<double, 1> Q(Q_p, Dim(1, 0));
    i64 L{};
    i64 J{};
    i64 K{};
    L = 511;
    J = 1;
    K = NWORD;
    L10:;
    K = K - 511;
    { auto t416_ = K;
      if (t416_ < 0) goto L20; else if (t416_ == 0) goto L30; else goto L30; }
    L20:;
    L = K + 511;
    L30:;
    PUT(&Q(J), L, NUM3);
    J = J + 511;
    { auto t417_ = K;
      if (t417_ < 0) goto L40; else if (t417_ == 0) goto L40; else goto L10; }
    L40:;
    return;
}

void PRINT(i64& __restrict__ N1, i64& __restrict__ N2, i64& __restrict__ IW) {
    constexpr i64 MAXCEN = 200;
    constexpr i64 MAXN3 = 600;
    constexpr i64 MAXEXP = 4400;
    constexpr i64 MAXBFN = 1350;
    constexpr i64 MAXSHL = 500;
    FArr<double, 1> T(reinterpret_cast<double*>(cb_SYMTRY + 0), 216);
    FArr<i64, 1> INVT(reinterpret_cast<i64*>(cb_SYMTRY + 1728), 24);
    FArr<i64, 2> ISO(reinterpret_cast<i64*>(cb_SYMTRY + 1920), MAXSHL, 24);
    i64& NT = *reinterpret_cast<i64*>(cb_SYMTRY + 97920);
    i64& NT2 = *reinterpret_cast<i64*>(cb_SYMTRY + 97928);
    FArr<double, 1> XX(reinterpret_cast<double*>(cb_SYMTRY + 97936), 21);
    i64& INDEX = *reinterpret_cast<i64*>(cb_SYMTRY + 98104);
    i64& NAXIS = *reinterpret_cast<i64*>(cb_SYMTRY + 98112);
    i64 NN_s[48];
    FArr<i64, 1> NN(NN_s, 48);
    i64 IMAX{};
    i64 IMIN{};
    i64 NJ{};
    i64 J{};
    i64 NI{};
    i64 I_{};
    static const char FMT_40[] = "(4X,4(3F10.5,2H *))";
    static const char FMT_50[] = "(/)";
    IMAX = N1 - 1;
    L10:;
    IMIN = IMAX + 1;
    IMAX = IMAX + 4;
    if (IMAX > N2) IMAX = N2;
    NJ = 9 * N1 - 8;
    for (J = 1; J <= 3; ++J) {
        NI = 0;
        for (I_ = IMIN; I_ <= IMAX; ++I_) {
            NN(I_) = NJ + NI;
            NI = NI + 9;
        }
        {
            Out iow_(IW, FMT_40, nullptr);
            { i64 hi418_ = IMAX;
            for (I_ = IMIN; I_ <= hi418_; ++I_) {
                iow_ << T(NN(I_));
                iow_ << T(NN(I_) + 1);
                iow_ << T(NN(I_) + 2);
            }
            }
        }
        NJ = NJ + 3;
    }
    {
        Out iow_(IW, FMT_50, nullptr);
    }
    if (IMAX < N2) goto L10;
    return;
}

void MASTER() {
    constexpr i64 MAXCEN = 200;
    constexpr i64 MAXN3 = 600;
    constexpr i64 MAXEXP = 4400;
    constexpr i64 MAXBFN = 1350;
    constexpr i64 MAXSHL = 500;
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
    lgc& LADAPT = *reinterpret_cast<lgc*>(cb_OPTNS + 48);
    lgc& LSKIP = *reinterpret_cast<lgc*>(cb_OPTNS + 56);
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
    static char TYPE_s[80];
    CArr<1> TYPE(TYPE_s, 8, 10);
    i64 I_{};
    static const char FMT_70[] = "(//////1X,80('-')/30X,'ALL FINISHED'/1X,80('-'))";
    static bool data_done_ = false;
    if (!data_done_) {
        data_done_ = true;
        TYPE.at0(0).assign(lit("HFSCF"));
        TYPE.at0(1).assign(lit("FINISH"));
        TYPE.at0(2).assign(lit("INTEGRAL"));
        TYPE.at0(3).assign(lit("SCF"));
        TYPE.at0(4).assign(lit("GRADIENT"));
        TYPE.at0(5).assign(lit("GRADONE"));
        TYPE.at0(6).assign(lit("OPTIMIZE"));
        TYPE.at0(7).assign(lit("FORCE"));
        TYPE.at0(8).assign(lit("PROPERTY"));
        TYPE.at0(9).assign(lit("        "));
    }
    INIT();
    L20:;
    START();
    for (I_ = 1; I_ <= 10; ++I_) {
        if ((fcmp(RUNTYP, TYPE(I_)) == 0)) goto L40;
    }
    HONDER(lv<i64>(15));
    L40:;
    switch (I_) {
        case 1: goto L50;
        case 2: goto L60;
        case 3: goto L80;
        case 4: goto L50;
        case 5: goto L50;
        case 6: goto L50;
        case 7: goto L50;
        case 8: goto L50;
        case 9: goto L50;
        case 10: goto L20;
        default: break;
    }
    L50:;
    {
        Out iow_(6, nullptr, nullptr);
        iow_ << lit("ONLY RUNTYP=INTEGRAL IS POSSIBLE");
    }
    f_stop();
    goto L20;
    L80:;
    INTEG();
    HELFEY();
    goto L20;
    L60:;
    {
        Out iow_(IW, FMT_70, nullptr);
    }
    return;
}

void FMOVE(double* __restrict__ A_p, double* __restrict__ B_p, i64& __restrict__ NWORD) {
    FArr<double, 1> A(A_p, Dim(1, 0));
    FArr<double, 1> B(B_p, Dim(1, 0));
    i64 I_{};
    for (I_ = 1; I_ <= NWORD; ++I_) {
        B(I_) = A(I_);
    }
    return;
}

void SEARCH(i64& __restrict__ IBLK, i64& __restrict__ IUNIT) {
    i64& ISEL = *reinterpret_cast<i64*>(cb_DISC + 0);
    i64& ISELR = *reinterpret_cast<i64*>(cb_DISC + 8);
    i64& ISELW = *reinterpret_cast<i64*>(cb_DISC + 16);
    i64& IREP = *reinterpret_cast<i64*>(cb_DISC + 24);
    i64& ICHECK = *reinterpret_cast<i64*>(cb_DISC + 32);
    FArr<i64, 1> IPOS(reinterpret_cast<i64*>(cb_DISC + 40), 16);
    FArr<i64, 1> IBLKSZ(reinterpret_cast<i64*>(cb_DISC + 168), 16);
    IPOS(IUNIT) = IBLK;
    return;
}

void PUT(double* __restrict__ C_p, i64& __restrict__ NWORD, i64& __restrict__ IUNIT) {
    FArr<double, 1> BUFF(reinterpret_cast<double*>(cb_BUFIN + 0), 511);
    i64& ISEL = *reinterpret_cast<i64*>(cb_DISC + 0);
    i64& ISELR = *reinterpret_cast<i64*>(cb_DISC + 8);
    i64& ISELW = *reinterpret_cast<i64*>(cb_DISC + 16);
    i64& IREP = *reinterpret_cast<i64*>(cb_DISC + 24);
    i64& ICHECK = *reinterpret_cast<i64*>(cb_DISC + 32);
    FArr<i64, 1> IPOS(reinterpret_cast<i64*>(cb_DISC + 40), 16);
    FArr<i64, 1> IBLKSZ(reinterpret_cast<i64*>(cb_DISC + 168), 16);
    FArr<double, 1> C(C_p, Dim(1, 0));
    i64 IPOSN{};
    i64 I_{};
    IPOSN = IPOS(IUNIT);
    FMOVE(C.ptr(), BUFF.ptr(), NWORD);
    if (IUNIT == 3) {
        {
            Out iow_(6, nullptr, nullptr);
            iow_ << lit("PUT:  NWORD=");
            iow_ << NWORD;
        }
    }
    {
        UOut iow_(IUNIT, IPOSN, nullptr);
        { i64 hi419_ = 511;
        for (I_ = 1; I_ <= hi419_; ++I_) {
            iow_ << BUFF(I_);
        }
        }
        iow_ << NWORD;
    }
    IPOS(IUNIT) = IPOSN + 1;
    return;
}

void PUT2E(double* __restrict__ G_p, i64* __restrict__ INDIJ_p, i64* __restrict__ INDKL_p, i64& __restrict__ NWORD, i64& __restrict__ LBUFF, i64& __restrict__ IUNIT) {
    FArr<double, 1> G(G_p, Dim(1, 0));
    FArr<i64, 1> INDIJ(INDIJ_p, Dim(1, 0));
    FArr<i64, 1> INDKL(INDKL_p, Dim(1, 0));
    i64 I_{};
    {
        UOut iow_(IUNIT, -1, nullptr);
        { i64 hi420_ = LBUFF;
        for (I_ = 1; I_ <= hi420_; ++I_) {
            iow_ << G(I_);
        }
        }
        { i64 hi421_ = LBUFF;
        for (I_ = 1; I_ <= hi421_; ++I_) {
            iow_ << INDIJ(I_);
        }
        }
        { i64 hi422_ = LBUFF;
        for (I_ = 1; I_ <= hi422_; ++I_) {
            iow_ << INDKL(I_);
        }
        }
        iow_ << NWORD;
    }
    return;
}

void READQC(char* Q_p, i64& __restrict__ NWORD, i64& __restrict__ IBLK, i64& __restrict__ NUM3) {
    CArr<1> Q(Q_p, 8, Dim(1, 0));
    i64 J{};
    i64 L{};
    SEARCH(IBLK, NUM3);
    J = 1;
    L10:;
    GETCX(Q(J).p, L, NUM3);
    J = J + L;
    if (J <= NWORD) goto L10;
    return;
}

void WRT3C(char* Q_p, i64& __restrict__ NWORD, i64& __restrict__ IBLK, i64& __restrict__ NUM3) {
    CArr<1> Q(Q_p, 8, Dim(1, 0));
    i64 L{};
    i64 J{};
    i64 K{};
    SEARCH(IBLK, NUM3);
    L = 127;
    J = 1;
    K = NWORD;
    L10:;
    K = K - 127;
    { auto t423_ = K;
      if (t423_ < 0) goto L20; else if (t423_ == 0) goto L30; else goto L30; }
    L20:;
    L = K + 127;
    L30:;
    PUTCX(Q(J).p, L, NUM3);
    J = J + 127;
    { auto t424_ = K;
      if (t424_ < 0) goto L40; else if (t424_ == 0) goto L40; else goto L10; }
    L40:;
    return;
}

void FMOVEC(char* A_p, char* B_p, i64& __restrict__ NWORD) {
    CArr<1> A(A_p, 8, Dim(1, 0));
    CArr<1> B(B_p, 8, Dim(1, 0));
    i64 I_{};
    for (I_ = 1; I_ <= NWORD; ++I_) {
        B(I_).assign(A(I_));
    }
    return;
}

void PUTCX(char* C_p, i64& __restrict__ NWORD, i64& __restrict__ IUNIT) {
    CArr<1> CUFF((cb_CUFIN + 0), 8, 127);
    i64& ISEL = *reinterpret_cast<i64*>(cb_DISC + 0);
    i64& ISELR = *reinterpret_cast<i64*>(cb_DISC + 8);
    i64& ISELW = *reinterpret_cast<i64*>(cb_DISC + 16);
    i64& IREP = *reinterpret_cast<i64*>(cb_DISC + 24);
    i64& ICHECK = *reinterpret_cast<i64*>(cb_DISC + 32);
    FArr<i64, 1> IPOS(reinterpret_cast<i64*>(cb_DISC + 40), 16);
    FArr<i64, 1> IBLKSZ(reinterpret_cast<i64*>(cb_DISC + 168), 16);
    CArr<1> C(C_p, 8, Dim(1, 0));
    i64 IPOSN{};
    i64 I_{};
    IPOSN = IPOS(IUNIT);
    FMOVEC(C.ptr(), CUFF.ptr(), NWORD);
    {
        UOut iow_(IUNIT, IPOSN, nullptr);
        { i64 hi425_ = 127;
        for (I_ = 1; I_ <= hi425_; ++I_) {
            iow_ << CUFF(I_);
        }
        }
        iow_ << NWORD;
    }
    IPOS(IUNIT) = IPOSN + 1;
    return;
}

void GETCX(char* C_p, i64& __restrict__ NWORD, i64& __restrict__ IUNIT) {
    CArr<1> CUFF((cb_CUFIN + 0), 8, 127);
    i64& ISEL = *reinterpret_cast<i64*>(cb_DISC + 0);
    i64& ISELR = *reinterpret_cast<i64*>(cb_DISC + 8);
    i64& ISELW = *reinterpret_cast<i64*>(cb_DISC + 16);
    i64& IREP = *reinterpret_cast<i64*>(cb_DISC + 24);
    i64& ICHECK = *reinterpret_cast<i64*>(cb_DISC + 32);
    FArr<i64, 1> IPOS(reinterpret_cast<i64*>(cb_DISC + 40), 16);
    FArr<i64, 1> IBLKSZ(reinterpret_cast<i64*>(cb_DISC + 168), 16);
    CArr<1> C(C_p, 8, Dim(1, 0));
    i64 IPOSN{};
    i64 I_{};
    IPOSN = IPOS(IUNIT);
    {
        UIn ior_(IUNIT, IPOSN, nullptr);
        { i64 hi426_ = 127;
        for (I_ = 1; I_ <= hi426_; ++I_) {
            ior_ >> CUFF(I_);
        }
        }
        ior_ >> NWORD;
    }
    FMOVEC(CUFF.ptr(), C.ptr(), NWORD);
    IPOS(IUNIT) = IPOSN + 1;
    return;
}

void GET(double* __restrict__ C_p, i64& __restrict__ NWORD, i64& __restrict__ IUNIT) {
    FArr<double, 1> BUFF(reinterpret_cast<double*>(cb_BUFIN + 0), 511);
    i64& ISEL = *reinterpret_cast<i64*>(cb_DISC + 0);
    i64& ISELR = *reinterpret_cast<i64*>(cb_DISC + 8);
    i64& ISELW = *reinterpret_cast<i64*>(cb_DISC + 16);
    i64& IREP = *reinterpret_cast<i64*>(cb_DISC + 24);
    i64& ICHECK = *reinterpret_cast<i64*>(cb_DISC + 32);
    FArr<i64, 1> IPOS(reinterpret_cast<i64*>(cb_DISC + 40), 16);
    FArr<i64, 1> IBLKSZ(reinterpret_cast<i64*>(cb_DISC + 168), 16);
    FArr<double, 1> C(C_p, Dim(1, 0));
    i64 IPOSN{};
    i64 I_{};
    IPOSN = IPOS(IUNIT);
    {
        UIn ior_(IUNIT, IPOSN, nullptr);
        { i64 hi427_ = 511;
        for (I_ = 1; I_ <= hi427_; ++I_) {
            ior_ >> BUFF(I_);
        }
        }
        ior_ >> NWORD;
    }
    FMOVE(BUFF.ptr(), C.ptr(), NWORD);
    IPOS(IUNIT) = IPOSN + 1;
    return;
}

double VECSUM(double* __restrict__ A_p, double* __restrict__ B_p, i64& __restrict__ N) {
    FArr<double, 1> A(A_p, Dim(1, 0));
    FArr<double, 1> B(B_p, Dim(1, 0));
    double result_{};
    i64 I_{};
    result_ = 0.0e0;
    for (I_ = 1; I_ <= N; ++I_) {
        result_ = result_ + A(I_) * B(I_);
    }
    return result_;
    return result_;
}

void SAXPY(i64& __restrict__ N, double& __restrict__ SA, double* __restrict__ SX_p, double* __restrict__ SY_p) {
    FArr<double, 1> SX(SX_p, Dim(1, 0));
    FArr<double, 1> SY(SY_p, Dim(1, 0));
    i64 I_{};
    if (N <= 0 || SA == 0) return;
    for (I_ = 1; I_ <= N; ++I_) {
        SY(I_) = SA * SX(I_) + SY(I_);
    }
    return;
}

void ROPEN() {
    constexpr i64 MAXB = 1350;
    constexpr i64 NEXTRA = 20;
    constexpr i64 MAXEXT = MAXB + NEXTRA;
    constexpr i64 MAXGRP = 49;
    i64& ISEL = *reinterpret_cast<i64*>(cb_DISC + 0);
    i64& ISELR = *reinterpret_cast<i64*>(cb_DISC + 8);
    i64& ISELW = *reinterpret_cast<i64*>(cb_DISC + 16);
    i64& IREP = *reinterpret_cast<i64*>(cb_DISC + 24);
    i64& ICHECK = *reinterpret_cast<i64*>(cb_DISC + 32);
    FArr<i64, 1> IPOS(reinterpret_cast<i64*>(cb_DISC + 40), 16);
    FArr<i64, 1> IBLKSZ(reinterpret_cast<i64*>(cb_DISC + 168), 16);
    CArr<1> NAM((cb_DISCB + 0), 64, 16);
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
    char NAME_s[64];
    FStr NAME(NAME_s, 64);
    NAME.fill();
    if (ISEL == 4) goto L10;
    goto L500;
    L10:;
    NAME.assign(NAM(ISEL));
    if (IPNT > 1) {
        f_close(ISEL, FStr());
        f_open(ISEL, OpenSpec().file(NAME).status(lit("OLD")).access(lit("DIRECT")).form(lit("UNFORMATTED")).recl(4096));
    } else {
        f_open(ISEL, OpenSpec().file(NAME).status(lit("UNKNOWN")).access(lit("DIRECT")).form(lit("UNFORMATTED")).recl(4096));
    }
    IPOS(ISEL) = 0;
    L500:;
    return;
}
