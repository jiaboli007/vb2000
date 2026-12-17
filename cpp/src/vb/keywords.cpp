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

// Input line parsing and keyword handling
// Translated from vb2000.f by tools/f2cpp (direct translation, Fortran names and
// semantics preserved).  Routines: PRECALC, VBINPUT, SETKEYVAL, SEARCHFOR, CONVCASE, LOADBAS, LKELEM, PARMTHD, READNUM, ISNUMBER, READWDM, READWDS, READWD
#include "vb2000_decl.hpp"

void PRECALC(i64& __restrict__ ICHARGE, i64& __restrict__ MULTIPLICITY, FStr SOURCEDAT, i64& __restrict__ IFLAG) {
    constexpr i64 MAXCEN = 200;
    constexpr i64 MAXBFN = 1350;
    constexpr i64 NEXTRA = 20;
    constexpr i64 MAXEXT = MAXBFN + NEXTRA;
    constexpr i64 MAXGRP = 49;
    constexpr i64 MAXNAB = MAXCEN * MAXBFN / 2;
    constexpr i64 MAXBF2 = MAXBFN * MAXBFN;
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
    FArr<double, 1> VMO(cb_LMODAT.VMO, MAXBF2);
    FArr<double, 1> VLMO(cb_LMODAT.VLMO, MAXBF2);
    FArr<i64, 2> LMOLAB(cb_LMODAT.LMOLAB, 2, MAXBFN);
    FArr<i64, 2> LMOATM(cb_LMODAT.LMOATM, 5, MAXBFN);
    FArr<double, 1> PGM(cb_LMODAT.PGM, MAXNAB);
    FArr<double, 1> ENGLMO(cb_LMODAT.ENGLMO, MAXBFN);
    CArr<1> BONDLAB(cb_LMODAT.BONDLAB, 8, MAXBFN);
    FArr<i64, 2> MCLMO(cb_LMODAT.MCLMO, 5, 80);
    i64& LHFLAG = cb_LMODAT.LHFLAG;
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    CArr<1> ATMSYM(cb_ATOMSY.ATMSYM, 2, 92);
    FArr<double, 1> ATMCHG(cb_ATMCH.ATMCHG, MAXCEN);
    char SYMBOL_s[20];
    FStr SYMBOL(SYMBOL_s, 20);
    SYMBOL.fill();
    char KEYNAMES_s[2000];
    CArr<1> KEYNAMES(KEYNAMES_s, 20, 100);
    char MOLDENDAT_s[64];
    FStr MOLDENDAT(MOLDENDAT_s, 64);
    MOLDENDAT.fill();
    char BUFF_s[80];
    FStr BUFF(BUFF_s, 80);
    BUFF.fill();
    char WORD_s[80];
    FStr WORD(WORD_s, 80);
    WORD.fill();
    char KEYWORDS_s[8000];
    CArr<1> KEYWORDS(KEYWORDS_s, 80, 100);
    char COMMENTS_s[80];
    FStr COMMENTS(COMMENTS_s, 80);
    COMMENTS.fill();
    static char BASET_s[800000];
    CArr<1> BASET(BASET_s, 80, 10000);
    char BLANK_s[80];
    FStr BLANK(BLANK_s, 80);
    BLANK.fill();
    i64 LCTBAS_s[105];
    FArr<i64, 1> LCTBAS(LCTBAS_s, 105);
    i64 LENBAS_s[105];
    FArr<i64, 1> LENBAS(LENBAS_s, 105);
    i64 KEYLENS_s[100];
    FArr<i64, 1> KEYLENS(KEYLENS_s, 100);
    i64 KEYVALUES_s[50];
    FArr<i64, 1> KEYVALUES(KEYVALUES_s, 50);
    i64 ICURSOR{};
    i64 LENBUF{};
    i64 ITOPIC{};
    i64 IOENGI{};
    i64 IOK{};
    i64 I_{};
    i64 NWORD{};
    i64 NEWWORD{};
    i64 NELECTRON{};
    i64 J{};
    double TNATNUM{};
    i64 NALPHA{};
    i64 NBETA{};
    i64 IOUNIT{};
    double SCALING{};
    static const char FMT_101[] = "(' Input of molecule',/,' =================')";
    static const char FMT_201[] = "(' Title: ',A80)";
    static const char FMT_202[] = "('        ',A80)";
    static const char FMT_203[] = "(1X)";
    static const char FMT_900[] = "(' Charge =',I3,' Multiplicity =',I3)";
    static const char FMT_1400[] = "(\" Multiplicity and Nuclear Charge are not compatible\",  /,\" Please check and correct them. Exiting!\",/)";
    static const char FMT_102[] = "(/' Cartesian coordinates of atoms in Angstrom'/   ' ----------------------------------------------------'/   '                    X             Y             Z   '/)";
    static const char FMT_103[] = "(' No basis set for element ',I4)";
    static const char FMT_104[] = "('END')";
    static const char FMT_105[] = "(' ----------------------------------------------------'/)";
    static const char FMT_1000[] = "('TITLE'/'BASIS SET'/'CONVERGENCE 7'/'PRINT 3'/'ATOMS')";
    static const char FMT_1100[] = "(A10,F8.1,3F20.10)";
    static const char FMT_1110[] = "(1X,A2,3X,F5.1,3F14.6)";
    static const char FMT_1200[] = "(A80)";
    static const char FMT_1300[] = "('END'/'RUNTYP INTEGRAL'/'START'/'FINISH'/'  ')";
    IOCtl io_;
    sub(BLANK, 1, 40).assign(lit("                                        "));
    sub(BLANK, 41, 80).assign(lit("                                        "));
    SYMBOL.assign(lit("ATOM"));
    ICURSOR = 1;
    LENBUF = 80;
    ITOPIC = 1;
    GETIOUNIT(lit("IOENGI  "), IOENGI);
    NOBIAS = 0;
    LFROZN = 0;
    LCIONLY = 0;
    LPTALL = 0;
    LHYBRD = 0;
    SOURCEDAT.assign(cat(sub(FSTR, 1, LENFIL), lit(".source")));
    if (IPNT <= 1) {
        CHKINPUT(IOENGI);
        IMOLDEN = 0;
        LOCTOR(IOENGI, lit("$READMOLDEN").p, lv<i64>(11), IMOLDEN, lv<i64>(0));
        if (IMOLDEN == 1) {
            {
                In ior_(IOENGI, nullptr, nullptr);
                ior_ >> MOLDENDAT;
            }
            USEMOLDEN(MOLDENDAT, lv<i64>(1), lv<i64>(1), lv<i64>(0));
        }
    }
    {
        Out iow_(IOUTVB, FMT_101, nullptr);
    }
    LOCTOR2(IOENGI, lit("#!").p, lv<i64>(2), IOK, lv<i64>(1), BUFF);
    if (IOK == 0) ABORT0(lit("NOKEYWORDS"));
    CONVCASE(BUFF, lv<i64>(80), lv<i64>(1));
    {
        Out iow_(IOUTVB, lit("(1X,A80)"), nullptr);
        iow_ << BUFF;
    }
    for (I_ = 1; I_ <= LENBUF; ++I_) {
        if ((fcmp(sub(BUFF, I_, I_), lit("/")) == 0)) sub(BUFF, I_, I_).assign(lit(" "));
    }
    READWDS(BUFF, KEYWORDS.ptr(), KEYLENS.ptr(), ICURSOR, LENBUF, NWORD);
    L100:;
    {
        In ior_(IOENGI, lit("(A80)"), nullptr);
        ior_ >> BUFF;
    }
    CONVCASE(BUFF, lv<i64>(80), lv<i64>(1));
    {
        Out iow_(IOUTVB, lit("(1X,A80)"), nullptr);
        iow_ << BUFF;
    }
    ICURSOR = 1;
    READWDS(BUFF, KEYWORDS(NWORD + 1).p, &KEYLENS(NWORD + 1), ICURSOR, LENBUF, NEWWORD);
    NWORD = NWORD + NEWWORD;
    if (NEWWORD > 0) goto L100;
    ITOPIC = ITOPIC + 1;
    SETKEYVAL(NWORD, KEYWORDS.ptr(), KEYNAMES.ptr(), KEYVALUES.ptr());
    IRESTART = KEYVALUES(9);
    ICURSOR = 1;
    PARMTHD(KEYWORDS(2).p, KEYLENS(2), MTHEORY, METHOD.ptr(), NGPF, ICURSOR, MLORBIT.ptr(), MELE.ptr());
    WORD.assign(KEYWORDS(3));
    BASNAME.assign(sub(WORD, 1, 20));
    for (I_ = 1; I_ <= 105; ++I_) {
        LCTBAS(I_) = 0;
        LENBAS(I_) = 0;
    }
    {
        In ior_(IOENGI, lit("(A80)"), nullptr);
        ior_ >> COMMENTS;
    }
    {
        Out iow_(IOUTVB, FMT_201, nullptr);
        iow_ << COMMENTS;
    }
    L200:;
    {
        In ior_(IOENGI, lit("(A80)"), nullptr);
        ior_ >> BUFF;
    }
    if ((fcmp(BUFF, BLANK) != 0) && (fcmp(COMMENTS, BLANK) != 0)) {
        {
            Out iow_(IOUTVB, FMT_202, nullptr);
            iow_ << BUFF;
        }
        goto L200;
    }
    {
        Out iow_(IOUTVB, FMT_203, nullptr);
    }
    if (IFLAG == 0) return;
    ITOPIC = ITOPIC + 1;
    io_ = IOCtl();
    {
        In ior_(IOENGI, nullptr, &io_);
        ior_ >> ICHARGE;
        ior_ >> MULTIPLICITY;
    }
    if (io_.err) goto L901;
    goto L902;
    L901:;
    {
        Out iow_(IOUTVB, nullptr, nullptr);
        iow_ << lit("INPUT ERROR FOR CHARGE AND MULTIPLICITY");
    }
    ABORT0(lit("PRECALC001"));
    L902:;
    if (IFLAG == 2) return;
    {
        Out iow_(IOUTVB, FMT_900, nullptr);
        iow_ << ICHARGE;
        iow_ << MULTIPLICITY;
    }
    ITOPIC = ITOPIC + 1;
    NATOM = 0;
    NELECTRON = 0;
    if (IMOLDEN == 1) {
        USEMOLDEN(MOLDENDAT, lv<i64>(2), lv<i64>(1), lv<i64>(0));
        goto L400;
    }
    L300:;
    io_ = IOCtl();
    {
        In ior_(IOENGI, lit("(A80)"), &io_);
        ior_ >> BUFF;
    }
    if (io_.end) goto L400;
    if (io_.err) goto L400;
    if ((fcmp(sub(BUFF, 1, 80), sub(BLANK, 1, 80)) == 0)) goto L400;
    NATOM = NATOM + 1;
    io_ = IOCtl();
    {
        In ior_(sub(BUFF, 1, 80), nullptr, &io_);
        ior_ >> NATNUM(NATOM);
        { i64 hi314_ = 3;
        for (J = 1; J <= hi314_; ++J) {
            ior_ >> XYZ(J, NATOM);
        }
        }
    }
    if (io_.err) goto L301;
    goto L303;
    L301:;
    io_ = IOCtl();
    {
        In ior_(sub(BUFF, 1, 80), nullptr, &io_);
        ior_ >> TNATNUM;
        { i64 hi315_ = 3;
        for (J = 1; J <= hi315_; ++J) {
            ior_ >> XYZ(J, NATOM);
        }
        }
    }
    if (io_.err) goto L302;
    NATNUM(NATOM) = i64(TNATNUM + 0.1e0);
    if (NATNUM(NATOM) == 0) NATNUM(NATOM) = 106;
    goto L303;
    L302:;
    {
        Out iow_(IOUTVB, nullptr, nullptr);
    }
    {
        Out iow_(IOUTVB, lit("(A80)"), nullptr);
        iow_ << BUFF;
    }
    ABORT0(lit("INPUTERROR"));
    L303:;
    NELECTRON = NELECTRON + NATNUM(NATOM);
    goto L300;
    L400:;
    if (NATOM >= MAXCEN) SIZEABT(NATOM, lv<i64>(MAXCEN), lit("NATOM       "), lit("MAXCEN"), IOUTVB, lv<lgc>(1));
    ITOPIC = ITOPIC + 1;
    NELECTRON = NELECTRON - ICHARGE;
    NALPHA = (NELECTRON + MULTIPLICITY - 1) / 2;
    NBETA = (NELECTRON - MULTIPLICITY + 1) / 2;
    if ((NALPHA + NBETA) != NELECTRON) {
        {
            Out iow_(IOUTVB, FMT_1400, nullptr);
        }
        ABRTVB();
    }
    if (MTHEORY == 8) {
        LHFLAG = 1;
        MELE(1) = NELECTRON;
        MLORBIT(1) = NELECTRON / 2;
        METHOD(1) = 2;
    }
    if (MTHEORY == 9) {
        LHFLAG = 2;
        MELE(1) = NELECTRON;
        MLORBIT(1) = NELECTRON / 2;
        METHOD(1) = 2;
    }
    if (IMOLDEN != 1) LOADBAS(BASNAME, BASET.ptr(), LCTBAS.ptr(), LENBAS.ptr());
    IOUNIT = 99;
    f_open(IOUNIT, OpenSpec().file(SOURCEDAT).status(lit("UNKNOWN")).access(lit("SEQUENTIAL")).form(lit("FORMATTED")));
    {
        Out iow_(IOUNIT, FMT_1000, nullptr);
    }
    SCALING = 1.0e0;
    if (KEYVALUES(3) == 1) SCALING = 1.0e0 / 0.52917724924e0;
    {
        Out iow_(IOUTVB, FMT_102, nullptr);
    }
    IMOLDEN = 0;
    LOCTOR(IOENGI, lit("$READMOLDEN").p, lv<i64>(11), IMOLDEN, lv<i64>(0));
    if (IMOLDEN == 1) {
        {
            In ior_(IOENGI, nullptr, nullptr);
            ior_ >> MOLDENDAT;
        }
    }
    { const i64 hi316_ = NATOM;
      for (I_ = 1; I_ <= hi316_; ++I_) {
        for (J = 1; J <= 3; ++J) {
            XYZ(J, I_) = XYZ(J, I_) * SCALING;
        }
        ATMCHG(I_) = double(NATNUM(I_));
        {
            Out iow_(IOUNIT, FMT_1100, nullptr);
            iow_ << SYMBOL;
            iow_ << ATMCHG(I_);
            { i64 hi317_ = 3;
            for (J = 1; J <= hi317_; ++J) {
                iow_ << XYZ(J, I_);
            }
            }
        }
        for (J = 1; J <= 3; ++J) {
            XYZ(J, I_) = XYZ(J, I_) * 0.52917724924e0;
        }
        {
            Out iow_(IOUTVB, FMT_1110, nullptr);
            iow_ << ATMSYM(NATNUM(I_));
            iow_ << ATMCHG(I_);
            { i64 hi318_ = 3;
            for (J = 1; J <= hi318_; ++J) {
                iow_ << XYZ(J, I_);
            }
            }
        }
        if (IMOLDEN == 1) {
            USEMOLDEN(MOLDENDAT, lv<i64>(3), IOUNIT, I_);
        } else {
            if (LENBAS(NATNUM(I_)) <= 0) {
                {
                    Out iow_(IOUTVB, FMT_103, nullptr);
                    iow_ << NATNUM(I_);
                }
                ABRTVB();
            }
            for (J = LCTBAS(NATNUM(I_)); J <= LCTBAS(NATNUM(I_)) + LENBAS(NATNUM(I_)) - 1; ++J) {
                {
                    Out iow_(IOUNIT, FMT_1200, nullptr);
                    iow_ << BASET(J);
                }
            }
            {
                Out iow_(IOUNIT, FMT_104, nullptr);
            }
        }
    }
    }
    if (IMOLDEN == 1) f_close(95, FStr());
    {
        Out iow_(IOUTVB, FMT_105, nullptr);
    }
    {
        Out iow_(IOUNIT, FMT_1300, nullptr);
    }
    f_close(IOUNIT, FStr());
    FLUSH(IOUTVB);
    return;
}

void VBINPUT(i64& __restrict__ IOVBIN, i64& __restrict__ IOENGI, double* __restrict__ XYZTMP_p, i64* __restrict__ NATNUM_p, i64& __restrict__ NATOMS, i64& __restrict__ IGUESSREAD, i64& __restrict__ IUNIT) {
    FArr<double, 2> XYZTMP(XYZTMP_p, 3, Dim(1, 0));
    FArr<i64, 1> NATNUM(NATNUM_p, Dim(1, 0));
    char BUFF_s[80];
    FStr BUFF(BUFF_s, 80);
    BUFF.fill();
    char KEYWORDS_s[8000];
    CArr<1> KEYWORDS(KEYWORDS_s, 80, 100);
    char COMMENTS_s[80];
    FStr COMMENTS(COMMENTS_s, 80);
    COMMENTS.fill();
    char BLANK_s[80];
    FStr BLANK(BLANK_s, 80);
    BLANK.fill();
    i64 KEYLENS_s[100];
    FArr<i64, 1> KEYLENS(KEYLENS_s, 100);
    i64 ICURSOR{};
    i64 LENBUF{};
    i64 ITOPIC{};
    i64 NWORD{};
    i64 IOK{};
    i64 I_{};
    i64 NEWWORD{};
    i64 ICHARGE{};
    i64 MULTIPLICITY{};
    i64 NATOM{};
    static const char FMT_1000[] = "(I4,3F12.6)";
    IOCtl io_;
    sub(BLANK, 1, 40).assign(lit("                                        "));
    sub(BLANK, 41, 80).assign(lit("                                        "));
    ICURSOR = 1;
    LENBUF = 80;
    ITOPIC = 1;
    NWORD = 0;
    f_rewind(IOENGI);
    f_rewind(IOVBIN);
    LOCTOR2(IOVBIN, lit("#!").p, lv<i64>(2), IOK, lv<i64>(1), BUFF);
    if (IOK == 0) ABORT0(lit("NOKEYWORDS"));
    IUNIT = 1;
    for (I_ = 3; I_ <= 77; ++I_) {
        if ((fcmp(sub(BUFF, I_, I_ + 3), lit("BOHR")) == 0)) {
            IUNIT = 2;
            goto L120;
        }
    }
    L120:;
    {
        Out iow_(IOENGI, lit("(A80)"), nullptr);
        iow_ << BUFF;
    }
    if (IGUESSREAD > 0) {
        {
            Out iow_(IOENGI, nullptr, nullptr);
            iow_ << lit("GUESS=READ");
        }
    }
    L100:;
    io_ = IOCtl();
    {
        In ior_(IOVBIN, lit("(A80)"), &io_);
        ior_ >> BUFF;
    }
    if (io_.end) goto L110;
    {
        Out iow_(IOENGI, lit("(A80)"), nullptr);
        iow_ << BUFF;
    }
    ICURSOR = 1;
    READWDS(BUFF, KEYWORDS(NWORD + 1).p, &KEYLENS(NWORD + 1), ICURSOR, LENBUF, NEWWORD);
    NWORD = NWORD + NEWWORD;
    if (NEWWORD > 0) goto L100;
    L110:;
    ITOPIC = ITOPIC + 1;
    {
        In ior_(IOVBIN, lit("(A80)"), nullptr);
        ior_ >> COMMENTS;
    }
    {
        Out iow_(IOENGI, lit("(A80)"), nullptr);
        iow_ << COMMENTS;
    }
    L200:;
    {
        In ior_(IOVBIN, lit("(A80)"), nullptr);
        ior_ >> BUFF;
    }
    {
        Out iow_(IOENGI, lit("(A80)"), nullptr);
        iow_ << BUFF;
    }
    if ((fcmp(BUFF, BLANK) != 0) && (fcmp(COMMENTS, BLANK) != 0)) goto L200;
    ITOPIC = ITOPIC + 1;
    {
        In ior_(IOVBIN, nullptr, nullptr);
        ior_ >> ICHARGE;
        ior_ >> MULTIPLICITY;
    }
    {
        Out iow_(IOENGI, nullptr, nullptr);
        iow_ << ICHARGE;
        iow_ << MULTIPLICITY;
    }
    ITOPIC = ITOPIC + 1;
    NATOM = 0;
    L300:;
    {
        In ior_(IOVBIN, lit("(A80)"), nullptr);
        ior_ >> BUFF;
    }
    if ((fcmp(sub(BUFF, 1, 80), sub(BLANK, 1, 80)) == 0)) goto L400;
    NATOM = NATOM + 1;
    goto L300;
    L400:;
    ITOPIC = ITOPIC + 1;
    for (I_ = 1; I_ <= NATOMS; ++I_) {
        {
            Out iow_(IOENGI, FMT_1000, nullptr);
            iow_ << NATNUM(I_);
            iow_ << XYZTMP(1, I_);
            iow_ << XYZTMP(2, I_);
            iow_ << XYZTMP(3, I_);
        }
    }
    {
        Out iow_(IOENGI, nullptr, nullptr);
    }
    L450:;
    io_ = IOCtl();
    {
        In ior_(IOVBIN, lit("(A80)"), &io_);
        ior_ >> BUFF;
    }
    if (io_.end) goto L500;
    if (io_.err) goto L500;
    {
        Out iow_(IOENGI, lit("(A80)"), nullptr);
        iow_ << BUFF;
    }
    goto L450;
    L500:;
    return;
}

void SETKEYVAL(i64& __restrict__ NWORD, char* KEYWORDS_p, char* KEYNAMES_p, i64* __restrict__ KEYVALUES_p) {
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
    CArr<1> KEYWORDS(KEYWORDS_p, 80, Dim(1, 0));
    CArr<1> KEYNAMES(KEYNAMES_p, 20, Dim(1, 0));
    FArr<i64, 1> KEYVALUES(KEYVALUES_p, Dim(1, 0));
    char A_s[80];
    FStr A(A_s, 80);
    A.fill();
    i64 LEN{};
    i64 IFOUND{};
    i64 I_{};
    KEYNAMES(1).assign(lit("METHOD"));
    KEYNAMES(2).assign(lit("BASIS SET"));
    KEYNAMES(3).assign(lit("UNITS"));
    KEYVALUES(3) = 1;
    KEYVALUES(4) = 0;
    KEYVALUES(5) = 0;
    KEYVALUES(6) = 0;
    KEYVALUES(7) = 0;
    KEYVALUES(8) = 0;
    KEYVALUES(9) = 0;
    KEYVALUES(10) = 0;
    KEYVALUES(11) = 0;
    KEYVALUES(12) = 0;
    KEYVALUES(13) = 0;
    KEYVALUES(14) = 0;
    KEYVALUES(15) = 0;
    LFROZN = 0;
    LCIONLY = 0;
    LHYBRD = 0;
    LPTALL = 0;
    NOBIAS = 0;
    LTEST = 0;
    A.assign(lit("UNITS=BOHR"));
    LEN = 10;
    SEARCHFOR(A.p, LEN, KEYWORDS.ptr(), NWORD, IFOUND);
    if (IFOUND == 1) KEYVALUES(3) = 2;
    A.assign(lit("FROZEN"));
    LEN = 6;
    SEARCHFOR(A.p, LEN, KEYWORDS.ptr(), NWORD, IFOUND);
    if (IFOUND == 1) {
        KEYVALUES(4) = 1;
        LFROZN = 1;
    }
    A.assign(lit("CIONLY"));
    LEN = 6;
    SEARCHFOR(A.p, LEN, KEYWORDS.ptr(), NWORD, IFOUND);
    if (IFOUND == 1) {
        KEYVALUES(5) = 1;
        LCIONLY = 1;
    }
    A.assign(lit("HYBRID"));
    LEN = 6;
    SEARCHFOR(A.p, LEN, KEYWORDS.ptr(), NWORD, IFOUND);
    if (IFOUND == 1) {
        KEYVALUES(6) = 1;
        LHYBRD = 1;
    }
    A.assign(lit("PRINTALL"));
    LEN = 8;
    SEARCHFOR(A.p, LEN, KEYWORDS.ptr(), NWORD, IFOUND);
    if (IFOUND == 1) {
        KEYVALUES(7) = 1;
        LPTALL = 1;
    }
    A.assign(lit("NOBIAS"));
    LEN = 6;
    SEARCHFOR(A.p, LEN, KEYWORDS.ptr(), NWORD, IFOUND);
    if (IFOUND == 1) {
        KEYVALUES(8) = 1;
        NOBIAS = 1;
    }
    A.assign(lit("RESTART"));
    LEN = 7;
    SEARCHFOR(A.p, LEN, KEYWORDS.ptr(), NWORD, IFOUND);
    if (IFOUND == 1) {
        KEYVALUES(9) = 2;
        IRESTART = 2;
        KEYVALUES(10) = 1;
    }
    A.assign(lit("LMONLY"));
    LEN = 6;
    SEARCHFOR(A.p, LEN, KEYWORDS.ptr(), NWORD, IFOUND);
    if (IFOUND == 1) {
        KEYVALUES(9) = -1;
        IRESTART = -1;
    }
    A.assign(lit("GUESS=READ"));
    LEN = 10;
    SEARCHFOR(A.p, LEN, KEYWORDS.ptr(), NWORD, IFOUND);
    if (IFOUND == 1) {
        KEYVALUES(10) = 1;
        KEYVALUES(9) = 1;
        IRESTART = 1;
    }
    MROT = 1;
    A.assign(lit("NOROT"));
    LEN = 5;
    SEARCHFOR(A.p, LEN, KEYWORDS.ptr(), NWORD, IFOUND);
    if (IFOUND == 1) {
        KEYVALUES(11) = 1;
        MROT = 0;
    }
    A.assign(lit("TEST"));
    LEN = 4;
    SEARCHFOR(A.p, LEN, KEYWORDS.ptr(), NWORD, IFOUND);
    if (IFOUND >= 1) {
        KEYVALUES(12) = 1;
        LTEST = 1;
        LPTALL = 1;
    }
    A.assign(lit("SPDEN"));
    LEN = 5;
    SEARCHFOR(A.p, LEN, KEYWORDS.ptr(), NWORD, IFOUND);
    if (IFOUND >= 1) {
        KEYVALUES(13) = 1;
    }
    A.assign(lit("DIIS"));
    LEN = 4;
    SEARCHFOR(A.p, LEN, KEYWORDS.ptr(), NWORD, IFOUND);
    if (IFOUND >= 1) {
        KEYVALUES(14) = 1;
    }
    A.assign(lit("SPHER"));
    LEN = 5;
    SEARCHFOR(A.p, LEN, KEYWORDS.ptr(), NWORD, IFOUND);
    if (IFOUND >= 1) {
        KEYVALUES(15) = 1;
    }
    for (I_ = 1; I_ <= 49; ++I_) {
        KEY(I_) = KEYVALUES(I_);
    }
    return;
}

void SEARCHFOR(char* STRING_p, i64& __restrict__ LENSTR, char* KEYWORDS_p, i64& __restrict__ NWORD, i64& __restrict__ IFOUND) {
    CArr<1> STRING(STRING_p, 1, Dim(1, 0));
    CArr<1> KEYWORDS(KEYWORDS_p, 80, Dim(1, 0));
    char A_s[80];
    FStr A(A_s, 80);
    A.fill();
    char B_s[80];
    FStr B(B_s, 80);
    B.fill();
    i64 I_{};
    for (I_ = 1; I_ <= LENSTR; ++I_) {
        sub(A, I_, I_).assign(STRING(I_));
    }
    IFOUND = 0;
    for (I_ = 1; I_ <= NWORD; ++I_) {
        B.assign(KEYWORDS(I_));
        if ((fcmp(sub(A, 1, LENSTR), sub(B, 1, LENSTR)) == 0)) {
            IFOUND = 1;
        }
    }
    return;
}

void CONVCASE(FStr STRING, i64& __restrict__ LEN, i64& __restrict__ ICASE) {
    i64 I_{};
    i64 IC{};
    static char UCASE_s[26];
    FStr UCASE(UCASE_s, 26);
    static char LCASE_s[26];
    FStr LCASE(LCASE_s, 26);
    static bool data_done_ = false;
    if (!data_done_) {
        data_done_ = true;
        UCASE.assign(lit("ABCDEFGHIJKLMNOPQRSTUVWXYZ"));
        LCASE.assign(lit("abcdefghijklmnopqrstuvwxyz"));
    }
    {
        auto sel319_ = ICASE;
        if (sel319_ == 1) {
            for (I_ = 1; I_ <= LEN; ++I_) {
                IC = f_index(LCASE, sub(STRING, I_, I_));
                if (IC > 0) sub(STRING, I_, I_).assign(sub(UCASE, IC, IC));
            }
        } else if (sel319_ == 2) {
            for (I_ = 1; I_ <= LEN; ++I_) {
                IC = f_index(UCASE, sub(STRING, I_, I_));
                if (IC > 0) sub(STRING, I_, I_).assign(sub(LCASE, IC, IC));
            }
        }
    }
    return;
}

void LOADBAS(FStr BASNAME, char* BASET_p, i64* __restrict__ LCTBAS_p, i64* __restrict__ LENBAS_p) {
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    CArr<1> BASET(BASET_p, 80, Dim(1, 0));
    FArr<i64, 1> LCTBAS(LCTBAS_p, Dim(1, 0));
    FArr<i64, 1> LENBAS(LENBAS_p, Dim(1, 0));
    char WORD_s[80];
    FStr WORD(WORD_s, 80);
    WORD.fill();
    char PATH_s[80];
    FStr PATH(PATH_s, 80);
    PATH.fill();
    char A_s[80];
    FStr A(A_s, 80);
    A.fill();
    char VBPATH_s[80];
    FStr VBPATH(VBPATH_s, 80);
    VBPATH.fill();
    char TPATH_s[80];
    FStr TPATH(TPATH_s, 80);
    TPATH.fill();
    lgc GOTPATH{};
    lgc GOTFILE{};
    i64 IOENGI{};
    i64 K{};
    i64 IOK{};
    i64 ICURSOR{};
    i64 LENBUF{};
    i64 LENW{};
    i64 I_{};
    i64 IOUNIT{};
    i64 NREC{};
    i64 IST{};
    i64 NELEM{};
    static const char FMT_1100[] = "(/' The following basis sets are available:'//' D95:         Double-zeta basis set'/' MIDIX:       MIDI! basis set (Uni. of Minnesota)'/' STO-3G:      STO-3G basis set'/' STO-4G:      STO-4G basis set'/' STO-6G:      STO-6G basis set'/' 3-21G:       3-21G basis set'/' 3-21G*:      3-21G* basis set'/' 6-31G:       6-31G basis set'/' 6-31G*:      6-31G* basis set'/' 6-31G**:     6-31G** basis set'/' 6-31+G*:     6-31+G* basis set'/' 6-31++G**:   6-31++G** basis set'/' cc-pVDZ:     cc-pVDZ basis set'/' AUG-cc-pVDZ: AUG-cc-pVDZ basis set'/' TZVP:        Triple-zeta valence + polarisation basis set'/'              but only TZV for Sc - Zn'/' GEN:         General basis set (provided by user)'/' GENNG:       As GEN for general STO-nG, using VBOLIB'/)";
    static const char FMT_103[] = "(' Unknown basis set name: ',A20)";
    static const char FMT_102[] = "(/,' BASIS SET FILE IS: ',A80)";
    static const char FMT_104[] = "(\" BASIS SET FILE DOES NOT EXIST!\",/ \" The file must be in BASET or a full path.\",/,\" The file may really be missing, but check that you\",/ ,\" do not have  the symbol & in your data elsewhere.\")";
    IOCtl io_;
    PATH.assign(lit("BASET/"));
    GETIOUNIT(lit("IOENGI  "), IOENGI);
    GETVBPATH(VBPATH);
    CONVCASE(BASNAME, lv<i64>(20), lv<i64>(1));
    if ((fcmp(BASNAME, lit("D95")) == 0)) {
        sub(PATH, 7, 9).assign(lit("D95"));
        K = 9;
    } else if ((fcmp(BASNAME, lit("MIDIX")) == 0) || (fcmp(BASNAME, lit("MIDI!")) == 0)) {
        sub(PATH, 7, 11).assign(lit("MIDIX"));
        K = 11;
    } else if ((fcmp(BASNAME, lit("STO-3G")) == 0)) {
        sub(PATH, 7, 12).assign(lit("STO-3G"));
        K = 12;
    } else if ((fcmp(BASNAME, lit("STO-4G")) == 0)) {
        sub(PATH, 7, 12).assign(lit("STO-4G"));
        K = 12;
    } else if ((fcmp(BASNAME, lit("STO-6G")) == 0)) {
        sub(PATH, 7, 12).assign(lit("STO-6G"));
        K = 12;
    } else if ((fcmp(BASNAME, lit("3-21G")) == 0)) {
        sub(PATH, 7, 11).assign(lit("3-21G"));
        K = 11;
    } else if ((fcmp(BASNAME, lit("3-21G*")) == 0) || (fcmp(BASNAME, lit("3-21GSTAR")) == 0)) {
        sub(PATH, 7, 15).assign(lit("3-21GSTAR"));
        BASNAME.assign(lit("3-21GSTAR"));
        K = 15;
    } else if ((fcmp(BASNAME, lit("6-31G")) == 0)) {
        sub(PATH, 7, 11).assign(lit("6-31G"));
        K = 11;
    } else if ((fcmp(BASNAME, lit("6-31G*")) == 0) || (fcmp(BASNAME, lit("6-31GSTAR")) == 0)) {
        sub(PATH, 7, 15).assign(lit("6-31GSTAR"));
        BASNAME.assign(lit("6-31GSTAR"));
        K = 15;
    } else if ((fcmp(BASNAME, lit("6-31+G*")) == 0) || (fcmp(BASNAME, lit("6-31PGSTAR")) == 0)) {
        sub(PATH, 7, 16).assign(lit("6-31PGSTAR"));
        BASNAME.assign(lit("6-31PGSTAR"));
        K = 16;
    } else if ((fcmp(BASNAME, lit("6-31G**")) == 0) || (fcmp(BASNAME, lit("6-31G2STAR")) == 0)) {
        sub(PATH, 7, 16).assign(lit("6-31G2STAR"));
        BASNAME.assign(lit("6-31G2STAR"));
        K = 16;
    } else if ((fcmp(BASNAME, lit("6-31++G**")) == 0) || (fcmp(BASNAME, lit("6-31PPG2STAR")) == 0)) {
        sub(PATH, 7, 18).assign(lit("6-31PPG2STAR"));
        BASNAME.assign(lit("6-31PPG2STAR"));
        K = 18;
    } else if ((fcmp(BASNAME, lit("CC-PVDZ")) == 0)) {
        sub(PATH, 7, 13).assign(lit("cc-pVDZ"));
        K = 13;
    } else if ((fcmp(BASNAME, lit("AUG-CC-PVDZ")) == 0)) {
        sub(PATH, 7, 17).assign(lit("AUG-cc-pVDZ"));
        K = 17;
    } else if ((fcmp(BASNAME, lit("TZVP")) == 0)) {
        sub(PATH, 7, 10).assign(lit("TZVP"));
        K = 10;
    } else if ((fcmp(BASNAME, lit("GEN")) == 0) || (fcmp(BASNAME, lit("GENNG")) == 0)) {
        LOCTOR(IOENGI, lit("&").p, lv<i64>(1), IOK, lv<i64>(0));
        if (IOK == 0) {
            {
                Out iow_(IOUTVB, nullptr, nullptr);
                iow_ << lit(" Please provide the basis set file name with path");
            }
            ABRTVB();
        }
        f_backspace(IOENGI);
        {
            In ior_(IOENGI, lit("(A80)"), nullptr);
            ior_ >> A;
        }
        ICURSOR = 1;
        LENBUF = 80;
        READWDM(A.p, WORD.p, LENW, ICURSOR, LENBUF);
        GOTPATH = 0;
        if ((fcmp(sub(WORD, LENW - 1, LENW), lit("/N")) == 0)) {
            sub(WORD, LENW - 1, LENW).assign(lit("  "));
            LENW = LENW - 2;
        }
        for (I_ = 2; I_ <= LENW; ++I_) {
            if ((fcmp(sub(WORD, I_, I_), lit("/")) == 0)) {
                GOTPATH = 1;
                goto L99;
            }
        }
        L99:;
        if (GOTPATH) {
            PATH.assign(lit(" "));
            sub(PATH, 1, LENW - 1).assign(sub(WORD, 2, LENW));
            LENW = LENW - 1;
            K = 0;
        } else {
            K = LENW + 5;
            sub(PATH, 7, K).assign(sub(WORD, 2, LENW));
        }
    } else {
        {
            Out iow_(IOUTVB, FMT_103, nullptr);
            iow_ << BASNAME;
        }
        {
            Out iow_(IOUTVB, FMT_1100, nullptr);
        }
        ABRTVB();
    }
    if (K == 0) {
        sub(TPATH, 1, LENW).assign(sub(PATH, 1, LENW));
        for (I_ = LENW + 1; I_ <= 80; ++I_) {
            sub(TPATH, I_, I_).assign(lit(" "));
        }
    } else {
        PATHST(TPATH, VBPATH, lit("/               "), PATH, K);
    }
    {
        Out iow_(IOUTVB, FMT_102, nullptr);
        iow_ << TPATH;
    }
    f_inquire(InquireSpec().file(TPATH).exist(GOTFILE));
    if (!GOTFILE) {
        {
            Out iow_(IOUTVB, FMT_104, nullptr);
        }
        ABRTVB();
    }
    IOUNIT = 99;
    f_open(IOUNIT, OpenSpec().file(TPATH).status(lit("OLD")));
    NREC = 1;
    L10:;
    io_ = IOCtl();
    {
        In ior_(IOUNIT, lit("(A80)"), &io_);
        ior_ >> BASET(NREC);
    }
    if (io_.end) goto L100;
    if (io_.err) goto L100;
    NREC = NREC + 1;
    goto L10;
    L100:;
    NREC = NREC - 1;
    f_close(IOUNIT, FStr());
    IST = 0;
    for (I_ = 1; I_ <= NREC; ++I_) {
        A.assign(BASET(I_));
        if (IST == 0 && (fcmp(sub(A, 1, 1), lit("-")) == 0)) {
            IST = 1;
            LKELEM(A, NELEM);
            if (NELEM > 0) LCTBAS(NELEM) = I_ + 1;
        } else if (IST == 1 && (fcmp(sub(A, 1, 4), lit("****")) == 0)) {
            IST = 0;
            LENBAS(NELEM) = I_ - LCTBAS(NELEM);
        }
    }
    return;
}

void LKELEM(FStr STRING, i64& __restrict__ NELEM) {
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    static char ATMSYM_s[184];
    CArr<1> ATMSYM(ATMSYM_s, 2, 92);
    i64 I_{};
    static const char FMT_2[] = "(' Unknown element: ',A5)";
    static bool data_done_ = false;
    if (!data_done_) {
        data_done_ = true;
        ATMSYM.at0(0).assign(lit("H "));
        ATMSYM.at0(1).assign(lit("He"));
        ATMSYM.at0(2).assign(lit("Li"));
        ATMSYM.at0(3).assign(lit("Be"));
        ATMSYM.at0(4).assign(lit("B "));
        ATMSYM.at0(5).assign(lit("C "));
        ATMSYM.at0(6).assign(lit("N "));
        ATMSYM.at0(7).assign(lit("O "));
        ATMSYM.at0(8).assign(lit("F "));
        ATMSYM.at0(9).assign(lit("Ne"));
        ATMSYM.at0(10).assign(lit("Na"));
        ATMSYM.at0(11).assign(lit("Mg"));
        ATMSYM.at0(12).assign(lit("Al"));
        ATMSYM.at0(13).assign(lit("Si"));
        ATMSYM.at0(14).assign(lit("P "));
        ATMSYM.at0(15).assign(lit("S "));
        ATMSYM.at0(16).assign(lit("Cl"));
        ATMSYM.at0(17).assign(lit("Ar"));
        ATMSYM.at0(18).assign(lit("K "));
        ATMSYM.at0(19).assign(lit("Ca"));
        ATMSYM.at0(20).assign(lit("Sc"));
        ATMSYM.at0(21).assign(lit("Ti"));
        ATMSYM.at0(22).assign(lit("V "));
        ATMSYM.at0(23).assign(lit("Cr"));
        ATMSYM.at0(24).assign(lit("Mn"));
        ATMSYM.at0(25).assign(lit("Fe"));
        ATMSYM.at0(26).assign(lit("Co"));
        ATMSYM.at0(27).assign(lit("Ni"));
        ATMSYM.at0(28).assign(lit("Cu"));
        ATMSYM.at0(29).assign(lit("Zn"));
        ATMSYM.at0(30).assign(lit("Ga"));
        ATMSYM.at0(31).assign(lit("Ge"));
        ATMSYM.at0(32).assign(lit("As"));
        ATMSYM.at0(33).assign(lit("Se"));
        ATMSYM.at0(34).assign(lit("Br"));
        ATMSYM.at0(35).assign(lit("Kr"));
        ATMSYM.at0(36).assign(lit("Rb"));
        ATMSYM.at0(37).assign(lit("Sr"));
        ATMSYM.at0(38).assign(lit("Y "));
        ATMSYM.at0(39).assign(lit("Zr"));
        ATMSYM.at0(40).assign(lit("Nb"));
        ATMSYM.at0(41).assign(lit("Mo"));
        ATMSYM.at0(42).assign(lit("Tc"));
        ATMSYM.at0(43).assign(lit("Ru"));
        ATMSYM.at0(44).assign(lit("Rh"));
        ATMSYM.at0(45).assign(lit("Pd"));
        ATMSYM.at0(46).assign(lit("Ag"));
        ATMSYM.at0(47).assign(lit("Cd"));
        ATMSYM.at0(48).assign(lit("In"));
        ATMSYM.at0(49).assign(lit("Sn"));
        ATMSYM.at0(50).assign(lit("Sb"));
        ATMSYM.at0(51).assign(lit("Te"));
        ATMSYM.at0(52).assign(lit("I "));
        ATMSYM.at0(53).assign(lit("Xe"));
        ATMSYM.at0(54).assign(lit("Cs"));
        ATMSYM.at0(55).assign(lit("Ba"));
        ATMSYM.at0(56).assign(lit("La"));
        ATMSYM.at0(57).assign(lit("Ce"));
        ATMSYM.at0(58).assign(lit("Pr"));
        ATMSYM.at0(59).assign(lit("Nd"));
        ATMSYM.at0(60).assign(lit("Pm"));
        ATMSYM.at0(61).assign(lit("Sm"));
        ATMSYM.at0(62).assign(lit("Eu"));
        ATMSYM.at0(63).assign(lit("Gd"));
        ATMSYM.at0(64).assign(lit("Tb"));
        ATMSYM.at0(65).assign(lit("Dy"));
        ATMSYM.at0(66).assign(lit("Ho"));
        ATMSYM.at0(67).assign(lit("Er"));
        ATMSYM.at0(68).assign(lit("Tm"));
        ATMSYM.at0(69).assign(lit("Yb"));
        ATMSYM.at0(70).assign(lit("Lu"));
        ATMSYM.at0(71).assign(lit("Hf"));
        ATMSYM.at0(72).assign(lit("Ta"));
        ATMSYM.at0(73).assign(lit("W "));
        ATMSYM.at0(74).assign(lit("Re"));
        ATMSYM.at0(75).assign(lit("Os"));
        ATMSYM.at0(76).assign(lit("Ir"));
        ATMSYM.at0(77).assign(lit("Pt"));
        ATMSYM.at0(78).assign(lit("Au"));
        ATMSYM.at0(79).assign(lit("Hg"));
        ATMSYM.at0(80).assign(lit("Tl"));
        ATMSYM.at0(81).assign(lit("Pb"));
        ATMSYM.at0(82).assign(lit("Bi"));
        ATMSYM.at0(83).assign(lit("Po"));
        ATMSYM.at0(84).assign(lit("At"));
        ATMSYM.at0(85).assign(lit("Rn"));
        ATMSYM.at0(86).assign(lit("Fr"));
        ATMSYM.at0(87).assign(lit("Ra"));
        ATMSYM.at0(88).assign(lit("Ac"));
        ATMSYM.at0(89).assign(lit("Th"));
        ATMSYM.at0(90).assign(lit("Pa"));
        ATMSYM.at0(91).assign(lit("U "));
    }
    for (I_ = 1; I_ <= 92; ++I_) {
        if ((fcmp(sub(STRING, 1, 3), cat(lit("-"), ATMSYM(I_))) == 0)) {
            NELEM = I_;
            goto L1;
        }
    }
    {
        Out iow_(IOUTVB, FMT_2, nullptr);
        iow_ << STRING;
    }
    ABRTVB();
    L1:;
    return;
}

void PARMTHD(char* STRING_p, i64& __restrict__ LEN1, i64& __restrict__ MTHEORY, i64* __restrict__ METHOD_p, i64& __restrict__ NG, i64& __restrict__ ICURSOR, i64* __restrict__ MORB_p, i64* __restrict__ MELE_p) {
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    CArr<1> STRING(STRING_p, 1, Dim(1, 0));
    FArr<i64, 1> METHOD(METHOD_p, Dim(1, 0));
    FArr<i64, 1> MORB(MORB_p, Dim(1, 0));
    FArr<i64, 1> MELE(MELE_p, Dim(1, 0));
    char WORD_s[80];
    FStr WORD(WORD_s, 80);
    WORD.fill();
    i64 LENW{};
    i64 LENBUF{};
    i64 IDOT{};
    i64 M{};
    i64 N{};
    i64 NELE{};
    i64 K{};
    i64 I_{};
    i64 METOTAL{};
    i64 MTHEO{};
    LENW = 0;
    LENBUF = LEN1;
    IDOT = 0;
    for (I_ = ICURSOR; I_ <= LENBUF; ++I_) {
        if ((fcmp(STRING(I_), lit(".")) == 0)) IDOT = IDOT + 1;
    }
    if (IDOT > 0) goto L200;
    M = 0;
    N = 0;
    NG = 1;
    WORD.assign(lit(" "));
    READWDM(STRING.ptr(), WORD.p, LENW, ICURSOR, LENBUF);
    if ((fcmp(WORD, lit("HF")) == 0)) {
        NELE = 0;
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit("TODO: Please check NELE will be corrected later");
        }
        MORB(1) = (NELE + 1) / 2;
        MELE(1) = NELE;
        MTHEORY = 1;
    } else if ((fcmp(WORD, lit("VB")) == 0)) {
        MTHEORY = 2;
        READNUM(STRING.ptr(), M, LENW, ICURSOR, LENBUF);
        N = M;
        if (M < 0) {
            {
                Out iow_(IOUTVB, nullptr, nullptr);
                iow_ << lit("The number of electrons in VB group must > 0");
            }
            ABORT0(lit("PARATH0000"));
        }
    } else if ((fcmp(WORD, lit("SCGVB")) == 0) || (fcmp(WORD, lit("SCVB")) == 0) || (fcmp(WORD, lit("SC")) == 0)) {
        MTHEORY = 3;
        READNUM(STRING.ptr(), M, LENW, ICURSOR, LENBUF);
        READNUM(STRING.ptr(), N, LENW, ICURSOR, LENBUF);
        if (N == 0) N = M;
    } else if ((fcmp(WORD, lit("CASVB")) == 0)) {
        MTHEORY = 4;
        READNUM(STRING.ptr(), M, LENW, ICURSOR, LENBUF);
        READNUM(STRING.ptr(), N, LENW, ICURSOR, LENBUF);
    } else if ((fcmp(WORD, lit("ION")) == 0) || (fcmp(WORD, lit("SEN")) == 0)) {
        MTHEORY = 5;
        READNUM(STRING.ptr(), M, LENW, ICURSOR, LENBUF);
        READNUM(STRING.ptr(), N, LENW, ICURSOR, LENBUF);
    } else if ((fcmp(WORD, lit("GPF")) == 0)) {
        MTHEORY = 6;
        READNUM(STRING.ptr(), NG, LENW, ICURSOR, LENBUF);
    } else if ((fcmp(WORD, lit("LHF")) == 0)) {
        NG = 1;
        MTHEORY = 8;
        METHOD(1) = 2;
    } else if ((fcmp(WORD, lit("LHF2")) == 0)) {
        NG = 1;
        MTHEORY = 9;
        METHOD(1) = 2;
    } else {
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit(" Unknown method");
        }
        ABORT0(lit("PARMTH0001"));
    }
    if (1 < MTHEORY && MTHEORY < 6) {
        NG = 2;
        MORB(1) = 0;
        MELE(1) = 0;
        METHOD(1) = 1;
        MORB(2) = N;
        MELE(2) = M;
        METHOD(2) = MTHEORY;
    }
    return;
    L200:;
    MTHEORY = 7;
    METOTAL = 0;
    NG = IDOT + 2;
    for (K = 1; K <= IDOT + 1; ++K) {
        M = 0;
        N = 0;
        WORD.assign(lit(" "));
        READWDM(STRING.ptr(), WORD.p, LENW, ICURSOR, LENBUF);
        if ((fcmp(WORD, lit("VB")) == 0)) {
            MTHEO = 2;
            READNUM(STRING.ptr(), M, LENW, ICURSOR, LENBUF);
            N = M;
            ICURSOR = ICURSOR + 2;
        } else if ((fcmp(WORD, lit("SCGVB")) == 0) || (fcmp(WORD, lit("SCVB")) == 0) || (fcmp(WORD, lit("SC")) == 0)) {
            MTHEO = 3;
            READNUM(STRING.ptr(), M, LENW, ICURSOR, LENBUF);
            N = 0;
            if ((fcmp(STRING(ICURSOR), lit(")")) != 0)) READNUM(STRING.ptr(), N, LENW, ICURSOR, LENBUF);
            if (N == 0) N = M;
            if (M > 12) {
                {
                    Out iow_(IOUTVB, lit("(\" SC NOT POSSIBLE FOR MORE THAN 12 ELECTRONS\")"), nullptr);
                }
                ABORT0(lit("PARMTH0003"));
            }
            ICURSOR = ICURSOR + 2;
        } else if ((fcmp(WORD, lit("CASVB")) == 0)) {
            MTHEO = 4;
            READNUM(STRING.ptr(), M, LENW, ICURSOR, LENBUF);
            READNUM(STRING.ptr(), N, LENW, ICURSOR, LENBUF);
            ICURSOR = ICURSOR + 2;
        } else if ((fcmp(WORD, lit("ION")) == 0) || (fcmp(WORD, lit("SEN")) == 0)) {
            MTHEO = 5;
            READNUM(STRING.ptr(), M, LENW, ICURSOR, LENBUF);
            READNUM(STRING.ptr(), N, LENW, ICURSOR, LENBUF);
            ICURSOR = ICURSOR + 2;
        } else {
            {
                Out iow_(IOUTVB, nullptr, nullptr);
                iow_ << lit("Error in dot notation - maybe space in keywords");
            }
            {
                Out iow_(IOUTVB, lit("(\"WORD,K,M,N= \",A6,3I3)"), nullptr);
                iow_ << sub(WORD, 1, 6);
                iow_ << K;
                iow_ << M;
                iow_ << N;
            }
            ABORT0(lit("PARMTH0002"));
        }
        METOTAL = METOTAL + M;
        MELE(K + 1) = M;
        MORB(K + 1) = N;
        METHOD(K + 1) = MTHEO;
    }
    return;
}

void READNUM(char* STRING_p, i64& __restrict__ NUM, i64& __restrict__ LENS, i64& __restrict__ ICURSOR, i64& __restrict__ LENBUF) {
    CArr<1> STRING(STRING_p, 1, Dim(1, 0));
    i64 IST{};
    i64 I_{};
    i64 ITEMP{};
    LENS = 0;
    IST = 0;
    NUM = 0;
    for (I_ = ICURSOR; I_ <= LENBUF; ++I_) {
        ITEMP = ISNUMBER(STRING(I_));
        if (IST == 0 && (ITEMP >= 0)) {
            NUM = ISNUMBER(STRING(I_));
            IST = 1;
            LENS = 1;
        } else if (IST == 1 && (ITEMP >= 0)) {
            LENS = LENS + 1;
            NUM = NUM * 10 + ISNUMBER(STRING(I_));
        } else if (IST == 1 && (ITEMP < 0)) {
            ICURSOR = I_;
            return;
        }
    }
    ICURSOR = LENBUF;
}

i64 ISNUMBER(FStr CHAR) {
    char NUMBER_s[10];
    FStr NUMBER(NUMBER_s, 10);
    NUMBER.fill();
    i64 result_{};
    i64 I_{};
    NUMBER.assign(lit("1234567890"));
    result_ = -1;
    for (I_ = 1; I_ <= 10; ++I_) {
        if ((fcmp(CHAR, sub(NUMBER, I_, I_)) == 0)) {
            result_ = I_;
            if (I_ == 10) result_ = 0;
            return result_;
        }
    }
    return result_;
}

void READWDM(char* STRING_p, char* WORD_p, i64& __restrict__ LENS, i64& __restrict__ ICURSOR, i64& __restrict__ LENBUF) {
    CArr<1> STRING(STRING_p, 1, Dim(1, 0));
    CArr<1> WORD(WORD_p, 1, Dim(1, 0));
    i64 IST{};
    i64 I_{};
    LENS = 0;
    IST = 0;
    for (I_ = ICURSOR; I_ <= LENBUF; ++I_) {
        if (IST == 0 && ((fcmp(STRING(I_), lit(" ")) != 0) && (fcmp(STRING(I_), lit("(")) != 0))) {
            WORD(1).assign(STRING(I_));
            IST = 1;
            LENS = 1;
        } else if (IST == 1 && ((fcmp(STRING(I_), lit(" ")) != 0) && (fcmp(STRING(I_), lit("(")) != 0))) {
            LENS = LENS + 1;
            WORD(LENS).assign(STRING(I_));
        } else if (IST == 1 && ((fcmp(STRING(I_), lit(" ")) == 0) || (fcmp(STRING(I_), lit("(")) == 0))) {
            ICURSOR = I_;
            return;
        }
    }
    ICURSOR = LENBUF;
}

void READWDS(FStr BUFF, char* WORDS_p, i64* __restrict__ LENS_p, i64& __restrict__ ICURSOR, i64& __restrict__ LENBUF, i64& __restrict__ NWORD) {
    CArr<1> WORDS(WORDS_p, 80, Dim(1, 0));
    FArr<i64, 1> LENS(LENS_p, Dim(1, 0));
    NWORD = 0;
    L100:;
    NWORD = NWORD + 1;
    WORDS(NWORD).assign(lit(" "));
    READWD(BUFF.p, WORDS(NWORD).p, LENS(NWORD), ICURSOR, LENBUF);
    if (ICURSOR < LENBUF && LENS(NWORD) > 0) goto L100;
    if (LENS(NWORD) <= 0) NWORD = NWORD - 1;
    return;
}

void READWD(char* STRING_p, char* WORD_p, i64& __restrict__ LENS, i64& __restrict__ ICURSOR, i64& __restrict__ LENBUF) {
    CArr<1> STRING(STRING_p, 1, Dim(1, 0));
    CArr<1> WORD(WORD_p, 1, Dim(1, 0));
    i64 IST{};
    i64 I_{};
    LENS = 0;
    IST = 0;
    for (I_ = ICURSOR; I_ <= LENBUF; ++I_) {
        if (IST == 0 && (fcmp(STRING(I_), lit(" ")) != 0)) {
            WORD(1).assign(STRING(I_));
            IST = 1;
            LENS = 1;
        } else if (IST == 1 && (fcmp(STRING(I_), lit(" ")) != 0)) {
            LENS = LENS + 1;
            WORD(LENS).assign(STRING(I_));
        } else if (IST == 1 && (fcmp(STRING(I_), lit(" ")) == 0)) {
            ICURSOR = I_;
            return;
        }
    }
    ICURSOR = LENBUF;
}
