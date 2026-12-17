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

// Orbital localisation
// Translated from vb2000.f by tools/f2cpp (direct translation, Fortran names and
// semantics preserved).  Routines: LOCAPM, LOCANVBO, LOCALI, SETMASK, MULLIKEN, BINSEARCH, QUICKSCANE, MC2, CHALMO
#include "vb2000_decl.hpp"

#include <algorithm>
#include <vector>

void LOCAPM(i64& __restrict__ N, i64& __restrict__ NLOCAL, i64& __restrict__ NATOMS, i64* __restrict__ NAO_p, double* __restrict__ S_p, double* __restrict__ W_p, double* __restrict__ V_p, double* __restrict__ PGM_p, double* __restrict__ EIG_p, i64& __restrict__ LVIR, i64& __restrict__ LPTALL, char* BFLABE_p, double& __restrict__ CSPLIT, i64& __restrict__ LPIMO) {
    constexpr double EPS = 0.5e-6;
    constexpr double ANGLES = 0.01e0;
    constexpr i64 MAXIT = 150;
    constexpr i64 MAXBF = 5000;
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    FArr<i64, 1> NAO(NAO_p, Dim(1, 0));
    FArr<double, 1> S(S_p, Dim(1, 0));
    FArr<double, 2> W(W_p, N, Dim(1, 0));
    FArr<double, 2> V(V_p, N, Dim(1, 0));
    FArr<double, 2> PGM(PGM_p, NATOMS, NLOCAL);
    FArr<double, 1> EIG(EIG_p, Dim(1, 0));
    CArr<1> BFLABE(BFLABE_p, 12, Dim(1, 0));
    char DUMMY_s[12];
    FStr DUMMY(DUMMY_s, 12);
    DUMMY.fill();
    double RI_s[5000];
    FArr<double, 1> RI(RI_s, MAXBF);
    double RJ_s[5000];
    FArr<double, 1> RJ(RJ_s, MAXBF);
    i64 NA_s[5000];
    FArr<i64, 1> NA(NA_s, MAXBF);
    double SPAS_s[5000];
    FArr<double, 1> SPAS(SPAS_s, MAXBF);
    double SPAT_s[5000];
    FArr<double, 1> SPAT(SPAT_s, MAXBF);
    double TPAT_s[5000];
    FArr<double, 1> TPAT(TPAT_s, MAXBF);
    double ELMO_s[5000];
    FArr<double, 1> ELMO(ELMO_s, 5000);
    i64 LPFLAG_s[5000];
    FArr<i64, 1> LPFLAG(LPFLAG_s, 5000);
    double TX_s[5000];
    FArr<double, 1> TX(TX_s, 5000);
    i64 IOENGI{};
    i64 LPTVIR{};
    i64 IOK{};
    i64 ITER{};
    i64 NT{};
    i64 I_{};
    i64 J{};
    i64 NATOMX{};
    double SA{};
    double CA{};
    i64 K{};
    double SK{};
    double ELGAP{};
    double ELGAPM{};
    i64 NROT{};
    double ALPHAM{};
    double DELTAE{};
    i64 L{};
    i64 KL{};
    i64 NATM{};
    double AST{};
    double BST{};
    double SI4A{};
    double ALPHA{};
    i64 KN{};
    i64 LN{};
    double FPGM{};
    double SPGM{};
    double RPGM{};
    DUMMY.assign(lit("            "));
    GETIOUNIT(lit("IOENGI  "), IOENGI);
    if (LVIR == 1) {
        LPTVIR = 0;
        LOCTOR(IOENGI, lit("$LPTVIR").p, lv<i64>(7), IOK, lv<i64>(0));
        if (IOK == 1) {
            {
                In ior_(IOENGI, nullptr, nullptr);
                ior_ >> LPTVIR;
            }
        }
        if (LPTVIR > NLOCAL) LPTVIR = NLOCAL;
    }
    if (N > 5000) ABORT0(lit("LOCAPM01  "));
    ITER = 0;
    NT = 0;
    for (I_ = 1; I_ <= NATOMS; ++I_) {
        for (J = 1; J <= NAO(I_); ++J) {
            NT = NT + 1;
            NA(NT) = I_;
        }
    }
    NATOMX = NATOMS;
    if (LPIMO == 1) {
        NT = N;
        for (J = 1; J <= N; ++J) {
            NA(J) = J;
        }
        NATOMX = N;
    }
    if (NT != N || NT > MAXBF) {
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit("DATA WRONG !");
        }
        ABORT0(lit("LOCAPM02  "));
    }
    for (I_ = 1; I_ <= N; ++I_) {
        for (J = 1; J <= NLOCAL; ++J) {
            W(I_, J) = 0.0e0;
        }
        W(I_, I_) = 1.0e0;
        ELMO(I_) = EIG(I_);
    }
    { const i64 hi271_ = NLOCAL;
      for (I_ = 1; I_ <= hi271_; ++I_) {
        { const i64 hi272_ = NLOCAL;
          for (J = I_ + 1; J <= hi272_; ++J) {
            QUICKSCANE(N, &V(1, I_), &V(1, J), S.ptr(), NA.ptr(), lv<double>(ANGLES), SA, CA);
            if (LPIMO == 1) {
                CA = std::cos(ANGLES);
                SA = std::sin(ANGLES);
            }
            for (K = 1; K <= N; ++K) {
                SK = V(K, I_);
                V(K, I_) = CA * V(K, I_) + SA * V(K, J);
                V(K, J) = CA * V(K, J) - SA * SK;
                SK = W(K, I_);
                W(K, I_) = CA * W(K, I_) + SA * W(K, J);
                W(K, J) = CA * W(K, J) - SA * SK;
            }
        }
        }
    }
    }
    ELGAP = 1.0e0;
    ELGAPM = f_abs(EIG(NLOCAL) - EIG(1)) + 1.0e-5;
    L10:;
    ITER = ITER + 1;
    NROT = 0;
    ALPHAM = 0.0e0;
    for (I_ = 1; I_ <= NLOCAL; ++I_) {
        for (J = I_ + 1; J <= NLOCAL; ++J) {
            DELTAE = f_abs(EIG(J) - EIG(I_));
            if (DELTAE > ELGAP) goto L101;
            for (K = 1; K <= N; ++K) {
                RI(K) = 0.0e0;
                RJ(K) = 0.0e0;
                for (L = 1; L <= N; ++L) {
                    if (K > L) {
                        KL = K * (K - 1) / 2 + L;
                    } else {
                        KL = L * (L - 1) / 2 + K;
                    }
                    RI(K) = RI(K) + 0.5e0 * V(L, I_) * S(KL);
                    RJ(K) = RJ(K) + 0.5e0 * V(L, J) * S(KL);
                }
            }
            for (K = 1; K <= NATOMX; ++K) {
                SPAS(K) = 0.0e0;
                TPAT(K) = 0.0e0;
                SPAT(K) = 0.0e0;
            }
            for (K = 1; K <= N; ++K) {
                NATM = NA(K);
                SPAS(NATM) = SPAS(NATM) + V(K, I_) * RI(K) * 2.0e0;
                TPAT(NATM) = TPAT(NATM) + V(K, J) * RJ(K) * 2.0e0;
                SPAT(NATM) = SPAT(NATM) + V(K, J) * RI(K) + V(K, I_) * RJ(K);
            }
            AST = 0.0e0;
            BST = 0.0e0;
            for (K = 1; K <= NATOMX; ++K) {
                AST = AST + f_pow(SPAT(K), 2) - f_pow((SPAS(K) - TPAT(K)), 2) / 4.0e0;
                BST = BST + (SPAS(K) - TPAT(K)) * SPAT(K);
            }
            if (f_abs(BST) > EPS) {
                SI4A = BST / std::sqrt((f_pow(AST, 2) + f_pow(BST, 2)));
                ALPHA = std::asin(SI4A) / 4.0e0;
                if (f_abs(ALPHA) > ALPHAM) ALPHAM = f_abs(ALPHA);
                if (f_abs(ALPHA) > EPS) {
                    NROT = NROT + 1;
                    CA = std::cos(ALPHA);
                    SA = std::sin(ALPHA);
                    for (K = 1; K <= N; ++K) {
                        SK = V(K, I_);
                        V(K, I_) = CA * V(K, I_) + SA * V(K, J);
                        V(K, J) = CA * V(K, J) - SA * SK;
                        SK = W(K, I_);
                        W(K, I_) = CA * W(K, I_) + SA * W(K, J);
                        W(K, J) = CA * W(K, J) - SA * SK;
                    }
                }
            }
            L101:;
        }
    }
    if (NROT > 0 && ITER <= MAXIT) goto L10;
    if (NROT == 0 || ((ITER / 10) * 10 == ITER)) {
        ELGAP = ELGAP + ELGAP;
    }
    if (ITER <= MAXIT && (ELGAP <= ELGAPM * double(2) || NROT > 0)) goto L10;
    for (I_ = 1; I_ <= NLOCAL; ++I_) {
        ELMO(I_) = 0.0e0;
        for (J = 1; J <= NLOCAL; ++J) {
            ELMO(I_) = ELMO(I_) + W(J, I_) * W(J, I_) * EIG(J);
        }
    }
    if (LPIMO == 1) return;
    RORDER(V.ptr(), W.ptr(), ELMO.ptr(), NLOCAL, N);
    for (I_ = 1; I_ <= NLOCAL; ++I_) {
        for (K = 1; K <= NATOMS; ++K) {
            PGM(K, I_) = 0.0e0;
        }
        for (K = 1; K <= N; ++K) {
            KN = NA(K);
            for (L = 1; L <= N; ++L) {
                LN = NA(L);
                if (K > L) {
                    KL = K * (K - 1) / 2 + L;
                } else {
                    KL = L * (L - 1) / 2 + K;
                }
                PGM(KN, I_) = PGM(KN, I_) + V(L, I_) * S(KL) * V(K, I_);
                PGM(LN, I_) = PGM(LN, I_) + V(L, I_) * S(KL) * V(K, I_);
            }
        }
        LPFLAG(I_) = 0;
        FPGM = 0.0e0;
        SPGM = 0.0e0;
        for (L = 1; L <= NATOMS; ++L) {
            if (f_abs(PGM(L, I_)) > FPGM) {
                SPGM = FPGM;
                FPGM = f_abs(PGM(L, I_));
            } else if (f_abs(PGM(L, I_)) > SPGM) {
                SPGM = f_abs(PGM(L, I_));
            }
        }
        RPGM = SPGM / FPGM;
        if (RPGM < CSPLIT) LPFLAG(I_) = 1;
    }
    for (I_ = 1; I_ <= NLOCAL; ++I_) {
        TX(I_) = 1.0e-10 * double(I_) - double(LPFLAG(I_));
    }
    RORDER(ELMO.ptr(), W.ptr(), TX.ptr(), NLOCAL, lv<i64>(1));
    for (I_ = 1; I_ <= NLOCAL; ++I_) {
        TX(I_) = 1.0e-10 * double(I_) - double(LPFLAG(I_));
    }
    RORDER(PGM.ptr(), W.ptr(), TX.ptr(), NLOCAL, NATOMS);
    for (I_ = 1; I_ <= NLOCAL; ++I_) {
        TX(I_) = 1.0e-10 * double(I_) - double(LPFLAG(I_));
    }
    RORDER(V.ptr(), W.ptr(), TX.ptr(), NLOCAL, N);
    for (I_ = 1; I_ <= NLOCAL; ++I_) {
        EIG(I_) = ELMO(I_);
    }
    if (LPTALL == 1) {
        if (LVIR == 0) MPRINT(V.ptr(), ELMO.ptr(), N, NLOCAL, lv<i64>(1), BFLABE.ptr(), DUMMY.p);
        if (LVIR == 1) MPRINT(V.ptr(), ELMO.ptr(), N, LPTVIR, lv<i64>(1), BFLABE.ptr(), DUMMY.p);
    }
    return;
}

void LOCANVBO(i64& __restrict__ MORB, double* __restrict__ BASIS_p) {
    constexpr i64 MAXCEN = 200;
    constexpr i64 MAXBFN = 1350;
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
    FArr<double, 1> BASIS(BASIS_p, Dim(1, 0));
    std::vector<double> scratch;
    FArr<double, 1> W;
    i64 NAT_s[1350];
    FArr<i64, 1> NAT(NAT_s, MAXBFN);
    static i64 MASKLOCA_s[40000];
    FArr<i64, 1> MASKLOCA(MASKLOCA_s, 40000L);
    i64 IOENGI{};
    i64 IOK{};
    i64 NNS{};
    i64 NPGM{};
    i64 NWK{};
    i64 NT{};
    i64 I_{};
    i64 J{};
    GETIOUNIT(lit("IOENGI  "), IOENGI);
    LOCTOR(IOENGI, lit("$NOLOCVBO").p, lv<i64>(9), IOK, lv<i64>(0));
    if (IOK == 1) {
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit("VBO LOCALIZATION IS DISABLED FOR CASVB");
        }
        return;
    }
    if (MORB > 200) ABORT0(lit("LOCANVBO01"));
    NNS = 1;
    NPGM = NNS + NBASIS * (NBASIS + 1) / 2;
    NWK = NPGM + NATOM * MORB;
    // Packed overlap, atomic populations, and the Hamiltonian/localization work area.
    scratch.assign(static_cast<size_t>(NWK - 1 + std::max(NBASIS * (NBASIS + 1) / 2, NBASIS * MORB)), 0.0);
    W = FArr<double, 1>(scratch.data(), Dim(1, 0));
    NT = 0;
    for (I_ = 1; I_ <= NATOM; ++I_) {
        for (J = 1; J <= NATBAS(I_); ++J) {
            NT = NT + 1;
            NAT(NT) = I_;
        }
    }
    READ1E(&W(NNS), &W(NWK));
    MULLIKEN(NBASIS, MORB, BASIS.ptr(), &W(NNS), NAT.ptr(), NATOM, &W(NPGM));
    SETMASK(MORB, NATOM, &W(NPGM), MASKLOCA.ptr());
    LOCALI(NBASIS, MORB, NATOM, NATBAS.ptr(), &W(NNS), &W(NWK), BASIS.ptr(), &W(NPGM), MASKLOCA.ptr());
    return;
}

void LOCALI(i64& __restrict__ N, i64& __restrict__ NLOCAL, i64& __restrict__ NATOMS, i64* __restrict__ NAO_p, double* __restrict__ S_p, double* __restrict__ W_p, double* __restrict__ V_p, double* __restrict__ PGM_p, i64* __restrict__ MASKLOCA_p) {
    constexpr i64 MAXBF = 5000;
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    FArr<i64, 1> NAO(NAO_p, Dim(1, 0));
    FArr<double, 1> S(S_p, Dim(1, 0));
    FArr<double, 2> W(W_p, N, Dim(1, 0));
    FArr<double, 2> V(V_p, N, Dim(1, 0));
    FArr<double, 2> PGM(PGM_p, NATOMS, NLOCAL);
    FArr<i64, 2> MASKLOCA(MASKLOCA_p, NLOCAL, NLOCAL);
    i64 NA_s[5000];
    FArr<i64, 1> NA(NA_s, MAXBF);
    i64 NT{};
    i64 I_{};
    i64 J{};
    i64 NSEARCH{};
    i64 NSCANE{};
    double CRANGE{};
    i64 L{};
    i64 K{};
    i64 KN{};
    i64 LN{};
    i64 KL{};
    if (N > MAXBF) ABORT0(lit("LOCALI01  "));
    NT = 0;
    for (I_ = 1; I_ <= NATOMS; ++I_) {
        for (J = 1; J <= NAO(I_); ++J) {
            NT = NT + 1;
            NA(NT) = I_;
        }
    }
    if (NT != N || NT > MAXBF) {
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit("DATA WRONG !");
        }
        ABORT0(lit("LOCALI02  "));
    }
    for (I_ = 1; I_ <= NLOCAL; ++I_) {
        for (J = 1; J <= N; ++J) {
            W(J, I_) = V(J, I_);
        }
    }
    NSEARCH = 4;
    NSCANE = 20;
    CRANGE = 0.5e0;
    for (L = 1; L <= NSEARCH; ++L) {
        { const i64 hi273_ = NLOCAL;
          for (I_ = 1; I_ <= hi273_; ++I_) {
            { const i64 hi274_ = NLOCAL;
              for (J = 1; J <= hi274_; ++J) {
                if (MASKLOCA(I_, J) == 0) goto L4;
                BINSEARCH(N, &W(1, I_), &V(1, J), S.ptr(), NA.ptr(), CRANGE, NSCANE);
                L4:;
            }
            }
        }
        }
        CRANGE = CRANGE / 10.0e0;
        for (I_ = 1; I_ <= NLOCAL; ++I_) {
            for (J = 1; J <= N; ++J) {
                V(J, I_) = W(J, I_);
            }
        }
    }
    for (I_ = 1; I_ <= NLOCAL; ++I_) {
        for (J = 1; J <= N; ++J) {
            V(J, I_) = W(J, I_);
        }
    }
    for (I_ = 1; I_ <= NLOCAL; ++I_) {
        for (K = 1; K <= NATOMS; ++K) {
            PGM(K, I_) = 0.0e0;
        }
        for (K = 1; K <= N; ++K) {
            KN = NA(K);
            for (L = 1; L <= N; ++L) {
                LN = NA(L);
                if (K > L) {
                    KL = K * (K - 1) / 2 + L;
                } else {
                    KL = L * (L - 1) / 2 + K;
                }
                PGM(KN, I_) = PGM(KN, I_) + V(L, I_) * S(KL) * V(K, I_);
                PGM(LN, I_) = PGM(LN, I_) + V(L, I_) * S(KL) * V(K, I_);
            }
        }
    }
    return;
}

void SETMASK(i64& __restrict__ MORB, i64& __restrict__ NATOMS, double* __restrict__ PGM_p, i64* __restrict__ MASKLOCA_p) {
    FArr<double, 2> PGM(PGM_p, NATOMS, MORB);
    FArr<i64, 2> MASKLOCA(MASKLOCA_p, MORB, MORB);
    i64 MOATOM_s[1000];
    FArr<i64, 1> MOATOM(MOATOM_s, 1000);
    double PGMT_s[1000];
    FArr<double, 1> PGMT(PGMT_s, 1000);
    i64 NWA_s[1000];
    FArr<i64, 1> NWA(NWA_s, 1000);
    i64 I_{};
    i64 M4{};
    i64 J{};
    { const i64 hi275_ = MORB;
      for (I_ = 1; I_ <= hi275_; ++I_) {
        M4 = 4;
        if (M4 > NATOMS) M4 = NATOMS;
        for (J = 1; J <= NATOMS; ++J) {
            PGMT(J) = PGM(J, I_);
        }
        SHELL(PGMT.ptr(), NWA.ptr(), NATOMS);
        for (J = 1; J <= M4; ++J) {
        }
        MOATOM(I_) = NWA(NATOMS);
    }
    }
    for (I_ = 1; I_ <= MORB; ++I_) {
        for (J = 1; J <= MORB; ++J) {
            MASKLOCA(I_, J) = 1;
            if (MOATOM(I_) == MOATOM(J)) MASKLOCA(I_, J) = 0;
            if (I_ == J) MASKLOCA(I_, J) = 0;
        }
    }
    return;
}

void MULLIKEN(i64& __restrict__ N, i64& __restrict__ NORB, double* __restrict__ V_p, double* __restrict__ S_p, i64* __restrict__ NA_p, i64& __restrict__ NATOMS, double* __restrict__ PGM_p) {
    FArr<double, 2> V(V_p, N, NORB);
    FArr<double, 1> S(S_p, Dim(1, 0));
    FArr<i64, 1> NA(NA_p, Dim(1, 0));
    FArr<double, 2> PGM(PGM_p, NATOMS, NORB);
    i64 I_{};
    i64 K{};
    i64 KN{};
    i64 L{};
    double FACTOR{};
    i64 LN{};
    i64 KL{};
    for (I_ = 1; I_ <= NORB; ++I_) {
        for (K = 1; K <= NATOMS; ++K) {
            PGM(K, I_) = 0.0e0;
        }
        for (K = 1; K <= N; ++K) {
            KN = NA(K);
            for (L = 1; L <= K; ++L) {
                FACTOR = 1.0e0;
                if (K == L) FACTOR = 0.5e0;
                LN = NA(L);
                if (K > L) {
                    KL = K * (K - 1) / 2 + L;
                } else {
                    KL = L * (L - 1) / 2 + K;
                }
                PGM(KN, I_) = PGM(KN, I_) + FACTOR * V(L, I_) * S(KL) * V(K, I_);
                PGM(LN, I_) = PGM(LN, I_) + FACTOR * V(L, I_) * S(KL) * V(K, I_);
            }
        }
    }
    return;
}

void BINSEARCH(i64& __restrict__ N, double* __restrict__ W_p, double* __restrict__ V_p, double* __restrict__ S_p, i64* __restrict__ NA_p, double& __restrict__ CRANGE, i64& __restrict__ NSCANE) {
    FArr<double, 1> W(W_p, Dim(1, 0));
    FArr<double, 1> V(V_p, Dim(1, 0));
    FArr<double, 1> S(S_p, Dim(1, 0));
    FArr<i64, 1> NA(NA_p, Dim(1, 0));
    double VT_s[5000];
    FArr<double, 1> VT(VT_s, 5000);
    double C1{};
    double C2{};
    double C2MAX{};
    double CCMX{};
    i64 I_{};
    double CX{};
    i64 K{};
    double CMX{};
    C1 = -CRANGE;
    C2 = CRANGE;
    C2MAX = 0.0e0;
    CCMX = 0.0e0;
    { const i64 hi276_ = NSCANE + 1;
      for (I_ = 1; I_ <= hi276_; ++I_) {
        CX = C1 + double(I_ - 1) * (C2 - C1) / double(NSCANE);
        for (K = 1; K <= N; ++K) {
            VT(K) = W(K) + CX * V(K);
        }
        MC2(N, VT.ptr(), S.ptr(), NA.ptr(), CMX, lv<i64>(3));
        if (CMX > C2MAX) {
            C2MAX = CMX;
            CCMX = CX;
        }
    }
    }
    for (K = 1; K <= N; ++K) {
        W(K) = W(K) + CCMX * V(K);
    }
    MC2(N, W.ptr(), S.ptr(), NA.ptr(), CMX, lv<i64>(3));
    return;
}

void QUICKSCANE(i64& __restrict__ N, double* __restrict__ V1_p, double* __restrict__ V2_p, double* __restrict__ S_p, i64* __restrict__ NA_p, double& __restrict__ SANGLE, double& __restrict__ SINA, double& __restrict__ COSA) {
    FArr<double, 1> V1(V1_p, Dim(1, 0));
    FArr<double, 1> V2(V2_p, Dim(1, 0));
    FArr<double, 1> S(S_p, Dim(1, 0));
    FArr<i64, 1> NA(NA_p, Dim(1, 0));
    double VT1_s[5000];
    FArr<double, 1> VT1(VT1_s, 5000);
    double VT2_s[5000];
    FArr<double, 1> VT2(VT2_s, 5000);
    double C1{};
    double C2{};
    double C2MAX{};
    double CCMX{};
    i64 NSCANE{};
    i64 NMID{};
    double C2Z{};
    i64 I_{};
    double CX{};
    double SA{};
    double CA{};
    i64 K{};
    double CMA{};
    double CMB{};
    double CMX{};
    C1 = -SANGLE;
    C2 = SANGLE;
    C2MAX = 0.0e0;
    CCMX = 0.0e0;
    NSCANE = 2;
    NMID = NSCANE / 2 + 1;
    C2Z = 0.0e0;
    for (I_ = 1; I_ <= NSCANE + 1; ++I_) {
        CX = C1 + double(I_ - 1) * (C2 - C1) / double(NSCANE);
        SA = std::sin(CX);
        CA = std::cos(CX);
        for (K = 1; K <= N; ++K) {
            VT1(K) = CA * V1(K) + SA * V2(K);
            VT2(K) = CA * V2(K) - SA * V1(K);
        }
        MC2(N, VT1.ptr(), S.ptr(), NA.ptr(), CMA, lv<i64>(1));
        MC2(N, VT2.ptr(), S.ptr(), NA.ptr(), CMB, lv<i64>(1));
        CMX = CMA + CMB;
        if (I_ == NMID) C2Z = CMX;
        if (CMX > C2MAX) {
            C2MAX = CMX;
            CCMX = CX;
        }
    }
    if (f_abs((C2Z - C2MAX) / SANGLE) < 0.0001e0) CCMX = 0.001e0 * SANGLE;
    SINA = std::sin(CCMX);
    COSA = std::cos(CCMX);
    return;
}

void MC2(i64& __restrict__ N, double* __restrict__ V_p, double* __restrict__ S_p, i64* __restrict__ NA_p, double& __restrict__ C2, i64& __restrict__ IOP) {
    FArr<double, 1> V(V_p, Dim(1, 0));
    FArr<double, 1> S(S_p, Dim(1, 0));
    FArr<i64, 1> NA(NA_p, Dim(1, 0));
    double CHARGE_s[5000];
    FArr<double, 1> CHARGE(CHARGE_s, 5000);
    double CSITE_s[5000];
    FArr<double, 1> CSITE(CSITE_s, 5000);
    double CSQ_s[5000];
    FArr<double, 1> CSQ(CSQ_s, 5000);
    i64 NATOMS{};
    i64 I_{};
    i64 IERR{};
    i64 IJ{};
    i64 NAI{};
    i64 J{};
    double FACTOR{};
    i64 NAJ{};
    double C1{};
    NATOMS = NA(N);
    for (I_ = 1; I_ <= NATOMS; ++I_) {
        CHARGE(I_) = 0.0e0;
        CSQ(I_) = 0.0e0;
        CSITE(I_) = 0.0e0;
    }
    NORMORB(N, lv<i64>(1), V.ptr(), S.ptr(), IERR);
    IJ = 0;
    for (I_ = 1; I_ <= N; ++I_) {
        NAI = NA(I_);
        CSQ(NAI) = CSQ(NAI) + V(I_) * V(I_);
        for (J = 1; J <= I_; ++J) {
            FACTOR = 1.0e0;
            if (I_ == J) FACTOR = 0.5e0;
            IJ = IJ + 1;
            NAJ = NA(J);
            CHARGE(NAI) = CHARGE(NAI) + FACTOR * V(I_) * V(J) * S(IJ);
            CHARGE(NAJ) = CHARGE(NAJ) + FACTOR * V(I_) * V(J) * S(IJ);
            if (NAI == NAJ) CSITE(NAI) = CSITE(NAI) + 2.0e0 * FACTOR * V(I_) * V(J) * S(IJ);
        }
    }
    C2 = 0.0e0;
    C1 = 0.0e0;
    for (I_ = 1; I_ <= NATOMS; ++I_) {
        if (IOP == 1) {
            C1 = C1 + CHARGE(I_);
        } else if (IOP == 2) {
            C1 = C1 + CSQ(I_);
        } else if (IOP == 3) {
            C1 = C1 + CSITE(I_);
        } else {
            ABORT0(lit("MC20000001"));
        }
    }
    for (I_ = 1; I_ <= NATOMS; ++I_) {
        if (IOP == 1) {
            C2 = C2 + CHARGE(I_) * CHARGE(I_);
        } else if (IOP == 2) {
            C2 = C2 + CSQ(I_) * CSQ(I_);
        } else if (IOP == 3) {
            C2 = C2 + CSITE(I_) * CSITE(I_);
        } else {
            ABORT0(lit("MC20000002"));
        }
    }
    C2 = C2 / (C1 * C1);
    return;
}

void CHALMO(i64& __restrict__ M, i64& __restrict__ NCORE, i64& __restrict__ NATOM, i64* __restrict__ NATBAS_p, char* BFLABE_p, double* __restrict__ WBASIS_p, double* __restrict__ S_p, double* __restrict__ PGM_p, double* __restrict__ W_p, double* __restrict__ E_p, double* __restrict__ CHAMAX_p, i64* __restrict__ MAXCHA_p, double& __restrict__ CSPLIT, i64& __restrict__ LPTALL) {
    FArr<i64, 1> NATBAS(NATBAS_p, Dim(1, 0));
    CArr<1> BFLABE(BFLABE_p, 12, Dim(1, 0));
    FArr<double, 2> WBASIS(WBASIS_p, M, Dim(1, 0));
    FArr<double, 1> S(S_p, Dim(1, 0));
    FArr<double, 2> PGM(PGM_p, NATOM, Dim(1, 0));
    FArr<double, 1> W(W_p, Dim(1, 0));
    FArr<double, 1> E(E_p, Dim(1, 0));
    FArr<double, 2> CHAMAX(CHAMAX_p, 4, Dim(1, 0));
    FArr<i64, 2> MAXCHA(MAXCHA_p, 4, Dim(1, 0));
    i64 NWA_s[1000];
    FArr<i64, 1> NWA(NWA_s, 1000);
    double PGMT_s[1000];
    FArr<double, 1> PGMT(PGMT_s, 1000);
    i64 NDGSIZE_s[1000];
    FArr<i64, 1> NDGSIZE(NDGSIZE_s, 1000);
    i64 NVIR{};
    i64 I_{};
    i64 M4{};
    i64 J{};
    i64 LPIMO{};
    i64 IOENGI{};
    i64 IOK{};
    i64 NDG{};
    i64 NGG{};
    i64 NGP{};
    i64 NBASIS{};
    i64 NWK0{};
    i64 NWK1{};
    NVIR = M - NCORE;
    LOCAPM(M, NCORE, NATOM, NATBAS.ptr(), S.ptr(), W.ptr(), WBASIS.ptr(), PGM.ptr(), E.ptr(), lv<i64>(0), LPTALL, BFLABE.ptr(), CSPLIT, lv<i64>(0));
    if (NVIR > 0) {
        LOCAPM(M, NVIR, NATOM, NATBAS.ptr(), S.ptr(), W.ptr(), &WBASIS(1, NCORE + 1), &PGM(1, NCORE + 1), &E(NCORE + 1), lv<i64>(1), LPTALL, BFLABE.ptr(), CSPLIT, lv<i64>(0));
    }
    { const i64 hi277_ = M;
      for (I_ = 1; I_ <= hi277_; ++I_) {
        M4 = 4;
        if (M4 > NATOM) M4 = NATOM;
        for (J = 1; J <= NATOM; ++J) {
            PGMT(J) = PGM(J, I_);
        }
        SHELL(PGMT.ptr(), NWA.ptr(), NATOM);
        for (J = 1; J <= M4; ++J) {
            CHAMAX(J, I_) = PGMT(NATOM - J + 1);
            MAXCHA(J, I_) = NWA(NATOM - J + 1);
        }
    }
    }
    LPIMO = 0;
    GETIOUNIT(lit("IOENGI  "), IOENGI);
    LOCTOR(IOENGI, lit("$LPIMO").p, lv<i64>(6), IOK, lv<i64>(0));
    if (IOK == 1) LPIMO = 1;
    NDG = 0;
    NDGSIZE(1) = 1;
    for (I_ = 1; I_ <= NCORE - 1; ++I_) {
        if (f_abs(E(I_ + 1) - E(I_)) > 1.0e-3) {
            NDG = NDG + 1;
            NDGSIZE(NDG + 1) = I_ + 1;
        }
    }
    NDG = NDG + 1;
    NDGSIZE(NDG + 1) = NCORE + 1;
    for (I_ = 1; I_ <= NDG + 1; ++I_) {
    }
    for (I_ = 1; I_ <= NDG; ++I_) {
        NGG = NDGSIZE(I_);
        NGP = NDGSIZE(I_ + 1) - NDGSIZE(I_);
        if (NGP > 1 && LPIMO == 1) {
            LOCAPM(M, NGP, NATOM, NATBAS.ptr(), S.ptr(), W.ptr(), &WBASIS(1, NGG), &PGM(1, NGG), &E(NGG), lv<i64>(1), LPTALL, BFLABE.ptr(), CSPLIT, lv<i64>(1));
        }
    }
    NBASIS = M;
    NWK0 = 1;
    NWK1 = NWK0 + NBASIS * NBASIS;
    LMOTRN(NBASIS, WBASIS.ptr(), &W(NWK0), NATOM, PGM.ptr(), E.ptr(), &W(NWK1));
    return;
}
