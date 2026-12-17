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

// Localised molecular orbital labelling and canonicalisation
// Translated from vb2000.f by tools/f2cpp (direct translation, Fortran names and
// semantics preserved).  Routines: CANLMO, CLMOLAB, CVBOLAB, DECODEIJ, CANONLP, CANONPI, GENBDLMO, NORMORB, ORBOVL
#include "vb2000_decl.hpp"

void CANLMO(double* __restrict__ WLMO_p, double* __restrict__ S_p, i64& __restrict__ NCORE, i64& __restrict__ NBASIS, double* __restrict__ CHAMAX_p, i64* __restrict__ MAXCHA_p, double* __restrict__ W_p, i64* __restrict__ NAO_p, double& __restrict__ CSPLIT, char* BFLABE_p, i64* __restrict__ NAOST_p, i64& __restrict__ IOLVBO, i64& __restrict__ IOENGI, i64& __restrict__ LPRT) {
    constexpr i64 MAXCEN = 200;
    constexpr i64 MAXBFN = 1350;
    constexpr i64 MAXNAB = MAXCEN * MAXBFN / 2;
    constexpr i64 MAXBF2 = MAXBFN * MAXBFN;
    FArr<double, 1> VMO(cb_LMODAT.VMO, MAXBF2);
    FArr<double, 1> VLMO(cb_LMODAT.VLMO, MAXBF2);
    FArr<i64, 2> LMOLAB(cb_LMODAT.LMOLAB, 2, MAXBFN);
    FArr<i64, 2> LMOATM(cb_LMODAT.LMOATM, 5, MAXBFN);
    FArr<double, 1> PGM(cb_LMODAT.PGM, MAXNAB);
    FArr<double, 1> ENGLMO(cb_LMODAT.ENGLMO, MAXBFN);
    CArr<1> BONDLAB(cb_LMODAT.BONDLAB, 8, MAXBFN);
    FArr<i64, 2> MCLMO(cb_LMODAT.MCLMO, 5, 80);
    i64& LHFLAG = cb_LMODAT.LHFLAG;
    FArr<double, 2> XYZMOL(cb_MTOPOL.XYZMOL, 3, 1000);
    i64& NATOMS = cb_MTOPOL.NATOMS;
    FArr<i64, 1> NATNNU(cb_MTOPOL.NATNNU, 1001);
    FArr<i64, 2> NBONDALIST(cb_MTOPOL.NBONDALIST, 10, 1000);
    FArr<i64, 2> NBONDTYPE(cb_MTOPOL.NBONDTYPE, 10, 1000);
    FArr<double, 1> WLMO(WLMO_p, Dim(1, 0));
    FArr<double, 1> S(S_p, Dim(1, 0));
    FArr<double, 2> CHAMAX(CHAMAX_p, 4, Dim(1, 0));
    FArr<i64, 2> MAXCHA(MAXCHA_p, 4, Dim(1, 0));
    FArr<double, 1> W(W_p, Dim(1, 0));
    FArr<i64, 1> NAO(NAO_p, Dim(1, 0));
    CArr<1> BFLABE(BFLABE_p, 12, Dim(1, 0));
    FArr<i64, 1> NAOST(NAOST_p, Dim(1, 0));
    i64 NA_s[1000];
    FArr<i64, 1> NA(NA_s, 1000);
    i64 NATOMBOND_s[1000];
    FArr<i64, 1> NATOMBOND(NATOMBOND_s, 1000);
    i64 NATOMLP_s[1000];
    FArr<i64, 1> NATOMLP(NATOMLP_s, 1000);
    i64 NAOFFSET_s[1000];
    FArr<i64, 1> NAOFFSET(NAOFFSET_s, 1000);
    i64 I_{};
    i64 J{};
    i64 MCLMOCOUNT{};
    i64 NAT2{};
    i64 MCINDEX{};
    double RAT1{};
    double RAT2{};
    i64 IJ{};
    i64 K{};
    i64 II{};
    i64 ICOUNT{};
    i64 LMODEX{};
    i64 LPINDX{};
    i64 IOK{};
    i64 IFAIL{};
    i64 NT{};
    i64 IV{};
    i64 KN{};
    i64 L{};
    i64 LN{};
    i64 KL{};
    for (I_ = 1; I_ <= NBASIS * NCORE; ++I_) {
        VLMO(I_) = WLMO(I_);
    }
    for (I_ = 1; I_ <= MAXBFN; ++I_) {
        LMOLAB(1, I_) = 0;
        LMOLAB(2, I_) = 0;
        LMOATM(1, I_) = 0;
        LMOATM(2, I_) = 0;
        LMOATM(3, I_) = 0;
        LMOATM(4, I_) = 0;
        LMOATM(5, I_) = 0;
    }
    for (I_ = 1; I_ <= 80; ++I_) {
        for (J = 1; J <= 5; ++J) {
            MCLMO(J, I_) = 0;
        }
    }
    MCLMOCOUNT = 0;
    NAT2 = NATOMS * (NATOMS + 1) / 2;
    MCINDEX = 0;
    for (I_ = NCORE; I_ >= 1; --I_) {
        RAT1 = f_abs(CHAMAX(2, I_) / CHAMAX(1, I_));
        RAT2 = 0.0e0;
        if (NATOMS >= 3) RAT2 = f_abs(CHAMAX(3, I_) / CHAMAX(1, I_));
        if (RAT1 < CSPLIT) {
            IJ = IJ00(MAXCHA(1, I_), MAXCHA(1, I_));
            LMOLAB(1, I_) = IJ;
            LMOATM(1, I_) = MAXCHA(1, I_);
            LMOATM(5, I_) = 1;
        } else if (RAT2 < CSPLIT) {
            IJ = IJ00(MAXCHA(1, I_), MAXCHA(2, I_));
            LMOLAB(1, I_) = IJ;
            LMOATM(1, I_) = MAXCHA(1, I_);
            LMOATM(2, I_) = MAXCHA(2, I_);
            LMOATM(5, I_) = 2;
        } else {
            MCLMOCOUNT = MCLMOCOUNT + 1;
            LMOLAB(1, I_) = MCINDEX;
            LMOLAB(2, I_) = MCLMOCOUNT;
            MCLMO(1, MCLMOCOUNT) = I_;
            MCLMO(2, MCLMOCOUNT) = MAXCHA(1, I_);
            MCLMO(3, MCLMOCOUNT) = MAXCHA(2, I_);
            MCLMO(4, MCLMOCOUNT) = MAXCHA(3, I_);
            LMOATM(1, I_) = MAXCHA(1, I_);
            LMOATM(2, I_) = MAXCHA(2, I_);
            LMOATM(3, I_) = MAXCHA(3, I_);
            LMOATM(5, I_) = 3;
            if (NATOMS > 3) MCLMO(5, MCLMOCOUNT) = MAXCHA(4, I_);
            if (NATOMS > 3) LMOATM(4, I_) = MAXCHA(4, I_);
            if (NATOMS > 3) LMOATM(5, I_) = 4;
        }
    }
    for (K = 1; K <= NATOMS; ++K) {
        NATOMBOND(K) = 0;
        NATOMLP(K) = 0;
    }
    { const i64 hi307_ = NCORE;
      for (K = 1; K <= hi307_; ++K) {
        IJ = LMOLAB(1, K);
        DECODEIJ(IJ, I_, J);
        if (IJ > 0 && I_ != J) {
            NATOMBOND(I_) = NATOMBOND(I_) + 1;
            NATOMBOND(J) = NATOMBOND(J) + 1;
        }
    }
    }
    for (I_ = 1; I_ <= NATOMS; ++I_) {
        if ((NATNNU(I_) >= 7 && NATNNU(I_) <= 9) || (NATNNU(I_) >= 15 && NATNNU(I_) <= 17) || NATNNU(I_) == 35 || NATNNU(I_) == 53) {
            NATOMLP(I_) = 4 - NATOMBOND(I_);
        }
    }
    for (I_ = 1; I_ <= NATOMS; ++I_) {
        II = I_ * (I_ + 1) / 2;
        ICOUNT = 0;
        for (LMODEX = 1; LMODEX <= NCORE; ++LMODEX) {
            if (LMOLAB(1, LMODEX) == II) {
                ICOUNT = ICOUNT + 1;
                LMOLAB(2, LMODEX) = ICOUNT;
            }
        }
        NAOFFSET(I_) = ICOUNT - NATOMLP(I_);
    }
    for (IJ = 1; IJ <= NAT2; ++IJ) {
        DECODEIJ(IJ, I_, J);
        ICOUNT = 0;
        for (LMODEX = 1; LMODEX <= NCORE; ++LMODEX) {
            if (LMOLAB(1, LMODEX) == IJ) {
                ICOUNT = ICOUNT + 1;
                LMOLAB(2, LMODEX) = ICOUNT;
                if (I_ == J) {
                    LPINDX = ICOUNT - NAOFFSET(I_);
                    if (LPINDX < 0) LPINDX = 0;
                    LMOLAB(2, LMODEX) = LPINDX;
                }
            }
        }
    }
    LOCTOR(IOENGI, lit("$CANONLP").p, lv<i64>(8), IOK, lv<i64>(0));
    if (IOK == 1) {
        CANONLP(NATOMS, NCORE, LMOLAB.ptr(), NATNNU.ptr(), VLMO.ptr(), NBASIS, S.ptr(), BFLABE.ptr(), NAOST.ptr(), W.ptr(), IOLVBO);
    }
    for (I_ = 1; I_ <= NBASIS * NCORE; ++I_) {
        WLMO(I_) = VLMO(I_);
    }
    LOCTOR(IOENGI, lit("$CANONPI").p, lv<i64>(8), IOK, lv<i64>(0));
    if (IOK == 1) {
        CANONPI(NATOMS, NCORE, LMOLAB.ptr(), VLMO.ptr(), NBASIS, S.ptr(), W.ptr(), IOLVBO, IFAIL);
    }
    for (I_ = 1; I_ <= NBASIS * NCORE; ++I_) {
        WLMO(I_) = VLMO(I_);
    }
    NT = 0;
    for (I_ = 1; I_ <= NATOMS; ++I_) {
        for (J = 1; J <= NAO(I_); ++J) {
            NT = NT + 1;
            NA(NT) = I_;
        }
    }
    for (I_ = 1; I_ <= NCORE; ++I_) {
        II = (I_ - 1) * NATOMS;
        IV = (I_ - 1) * NBASIS;
        for (K = 1; K <= NATOMS; ++K) {
            PGM(K + II) = 0.0e0;
        }
        for (K = 1; K <= NBASIS; ++K) {
            KN = NA(K);
            for (L = 1; L <= NBASIS; ++L) {
                LN = NA(L);
                if (K > L) {
                    KL = K * (K - 1) / 2 + L;
                } else {
                    KL = L * (L - 1) / 2 + K;
                }
                PGM(KN + II) = PGM(KN + II) + VLMO(L + IV) * S(KL) * VLMO(K + IV);
                PGM(LN + II) = PGM(LN + II) + VLMO(L + IV) * S(KL) * VLMO(K + IV);
            }
        }
    }
    CLMOLAB(LMOLAB.ptr(), BONDLAB.ptr(), NCORE, MCINDEX);
    if (LPRT == 1) {
        MPRINT(VLMO.ptr(), ENGLMO.ptr(), NBASIS, NCORE, lv<i64>(5), BFLABE.ptr(), BONDLAB.ptr());
        MPRINT(PGM.ptr(), ENGLMO.ptr(), NATOMS, NCORE, lv<i64>(2), BFLABE.ptr(), BONDLAB.ptr());
    }
    return;
}

void CLMOLAB(i64* __restrict__ LMOLAB_p, char* BONDLAB_p, i64& __restrict__ NLMO, i64& __restrict__ MCINDEX) {
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    FArr<i64, 2> LMOLAB(LMOLAB_p, 2, Dim(1, 0));
    CArr<1> BONDLAB(BONDLAB_p, 8, Dim(1, 0));
    char NUMBER_s[80];
    FStr NUMBER(NUMBER_s, 80);
    NUMBER.fill();
    char FLAG_s[80];
    FStr FLAG(FLAG_s, 80);
    FLAG.fill();
    i64 I_{};
    i64 II{};
    i64 NBC{};
    i64 NCC{};
    i64 IA{};
    i64 IB{};
    i64 NC1{};
    i64 NC2{};
    i64 IDFF{};
    i64 J{};
    NUMBER.assign(lit("0123456789"));
    { const i64 hi308_ = NLMO;
      for (I_ = 1; I_ <= hi308_; ++I_) {
        FLAG.assign(lit(" "));
        II = LMOLAB(1, I_);
        NBC = LMOLAB(2, I_) + 1;
        if (II == MCINDEX) {
            sub(FLAG, 1, 2).assign(lit("MC"));
            NCC = 2;
        } else {
            DECODEIJ(II, IA, IB);
            if (IA > 99 || IB > 99) {
                {
                    Out iow_(IOUTVB, nullptr, nullptr);
                    iow_ << lit("WARNING: LMO LABEL TRUNCATED!");
                }
            }
            NC1 = 1 + IA / 10;
            NC2 = 1 + IA - 10 * (NC1 - 1);
            NCC = 0;
            if (NC1 > 1) {
                NCC = NCC + 1;
                sub(FLAG, NCC, NCC).assign(sub(NUMBER, NC1, NC1));
            }
            NCC = NCC + 1;
            sub(FLAG, NCC, NCC).assign(sub(NUMBER, NC2, NC2));
            if (IA != IB) {
                NCC = NCC + 1;
                sub(FLAG, NCC, NCC).assign(lit("-"));
                NC1 = 1 + IB / 10;
                NC2 = 1 + IB - 10 * (NC1 - 1);
                if (NC1 > 1) {
                    NCC = NCC + 1;
                    sub(FLAG, NCC, NCC).assign(sub(NUMBER, NC1, NC1));
                }
                NCC = NCC + 1;
                sub(FLAG, NCC, NCC).assign(sub(NUMBER, NC2, NC2));
            } else {
                NCC = NCC + 1;
                sub(FLAG, NCC, NCC).assign(lit(":"));
            }
        }
        NCC = NCC + 1;
        sub(FLAG, NCC, NCC).assign(lit("("));
        NCC = NCC + 1;
        sub(FLAG, NCC, NCC).assign(sub(NUMBER, NBC, NBC));
        NCC = NCC + 1;
        sub(FLAG, NCC, NCC).assign(lit(")"));
        if (NCC < 8) {
            IDFF = 8 - NCC;
            for (J = 8; J >= IDFF + 1; --J) {
                sub(FLAG, J, J).assign(sub(FLAG, J - IDFF, J - IDFF));
            }
            for (J = 1; J <= IDFF; ++J) {
                sub(FLAG, J, J).assign(lit(" "));
            }
        }
        BONDLAB(I_).assign(sub(FLAG, 1, 8));
    }
    }
    return;
}

void CVBOLAB(i64& __restrict__ NATOM1, i64& __restrict__ NATOM2, i64& __restrict__ NBTYPE, i64& __restrict__ NBINDX, FStr ATEMP) {
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    char NUMBER_s[80];
    FStr NUMBER(NUMBER_s, 80);
    NUMBER.fill();
    char FLAG_s[80];
    FStr FLAG(FLAG_s, 80);
    FLAG.fill();
    i64 NBC{};
    i64 NC1{};
    i64 NC2{};
    i64 NCC{};
    i64 IDFF{};
    i64 J{};
    NUMBER.assign(lit("0123456789"));
    if (NATOM1 > 99 || NATOM2 > 99) {
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit("WARNING: LMO LABELS ARE TRUNCATED!");
        }
    }
    if (NBTYPE < 1 || NBTYPE > 3) {
        ATEMP.assign(lit("UNKNOWN!"));
        return;
    }
    NBC = NBINDX + 1;
    NC1 = 1 + NATOM1 / 10;
    NC2 = 1 + NATOM1 - 10 * (NC1 - 1);
    NCC = 0;
    if (NC1 > 1) {
        NCC = NCC + 1;
        sub(FLAG, NCC, NCC).assign(sub(NUMBER, NC1, NC1));
    }
    NCC = NCC + 1;
    sub(FLAG, NCC, NCC).assign(sub(NUMBER, NC2, NC2));
    if (NBTYPE == 1) {
        NCC = NCC + 1;
        sub(FLAG, NCC, NCC).assign(lit("-"));
        NCC = NCC + 1;
        sub(FLAG, NCC, NCC).assign(lit(">"));
        NC1 = 1 + NATOM2 / 10;
        NC2 = 1 + NATOM2 - 10 * (NC1 - 1);
        if (NC1 > 1) {
            NCC = NCC + 1;
            sub(FLAG, NCC, NCC).assign(sub(NUMBER, NC1, NC1));
        }
        NCC = NCC + 1;
        sub(FLAG, NCC, NCC).assign(sub(NUMBER, NC2, NC2));
    } else if (NBTYPE == 2) {
        NCC = NCC + 1;
        sub(FLAG, NCC, NCC).assign(lit("^"));
    } else if (NBTYPE == 3) {
        NCC = NCC + 1;
        sub(FLAG, NCC, NCC).assign(lit(":"));
    }
    NCC = NCC + 1;
    sub(FLAG, NCC, NCC).assign(lit("("));
    NCC = NCC + 1;
    sub(FLAG, NCC, NCC).assign(sub(NUMBER, NBC, NBC));
    NCC = NCC + 1;
    sub(FLAG, NCC, NCC).assign(lit(")"));
    if (NCC < 8) {
        IDFF = 8 - NCC;
        for (J = 8; J >= IDFF + 1; --J) {
            sub(FLAG, J, J).assign(sub(FLAG, J - IDFF, J - IDFF));
        }
        for (J = 1; J <= IDFF; ++J) {
            sub(FLAG, J, J).assign(lit(" "));
        }
    }
    ATEMP.assign(sub(FLAG, 1, 8));
    return;
}

void DECODEIJ(i64& __restrict__ II, i64& __restrict__ IA, i64& __restrict__ IB) {
    IA = i64(std::sqrt(double(II + II + 1)));
    IB = II - IA * (IA - 1) / 2;
    if (IB > IA) {
        IB = IB - IA;
        IA = IA + 1;
    }
    return;
}

void CANONLP(i64& __restrict__ NATOMS, i64& __restrict__ NLMO, i64* __restrict__ LMOLAB_p, i64* __restrict__ NATNNU_p, double* __restrict__ VLMO_p, i64& __restrict__ NBASIS, double* __restrict__ S_p, char* BFLABE_p, i64* __restrict__ NAOST_p, double* __restrict__ W_p, i64& __restrict__ IOLVBO) {
    FArr<i64, 2> LMOLAB(LMOLAB_p, 2, Dim(1, 0));
    FArr<i64, 1> NATNNU(NATNNU_p, Dim(1, 0));
    FArr<double, 2> VLMO(VLMO_p, NBASIS, Dim(1, 0));
    FArr<double, 1> S(S_p, Dim(1, 0));
    CArr<1> BFLABE(BFLABE_p, 12, Dim(1, 0));
    FArr<i64, 1> NAOST(NAOST_p, Dim(1, 0));
    FArr<double, 1> W(W_p, Dim(1, 0));
    char AOLABEL_s[12000];
    CArr<1> AOLABEL(AOLABEL_s, 12, 1000);
    char ATEMP_s[12];
    FStr ATEMP(ATEMP_s, 12);
    ATEMP.fill();
    char BTEMP_s[12];
    FStr BTEMP(BTEMP_s, 12);
    BTEMP.fill();
    static double VLP_s[10000];
    FArr<double, 1> VLP(VLP_s, 10000);
    double TMPDIR_s[30];
    FArr<double, 2> TMPDIR(TMPDIR_s, 3, 10);
    double VBOLP_s[1000];
    FArr<double, 1> VBOLP(VBOLP_s, 1000);
    double PLVBDIR_s[3];
    FArr<double, 1> PLVBDIR(PLVBDIR_s, 3);
    double VBOLDIR_s[3];
    FArr<double, 1> VBOLDIR(VBOLDIR_s, 3);
    double VTMP_s[1000];
    FArr<double, 1> VTMP(VTMP_s, 1000);
    double RMAT_s[9];
    FArr<double, 2> RMAT(RMAT_s, 3, 3);
    i64 LPTYPE_s[10];
    FArr<i64, 1> LPTYPE(LPTYPE_s, 10);
    double PROJECTION_s[1000];
    FArr<double, 2> PROJECTION(PROJECTION_s, 10, 100);
    double RLP_s[100];
    FArr<double, 1> RLP(RLP_s, 100);
    i64 IN_s[100];
    FArr<i64, 1> IN(IN_s, 100);
    i64 MASKLP_s[100];
    FArr<i64, 1> MASKLP(MASKLP_s, 100);
    i64 LP2LMO_s[10];
    FArr<i64, 1> LP2LMO(LP2LMO_s, 10);
    i64 LMOMAPED_s[100];
    FArr<i64, 1> LMOMAPED(LMOMAPED_s, 100);
    i64 LMOIDX_s[100];
    FArr<i64, 1> LMOIDX(LMOIDX_s, 100);
    i64 NATOMBOND_s[1000];
    FArr<i64, 1> NATOMBOND(NATOMBOND_s, 1000);
    i64 K{};
    i64 IJ{};
    i64 I_{};
    i64 J{};
    i64 II{};
    i64 NACORE{};
    i64 NAB{};
    i64 JJ{};
    i64 LMOID{};
    i64 NATOM1{};
    i64 NATNUM{};
    i64 NAOSTI{};
    i64 NLP{};
    i64 IERR{};
    i64 LPDEX{};
    i64 LPTYPEJ{};
    i64 NAOFRG{};
    i64 KK{};
    double VL{};
    double AB{};
    double PMAX{};
    i64 LMODEX{};
    i64 L{};
    i64 LMODXJ{};
    i64 NSS{};
    i64 NSA{};
    i64 NV{};
    i64 NW{};
    for (K = 1; K <= NATOMS; ++K) {
        NATOMBOND(K) = 0;
    }
    { const i64 hi309_ = NLMO;
      for (K = 1; K <= hi309_; ++K) {
        IJ = LMOLAB(1, K);
        DECODEIJ(IJ, I_, J);
        if (IJ > 0 && I_ != J) {
            NATOMBOND(I_) = NATOMBOND(I_) + 1;
            NATOMBOND(J) = NATOMBOND(J) + 1;
        }
    }
    }
    { const i64 hi310_ = NATOMS;
      for (I_ = 1; I_ <= hi310_; ++I_) {
        if ((NATNNU(I_) >= 7 && NATNNU(I_) <= 9) || (NATNNU(I_) >= 15 && NATNNU(I_) <= 17) || NATNNU(I_) == 35 || NATNNU(I_) == 53) {
            II = I_ * (I_ + 1) / 2;
            NACORE = 0;
            for (J = NLMO; J >= 1; --J) {
                if (LMOLAB(1, J) == II) {
                    NACORE = NACORE + 1;
                    LMOIDX(NACORE) = J;
                    NAB = (NACORE - 1) * NBASIS;
                    JJ = (J - 1) * NBASIS;
                    for (K = 1; K <= NBASIS; ++K) {
                        W(NAB + K) = VLMO(K, J);
                    }
                }
            }
            for (J = 1; J <= NACORE; ++J) {
                LMOID = LMOIDX(J);
                LMOLAB(2, LMOID) = 0;
            }
            NATOM1 = I_;
            NATNUM = NATNNU(NATOM1);
            NAOSTI = NAOST(NATOM1);
            FINDLPDIR(NATOM1, NLP, LPTYPE.ptr(), TMPDIR.ptr(), IERR);
            if (NLP > (4 - NATOMBOND(NATOM1))) NLP = 4 - NATOMBOND(NATOM1);
            NACORE = NLP;
            if (IOLVBO == 0) goto L300;
            for (J = 1; J <= NLP; ++J) {
                LPDEX = J;
                LPTYPEJ = LPTYPE(J);
                LOOKLP(NATNUM, VBOLDIR.ptr(), VBOLP.ptr(), AOLABEL.ptr(), NAOFRG, LPTYPEJ, IOLVBO);
                PLVBDIR(1) = TMPDIR(1, LPDEX);
                PLVBDIR(2) = TMPDIR(2, LPDEX);
                PLVBDIR(3) = TMPDIR(3, LPDEX);
                TRNV2V(VBOLDIR.ptr(), PLVBDIR.ptr(), RMAT.ptr(), IERR);
                if (IERR == 1) ABORT0(lit("CANONLP001"));
                for (K = 1; K <= NBASIS; ++K) {
                    VTMP(K) = 0.0e0;
                }
                for (K = 1; K <= NAOFRG; ++K) {
                    VTMP(NAOSTI + K - 1) = VBOLP(K);
                    ATEMP.assign(AOLABEL(K));
                    BTEMP.assign(BFLABE(NAOSTI + K - 1));
                    if ((fcmp(sub(ATEMP, 11, 12), sub(BTEMP, 11, 12)) != 0)) ABORT0(lit("CANONLP002"));
                }
                ORBTRN(NAOFRG, lv<i64>(1), BFLABE(NAOSTI).p, &VTMP(NAOSTI), RMAT.ptr(), &VTMP(NAOSTI));
                JJ = (J - 1) * NBASIS;
                for (K = 1; K <= NBASIS; ++K) {
                    VLP(JJ + K) = VTMP(K);
                }
            }
            for (J = 1; J <= NLP; ++J) {
                JJ = (J - 1) * NBASIS;
                NORMORB(NBASIS, lv<i64>(1), &VLP(JJ + 1), S.ptr(), IERR);
            }
            for (K = 1; K <= NACORE; ++K) {
                KK = (K - 1) * NBASIS;
                VL = 0.0e0;
                for (J = 1; J <= NLP; ++J) {
                    JJ = (J - 1) * NBASIS;
                    ORBOVL(NBASIS, &VLP(JJ + 1), &W(KK + 1), S.ptr(), AB);
                    PROJECTION(J, K) = AB;
                    VL = VL + AB * AB;
                }
                RLP(K) = VL;
            }
            SHELL(RLP.ptr(), IN.ptr(), NACORE);
            for (J = 1; J <= NACORE; ++J) {
                MASKLP(J) = 0;
                LMOMAPED(J) = 0;
            }
            for (J = NACORE; J >= NACORE - NLP + 1; --J) {
                MASKLP(IN(J)) = 1;
            }
            for (J = 1; J <= NLP; ++J) {
                PMAX = 0.0e0;
                LMODEX = 0;
                for (K = 1; K <= NACORE; ++K) {
                    PROJECTION(J, K) = PROJECTION(J, K) * double(MASKLP(K));
                    if (PMAX < f_abs(PROJECTION(J, K)) && LMOMAPED(K) == 0) {
                        PMAX = f_abs(PROJECTION(J, K));
                        LMODEX = K;
                    }
                }
                if (LMODEX == 0) ABORT0(lit("CANONLP003"));
                LP2LMO(J) = LMODEX;
                LMOMAPED(LMODEX) = 1;
            }
            for (J = 1; J <= NACORE; ++J) {
                LMOLAB(2, LMOIDX(J)) = 0;
            }
            for (J = 1; J <= NLP; ++J) {
                LMOLAB(2, LMOIDX(LP2LMO(J))) = J;
            }
            for (J = 1; J <= NLP; ++J) {
                JJ = (J - 1) * NBASIS;
                for (K = 1; K <= NBASIS; ++K) {
                    VLP(JJ + K) = 0.0e0;
                }
                for (K = 1; K <= NACORE; ++K) {
                    KK = (K - 1) * NBASIS;
                    for (L = 1; L <= NBASIS; ++L) {
                        VLP(JJ + L) = VLP(JJ + L) + PROJECTION(J, K) * W(KK + L);
                    }
                }
                NORMORB(NBASIS, lv<i64>(1), &VLP(JJ + 1), S.ptr(), IERR);
                if (IERR == 1) ABORT0(lit("CANONLP004"));
                LMODXJ = LMOIDX(LP2LMO(J));
                for (L = 1; L <= NBASIS; ++L) {
                    VLMO(L, LMODXJ) = VLP(JJ + L);
                }
            }
            NSS = 1;
            NSA = NSS + NBASIS * NBASIS;
            NV = NSA + NBASIS * NBASIS;
            NW = NV + NBASIS * NBASIS;
            for (J = 1; J <= NBASIS; ++J) {
                JJ = NSS - 1 + (J - 1) * NBASIS;
                for (K = 1; K <= NBASIS; ++K) {
                    W(JJ + K) = S(IJ00(J, K));
                }
            }
            LOWD(NBASIS, NLP, &W(NSS), VLP.ptr(), &W(NSA), &W(NV), &W(NW), IERR);
            if (IERR == 1) ABORT0(lit("CANONLP005"));
            for (J = 1; J <= NLP; ++J) {
                JJ = NV - 1 + (J - 1) * NBASIS;
                LMODXJ = LMOIDX(LP2LMO(J));
                for (L = 1; L <= NBASIS; ++L) {
                    VLMO(L, LMODXJ) = W(JJ + L);
                }
            }
        } else {
            II = I_ * (I_ + 1) / 2;
            for (J = 1; J <= NLMO; ++J) {
                if (LMOLAB(1, J) == II) LMOLAB(2, J) = 0;
            }
        }
        L300:;
    }
    }
    return;
}

void CANONPI(i64& __restrict__ NATOMS, i64& __restrict__ NLMO, i64* __restrict__ LMOLAB_p, double* __restrict__ VLMO_p, i64& __restrict__ NBASIS, double* __restrict__ S_p, double* __restrict__ W_p, i64& __restrict__ IOLVBO, i64& __restrict__ IFAIL) {
    FArr<i64, 2> LMOLAB(LMOLAB_p, 2, Dim(1, 0));
    FArr<double, 2> VLMO(VLMO_p, NBASIS, Dim(1, 0));
    FArr<double, 1> S(S_p, Dim(1, 0));
    FArr<double, 1> W(W_p, Dim(1, 0));
    static double BLMO_s[10000];
    FArr<double, 1> BLMO(BLMO_s, 10000);
    double PROJECTION_s[1000];
    FArr<double, 2> PROJECTION(PROJECTION_s, 10, 100);
    i64 LPI2LMO_s[10];
    FArr<i64, 1> LPI2LMO(LPI2LMO_s, 10);
    i64 LMOMAPED_s[100];
    FArr<i64, 1> LMOMAPED(LMOMAPED_s, 100);
    i64 LMOIDX_s[100];
    FArr<i64, 1> LMOIDX(LMOIDX_s, 100);
    i64 IA{};
    i64 IB{};
    i64 IAXX{};
    i64 IBXX{};
    i64 IAB{};
    i64 LMOBONDS{};
    i64 J{};
    i64 NAB{};
    i64 JJ{};
    i64 K{};
    i64 IERR{};
    i64 NBLMO{};
    i64 KK{};
    double VL{};
    double AB{};
    double PMAX{};
    i64 LMODEX{};
    i64 L{};
    i64 LMODXJ{};
    i64 NSS{};
    i64 NSA{};
    i64 NV{};
    i64 NW{};
    IFAIL = 0;
    { const i64 hi311_ = NATOMS;
      for (IA = 1; IA <= hi311_; ++IA) {
        { const i64 hi312_ = NATOMS;
          for (IB = IA + 1; IB <= hi312_; ++IB) {
            IAXX = IA;
            IBXX = IB;
            IAB = IB * (IB - 1) / 2 + IA;
            LMOBONDS = 0;
            for (J = 1; J <= NLMO; ++J) {
                if (LMOLAB(1, J) == IAB) {
                    LMOBONDS = LMOBONDS + 1;
                    LMOLAB(2, J) = LMOBONDS;
                    LMOIDX(LMOBONDS) = J;
                    NAB = (LMOBONDS - 1) * NBASIS;
                    JJ = (J - 1) * NBASIS;
                    for (K = 1; K <= NBASIS; ++K) {
                        W(NAB + K) = VLMO(K, J);
                    }
                }
            }
            for (J = 1; J <= LMOBONDS; ++J) {
                JJ = (J - 1) * NBASIS;
                for (K = 1; K <= NBASIS; ++K) {
                }
            }
            if (LMOBONDS <= 2 || IOLVBO == 0) goto L300;
            GENBDLMO(IAXX, IBXX, NBASIS, BLMO.ptr(), LMOBONDS, IOLVBO, IERR);
            if (IERR == 1) {
                IFAIL = 1;
                goto L300;
            }
            NBLMO = LMOBONDS;
            for (J = 1; J <= NBLMO; ++J) {
                JJ = (J - 1) * NBASIS;
                NORMORB(NBASIS, lv<i64>(1), &BLMO(JJ + 1), S.ptr(), IERR);
            }
            for (K = 1; K <= LMOBONDS; ++K) {
                KK = (K - 1) * NBASIS;
                VL = 0.0e0;
                for (J = 1; J <= NBLMO; ++J) {
                    JJ = (J - 1) * NBASIS;
                    ORBOVL(NBASIS, &BLMO(JJ + 1), &W(KK + 1), S.ptr(), AB);
                    PROJECTION(J, K) = AB;
                    VL = VL + AB * AB;
                }
            }
            for (J = 1; J <= LMOBONDS; ++J) {
                LMOMAPED(J) = 0;
            }
            for (J = 1; J <= NBLMO; ++J) {
                PMAX = 0.0e0;
                LMODEX = 0;
                for (K = 1; K <= LMOBONDS; ++K) {
                    if (PMAX < f_abs(PROJECTION(J, K)) && LMOMAPED(K) == 0) {
                        PMAX = f_abs(PROJECTION(J, K));
                        LMODEX = K;
                    }
                }
                if (LMODEX == 0) ABORT0(lit("CANONPIX  "));
                LPI2LMO(J) = LMODEX;
                LMOMAPED(LMODEX) = 1;
            }
            for (J = 1; J <= NBLMO; ++J) {
                JJ = (J - 1) * NBASIS;
                for (K = 1; K <= NBASIS; ++K) {
                    BLMO(JJ + K) = 0.0e0;
                }
                for (K = 1; K <= LMOBONDS; ++K) {
                    KK = (K - 1) * NBASIS;
                    for (L = 1; L <= NBASIS; ++L) {
                        BLMO(JJ + L) = BLMO(JJ + L) + PROJECTION(J, K) * W(KK + L);
                    }
                }
                LMODXJ = LMOIDX(LPI2LMO(J));
                for (L = 1; L <= NBASIS; ++L) {
                    VLMO(L, LMODXJ) = BLMO(JJ + L);
                }
                LMOLAB(2, LMODXJ) = J;
            }
            NSS = 1;
            NSA = NSS + NBASIS * NBASIS;
            NV = NSA + NBASIS * NBASIS;
            NW = NV + NBASIS * NBASIS;
            for (J = 1; J <= NBASIS; ++J) {
                JJ = NSS - 1 + (J - 1) * NBASIS;
                for (K = 1; K <= NBASIS; ++K) {
                    W(JJ + K) = S(IJ00(J, K));
                }
            }
            LOWD(NBASIS, LMOBONDS, &W(NSS), BLMO.ptr(), &W(NSA), &W(NV), &W(NW), IERR);
            if (IERR == 1) ABORT0(lit("CANONPI01 "));
            for (J = 1; J <= NBLMO; ++J) {
                JJ = NV - 1 + (J - 1) * NBASIS;
                LMODXJ = LMOIDX(LPI2LMO(J));
                for (L = 1; L <= NBASIS; ++L) {
                }
            }
            L300:;
        }
        }
    }
    }
    return;
}

void GENBDLMO(i64& __restrict__ NATOM1, i64& __restrict__ NATOM2, i64& __restrict__ NBASIS, double* __restrict__ BLMO_p, i64& __restrict__ LMOBONDS, i64& __restrict__ IOLVBO, i64& __restrict__ IERR) {
    FArr<double, 2> BLMO(BLMO_p, NBASIS, Dim(1, 0));
    double VBOD1_s[3];
    FArr<double, 1> VBOD1(VBOD1_s, 3);
    double VBOD2_s[3];
    FArr<double, 1> VBOD2(VBOD2_s, 3);
    double V1_s[2000];
    FArr<double, 1> V1(V1_s, 2000);
    double V2_s[2000];
    FArr<double, 1> V2(V2_s, 2000);
    i64 I_{};
    i64 NBTYPE{};
    double AB{};
    double FACTOR{};
    i64 J{};
    IERR = 0;
    { const i64 hi313_ = LMOBONDS;
      for (I_ = 1; I_ <= hi313_; ++I_) {
        NBTYPE = I_;
        AVBOGEN(NATOM1, NATOM2, NBTYPE, V1.ptr(), VBOD1.ptr(), IOLVBO, IERR);
        AVBOGEN(NATOM2, NATOM1, NBTYPE, V2.ptr(), VBOD2.ptr(), IOLVBO, IERR);
        DOTPROD(VBOD1.ptr(), VBOD2.ptr(), AB);
        if (f_abs(AB) < 0.866e0) {
            IERR = 1;
            return;
        } else {
            FACTOR = 1.0e0;
            if (f_abs(AB) < 0.0e0) FACTOR = -1.0e0;
            for (J = 1; J <= NBASIS; ++J) {
                BLMO(J, I_) = V1(J) + FACTOR * V2(J);
            }
        }
    }
    }
    return;
}

void NORMORB(i64& __restrict__ NBASIS, i64& __restrict__ NORB, double* __restrict__ A_p, double* __restrict__ S_p, i64& __restrict__ IERR) {
    constexpr double EPS = 0.000001e0;
    FArr<double, 2> A(A_p, NBASIS, NORB);
    FArr<double, 1> S(S_p, Dim(1, 0));
    i64 I_{};
    double SUM{};
    i64 J{};
    i64 K{};
    IERR = 0;
    for (I_ = 1; I_ <= NORB; ++I_) {
        SUM = 0.0e0;
        for (J = 1; J <= NBASIS; ++J) {
            for (K = 1; K <= NBASIS; ++K) {
                SUM = SUM + A(J, I_) * S(IJ00(J, K)) * A(K, I_);
            }
        }
        SUM = std::sqrt(SUM);
        if (SUM < EPS) {
            IERR = 1;
            return;
        }
        for (J = 1; J <= NBASIS; ++J) {
            A(J, I_) = A(J, I_) / SUM;
        }
    }
    return;
}

void ORBOVL(i64& __restrict__ NBASIS, double* __restrict__ A_p, double* __restrict__ B_p, double* __restrict__ S_p, double& __restrict__ AB) {
    FArr<double, 1> A(A_p, NBASIS);
    FArr<double, 1> B(B_p, NBASIS);
    FArr<double, 1> S(S_p, Dim(1, 0));
    i64 I_{};
    i64 J{};
    AB = 0.0e0;
    for (I_ = 1; I_ <= NBASIS; ++I_) {
        for (J = 1; J <= NBASIS; ++J) {
            AB = AB + A(I_) * S(IJ00(I_, J)) * B(J);
        }
    }
    return;
}
