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

// Basis set set-up and Molden reader
// Translated from vb2000-so.f by tools/f2cpp (direct translation, Fortran names and
// semantics preserved).  Routines: BASISA, BASNORM, USEMOLDEN, LENLINE, LFIND
#include "vb2000_decl.hpp"

void BASISA(i64& __restrict__ NATOM) {
    constexpr i64 MAXSHL = 500;
    constexpr i64 MAXCEN = 200;
    constexpr i64 MAXPRM = 15;
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    FArr<double, 2> XEXP(cb_SEEING.XEXP, MAXSHL, MAXPRM);
    FArr<double, 2> COEFF(cb_SEEING.COEFF, MAXSHL, MAXPRM);
    FArr<i64, 1> NF(cb_SEEING.NF, MAXSHL);
    FArr<i64, 1> KATOM(cb_SEEING.KATOM, MAXCEN);
    i64& IMOL = cb_SEEING.IMOL;
    i64& JMOL = cb_SEEING.JMOL;
    lgc& LOGMOL = cb_SEEING.LOGMOL;
    CArr<1> SYM(cb_SEEING.SYM, 1, MAXSHL);
    char CHAR3_s[3];
    FStr CHAR3(CHAR3_s, 3);
    CHAR3.fill();
    char CHAR5_s[5];
    FStr CHAR5(CHAR5_s, 5);
    CHAR5.fill();
    char SOURCEDAT_s[40];
    FStr SOURCEDAT(SOURCEDAT_s, 40);
    SOURCEDAT.fill();
    char RECORD_s[40];
    FStr RECORD(RECORD_s, 40);
    RECORD.fill();
    i64 IOUNIT{};
    i64 NN{};
    i64 I_{};
    i64 J{};
    i64 K{};
    i64 JJ{};
    double E{};
    double C{};
    IOUNIT = 99;
    SOURCEDAT.assign(cat(sub(FSTR, 1, LENFIL), lit(".source")));
    f_open(IOUNIT, OpenSpec().file(SOURCEDAT).status(lit("UNKNOWN")).access(lit("SEQUENTIAL")).form(lit("FORMATTED")));
    f_rewind(IOUNIT);
    L11:;
    {
        In ior_(IOUNIT, lit("(A5)"), nullptr);
        ior_ >> CHAR5;
    }
    if ((fcmp(CHAR5, lit("ATOMS")) != 0)) goto L11;
    NN = 0;
    { const i64 hi512_ = NATOM;
      for (I_ = 1; I_ <= hi512_; ++I_) {
        {
            In ior_(IOUNIT, lit("(A5)"), nullptr);
            ior_ >> CHAR5;
        }
        KATOM(I_) = 0;
        L13:;
        {
            In ior_(IOUNIT, lit("(A40)"), nullptr);
            ior_ >> RECORD;
        }
        {
            In ior_(sub(RECORD, 1, 3), lit("(A3)"), nullptr);
            ior_ >> CHAR3;
        }
        if ((fcmp(CHAR3, lit("END")) == 0)) goto L12;
        KATOM(I_) = KATOM(I_) + 1;
        NN = NN + 1;
        {
            In ior_(sub(RECORD, 1, 40), nullptr, nullptr);
            ior_ >> JJ;
            ior_ >> SYM(NN);
            ior_ >> NF(NN);
        }
        CONVCASE(SYM(NN), lv<i64>(1), lv<i64>(2));
        if (NF(NN) >= MAXPRM) SIZEABT(NF(NN), lv<i64>(MAXPRM), lit("PRIMITIVES  "), lit("MAXPRM"), IOUTVB, lv<lgc>(1));
        for (J = 1; J <= NF(NN); ++J) {
            {
                In ior_(IOUNIT, nullptr, nullptr);
                ior_ >> K;
                ior_ >> E;
                ior_ >> C;
            }
            XEXP(NN, J) = E;
            COEFF(NN, J) = C;
        }
        goto L13;
        L12:;
    }
    }
    if (NN >= MAXSHL) SIZEABT(NN, lv<i64>(MAXSHL), lit("NO OF SHELLS"), lit("MAXSHL"), IOUTVB, lv<lgc>(1));
    BASNORM(NATOM);
    if (IOUNIT > 1000000L) {
        {
            Out iow_(6, nullptr, nullptr);
            iow_ << K;
            iow_ << JJ;
        }
    }
    return;
}

void BASNORM(i64& __restrict__ NATOM) {
    constexpr i64 MAXSHL = 500;
    constexpr i64 MAXCEN = 200;
    constexpr i64 MAXPRM = 15;
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    FArr<double, 2> XEXP(cb_SEEING.XEXP, MAXSHL, MAXPRM);
    FArr<double, 2> COEFF(cb_SEEING.COEFF, MAXSHL, MAXPRM);
    FArr<i64, 1> NF(cb_SEEING.NF, MAXSHL);
    FArr<i64, 1> KATOM(cb_SEEING.KATOM, MAXCEN);
    i64& IMOL = cb_SEEING.IMOL;
    i64& JMOL = cb_SEEING.JMOL;
    lgc& LOGMOL = cb_SEEING.LOGMOL;
    CArr<1> SYM(cb_SEEING.SYM, 1, MAXSHL);
    i64 NN{};
    i64 I_{};
    i64 KK{};
    i64 K1{};
    i64 J1{};
    i64 J2{};
    double C_s[30];
    FArr<double, 1> C(C_s, 30);
    double PI{};
    double PI32{};
    double E{};
    double EE{};
    double X{};
    double Y{};
    double Z{};
    static const char FMT_3[] = "(' INCORRECT SYMBOL')";
    PI = std::acos(-1.0e0);
    PI32 = PI * std::sqrt(PI);
    NN = 0;
    for (I_ = 1; I_ <= NATOM; ++I_) {
        for (KK = 1; KK <= KATOM(I_); ++KK) {
            NN = NN + 1;
            K1 = NF(NN);
            X = 0.0e0;
            for (J1 = 1; J1 <= K1; ++J1) {
                E = 2 * XEXP(NN, J1);
                EE = PI32 / (E * std::sqrt(E));
                if ((fcmp(SYM(NN), lit("s")) == 0)) {
                    Z = EE;
                    goto L12;
                }
                if ((fcmp(SYM(NN), lit("p")) == 0)) {
                    Z = 0.5e0 * EE / E;
                    goto L12;
                }
                if ((fcmp(SYM(NN), lit("d")) == 0)) {
                    Z = 0.75e0 * EE / (E * E);
                    goto L12;
                }
                goto L1;
                L12:;
                C(J1) = COEFF(NN, J1) / std::sqrt(Z);
            }
            for (J1 = 1; J1 <= K1; ++J1) {
                for (J2 = 1; J2 <= J1; ++J2) {
                    E = XEXP(NN, J1) + XEXP(NN, J2);
                    EE = E * std::sqrt(E);
                    if ((fcmp(SYM(NN), lit("s")) == 0)) {
                        Z = 1.0e0 / EE;
                        goto L11;
                    }
                    if ((fcmp(SYM(NN), lit("p")) == 0)) {
                        Z = 0.5e0 / (E * EE);
                        goto L11;
                    }
                    if ((fcmp(SYM(NN), lit("d")) == 0)) {
                        Z = 0.75e0 / (E * E * EE);
                        goto L11;
                    }
                    goto L1;
                    L11:;
                    Y = C(J1) * C(J2) * Z;
                    if (J1 != J2) Y = Y + Y;
                    X = X + Y;
                }
            }
            X = 1.0e0 / std::sqrt(X * PI32);
            for (J1 = 1; J1 <= K1; ++J1) {
                COEFF(NN, J1) = COEFF(NN, J1) * X;
            }
        }
    }
    return;
    L1:;
    {
        Out iow_(IOUTVB, FMT_3, nullptr);
    }
    return;
}

void USEMOLDEN(FStr MOLDENDAT, i64& __restrict__ IVAL, i64& __restrict__ IOUNIT, i64& __restrict__ IATOM) {
    constexpr i64 MAXBFN = 1350;
    constexpr i64 MAXCEN = 200;
    constexpr i64 NEXTRA = 20;
    constexpr i64 MAXEXT = MAXBFN + NEXTRA;
    constexpr i64 MAXGRP = 49;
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
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    FArr<double, 1> ATMCHG(cb_ATMCH.ATMCHG, MAXCEN);
    CArr<1> ATMSYM(cb_ATOMSY.ATMSYM, 2, 92);
    i64 I_{};
    i64 II{};
    i64 I1{};
    i64 J{};
    i64 JJ{};
    i64 J1{};
    i64 K{};
    i64 K1{};
    i64 N{};
    i64 NPR{};
    i64 NELECTRON{};
    i64 IONE{};
    i64 IEND{};
    i64 IOHFORB{};
    i64 NEIG{};
    i64 NEQ{};
    i64 NIN{};
    i64 NVV{};
    i64 LPOS{};
    i64 KEYVALUES_s[50];
    FArr<i64, 1> KEYVALUES(KEYVALUES_s, 50);
    i64 LEN{};
    lgc LOGB{};
    lgc LGOT{};
    char LETT_s[1];
    FStr LETT(LETT_s, 1);
    LETT.fill();
    char ATMS_s[2];
    FStr ATMS(ATMS_s, 2);
    ATMS.fill();
    char LINE__s[4];
    FStr LINE_(LINE__s, 4);
    LINE_.fill();
    char HEADER_s[15];
    FStr HEADER(HEADER_s, 15);
    HEADER.fill();
    char MOLHEAD_s[15];
    FStr MOLHEAD(MOLHEAD_s, 15);
    MOLHEAD.fill();
    char FILE__s[64];
    FStr FILE_(FILE__s, 64);
    FILE_.fill();
    char BUFF_s[80];
    FStr BUFF(BUFF_s, 80);
    BUFF.fill();
    double C{};
    double E{};
    double X{};
    double EIG_s[1000];
    FArr<double, 1> EIG(EIG_s, 1000);
    static double W_s[1000000];
    FArr<double, 1> W(W_s, 1000000L);
    static const char FMT_105[] = "(' ----------------------------------------------------'/)";
    static const char FMT_107[] = "(/' Cartesian coordinates of atoms in Bohr'/   ' ----------------------------------------------------'/   '                    X             Y             Z   '/)";
    static const char FMT_106[] = "(1X,A2,3X,F5.1,3F14.6)";
    IOCtl io_;
    MOLHEAD.assign(lit("[MOLDEN FORMAT]"));
    if (IVAL == 1) {
        f_open(95, OpenSpec().file(MOLDENDAT).status(lit("OLD")));
        L11:;
        io_ = IOCtl();
        {
            In ior_(95, lit("(A80)"), &io_);
            ior_ >> BUFF;
        }
        if (io_.end) goto L12;
        if (io_.err) goto L401;
        if ((fcmp(sub(BUFF, 1, 4), lit("[5D]")) == 0) || (fcmp(sub(BUFF, 2, 5), lit("[5D]")) == 0)) {
            {
                Out iow_(IOUTVB, lit("(\" READMOLDEN CAN NOT BE USED WITH A\"       \" SPHERICAL HARMONIC MOLDEN FILE\")"), nullptr);
            }
            {
                Out iow_(IOUTVB, lit("(\" USE molden2aim.f TO CONVERT FILE FROM 5D TO 6D.\")"), nullptr);
            }
            ABORT0(lit("MOLDENER04"));
        }
        goto L11;
        L12:;
        f_rewind(95);
        {
            Out iow_(IOUTVB, lit("(\" READMOLDEN ACTIVATED FOR \",A64)"), nullptr);
            iow_ << MOLDENDAT;
        }
        {
            Out iow_(IOUTVB, lit("(\" GEOMETRY, BASIS AND HF ORBITALS READ FROM MOLDEN FILE\",/)"), nullptr);
        }
        io_ = IOCtl();
        {
            In ior_(95, lit("(A80)"), &io_);
            ior_ >> BUFF;
        }
        if (io_.err) goto L401;
        {
            In ior_(sub(BUFF, 1, 15), lit("(A15)"), nullptr);
            ior_ >> HEADER;
        }
        CONVCASE(HEADER, lv<i64>(15), lv<i64>(1));
        if ((fcmp(HEADER, MOLHEAD) != 0)) {
            {
                In ior_(sub(BUFF, 2, 16), lit("(A15)"), nullptr);
                ior_ >> HEADER;
            }
            CONVCASE(HEADER, lv<i64>(15), lv<i64>(1));
        }
        if ((fcmp(HEADER, MOLHEAD) != 0)) goto L400;
        L13:;
        io_ = IOCtl();
        {
            In ior_(95, lit("(A80)"), &io_);
            ior_ >> BUFF;
        }
        if (io_.end) goto L14;
        if (io_.err) goto L401;
        CONVCASE(BUFF, lv<i64>(80), lv<i64>(1));
        if ((fcmp(sub(BUFF, 2, 6), lit("TITLE")) == 0) || (fcmp(sub(BUFF, 3, 7), lit("TITLE")) == 0)) {
            {
                Out iow_(IOUTVB, lit("(\" Molden title found:\")"), nullptr);
            }
            L15:;
            {
                In ior_(95, lit("(A80)"), nullptr);
                ior_ >> BUFF;
            }
            LEN = LENLINE(BUFF);
            if (LEN == 0) {
                {
                    Out iow_(IOUTVB, lit("(1X)"), nullptr);
                }
                goto L14;
            }
            {
                Out iow_(IOUTVB, lit("(1X,A80)"), nullptr);
                iow_ << BUFF;
            }
            goto L15;
        } else {
            goto L13;
        }
        L14:;
    }
    if (IVAL == 2) {
        NELECTRON = 0;
        f_rewind(95);
        L22:;
        io_ = IOCtl();
        {
            In ior_(95, lit("(A80)"), &io_);
            ior_ >> BUFF;
        }
        if (io_.end) goto L401;
        if (io_.err) goto L401;
        CONVCASE(BUFF, lv<i64>(80), lv<i64>(1));
        LEN = LENLINE(BUFF);
        for (I_ = 1; I_ <= LEN - 4; ++I_) {
            if ((fcmp(sub(BUFF, I_, I_ + 4), lit("ATOMS")) == 0)) {
                J = I_;
                goto L23;
            }
        }
        goto L22;
        L23:;
        for (I_ = J; I_ <= LEN - 1; ++I_) {
            if ((fcmp(sub(BUFF, I_, I_ + 1), lit("AU")) == 0)) {
                {
                    Out iow_(IOUTVB, lit("(\" AU found in MOLDEN file - BOHR set\")"), nullptr);
                }
                KEYVALUES(3) = 2;
                KEY(3) = 2;
                goto L24;
            }
            if ((fcmp(sub(BUFF, I_, I_ + 1), lit("AN")) == 0)) goto L24;
        }
        goto L403;
        L24:;
        if (KEYVALUES(3) == 2) {
            {
                Out iow_(IOUTVB, FMT_107, nullptr);
            }
        }
        L25:;
        io_ = IOCtl();
        {
            In ior_(95, lit("(A80)"), &io_);
            ior_ >> BUFF;
        }
        if (io_.end) goto L402;
        if (io_.err) goto L402;
        if ((fcmp(sub(BUFF, 1, 1), lit("[")) == 0) || (fcmp(sub(BUFF, 2, 2), lit("[")) == 0)) goto L27;
        NATOM = NATOM + 1;
        I_ = NATOM;
        io_ = IOCtl();
        {
            In ior_(sub(BUFF, 1, 80), nullptr, &io_);
            ior_ >> ATMS;
            ior_ >> N;
            ior_ >> NATNUM(NATOM);
            { i64 hi513_ = 3;
            for (J = 1; J <= hi513_; ++J) {
                ior_ >> XYZ(J, NATOM);
            }
            }
        }
        if (io_.err) goto L402;
        ATMCHG(I_) = double(NATNUM(I_));
        if (KEYVALUES(3) == 2) {
            {
                Out iow_(IOUTVB, FMT_106, nullptr);
                iow_ << ATMSYM(NATNUM(I_));
                iow_ << ATMCHG(I_);
                { i64 hi514_ = 3;
                for (J = 1; J <= hi514_; ++J) {
                    iow_ << XYZ(J, I_);
                }
                }
            }
        }
        NELECTRON = NELECTRON + NATNUM(NATOM);
        goto L25;
        L27:;
        if (KEYVALUES(3) == 2) {
            {
                Out iow_(IOUTVB, FMT_105, nullptr);
            }
        }
        f_close(95, FStr());
    }
    if (IVAL == 3) {
        if (IATOM == 1) {
            f_open(95, OpenSpec().file(MOLDENDAT).status(lit("OLD")));
            f_rewind(95);
            L38:;
            io_ = IOCtl();
            {
                In ior_(95, lit("(A80)"), &io_);
                ior_ >> BUFF;
            }
            if (io_.end) goto L402;
            if (io_.err) goto L402;
            if ((fcmp(sub(BUFF, 2, 4), lit("GTO")) == 0)) goto L36;
            if ((fcmp(sub(BUFF, 3, 5), lit("GTO")) == 0)) goto L36;
            goto L38;
        }
        L36:;
        io_ = IOCtl();
        {
            In ior_(95, lit("(A80)"), &io_);
            ior_ >> BUFF;
        }
        if (io_.end) goto L402;
        if (io_.err) goto L402;
        LEN = LENLINE(BUFF);
        {
            In ior_(sub(BUFF, 1, LEN), nullptr, nullptr);
            ior_ >> II;
        }
        L31:;
        io_ = IOCtl();
        {
            In ior_(95, lit("(A80)"), &io_);
            ior_ >> BUFF;
        }
        if (io_.end) goto L404;
        if (io_.err) goto L404;
        LEN = LENLINE(BUFF);
        if (LEN == 0) goto L37;
        J = 0;
        L32:;
        J = J + 1;
        io_ = IOCtl();
        {
            In ior_(sub(BUFF, J, J), lit("(A1)"), &io_);
            ior_ >> LETT;
        }
        if (io_.end) goto L31;
        if ((fcmp(LETT, lit(" ")) == 0)) goto L32;
        CONVCASE(LETT, lv<i64>(1), lv<i64>(1));
        if ((fcmp(LETT, lit("S")) != 0) && (fcmp(LETT, lit("P")) != 0) && (fcmp(LETT, lit("D")) != 0)) goto L404;
        NPR = 0;
        {
            In ior_(sub(BUFF, J + 1, LEN), nullptr, nullptr);
            ior_ >> NPR;
        }
        if (NPR == 0) ABORT0(lit(" NPR ERROR"));
        IONE = 1;
        if (II == IATOM) {
            {
                Out iow_(IOUNIT, lit("(I6,5X,A1,8X,I2)"), nullptr);
                iow_ << IONE;
                iow_ << LETT;
                iow_ << NPR;
            }
        }
        for (JJ = 1; JJ <= NPR; ++JJ) {
            io_ = IOCtl();
            {
                In ior_(95, lit("(A80)"), &io_);
                ior_ >> BUFF;
            }
            if (io_.end) goto L402;
            if (io_.err) goto L402;
            LEN = LENLINE(BUFF);
            {
                In ior_(sub(BUFF, 1, LEN), nullptr, nullptr);
                ior_ >> C;
                ior_ >> E;
            }
            if (II == IATOM) {
                {
                    Out iow_(IOUNIT, lit("(I5,F15.7,F15.10)"), nullptr);
                    iow_ << JJ;
                    iow_ << C;
                    iow_ << E;
                }
            }
        }
        goto L31;
        L37:;
        if (II == IATOM) {
            {
                Out iow_(IOUNIT, lit("(\"END\")"), nullptr);
            }
            return;
        }
    }
    if (IVAL == 4) {
        f_open(95, OpenSpec().file(MOLDENDAT).status(lit("OLD")));
        f_rewind(95);
        IOHFORB = IOUNIT;
        NEQ = 0;
        NVV = 0;
        J = 1;
        LOGB = 0;
        L41:;
        {
            In ior_(95, lit("(A80)"), nullptr);
            ior_ >> BUFF;
        }
        LEN = LENLINE(BUFF);
        if (LEN == 4 && (fcmp(sub(BUFF, 1, 4), lit("[MO]")) == 0)) goto L42;
        if (LEN > 4 && (fcmp(sub(BUFF, 2, 5), lit("[MO]")) == 0)) goto L42;
        goto L41;
        L42:;
        {
            In ior_(95, lit("(A80)"), nullptr);
            ior_ >> BUFF;
        }
        CONVCASE(BUFF, lv<i64>(80), lv<i64>(1));
        LEN = LENLINE(BUFF);
        LFIND(BUFF, LEN, lit("SYM="), lv<i64>(4), LGOT, LPOS);
        if (LGOT) {
            NEQ = NEQ + 1;
            goto L42;
        }
        LFIND(BUFF, LEN, lit("ENE="), lv<i64>(4), LGOT, LPOS);
        if (LGOT) {
            I_ = LPOS + 1;
            {
                In ior_(sub(BUFF, I_, LEN), nullptr, nullptr);
                ior_ >> EIG(J);
            }
            NEQ = NEQ + 1;
            NEIG = NEQ;
            goto L42;
        }
        LFIND(BUFF, LEN, lit("SPIN="), lv<i64>(5), LGOT, LPOS);
        if (LGOT) {
            NEQ = NEQ + 1;
            NIN = NEQ;
            for (K1 = 4; K1 <= LEN - 3; ++K1) {
                if ((fcmp(sub(BUFF, K1, K1 + 3), lit("BETA")) == 0)) {
                    LOGB = 1;
                    {
                        Out iow_(IOUTVB, lit("(\"FOUND BETA \",A80)"), nullptr);
                        iow_ << BUFF;
                    }
                }
            }
            goto L42;
        }
        LFIND(BUFF, LEN, lit("OCCUP="), lv<i64>(6), LGOT, LPOS);
        if (LGOT) {
            NEQ = NEQ + 1;
            goto L44;
        }
        goto L43;
        L44:;
        {
            In ior_(95, lit("(A80)"), nullptr);
            ior_ >> BUFF;
        }
        LEN = LENLINE(BUFF);
        L43:;
        for (II = 2; II <= LEN; ++II) {
            if ((fcmp(sub(BUFF, II, II), lit("=")) == 0)) goto L45;
        }
        io_ = IOCtl();
        {
            In ior_(sub(BUFF, 1, LEN), nullptr, &io_);
            ior_ >> I_;
            ior_ >> X;
        }
        if (io_.err) goto L405;
        W(NVV + I_ - 1) = X;
        goto L44;
        L45:;
        NBASIS = I_;
        I_ = NVV + I_ - 1;
        IEND = 1;
        { const i64 hi515_ = NBASIS;
          for (J = 2; J <= hi515_; ++J) {
            for (II = 1; II <= NEQ; ++II) {
                if (II == 1 && J == 2) goto L46;
                if (II != NEIG) {
                    io_ = IOCtl();
                    {
                        In ior_(95, lit("(A80)"), &io_);
                        ior_ >> BUFF;
                    }
                    if (io_.end) goto L47;
                }
                if (II == NEIG) {
                    io_ = IOCtl();
                    {
                        In ior_(95, nullptr, &io_);
                        ior_ >> LINE_;
                        ior_ >> EIG(J);
                    }
                    if (io_.end) goto L47;
                }
                if (II == NIN) {
                    LEN = LENLINE(BUFF);
                    CONVCASE(BUFF, lv<i64>(80), lv<i64>(1));
                    for (K1 = 4; K1 <= LEN - 3; ++K1) {
                        if (!LOGB && (fcmp(sub(BUFF, K1, K1 + 3), lit("BETA")) == 0)) goto L47;
                    }
                }
                L46:;
            }
            for (K = 1; K <= NBASIS; ++K) {
                io_ = IOCtl();
                {
                    In ior_(95, nullptr, &io_);
                    ior_ >> K1;
                    ior_ >> X;
                }
                if (io_.end) goto L47;
                I_ = I_ + 1;
                W(I_) = X;
            }
            IEND = IEND + 1;
        }
        }
        for (I_ = 1; I_ <= IEND - 1; ++I_) {
            for (J = I_ + 1; J <= IEND; ++J) {
                I1 = NVV + (I_ - 1) * NBASIS;
                J1 = NVV + (J - 1) * NBASIS;
                if (EIG(J) < EIG(I_)) {
                    X = EIG(J);
                    EIG(J) = EIG(I_);
                    EIG(I_) = X;
                    for (K = 1; K <= NBASIS; ++K) {
                        X = W(J1 + K - 1);
                        W(J1 + K - 1) = W(I1 + K - 1);
                        W(I1 + K - 1) = X;
                    }
                }
            }
        }
        L47:;
        if (IEND < NBASIS) {
            for (K = IEND + 1; K <= NBASIS; ++K) {
                EIG(K) = 0.0e0;
                for (J = 1; J <= NBASIS; ++J) {
                    I_ = I_ + 1;
                    W(I_) = 0.0e0;
                }
            }
        }
        II = NBASIS * NBASIS;
        FILE_.assign(cat(cat(sub(FSTR, 1, LENFIL), lit(".")), FUNIT(3)));
        f_open(IOHFORB, OpenSpec().file(FILE_).status(lit("UNKNOWN")).access(lit("SEQUENTIAL")).form(lit("UNFORMATTED")));
        f_rewind(IOHFORB);
        {
            UOut iow_(IOHFORB, -1, nullptr);
            iow_ << NBASIS;
            { i64 hi516_ = NBASIS;
            for (J = 1; J <= hi516_; ++J) {
                iow_ << 2;
            }
            }
        }
        {
            UOut iow_(IOHFORB, -1, nullptr);
            { i64 hi517_ = NBASIS;
            for (J = 1; J <= hi517_; ++J) {
                iow_ << EIG(J);
            }
            }
        }
        {
            UOut iow_(IOHFORB, -1, nullptr);
            { i64 hi518_ = II;
            for (I_ = 1; I_ <= hi518_; ++I_) {
                iow_ << W(NVV + I_ - 1);
            }
            }
        }
        f_close(IOHFORB, FStr());
        f_close(95, FStr());
    }
    return;
    L400:;
    {
        Out iow_(IOUTVB, lit("(\" READMOLDEN FILE CORRUPTED\")"), nullptr);
    }
    ABORT0(lit("MOLDENER00"));
    L401:;
    {
        Out iow_(IOUTVB, lit("(A80)"), nullptr);
        iow_ << BUFF;
    }
    ABORT0(lit("MOLDENER01"));
    L402:;
    {
        Out iow_(IOUTVB, nullptr, nullptr);
        iow_ << lit("WRONG FORMAT IN MOLDEN FILE. PLEASE CHECK THIS LINE");
    }
    {
        Out iow_(IOUTVB, lit("(A80)"), nullptr);
        iow_ << BUFF;
    }
    ABORT0(lit("MOLDENER02"));
    L403:;
    {
        Out iow_(IOUTVB, lit("(\" GTOs NOT FOUND IN MOLDEN FILE\")"), nullptr);
    }
    ABORT0(lit("MOLDENER03"));
    L404:;
    {
        Out iow_(IOUTVB, lit("(\" READMOLDEN FILE CORRUPTED\")"), nullptr);
    }
    ABORT0(lit("MOLDENER04"));
    L405:;
    {
        Out iow_(IOUTVB, lit("(\" ERROR in \", A80)"), nullptr);
        iow_ << BUFF;
    }
    ABORT0(lit("MOLDENER05"));
}

i64 LENLINE(FStr CHARS) {
    i64 J{};
    i64 K{};
    i64 result_{};
    for (J = CHARS.n; J >= 1; --J) {
        K = f_ichar(sub(CHARS, J, J));
        if (K > 32 && K <= 126) goto L1;
    }
    J = 0;
    L1:;
    result_ = J;
    return result_;
    return result_;
}

void LFIND(FStr BUFF, i64& __restrict__ LEN1, FStr GET, i64& __restrict__ LEN2, lgc& __restrict__ L, i64& __restrict__ IPOS) {
    i64 I_{};
    i64 J{};
    i64 K{};
    L = 0;
    K = LEN1 - LEN2 + 1;
    for (I_ = 1; I_ <= K; ++I_) {
        J = I_ + LEN2 - 1;
        if ((fcmp(sub(BUFF, I_, J), sub(GET, 1, LEN2)) == 0)) {
            L = 1;
            IPOS = J;
            goto L1;
        }
    }
    L1:;
    return;
}
