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

// Spin-coupling structure symmetry generation
// Translated from vb2000.f by tools/f2cpp (direct translation, Fortran names and
// semantics preserved).  Routines: GSYMBO, BTSORT, TRNODE, BTYPE, KBTDIFF, IBTDIFF, GSYM00, GSYM01, GSYM02, GSYM03, GSYM04, STDFOM, YANGHUI, NCOMBI
#include "vb2000_decl.hpp"

void GSYMBO(i64& __restrict__ N, i64& __restrict__ NS, i64* __restrict__ NASTR_p, i64& __restrict__ NSTR, i64* __restrict__ KTNODE_p, i64& __restrict__ NODES, i64& __restrict__ IDERANK, i64& __restrict__ MAXNODE) {
    FArr<i64, 2> NASTR(NASTR_p, N, Dim(1, 0));
    FArr<i64, 1> KTNODE(KTNODE_p, Dim(1, 0));
    i64 NWK{};
    i64 K{};
    i64 I_{};
    i64 NSET{};
    i64 NK{};
    std::vector<i64> NW_v;
    FArr<i64, 1> NW(nullptr, Dim(1,0));
    std::vector<i64> NPATN_v;
    FArr<i64, 1> NPATN(nullptr, Dim(1,0));
    i64 MAXNWK{};
    i64 IER{};
    MAXNWK = 0;
    for (K = 1; K <= IDERANK + 2; ++K) {
        MAXNWK = MAXNWK + NCOMBI(N, K);
    }
    MAXNWK = MAXNWK * (N + 5) * NSTR + 1;
    try {
        NW_v.assign((MAXNWK), i64());
        NW = FArr<i64, 1>(NW_v.data(), MAXNWK);
        NPATN_v.assign((MAXNWK), i64());
        NPATN = FArr<i64, 1>(NPATN_v.data(), MAXNWK);
        IER = 0;
    } catch (std::bad_alloc&) {
        IER = 1;
    }
    if (IER != 0) {
        {
            Out iow_(6, nullptr, nullptr);
            iow_ << lit(" ALLOCATION FAILED. MAXNWK=");
            iow_ << MAXNWK;
            iow_ << lit("ERROR=");
            iow_ << IER;
        }
        ABORT0(lit("GSYMBO01  "));
    }
    NWK = 1;
    { const i64 hi184_ = IDERANK + 2;
      for (K = 1; K <= hi184_; ++K) {
        if (K > N) break;
        NK = NCOMBI(N, K);
        { const i64 hi185_ = NSTR;
          for (I_ = 1; I_ <= hi185_; ++I_) {
            if (K == 0) GSYM00(N, NS, &NASTR(1, I_), &NPATN(NWK), I_);
            if (K == 1) GSYM01(N, NS, lv<i64>(1), &NASTR(1, I_), &NPATN(NWK), I_);
            if (K == 2) GSYM02(N, NS, lv<i64>(2), &NASTR(1, I_), &NPATN(NWK), I_);
            if (K == 3) GSYM03(N, NS, lv<i64>(3), &NASTR(1, I_), &NPATN(NWK), I_);
            if (K == 4) GSYM04(N, NS, lv<i64>(4), &NASTR(1, I_), &NPATN(NWK), I_);
            NWK = NWK + NK * (N + 5);
        }
        }
    }
    }
    NSET = NWK / (N + 5);
    BTSORT(N, NS, NSET, NPATN.ptr(), NW.ptr(), KTNODE.ptr(), NODES, MAXNODE);
    NW_v.clear(); NW_v.shrink_to_fit(); NW = FArr<i64, 1>(nullptr, Dim(1,0));
    NPATN_v.clear(); NPATN_v.shrink_to_fit(); NPATN = FArr<i64, 1>(nullptr, Dim(1,0));
    IER = 0;
    if (IER != 0) {
        {
            Out iow_(6, nullptr, nullptr);
            iow_ << lit(" DEALLOCATION FAILED. ERROR=");
            iow_ << IER;
        }
        ABORT0(lit("GSYMBO02  "));
    }
    return;
}

void BTSORT(i64& __restrict__ N, i64& __restrict__ NS, i64& __restrict__ NSET, i64* __restrict__ NPATN_p, i64* __restrict__ NW_p, i64* __restrict__ KTNODE_p, i64& __restrict__ NODES, i64& __restrict__ MAXNODE) {
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    FArr<i64, 2> NPATN(NPATN_p, N + 5, Dim(1, 0));
    FArr<i64, 2> NW(NW_p, N, Dim(1, 0));
    FArr<i64, 2> KTNODE(KTNODE_p, 5, Dim(1, 0));
    i64 NWK_s[100];
    FArr<i64, 1> NWK(NWK_s, 100);
    i64 J{};
    i64 NMJ{};
    i64 IFLAG{};
    i64 I_{};
    i64 L{};
    i64 KR{};
    i64 KCOUNT{};
    i64 KDIFF{};
    J = NSET;
    L5:;
    if (J <= 1) goto L20;
    J = J / 2;
    NMJ = NSET - J;
    L8:;
    IFLAG = 0;
    for (I_ = 1; I_ <= NMJ; ++I_) {
        L = I_ + J;
        if (IBTDIFF(&NPATN(1, I_), &NPATN(1, L), N) <= 0) goto L10;
        INTEQU(NWK.ptr(), &NPATN(1, I_), lv<i64>(N + 5));
        INTEQU(&NPATN(1, I_), &NPATN(1, L), lv<i64>(N + 5));
        INTEQU(&NPATN(1, L), NWK.ptr(), lv<i64>(N + 5));
        IFLAG = 1;
        L10:;
    }
    if (IFLAG == 1) goto L8;
    goto L5;
    L20:;
    for (KR = N; KR >= 1; --KR) {
        KCOUNT = 1;
        NW(KR, 1) = KCOUNT;
        for (I_ = 1; I_ <= NSET - 1; ++I_) {
            KDIFF = KBTDIFF(&NPATN(1, I_), &NPATN(1, I_ + 1), N, KR);
            if (KDIFF == 0) {
                NW(KR, I_ + 1) = KCOUNT;
            } else if (KDIFF < 0) {
                KCOUNT = KCOUNT + 1;
                NW(KR, I_ + 1) = KCOUNT;
            } else {
                {
                    Out iow_(IOUTVB, nullptr, nullptr);
                    iow_ << lit("WRONG RESULTS");
                }
            }
        }
    }
    TRNODE(NPATN.ptr(), NW.ptr(), NSET, N, NS, KTNODE.ptr(), NODES, MAXNODE);
    return;
}

void TRNODE(i64* __restrict__ NPATN_p, i64* __restrict__ NW_p, i64& __restrict__ NGRP, i64& __restrict__ N, i64& __restrict__ NS, i64* __restrict__ KTNODE_p, i64& __restrict__ NODES, i64& __restrict__ MAXNODE) {
    i64& NPK1 = cb_AGCODE.NPK1;
    i64& NPK2 = cb_AGCODE.NPK2;
    i64& NPK3 = cb_AGCODE.NPK3;
    FArr<i64, 2> NPATN(NPATN_p, N + 5, Dim(1, 0));
    FArr<i64, 2> NW(NW_p, N, Dim(1, 0));
    FArr<i64, 2> KTNODE(KTNODE_p, 5, Dim(1, 0));
    i64 NWK_s[100];
    FArr<i64, 1> NWK(NWK_s, 100);
    i64 LPW_s[6];
    FArr<i64, 1> LPW(LPW_s, 6);
    i64 I_{};
    i64 K{};
    i64 KRANK{};
    i64 NI{};
    i64 NPARITY{};
    i64 IDCHID{};
    i64 IDTHIS{};
    i64 NSH{};
    i64 NBH{};
    i64 NPA{};
    i64 NSL{};
    i64 NBL{};
    i64 IRANKL{};
    i64 IRANKH{};
    i64 IDEN{};
    i64 N2{};
    i64 IA{};
    i64 IB{};
    i64 IC{};
    i64 ID{};
    i64 IABCD{};
    i64 ITYPE{};
    for (I_ = 1; I_ <= N; ++I_) {
        NWK(I_) = 0;
    }
    NODES = 0;
    { const i64 hi186_ = NGRP;
      for (K = 1; K <= hi186_; ++K) {
        KRANK = NPATN(N + 5, K);
        { const i64 hi187_ = N;
          for (I_ = 1; I_ <= hi187_; ++I_) {
            NI = N - I_ + 1;
            NPARITY = 1;
            IDCHID = 1;
            IDTHIS = 0;
            BTYPE(&NPATN(1, K), N, lv<i64>(NI - 1), NSH, NBH, NPA);
            BTYPE(&NPATN(1, K), N, NI, NSL, NBL, NPA);
            if (NI <= N) IDTHIS = NW(NI, K);
            if (NI > 1) IDCHID = NW(NI - 1, K);
            IRANKL = I_ - 1;
            IRANKH = I_;
            IDEN = 0;
            if (NI == KRANK) {
                IDEN = 1;
                IRANKH = N;
                NSH = NS;
                NBH = 0;
                N2 = f_mod(NPATN(N + 3, K), 2);
                if (N2 == 1) NPARITY = -1;
                if (KRANK == 4) {
                    IA = NPATN(1, K);
                    IB = NPATN(2, K);
                    IC = NPATN(3, K);
                    ID = NPATN(4, K);
                    IABCD = IA + IB * NPK1 + IC * NPK2 + ID * NPK3;
                }
                if (KRANK == 3) {
                    IA = NPATN(1, K);
                    IB = NPATN(2, K);
                    IC = NPATN(3, K);
                    IABCD = IA + IB * NPK1 + IC * NPK2;
                }
                if (KRANK == 2) {
                    IA = NPATN(1, K);
                    IB = NPATN(2, K);
                    IABCD = IA + IB * NPK1;
                }
                if (KRANK == 1) {
                    IA = NPATN(1, K);
                    IABCD = IA;
                }
                IDTHIS = NPATN(N + 4, K);
            } else {
                if (IDTHIS <= NWK(I_)) goto L200;
                IABCD = NPATN(NI, K);
            }
            NODES = NODES + 1;
            if (NODES > MAXNODE) {
                {
                    Out iow_(6, nullptr, nullptr);
                    iow_ << lit(" NODES=");
                    iow_ << NODES;
                }
                ABORT0(lit("TRNODE01  "));
            }
            LPW(1) = IRANKL;
            LPW(4) = IRANKH;
            LPW(2) = NSL;
            LPW(3) = NBL;
            LPW(5) = NSH;
            LPW(6) = NBH;
            if (IRANKH >= N) IDTHIS = NPATN(N + 4, K);
            LOOKUP(LPW.ptr(), ITYPE);
            KTNODE(1, NODES) = IABCD;
            KTNODE(2, NODES) = ITYPE;
            KTNODE(3, NODES) = IDTHIS * NPARITY;
            KTNODE(4, NODES) = IDCHID;
            KTNODE(5, NODES) = IDEN;
            if (IDEN == 1) goto L100;
            NWK(I_) = IDTHIS;
            L200:;
        }
        }
        L100:;
    }
    }
    return;
}

void BTYPE(i64* __restrict__ NPATN_p, i64& __restrict__ N, i64& __restrict__ K, i64& __restrict__ NSA, i64& __restrict__ NBA, i64& __restrict__ NPA) {
    FArr<i64, 1> NPATN(NPATN_p, N + 5);
    i64 NUPSA{};
    i64 NUPBA{};
    i64 LRNKA{};
    NUPSA = NPATN(N + 1);
    NUPBA = NPATN(N + 2);
    LRNKA = NPATN(N + 5);
    NSA = NUPSA;
    NBA = NUPBA;
    NPA = (N - K - NSA - NBA) / 2;
    if (K <= LRNKA) return;
    NBA = N - K - ((N - K) / 2) * 2;
    if (K <= LRNKA + NUPSA) {
        NSA = LRNKA + NUPSA - K;
        NBA = NUPBA;
    } else if (K <= LRNKA + NUPSA + NUPBA) {
        NBA = LRNKA + NUPSA + NUPBA - K;
        NSA = 0;
    } else {
        NSA = 0;
    }
    NPA = (N - K - NSA - NBA) / 2;
    return;
}

i64 KBTDIFF(i64* __restrict__ NPATNA_p, i64* __restrict__ NPATNB_p, i64& __restrict__ N, i64& __restrict__ KR) {
    FArr<i64, 1> NPATNA(NPATNA_p, N + 5);
    FArr<i64, 1> NPATNB(NPATNB_p, N + 5);
    i64 result_{};
    i64 NUPSA{};
    i64 NUPBA{};
    i64 LRNKA{};
    i64 NUPSB{};
    i64 NUPBB{};
    i64 LRNKB{};
    i64 K{};
    i64 NUPBAA{};
    i64 NUPBBB{};
    i64 NUPSAA{};
    i64 NUPSBB{};
    result_ = 0;
    NUPSA = NPATNA(N + 1);
    NUPBA = NPATNA(N + 2);
    LRNKA = NPATNA(N + 5);
    NUPSB = NPATNB(N + 1);
    NUPBB = NPATNB(N + 2);
    LRNKB = NPATNB(N + 5);
    for (K = N; K >= KR; --K) {
        if (K <= LRNKA && K <= LRNKB) return result_;
        if (K <= LRNKA) {
            result_ = 1;
            return result_;
        }
        if (K <= LRNKB) {
            result_ = -1;
            return result_;
        }
        NUPBAA = N - K + 1 - ((N - K + 1) / 2) * 2;
        NUPBBB = NUPBAA;
        NUPSAA = 0;
        NUPSBB = 0;
        if (K <= LRNKA + NUPSA) {
            NUPSAA = LRNKA + NUPSA - K;
            NUPBAA = NUPBA;
        } else if (K <= LRNKA + NUPSA + NUPBA) {
            NUPSAA = 0;
            NUPBAA = LRNKA + NUPSA + NUPBA - K;
        }
        if (K <= LRNKB + NUPSB) {
            NUPBBB = NUPBB;
            NUPSBB = LRNKB + NUPSB - K;
        } else if (K <= LRNKB + NUPSB + NUPBB) {
            NUPSBB = 0;
            NUPBBB = LRNKB + NUPSB + NUPBB - K;
        }
        if (NUPSAA > NUPSBB) {
            result_ = 1;
            return result_;
        }
        if (NUPSAA < NUPSBB) {
            result_ = -1;
            return result_;
        }
        if (NUPBAA > NUPBBB) {
            result_ = 1;
            return result_;
        }
        if (NUPBAA < NUPBBB) {
            result_ = -1;
            return result_;
        }
        if (NPATNA(K) > NPATNB(K)) {
            result_ = 1;
            return result_;
        }
        if (NPATNA(K) < NPATNB(K)) {
            result_ = -1;
            return result_;
        }
    }
    return result_;
    return result_;
}

i64 IBTDIFF(i64* __restrict__ NPATNA_p, i64* __restrict__ NPATNB_p, i64& __restrict__ N) {
    FArr<i64, 1> NPATNA(NPATNA_p, N + 5);
    FArr<i64, 1> NPATNB(NPATNB_p, N + 5);
    i64 result_{};
    i64 NUPSA{};
    i64 NUPBA{};
    i64 LRNKA{};
    i64 NUPSB{};
    i64 NUPBB{};
    i64 LRNKB{};
    i64 K{};
    i64 NUPBAA{};
    i64 NUPBBB{};
    i64 NUPSAA{};
    i64 NUPSBB{};
    result_ = 0;
    NUPSA = NPATNA(N + 1);
    NUPBA = NPATNA(N + 2);
    LRNKA = NPATNA(N + 5);
    NUPSB = NPATNB(N + 1);
    NUPBB = NPATNB(N + 2);
    LRNKB = NPATNB(N + 5);
    for (K = N; K >= 1; --K) {
        if (K <= LRNKA && K <= LRNKB) return result_;
        if (K <= LRNKA) {
            result_ = 1;
            return result_;
        }
        if (K <= LRNKB) {
            result_ = -1;
            return result_;
        }
        NUPBAA = N - K + 1 - ((N - K + 1) / 2) * 2;
        NUPBBB = NUPBAA;
        NUPSAA = 0;
        NUPSBB = 0;
        if (K <= LRNKA + NUPSA) {
            NUPSAA = LRNKA + NUPSA - K;
            NUPBAA = NUPBA;
        } else if (K <= LRNKA + NUPSA + NUPBA) {
            NUPSAA = 0;
            NUPBAA = LRNKA + NUPSA + NUPBA - K;
        }
        if (K <= LRNKB + NUPSB) {
            NUPBBB = NUPBB;
            NUPSBB = LRNKB + NUPSB - K;
        } else if (K <= LRNKB + NUPSB + NUPBB) {
            NUPSBB = 0;
            NUPBBB = LRNKB + NUPSB + NUPBB - K;
        }
        if (NUPSAA > NUPSBB) {
            result_ = 1;
            return result_;
        }
        if (NUPSAA < NUPSBB) {
            result_ = -1;
            return result_;
        }
        if (NUPBAA > NUPBBB) {
            result_ = 1;
            return result_;
        }
        if (NUPBAA < NUPBBB) {
            result_ = -1;
            return result_;
        }
        if (NPATNA(K) > NPATNB(K)) {
            result_ = 1;
            return result_;
        }
        if (NPATNA(K) < NPATNB(K)) {
            result_ = -1;
            return result_;
        }
    }
    return result_;
    return result_;
}

void GSYM00(i64& __restrict__ N, i64& __restrict__ NS, i64* __restrict__ NASTR_p, i64* __restrict__ NPATN_p, i64& __restrict__ NSTRUC) {
    FArr<i64, 1> NASTR(NASTR_p, N);
    FArr<i64, 2> NPATN(NPATN_p, N + 5, Dim(1, 0));
    i64 M{};
    i64 IJK{};
    for (M = 1; M <= N; ++M) {
        NPATN(M, 1) = NASTR(M);
    }
    IJK = 1;
    NPATN(N + 1, IJK) = NS;
    NPATN(N + 2, IJK) = 0;
    NPATN(N + 3, IJK) = 0;
    NPATN(N + 4, IJK) = NSTRUC;
    NPATN(N + 5, IJK) = 0;
    STDFOM(&NPATN(1, IJK), N, lv<i64>(0), NS);
    return;
}

void GSYM01(i64& __restrict__ N, i64& __restrict__ NS, i64& __restrict__ NK, i64* __restrict__ NASTR_p, i64* __restrict__ NPATN_p, i64& __restrict__ NSTRUC) {
    FArr<i64, 1> NASTR(NASTR_p, N);
    FArr<i64, 2> NPATN(NPATN_p, N + 5, Dim(1, 0));
    i64 NPAIR_s[100];
    FArr<i64, 1> NPAIR(NPAIR_s, 100);
    i64 NWK_s[100];
    FArr<i64, 1> NWK(NWK_s, 100);
    i64 I_{};
    i64 J{};
    i64 J1{};
    i64 J2{};
    i64 IJK{};
    i64 M{};
    i64 NUPS{};
    i64 NUPB{};
    i64 NPARITY{};
    i64 N1S{};
    i64 NSTART{};
    for (I_ = N - NS + 1; I_ <= N; ++I_) {
        NPAIR(I_) = 0;
    }
    for (J = 1; J <= (N - NS) / 2; ++J) {
        J1 = J + J - 1;
        J2 = J1 + 1;
        NPAIR(J1) = J2;
        NPAIR(J2) = J1;
    }
    IJK = 0;
    { const i64 hi188_ = N;
      for (I_ = 1; I_ <= hi188_; ++I_) {
        IJK = IJK + 1;
        for (M = 1; M <= N; ++M) {
            NWK(M) = NASTR(M);
        }
        NWK(I_) = 0;
        NUPS = 0;
        NUPB = 0;
        NPARITY = 0;
        if (NPAIR(I_) == 0) {
            NUPS = NUPS + 1;
            NPATN(NUPS, IJK) = NASTR(I_);
            NPARITY = NPARITY + I_ - NUPS;
        } else {
            NUPB = NUPB + 1;
            NPATN(NUPS + NUPB, IJK) = NASTR(I_);
            NPATN(NK + NS - NUPS + NUPB, IJK) = NASTR(NPAIR(I_));
            NWK(NPAIR(I_)) = 0;
        }
        N1S = 0;
        for (M = N - NS + 1; M <= N; ++M) {
            if (NWK(M) != 0) {
                N1S = N1S + 1;
                NPATN(NK + N1S, IJK) = NASTR(M);
                NWK(M) = 0;
            }
        }
        NSTART = 1 + (NS - NUPS) + NUPB;
        for (M = 1; M <= N; ++M) {
            if (NWK(M) != 0) {
                NSTART = NSTART + 1;
                NPATN(NSTART, IJK) = NASTR(M);
            }
        }
        NPATN(N + 1, IJK) = NS - NUPS;
        NPATN(N + 2, IJK) = NUPB;
        NPATN(N + 3, IJK) = NPARITY;
        NPATN(N + 4, IJK) = NSTRUC;
        NPATN(N + 5, IJK) = 1;
        STDFOM(&NPATN(1, IJK), N, lv<i64>(1), NS);
    }
    }
    return;
}

void GSYM02(i64& __restrict__ N, i64& __restrict__ NS, i64& __restrict__ NK, i64* __restrict__ NASTR_p, i64* __restrict__ NPATN_p, i64& __restrict__ NSTRUC) {
    FArr<i64, 1> NASTR(NASTR_p, N);
    FArr<i64, 2> NPATN(NPATN_p, N + 5, Dim(1, 0));
    i64 NPAIR_s[100];
    FArr<i64, 1> NPAIR(NPAIR_s, 100);
    i64 NWK_s[100];
    FArr<i64, 1> NWK(NWK_s, 100);
    i64 I_{};
    i64 J{};
    i64 J1{};
    i64 J2{};
    i64 IJK{};
    i64 M{};
    i64 NUPS{};
    i64 NUPB{};
    i64 NP{};
    i64 NPARITY{};
    i64 N2S{};
    i64 NSTART{};
    for (I_ = N - NS + 1; I_ <= N; ++I_) {
        NPAIR(I_) = 0;
    }
    for (J = 1; J <= (N - NS) / 2; ++J) {
        J1 = J + J - 1;
        J2 = J1 + 1;
        NPAIR(J1) = J2;
        NPAIR(J2) = J1;
    }
    IJK = 0;
    { const i64 hi189_ = N - 1;
      for (I_ = 1; I_ <= hi189_; ++I_) {
        { const i64 hi190_ = N;
          for (J = I_ + 1; J <= hi190_; ++J) {
            IJK = IJK + 1;
            for (M = 1; M <= N; ++M) {
                NWK(M) = NASTR(M);
            }
            NWK(I_) = 0;
            NWK(J) = 0;
            NUPS = 0;
            NUPB = 0;
            NP = 0;
            NPARITY = 0;
            if (NPAIR(I_) == 0) {
                NUPS = NUPS + 1;
                NPATN(NUPS, IJK) = NASTR(I_);
                NPARITY = NPARITY + I_ - NUPS;
            }
            if (NPAIR(J) == 0) {
                NUPS = NUPS + 1;
                NPATN(NUPS, IJK) = NASTR(J);
                NPARITY = NPARITY + J - NUPS;
            }
            if (NPAIR(I_) > 0 && NPAIR(I_) != J) {
                NUPB = NUPB + 1;
                NPATN(NUPS + NUPB, IJK) = NASTR(I_);
                NPATN(NK + NS - NUPS + NUPB, IJK) = NASTR(NPAIR(I_));
                NWK(NPAIR(I_)) = 0;
            }
            if (NPAIR(J) > 0 && NPAIR(J) != I_) {
                NUPB = NUPB + 1;
                NPATN(NUPS + NUPB, IJK) = NASTR(J);
                NPATN(NK + NS - NUPS + NUPB, IJK) = NASTR(NPAIR(J));
                NWK(NPAIR(J)) = 0;
            }
            N2S = 0;
            for (M = N - NS + 1; M <= N; ++M) {
                if (NWK(M) != 0) {
                    N2S = N2S + 1;
                    NPATN(NK + N2S, IJK) = NASTR(M);
                    NWK(M) = 0;
                }
            }
            if (NPAIR(I_) == J) {
                NPATN(NUPS + NUPB + NP + 1, IJK) = NASTR(I_);
                NPATN(NUPS + NUPB + NP + 2, IJK) = NASTR(J);
                NP = NP + 2;
            }
            NSTART = 2 + (NS - NUPS) + NUPB;
            for (M = 1; M <= N; ++M) {
                if (NWK(M) != 0) {
                    NSTART = NSTART + 1;
                    NPATN(NSTART, IJK) = NASTR(M);
                }
            }
            NPATN(N + 1, IJK) = NS - NUPS;
            NPATN(N + 2, IJK) = NUPB;
            NPATN(N + 3, IJK) = NPARITY;
            NPATN(N + 4, IJK) = NSTRUC;
            NPATN(N + 5, IJK) = 2;
            STDFOM(&NPATN(1, IJK), N, lv<i64>(2), NS);
        }
        }
    }
    }
    return;
}

void GSYM03(i64& __restrict__ N, i64& __restrict__ NS, i64& __restrict__ NK, i64* __restrict__ NASTR_p, i64* __restrict__ NPATN_p, i64& __restrict__ NSTRUC) {
    FArr<i64, 1> NASTR(NASTR_p, N);
    FArr<i64, 2> NPATN(NPATN_p, N + 5, Dim(1, 0));
    i64 NPAIR_s[100];
    FArr<i64, 1> NPAIR(NPAIR_s, 100);
    i64 NWK_s[100];
    FArr<i64, 1> NWK(NWK_s, 100);
    i64 I_{};
    i64 J{};
    i64 J1{};
    i64 J2{};
    i64 IJK{};
    i64 K{};
    i64 M{};
    i64 NUPS{};
    i64 NUPB{};
    i64 NP{};
    i64 NPARITY{};
    i64 N3S{};
    i64 NSTART{};
    for (I_ = N - NS + 1; I_ <= N; ++I_) {
        NPAIR(I_) = 0;
    }
    for (J = 1; J <= (N - NS) / 2; ++J) {
        J1 = J + J - 1;
        J2 = J1 + 1;
        NPAIR(J1) = J2;
        NPAIR(J2) = J1;
    }
    IJK = 0;
    { const i64 hi191_ = N - 2;
      for (I_ = 1; I_ <= hi191_; ++I_) {
        { const i64 hi192_ = N - 1;
          for (J = I_ + 1; J <= hi192_; ++J) {
            { const i64 hi193_ = N;
              for (K = J + 1; K <= hi193_; ++K) {
                IJK = IJK + 1;
                for (M = 1; M <= N; ++M) {
                    NWK(M) = NASTR(M);
                }
                NWK(I_) = 0;
                NWK(J) = 0;
                NWK(K) = 0;
                NUPS = 0;
                NUPB = 0;
                NP = 0;
                NPARITY = 0;
                if (NPAIR(I_) == 0) {
                    NUPS = NUPS + 1;
                    NPATN(NUPS, IJK) = NASTR(I_);
                    NPARITY = NPARITY + I_ - NUPS;
                }
                if (NPAIR(J) == 0) {
                    NUPS = NUPS + 1;
                    NPATN(NUPS, IJK) = NASTR(J);
                    NPARITY = NPARITY + J - NUPS;
                }
                if (NPAIR(K) == 0) {
                    NUPS = NUPS + 1;
                    NPATN(NUPS, IJK) = NASTR(K);
                    NPARITY = NPARITY + K - NUPS;
                }
                if (NPAIR(I_) > 0 && NPAIR(I_) != J) {
                    NUPB = NUPB + 1;
                    NPATN(NUPS + NUPB, IJK) = NASTR(I_);
                    NPATN(NK + NS - NUPS + NUPB, IJK) = NASTR(NPAIR(I_));
                    NWK(NPAIR(I_)) = 0;
                }
                if (NPAIR(J) > 0 && NPAIR(J) != I_ && NPAIR(J) != K) {
                    NUPB = NUPB + 1;
                    NPATN(NUPS + NUPB, IJK) = NASTR(J);
                    NPATN(NK + NS - NUPS + NUPB, IJK) = NASTR(NPAIR(J));
                    NWK(NPAIR(J)) = 0;
                }
                if (NPAIR(K) > 0 && NPAIR(K) != J) {
                    NUPB = NUPB + 1;
                    NPATN(NUPS + NUPB, IJK) = NASTR(K);
                    NPATN(NK + NS - NUPS + NUPB, IJK) = NASTR(NPAIR(K));
                    NWK(NPAIR(K)) = 0;
                }
                N3S = 0;
                for (M = N - NS + 1; M <= N; ++M) {
                    if (NWK(M) != 0) {
                        N3S = N3S + 1;
                        NPATN(NK + N3S, IJK) = NASTR(M);
                        NWK(M) = 0;
                    }
                }
                if (NPAIR(I_) == J) {
                    NPATN(NUPS + NUPB + NP + 1, IJK) = NASTR(I_);
                    NPATN(NUPS + NUPB + NP + 2, IJK) = NASTR(J);
                    NP = NP + 2;
                }
                if (NPAIR(J) == K) {
                    NPATN(NUPS + NUPB + NP + 1, IJK) = NASTR(J);
                    NPATN(NUPS + NUPB + NP + 2, IJK) = NASTR(K);
                    NP = NP + 2;
                }
                NSTART = 3 + (NS - NUPS) + NUPB;
                for (M = 1; M <= N; ++M) {
                    if (NWK(M) != 0) {
                        NSTART = NSTART + 1;
                        NPATN(NSTART, IJK) = NASTR(M);
                    }
                }
                NPATN(N + 1, IJK) = NS - NUPS;
                NPATN(N + 2, IJK) = NUPB;
                NPATN(N + 3, IJK) = NPARITY;
                NPATN(N + 4, IJK) = NSTRUC;
                NPATN(N + 5, IJK) = 3;
                STDFOM(&NPATN(1, IJK), N, lv<i64>(3), NS);
            }
            }
        }
        }
    }
    }
    return;
}

void GSYM04(i64& __restrict__ N, i64& __restrict__ NS, i64& __restrict__ NK, i64* __restrict__ NASTR_p, i64* __restrict__ NPATN_p, i64& __restrict__ NSTRUC) {
    FArr<i64, 1> NASTR(NASTR_p, N);
    FArr<i64, 2> NPATN(NPATN_p, N + 5, Dim(1, 0));
    i64 NPAIR_s[100];
    FArr<i64, 1> NPAIR(NPAIR_s, 100);
    i64 NWK_s[100];
    FArr<i64, 1> NWK(NWK_s, 100);
    i64 I_{};
    i64 J{};
    i64 J1{};
    i64 J2{};
    i64 IJKL{};
    i64 K{};
    i64 L{};
    i64 M{};
    i64 NUPS{};
    i64 NUPB{};
    i64 NP{};
    i64 NPARITY{};
    i64 N4S{};
    i64 NSTART{};
    for (I_ = N - NS + 1; I_ <= N; ++I_) {
        NPAIR(I_) = 0;
    }
    for (J = 1; J <= (N - NS) / 2; ++J) {
        J1 = J + J - 1;
        J2 = J1 + 1;
        NPAIR(J1) = J2;
        NPAIR(J2) = J1;
    }
    IJKL = 0;
    { const i64 hi194_ = N - 3;
      for (I_ = 1; I_ <= hi194_; ++I_) {
        { const i64 hi195_ = N - 2;
          for (J = I_ + 1; J <= hi195_; ++J) {
            { const i64 hi196_ = N - 1;
              for (K = J + 1; K <= hi196_; ++K) {
                { const i64 hi197_ = N;
                  for (L = K + 1; L <= hi197_; ++L) {
                    IJKL = IJKL + 1;
                    for (M = 1; M <= N; ++M) {
                        NWK(M) = NASTR(M);
                    }
                    NWK(I_) = 0;
                    NWK(J) = 0;
                    NWK(K) = 0;
                    NWK(L) = 0;
                    NUPS = 0;
                    NUPB = 0;
                    NP = 0;
                    NPARITY = 0;
                    if (NPAIR(I_) == 0) {
                        NUPS = NUPS + 1;
                        NPATN(NUPS, IJKL) = NASTR(I_);
                        NPARITY = NPARITY + I_ - NUPS;
                    }
                    if (NPAIR(J) == 0) {
                        NUPS = NUPS + 1;
                        NPATN(NUPS, IJKL) = NASTR(J);
                        NPARITY = NPARITY + J - NUPS;
                    }
                    if (NPAIR(K) == 0) {
                        NUPS = NUPS + 1;
                        NPATN(NUPS, IJKL) = NASTR(K);
                        NPARITY = NPARITY + K - NUPS;
                    }
                    if (NPAIR(L) == 0) {
                        NUPS = NUPS + 1;
                        NPATN(NUPS, IJKL) = NASTR(L);
                        NPARITY = NPARITY + L - NUPS;
                    }
                    if (NPAIR(I_) > 0 && NPAIR(I_) != J) {
                        NUPB = NUPB + 1;
                        NPATN(NUPS + NUPB, IJKL) = NASTR(I_);
                        NPATN(4 + NS - NUPS + NUPB, IJKL) = NASTR(NPAIR(I_));
                        NWK(NPAIR(I_)) = 0;
                    }
                    if (NPAIR(J) > 0 && NPAIR(J) != I_ && NPAIR(J) != K) {
                        NUPB = NUPB + 1;
                        NPATN(NUPS + NUPB, IJKL) = NASTR(J);
                        NPATN(4 + NS - NUPS + NUPB, IJKL) = NASTR(NPAIR(J));
                        NWK(NPAIR(J)) = 0;
                    }
                    if (NPAIR(K) > 0 && NPAIR(K) != J && NPAIR(K) != L) {
                        NUPB = NUPB + 1;
                        NPATN(NUPS + NUPB, IJKL) = NASTR(K);
                        NPATN(4 + NS - NUPS + NUPB, IJKL) = NASTR(NPAIR(K));
                        NWK(NPAIR(K)) = 0;
                    }
                    if (NPAIR(L) > 0 && NPAIR(L) != K) {
                        NUPB = NUPB + 1;
                        NPATN(NUPS + NUPB, IJKL) = NASTR(L);
                        NPATN(4 + NS - NUPS + NUPB, IJKL) = NASTR(NPAIR(L));
                        NWK(NPAIR(L)) = 0;
                    }
                    N4S = 0;
                    for (M = N - NS + 1; M <= N; ++M) {
                        if (NWK(M) != 0) {
                            N4S = N4S + 1;
                            NPATN(NK + N4S, IJKL) = NASTR(M);
                            NWK(M) = 0;
                        }
                    }
                    if (NPAIR(I_) == J) {
                        NPATN(NUPS + NUPB + NP + 1, IJKL) = NASTR(I_);
                        NPATN(NUPS + NUPB + NP + 2, IJKL) = NASTR(J);
                        NP = NP + 2;
                    }
                    if (NPAIR(J) == K) {
                        NPATN(NUPS + NUPB + NP + 1, IJKL) = NASTR(J);
                        NPATN(NUPS + NUPB + NP + 2, IJKL) = NASTR(K);
                        NP = NP + 2;
                    }
                    if (NPAIR(K) == L) {
                        NPATN(NUPS + NUPB + NP + 1, IJKL) = NASTR(K);
                        NPATN(NUPS + NUPB + NP + 2, IJKL) = NASTR(L);
                        NP = NP + 2;
                    }
                    NSTART = 4 + (NS - NUPS) + NUPB;
                    for (M = 1; M <= N; ++M) {
                        if (NWK(M) != 0) {
                            NSTART = NSTART + 1;
                            NPATN(NSTART, IJKL) = NASTR(M);
                        }
                    }
                    NPATN(N + 1, IJKL) = NS - NUPS;
                    NPATN(N + 2, IJKL) = NUPB;
                    NPATN(N + 3, IJKL) = NPARITY;
                    NPATN(N + 4, IJKL) = NSTRUC;
                    NPATN(N + 5, IJKL) = 4;
                    STDFOM(&NPATN(1, IJKL), N, lv<i64>(4), NS);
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

void STDFOM(i64* __restrict__ NPATN_p, i64& __restrict__ N, i64& __restrict__ NK, i64& __restrict__ NS) {
    FArr<i64, 1> NPATN(NPATN_p, Dim(1, 0));
    i64 NKS{};
    i64 NKB{};
    i64 NPARITY{};
    i64 I_{};
    i64 MINX{};
    i64 MINP{};
    i64 J{};
    i64 MTEMP{};
    i64 NSTART{};
    i64 I1{};
    i64 I2{};
    i64 NTEMP{};
    i64 J1{};
    NKS = NPATN(N + 1);
    NKB = NPATN(N + 2);
    NPARITY = NPATN(N + 3);
    for (I_ = 1; I_ <= NKS - 1; ++I_) {
        MINX = NPATN(NK + I_);
        MINP = NK + I_;
        for (J = I_ + 1; J <= NKS; ++J) {
            if (MINX > NPATN(NK + J)) {
                MINX = NPATN(NK + J);
                MINP = NK + J;
            }
        }
        if (MINP != NK + I_) {
            NPARITY = NPARITY + 1;
            NPATN(MINP) = NPATN(NK + I_);
            NPATN(NK + I_) = MINX;
        }
    }
    for (I_ = 1; I_ <= NKB - 1; ++I_) {
        MINX = NPATN(NK + NKS + I_);
        MINP = NK + NKS + I_;
        for (J = I_ + 1; J <= NKB; ++J) {
            if (MINX > NPATN(NK + NKS + J)) {
                MINX = NPATN(NK + NKS + J);
                MINP = NK + NKS + J;
            }
        }
        if (MINP != NK + NKS + I_) {
            NPATN(MINP) = NPATN(NK + NKS + I_);
            NPATN(NK + NKS + I_) = MINX;
            MTEMP = NPATN(NS - NKS + I_);
            NPATN(NS - NKS + I_) = NPATN(MINP + NS - NK - 2 * NKS);
            NPATN(MINP + NS - NK - 2 * NKS) = MTEMP;
        }
    }
    NSTART = NK + NKS + NKB;
    for (I_ = 1; I_ <= (N - NSTART) / 2; ++I_) {
        I1 = NSTART + I_ + I_ - 1;
        I2 = I1 + 1;
        if (NPATN(I1) > NPATN(I2)) {
            NTEMP = NPATN(I2);
            NPATN(I2) = NPATN(I1);
            NPATN(I1) = NTEMP;
        }
    }
    for (I_ = 1; I_ <= (N - NSTART) / 2 - 1; ++I_) {
        I1 = NSTART + I_ + I_ - 1;
        MINX = NPATN(I1);
        MINP = I1;
        for (J = I_ + 1; J <= (N - NSTART) / 2; ++J) {
            J1 = NSTART + J + J - 1;
            if (MINX > NPATN(J1)) {
                MINX = NPATN(J1);
                MINP = J1;
            }
        }
        if (MINP != I1) {
            NTEMP = NPATN(MINP);
            NPATN(MINP) = NPATN(I1);
            NPATN(I1) = NTEMP;
            NTEMP = NPATN(MINP + 1);
            NPATN(MINP + 1) = NPATN(I1 + 1);
            NPATN(I1 + 1) = NTEMP;
        }
    }
    NPATN(N + 3) = NPARITY;
    return;
}

void YANGHUI() {
    constexpr i64 MAXNORB2 = 500;
    constexpr i64 MAXLEV = 20;
    FArr<i64, 2> IYANG(cb_YANG.IYANG, MAXNORB2, MAXLEV);
    i64 I_{};
    i64 J{};
    for (I_ = 1; I_ <= MAXLEV; ++I_) {
        IYANG(1, I_) = 1;
    }
    for (J = 1; J <= MAXNORB2; ++J) {
        IYANG(J, 1) = 1;
    }
    for (I_ = 2; I_ <= MAXLEV; ++I_) {
        for (J = 2; J <= MAXNORB2; ++J) {
            // large entries of the table are never used; wrap-around instead of overflow UB
            IYANG(J, I_) = (i64)((uint64_t)IYANG(J - 1, I_) + (uint64_t)IYANG(J, I_ - 1));
        }
    }
}

i64 NCOMBI(i64& __restrict__ N, i64& __restrict__ M) {
    constexpr i64 MAXNORB2 = 500;
    constexpr i64 MAXLEV = 20;
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    FArr<i64, 2> IYANG(cb_YANG.IYANG, MAXNORB2, MAXLEV);
    i64 I_{};
    i64 J{};
    i64 result_{};
    I_ = N - M + 1;
    J = M + 1;
    if (M > N) {
        result_ = 0;
        return result_;
    }
    if (I_ > MAXNORB2 || J > MAXLEV) {
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit("OUT OF RANG IN NCOMBI!");
        }
        ABRTVB();
    }
    result_ = IYANG(I_, J);
    return result_;
    return result_;
}
