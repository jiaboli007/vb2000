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

// Orbital visualisation, cube, GAMESS/Molekel orbital output
// Translated from vb2000.f by tools/f2cpp (direct translation, Fortran names and
// semantics preserved).  Routines: VISUAL, CUBEDATA, SETCUBE, LINE, GMSORB, GMSPLT, XYZFILE, MOLEKEL, CUBE, GENGRID
#include "vb2000_decl.hpp"

#include <vector>

void VISUAL(double* __restrict__ RWRK_p, double* __restrict__ EIG_p, i64& __restrict__ ISTEP) {
    constexpr i64 MAXSHL = 500;
    constexpr i64 MAXPRM = 15;
    constexpr i64 MAXBFN = 1350;
    constexpr i64 MAXEXP = 4400;
    constexpr i64 MAXCEN = 200;
    constexpr i64 MAXCUB = 100;
    constexpr i64 NEXTRA = 20;
    constexpr i64 MAXEXT = MAXBFN + NEXTRA;
    constexpr i64 MAXGRP = 49;
    FArr<double, 1> XE(cb_CUBEC.XE, MAXEXP);
    FArr<double, 1> C(cb_CUBEC.C, MAXEXP);
    FArr<i64, 1> IT(cb_CUBEC.IT, MAXEXP);
    FArr<i64, 1> JT(cb_CUBEC.JT, MAXEXP);
    FArr<i64, 1> KT(cb_CUBEC.KT, MAXEXP);
    FArr<i64, 1> MT(cb_CUBEC.MT, MAXBFN);
    FArr<i64, 1> MCT(cb_CUBEC.MCT, MAXBFN);
    i64& IDENS = cb_DCUBE.IDENS;
    lgc& LDENS = cb_DCUBE.LDENS;
    lgc& LTOT = cb_DCUBE.LTOT;
    lgc& LGRP = cb_DCUBE.LGRP;
    lgc& LSD = cb_DCUBE.LSD;
    lgc& LGMS = cb_DCUBE.LGMS;
    lgc& LPRT = cb_DCUBE.LPRT;
    FStr DENFILE(cb_DCUBE2.DENFILE, 64);
    FArr<double, 2> XEXP(cb_SEEING.XEXP, MAXSHL, MAXPRM);
    FArr<double, 2> COEFF(cb_SEEING.COEFF, MAXSHL, MAXPRM);
    FArr<i64, 1> NF(cb_SEEING.NF, MAXSHL);
    FArr<i64, 1> KATOM(cb_SEEING.KATOM, MAXCEN);
    i64& IMOL = cb_SEEING.IMOL;
    i64& JMOL = cb_SEEING.JMOL;
    lgc& LOGMOL = cb_SEEING.LOGMOL;
    CArr<1> SYM(cb_SEEING.SYM, 1, MAXSHL);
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
    FArr<double, 1> ATMCHG(cb_ATMCH.ATMCHG, MAXCEN);
    CArr<1> ATMSYM(cb_ATOMSY.ATMSYM, 2, 92);
    FArr<double, 1> RWRK(RWRK_p, Dim(1, 0));
    FArr<double, 1> EIG(EIG_p, Dim(1, 0));
    static char BLANK_s[1];
    FStr BLANK(BLANK_s, 1);
    char TAG_s[3];
    FStr TAG(TAG_s, 3);
    TAG.fill();
    char TITLE_s[64];
    FStr TITLE(TITLE_s, 64);
    TITLE.fill();
    double TIME1{};
    double TIME2{};
    lgc LMOLT{};
    lgc LPLT{};
    lgc LVEC{};
    lgc LMKL{};
    lgc LMOLD{};
    lgc LXYZ{};
    lgc LCUBE{};
    lgc LGRID{};
    lgc LLINE{};
    lgc LFIRST{};
    lgc HAVE{};
    i64 KVB_s[100];
    FArr<i64, 1> KVB(KVB_s, MAXCUB);
    i64 IOK{};
    i64 IOENGI{};
    i64 I_{};
    i64 J{};
    i64 NP{};
    i64 NVB{};
    i64 IGRID{};
    i64 IOHFORB{};
    i64 I1{};
    i64 IERR{};
    i64 IPRM{};
    i64 NATPT{};
    i64 NCRIT{};
    i64 NPOINT{};
    i64 IBASCK{};
    i64 K{};
    i64 L{};
    i64 NBA2{};
    i64 LDMA{};
    i64 NOCB{};
    static double TOANG{};
    double XALL_s[30];
    FArr<double, 2> XALL(XALL_s, 3, 10);
    double C1_s[600];
    FArr<double, 2> C1(C1_s, 3, MAXCEN);
    double C2_s[4400];
    FArr<double, 1> C2(C2_s, MAXEXP);
    double C3_s[1350];
    FArr<double, 1> C3(C3_s, MAXBFN);
    char FSTR1_s[64];
    FStr FSTR1(FSTR1_s, 64);
    FSTR1.fill();
    char INPFILE_s[64];
    FStr INPFILE(INPFILE_s, 64);
    INPFILE.fill();
    static const char FMT_101[] = "(' CREATED FILE FOR MOLPLT ANALYSIS',/)";
    static const char FMT_121[] = "(' CREATED FILE FOR MOLEKEL ANALYSIS',/)";
    static const char FMT_122[] = "(' CREATED FILE FOR MOLDEN ANALYSIS',/)";
    static const char FMT_131[] = "(' CREATED XYZ FILE OF MOLECULAR COORDINATES - ',A64,/)";
    static const char FMT_142[] = "(' CUBE FILE FOR ORBITAL',I4,' CREATED AS ',A64)";
    static const char FMT_146[] = "(' GRID FILE FOR ORBITAL',I4,' CREATED AS ',A64)";
    static const char FMT_100[] = "(/,\" LINE FILE DETAILS\",/)";
    static const char FMT_102[] = "(2X,A2,3X,I4,2X,4F12.6)";
    static const char FMT_103[] = "(/,\" No. of VB orbitals =\",I2)";
    static const char FMT_104[] = "(\" VB orbital =\",I4)";
    static const char FMT_106[] = "(' NP CAN NOT EXCEED 100. IT IS',I4,/)";
    static const char FMT_107[] = "(\" ATOM  NPOINT    ATOM CHG\",7X,\"X\",11X,\"Y\",11X,\"Z\",/)";
    static const char FMT_108[] = "(\" THE VALUES OF NPOINT BELOW ARE THE SPREADSHEET POINTS\",\" FOR THE\",/,\" CRITICAL POINTS. THE ATOM SYMBOL AND CHARGE\",\" ASSUME THE CRITICAL\",/,\" POINT IS AN ATOM OR ASSOCIATED\",\" WITH AN ATOM\",/)";
    static const char FMT_109[] = "(7X,I4,2X,12X,3F12.6)";
    static const char FMT_110[] = "(' LINE FILE FOR ORBITAL',I4,' CREATED AS ',A64,/)";
    static const char FMT_150[] = "(' DENSITY FILE FOR GROUP',I4,' CREATED AS ',A64,/)";
    static const char FMT_152[] = "(' SPIN DENSITY FILE CREATED AS ',A64,/)";
    static const char FMT_153[] = "(' TOTAL DENSITY FILE CREATED AS ',A64,/)";
    static bool data_done_ = false;
    if (!data_done_) {
        data_done_ = true;
        TOANG = 0.52917724924e0;
        BLANK.assign(lit(" "));
    }
    IMOL = 96;
    JMOL = 97;
    LOGMOL = 1;
    if (LTEST == 1) {
        {
            Out iow_(IOUTVB, lit("(/,\" SEARCHING FOR VISUAL DATA WITH LMOs IN TEST RUN\",/)"), nullptr);
        }
    }
    NBA2 = NBASIS * (NBASIS + 1) / 2;
    LDMA = NBASIS * NBASIS + 1;
    // Packed density read from the density file for the cube plots.
    std::vector<double> density_storage(static_cast<size_t>(NBASIS * (NBASIS + 1) / 2));
    FArr<double, 1> density(density_storage.data(), Dim(1, 0));
    LMOLT = 0;
    LPLT = 0;
    LVEC = 0;
    LMKL = 0;
    LMOLD = 0;
    LXYZ = 0;
    LCUBE = 0;
    LGRID = 0;
    LLINE = 0;
    IGRID = 0;
    GETIOUNIT(lit("IOENGI  "), IOENGI);
    LOCTOR(IOENGI, lit("$MOLPLT").p, lv<i64>(7), IOK, lv<i64>(0));
    if (IOK == 1) LMOLT = 1;
    f_rewind(IOENGI);
    LOCTOR(IOENGI, lit("$PLTORB").p, lv<i64>(7), IOK, lv<i64>(0));
    if (IOK == 1) LPLT = 1;
    f_rewind(IOENGI);
    LOCTOR(IOENGI, lit("$VECONLY").p, lv<i64>(8), IOK, lv<i64>(0));
    if (IOK == 1) LVEC = 1;
    if (LPLT && LVEC) {
        LVEC = 0;
        {
            Out iow_(IOUTVB, lit("(\" $VECONLY IGNORED AS $PLTORB PRESENT\",/)"), nullptr);
        }
    }
    f_rewind(IOENGI);
    LOCTOR(IOENGI, lit("$MOLEKEL").p, lv<i64>(8), IOK, lv<i64>(0));
    if (IOK == 1) LMKL = 1;
    f_rewind(IOENGI);
    LOCTOR(IOENGI, lit("$MOLDEN").p, lv<i64>(7), IOK, lv<i64>(0));
    if (IOK == 1) LMOLD = 1;
    f_rewind(IOENGI);
    LOCTOR(IOENGI, lit("$XYZFILE").p, lv<i64>(8), IOK, lv<i64>(0));
    if (IOK == 1) LXYZ = 1;
    f_rewind(IOENGI);
    LOCTOR(IOENGI, lit("$GENGRID").p, lv<i64>(8), IOK, lv<i64>(0));
    if (IOK == 1) {
        LGRID = 1;
        IGRID = 1;
    }
    f_rewind(IOENGI);
    LOCTOR(IOENGI, lit("$GRID").p, lv<i64>(5), IOK, lv<i64>(0));
    if (IOK == 1) {
        if (IGRID == 1) {
            {
                Out iow_(IOUTVB, lit("(\" BOTH $GRID AND $GENGRID FOUND\")"), nullptr);
            }
            {
                Out iow_(IOUTVB, lit("(\" IGNORING $GRID\")"), nullptr);
            }
        } else {
            LGRID = 1;
            IGRID = 2;
        }
    }
    f_rewind(IOENGI);
    LOCTOR(IOENGI, lit("$CUBE").p, lv<i64>(5), IOK, lv<i64>(0));
    if (IOK == 1) LCUBE = 1;
    f_rewind(IOENGI);
    LOCTOR(IOENGI, lit("$LINE").p, lv<i64>(5), IOK, lv<i64>(0));
    if (IOK == 1) LLINE = 1;
    if (LDENS && LTEST == 1) {
        {
            Out iow_(IOUTVB, lit("(\" $DENSCUBE NOT ALLOWED IN TEST RUN\",/)"), nullptr);
        }
        LDENS = 0;
    }
    if (LTEST != 1 && MTHEORY == 1) {
        {
            Out iow_(IOUTVB, lit("(\" $DENSCUBE NOT ALLOWED FOR HF ONLY RUN\",/)"), nullptr);
        }
        LDENS = 0;
    }
    if (!(LMOLT || LPLT || LVEC || LMKL || LMOLD || LXYZ || LCUBE || LGRID || LLINE || LDENS)) return;
    if (LMOLT || LPLT || LVEC || LMKL || LMOLD || LCUBE || LGRID || LLINE || LDENS) {
        for (I_ = 1; I_ <= MAXSHL; ++I_) {
            SYM(I_).assign(BLANK);
        }
        IBASCK = 1;
        if (IBASCK == 1) BASISA(NATOM);
    }
    if (LPLT || LMKL || LMOLD || LCUBE || LGRID || LLINE) {
        if (LTEST != 1 && MTHEORY == 1) {
            NSUB = 1;
            NB1ADD(1) = 1;
            NB1ADD(2) = 1 + NBASIS;
            GETIOUNIT(lit("IOHFORB "), IOHFORB);
            RDMORB(IOHFORB, &RWRK(1), EIG.ptr(), NBASIS);
        }
    }
    FSTR1.assign(FSTR);
    if (ISTEP > 1) {
        {
            Out iow_(TAG, lit("(I3.3)"), nullptr);
            iow_ << ISTEP;
        }
        FSTR.assign(cat(cat(sub(FSTR, 1, LENFIL), lit("-p")), TAG));
        LENFIL = LENFIL + 5;
    }
    NOCB = NB1ADD(NSUB + 1) - 1;
    if (LTEST == 1) NOCB = (NELE - NSPIN) / 2 + NSPIN;
    if (LPLT) GMSORB(RWRK.ptr(), NOCB, lv<i64>(1), FSTR1, ISTEP);
    if (LVEC) GMSORB(RWRK.ptr(), NOCB, lv<i64>(2), FSTR1, ISTEP);
    if (!LMOLT) goto L201;
    GMSPLT(ATMSYM.ptr());
    {
        Out iow_(IOUTVB, FMT_101, nullptr);
    }
    L201:;
    if (!LMKL && !LMOLD) goto L203;
    if (LMKL) {
        MOLEKEL(RWRK.ptr(), IERR, lv<lgc>(1), NOCB);
        if (IERR == 0) {
            {
                Out iow_(IOUTVB, FMT_121, nullptr);
            }
        }
    }
    if (LMOLD) {
        MOLEKEL(RWRK.ptr(), IERR, lv<lgc>(0), NOCB);
        if (IERR == 0) {
            {
                Out iow_(IOUTVB, FMT_122, nullptr);
            }
        }
    }
    L203:;
    if (!LXYZ) goto L204;
    f_rewind(IOENGI);
    LOCTOR(IOENGI, lit("$XYZFILE").p, lv<i64>(8), IOK, lv<i64>(0));
    if (IOK == 1) {
        {
            In ior_(IOENGI, lit("(A32)"), nullptr);
            ior_ >> TITLE;
        }
        INPFILE.assign(cat(sub(FSTR, 1, LENFIL), lit(".xyz")));
        f_open(JMOL, OpenSpec().file(INPFILE).status(lit("UNKNOWN")).access(lit("SEQUENTIAL")).form(lit("FORMATTED")));
        J = LENFIL + 4;
        if (J > 32) J = 32;
        sub(TITLE, 33, 32 + J).assign(sub(INPFILE, 1, J));
        XYZFILE(XYZ.ptr(), NATOM, NATNUM.ptr(), TITLE, JMOL);
        {
            Out iow_(IOUTVB, FMT_131, nullptr);
            iow_ << INPFILE;
        }
        f_close(JMOL, FStr());
    }
    L204:;
    if (LCUBE || LGRID || LLINE || LDENS) {
        SETCUBE(IPRM, IERR);
        if (IERR == 1) return;
    }
    if (!LCUBE) goto L205;
    TIME1 = XCLOCK();
    LFIRST = 1;
    f_rewind(IOENGI);
    LOCTOR(IOENGI, lit("$CUBE").p, lv<i64>(5), IOK, lv<i64>(0));
    CUBEDATA(NVB, NP, KVB.ptr(), TITLE, IOENGI, IOUTVB, IERR, NOCB, lv<i64>(MAXCUB));
    if (IERR == 1) {
        {
            Out iow_(IOUTVB, FMT_106, nullptr);
            iow_ << NP;
        }
        goto L205;
    }
    for (J = 1; J <= NVB; ++J) {
        I_ = KVB(J);
        {
            Out iow_(TAG, lit("(I3.3)"), nullptr);
            iow_ << I_;
        }
        INPFILE.assign(cat(cat(cat(sub(FSTR, 1, LENFIL), lit("-orb-")), TAG), lit(".cube")));
        f_open(JMOL, OpenSpec().file(INPFILE).status(lit("UNKNOWN")).access(lit("SEQUENTIAL")).form(lit("FORMATTED")));
        for (I1 = 1; I1 <= NBASIS; ++I1) {
            C3(I1) = RWRK(I1 + (I_ - 1) * NBASIS);
        }
        for (I1 = 1; I1 <= IPRM; ++I1) {
            C2(I1) = C3(KT(I1));
        }
        for (I1 = 1; I1 <= IPRM; ++I1) {
            C2(I1) = C(I1) * C2(I1);
        }
        CUBE(C2.ptr(), TITLE, NP, I_, IPRM, LFIRST);
        f_close(JMOL, FStr());
        {
            Out iow_(IOUTVB, FMT_142, nullptr);
            iow_ << I_;
            iow_ << INPFILE;
        }
        LFIRST = 0;
    }
    TIME2 = XCLOCK();
    {
        Out iow_(IOUTVB, lit("(/,\" TIME FOR CUBE =\",F8.3)"), nullptr);
        iow_ << TIME2 - TIME1;
    }
    L205:;
    if (!LGRID) goto L206;
    TIME1 = XCLOCK();
    if (IGRID == 1) LOCTOR(IOENGI, lit("$GENGRID").p, lv<i64>(5), IOK, lv<i64>(0));
    if (IGRID == 2) LOCTOR(IOENGI, lit("$GRID").p, lv<i64>(5), IOK, lv<i64>(0));
    CUBEDATA(NVB, NP, KVB.ptr(), TITLE, IOENGI, IOUTVB, IERR, NOCB, lv<i64>(MAXCUB));
    if (IERR == 1) {
        {
            Out iow_(IOUTVB, FMT_106, nullptr);
            iow_ << NP;
        }
        goto L206;
    }
    for (J = 1; J <= NVB; ++J) {
        I_ = KVB(J);
        {
            Out iow_(TAG, lit("(I3.3)"), nullptr);
            iow_ << I_;
        }
        INPFILE.assign(cat(cat(cat(sub(FSTR, 1, LENFIL), lit("-orb-")), TAG), lit(".grd")));
        f_open(JMOL, OpenSpec().file(INPFILE).status(lit("UNKNOWN")).access(lit("SEQUENTIAL")).form(lit("FORMATTED")));
        for (I1 = 1; I1 <= NBASIS; ++I1) {
            C3(I1) = RWRK(I1 + (I_ - 1) * NBASIS);
        }
        for (I1 = 1; I1 <= IPRM; ++I1) {
            C2(I1) = C3(KT(I1));
        }
        for (I1 = 1; I1 <= IPRM; ++I1) {
            C2(I1) = C(I1) * C2(I1);
        }
        GENGRID(C2.ptr(), TITLE, NP, JMOL, I_, IPRM);
        f_close(JMOL, FStr());
        {
            Out iow_(IOUTVB, FMT_146, nullptr);
            iow_ << I_;
            iow_ << INPFILE;
        }
    }
    TIME2 = XCLOCK();
    {
        Out iow_(IOUTVB, lit("(/,\" TIME FOR GRID =\",F8.3)"), nullptr);
        iow_ << TIME2 - TIME1;
    }
    L206:;
    if (!LLINE) goto L207;
    TIME1 = XCLOCK();
    LFIRST = 1;
    f_rewind(IOENGI);
    LOCTOR(IOENGI, lit("$LINE").p, lv<i64>(5), IOK, lv<i64>(0));
    {
        In ior_(IOENGI, nullptr, nullptr);
        ior_ >> NVB;
    }
    {
        In ior_(IOENGI, nullptr, nullptr);
        { i64 hi339_ = NVB;
        for (J = 1; J <= hi339_; ++J) {
            ior_ >> KVB(J);
        }
        }
    }
    {
        In ior_(IOENGI, nullptr, nullptr);
        ior_ >> NCRIT;
        ior_ >> NP;
    }
    if (NCRIT < 2) NCRIT = 2;
    if (NP > 100) {
        {
            Out iow_(IOUTVB, FMT_106, nullptr);
            iow_ << NP;
        }
        goto L207;
    }
    {
        Out iow_(IOUTVB, FMT_100, nullptr);
    }
    {
        Out iow_(IOUTVB, FMT_108, nullptr);
    }
    {
        Out iow_(IOUTVB, FMT_107, nullptr);
    }
    NPOINT = 0;
    for (I_ = 1; I_ <= NCRIT; ++I_) {
        {
            In ior_(IOENGI, nullptr, nullptr);
            ior_ >> NATPT;
            { i64 hi340_ = 3;
            for (J = 1; J <= hi340_; ++J) {
                ior_ >> XALL(J, I_ + 1);
            }
            }
        }
        if (I_ == 1) {
            NPOINT = NPOINT + NP + 1;
        } else {
            NPOINT = NPOINT + 2 * NP + 1;
        }
        if (NATPT > 0) {
            {
                Out iow_(IOUTVB, FMT_102, nullptr);
                iow_ << ATMSYM(NATNUM(NATPT));
                iow_ << NPOINT;
                iow_ << ATMCHG(NATPT);
                { i64 hi341_ = 3;
                for (J = 1; J <= hi341_; ++J) {
                    iow_ << XALL(J, I_ + 1);
                }
                }
            }
        } else {
            {
                Out iow_(IOUTVB, FMT_109, nullptr);
                iow_ << NPOINT;
                { i64 hi342_ = 3;
                for (J = 1; J <= hi342_; ++J) {
                    iow_ << XALL(J, I_ + 1);
                }
                }
            }
        }
    }
    {
        Out iow_(IOUTVB, FMT_103, nullptr);
        iow_ << NVB;
    }
    for (I_ = 1; I_ <= NATOM; ++I_) {
        for (J = 1; J <= 3; ++J) {
            C1(J, I_) = XYZ(J, I_) / TOANG;
        }
    }
    for (I_ = 1; I_ <= NCRIT; ++I_) {
        for (J = 1; J <= 3; ++J) {
            XALL(J, I_ + 1) = XALL(J, I_ + 1) / TOANG;
        }
    }
    for (J = 1; J <= NVB; ++J) {
        I_ = KVB(J);
        {
            Out iow_(TAG, lit("(I3.3)"), nullptr);
            iow_ << I_;
        }
        INPFILE.assign(cat(cat(cat(sub(FSTR, 1, LENFIL), lit("-")), TAG), lit(".csv")));
        f_open(JMOL, OpenSpec().file(INPFILE).status(lit("UNKNOWN")).access(lit("SEQUENTIAL")).form(lit("FORMATTED")));
        for (I1 = 1; I1 <= NBASIS; ++I1) {
            C3(I1) = RWRK(I1 + (I_ - 1) * NBASIS);
        }
        for (I1 = 1; I1 <= IPRM; ++I1) {
            C2(I1) = C3(KT(I1));
        }
        for (I1 = 1; I1 <= IPRM; ++I1) {
            C2(I1) = C(I1) * C2(I1);
        }
        LINE(C1.ptr(), C2.ptr(), NCRIT, NP, IPRM, LFIRST, XALL.ptr());
        LFIRST = 0;
        f_close(JMOL, FStr());
        {
            Out iow_(IOUTVB, FMT_104, nullptr);
            iow_ << I_;
        }
        {
            Out iow_(IOUTVB, FMT_110, nullptr);
            iow_ << I_;
            iow_ << INPFILE;
        }
    }
    TIME2 = XCLOCK();
    {
        Out iow_(IOUTVB, lit("(/,\" TIME FOR LINE =\",F8.3)"), nullptr);
        iow_ << TIME2 - TIME1;
    }
    L207:;
    if (!LDENS) goto L208;
    TIME1 = XCLOCK();
    f_rewind(IOENGI);
    LOCTOR(IOENGI, lit("$DENSCUBE").p, lv<i64>(9), IOK, lv<i64>(0));
    {
        In ior_(IOENGI, lit("(A64)"), nullptr);
        ior_ >> TITLE;
    }
    if (LTEST == 1) NOCB = (NELE - NSPIN) / 2 + NSPIN;
    CUBEDATA(NVB, NP, KVB.ptr(), TITLE, IOENGI, IOUTVB, IERR, NOCB, lv<i64>(MAXCUB));
    if (IERR == 1) {
        {
            Out iow_(IOUTVB, FMT_106, nullptr);
            iow_ << NP;
        }
        goto L208;
    }
    f_open(IDENS, OpenSpec().file(DENFILE).status(lit("OLD")).form(lit("UNFORMATTED")));
    LFIRST = 1;
    if (LSD) {
        INPFILE.assign(cat(sub(FSTR, 1, LENFIL), lit("-dens-spin.cube")));
        f_open(JMOL, OpenSpec().file(INPFILE).status(lit("UNKNOWN")).access(lit("SEQUENTIAL")).form(lit("FORMATTED")));
        K = 1;
        {
            UIn ior_(IDENS, -1, nullptr);
            { i64 hi343_ = NBA2;
            for (L = 1; L <= hi343_; ++L) {
                ior_ >> density(L);
            }
            }
        }
        DENSCUBE(density.ptr(), TITLE, NP, K, LFIRST, NSPIN, lv<i64>(1));
        f_close(JMOL, FStr());
        LFIRST = 0;
        {
            Out iow_(IOUTVB, FMT_152, nullptr);
            iow_ << INPFILE;
        }
    }
    if (LGRP) {
        {
            UIn ior_(IDENS, -1, nullptr);
            ior_ >> J;
        }
        { const i64 hi344_ = NSUB;
          for (K = 1; K <= hi344_; ++K) {
            HAVE = 0;
            for (I_ = 1; I_ <= NVB; ++I_) {
                if (K == KVB(I_)) HAVE = 1;
            }
            {
                UIn ior_(IDENS, -1, nullptr);
                { i64 hi345_ = NBA2;
                for (L = 1; L <= hi345_; ++L) {
                    ior_ >> density(L);
                }
                }
            }
            if (HAVE) {
                {
                    Out iow_(TAG, lit("(I3.3)"), nullptr);
                    iow_ << K;
                }
                INPFILE.assign(cat(cat(cat(sub(FSTR, 1, LENFIL), lit("-dens-")), TAG), lit(".cube")));
                f_open(JMOL, OpenSpec().file(INPFILE).status(lit("UNKNOWN")).access(lit("SEQUENTIAL")).form(lit("FORMATTED")));
                DENSCUBE(density.ptr(), TITLE, NP, K, LFIRST, MELE(K), lv<i64>(2));
                f_close(JMOL, FStr());
                LFIRST = 0;
                {
                    Out iow_(IOUTVB, FMT_150, nullptr);
                    iow_ << K;
                    iow_ << INPFILE;
                }
            }
        }
        }
    }
    if (LTOT) {
        INPFILE.assign(cat(sub(FSTR, 1, LENFIL), lit("-dens-tot.cube")));
        f_open(JMOL, OpenSpec().file(INPFILE).status(lit("UNKNOWN")).access(lit("SEQUENTIAL")).form(lit("FORMATTED")));
        K = 1;
        {
            UIn ior_(IDENS, -1, nullptr);
            { i64 hi346_ = NBA2;
            for (L = 1; L <= hi346_; ++L) {
                ior_ >> density(L);
            }
            }
        }
        DENSCUBE(density.ptr(), TITLE, NP, K, LFIRST, NELE, lv<i64>(3));
        f_close(JMOL, FStr());
        LFIRST = 0;
        {
            Out iow_(IOUTVB, FMT_153, nullptr);
            iow_ << INPFILE;
        }
    }
    TIME2 = XCLOCK();
    {
        Out iow_(IOUTVB, lit("(\" TIME FOR DENSITY CUBES =\",F8.3)"), nullptr);
        iow_ << TIME2 - TIME1;
    }
    f_close(IDENS, lit("DELETE"));
    L208:;
    if (ISTEP > 1) {
        FSTR.assign(FSTR1);
        LENFIL = LENFIL - 5;
    }
    return;
}

void CUBEDATA(i64& __restrict__ NVB, i64& __restrict__ NP, i64* __restrict__ KVB_p, FStr TITLE, i64& __restrict__ IOENGI, i64& __restrict__ IOUTVB, i64& __restrict__ IERR, i64& __restrict__ NOCB, i64& __restrict__ MAXCUB) {
    i64& IDENS = cb_DCUBE.IDENS;
    lgc& LDENS = cb_DCUBE.LDENS;
    lgc& LTOT = cb_DCUBE.LTOT;
    lgc& LGRP = cb_DCUBE.LGRP;
    lgc& LSD = cb_DCUBE.LSD;
    lgc& LGMS = cb_DCUBE.LGMS;
    lgc& LPRT = cb_DCUBE.LPRT;
    FStr DENFILE(cb_DCUBE2.DENFILE, 64);
    FArr<i64, 1> KVB(KVB_p, MAXCUB);
    i64 I_{};
    i64 J{};
    i64 LVB_s[100];
    FArr<i64, 1> LVB(LVB_s, 100);
    IERR = 0;
    if (LGRP || !LDENS) {
        {
            In ior_(IOENGI, nullptr, nullptr);
            ior_ >> NVB;
        }
        if (NVB >= MAXCUB) SIZEABT(NVB, MAXCUB, lit("CUBE FILES  "), lit("MAXCUB"), IOUTVB, lv<lgc>(1));
        {
            In ior_(IOENGI, nullptr, nullptr);
            { i64 hi347_ = NVB;
            for (J = 1; J <= hi347_; ++J) {
                ior_ >> KVB(J);
            }
            }
        }
        I_ = 0;
        for (J = 1; J <= NVB; ++J) {
            if (KVB(J) <= NOCB) {
                I_ = I_ + 1;
                LVB(I_) = KVB(J);
            } else {
                {
                    Out iow_(IOUTVB, lit("(/,\"ORBITAL\",I4,        \" REMOVED FROM LIST - NOT AVAILABLE\")"), nullptr);
                    iow_ << KVB(J);
                }
            }
        }
        NVB = I_;
        for (J = 1; J <= NVB; ++J) {
            KVB(J) = LVB(J);
        }
    }
    {
        In ior_(IOENGI, lit("(A64)"), nullptr);
        ior_ >> TITLE;
    }
    {
        In ior_(IOENGI, nullptr, nullptr);
        ior_ >> NP;
    }
    if (NP == 0) NP = 80;
    if (NP > 100) IERR = 1;
    return;
}

void SETCUBE(i64& __restrict__ IPRM, i64& __restrict__ IERR) {
    constexpr i64 MAXEXP = 4400;
    constexpr i64 MAXBFN = 1350;
    constexpr i64 MAXSHL = 500;
    constexpr i64 MAXCEN = 200;
    constexpr i64 MAXPRM = 15;
    i64& NUMD = cb_DORF.NUMD;
    i64& NUMF = cb_DORF.NUMF;
    FArr<double, 1> XE(cb_CUBEC.XE, MAXEXP);
    FArr<double, 1> C(cb_CUBEC.C, MAXEXP);
    FArr<i64, 1> IT(cb_CUBEC.IT, MAXEXP);
    FArr<i64, 1> JT(cb_CUBEC.JT, MAXEXP);
    FArr<i64, 1> KT(cb_CUBEC.KT, MAXEXP);
    FArr<i64, 1> MT(cb_CUBEC.MT, MAXBFN);
    FArr<i64, 1> MCT(cb_CUBEC.MCT, MAXBFN);
    FArr<double, 2> XEXP(cb_SEEING.XEXP, MAXSHL, MAXPRM);
    FArr<double, 2> COEFF(cb_SEEING.COEFF, MAXSHL, MAXPRM);
    FArr<i64, 1> NF(cb_SEEING.NF, MAXSHL);
    FArr<i64, 1> KATOM(cb_SEEING.KATOM, MAXCEN);
    i64& IMOL = cb_SEEING.IMOL;
    i64& JMOL = cb_SEEING.JMOL;
    lgc& LOGMOL = cb_SEEING.LOGMOL;
    CArr<1> SYM(cb_SEEING.SYM, 1, MAXSHL);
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
    double& HALF = cb_SPHCON.HALF;
    double& THR = cb_SPHCON.THR;
    double& FOUR = cb_SPHCON.FOUR;
    double& FIVE = cb_SPHCON.FIVE;
    double& X10 = cb_SPHCON.X10;
    double& X20 = cb_SPHCON.X20;
    double& SQ2 = cb_SPHCON.SQ2;
    double& SQ3 = cb_SPHCON.SQ3;
    double& SQ5 = cb_SPHCON.SQ5;
    double& SQ6 = cb_SPHCON.SQ6;
    double& SQ7 = cb_SPHCON.SQ7;
    double& SQ10 = cb_SPHCON.SQ10;
    double& SQ14 = cb_SPHCON.SQ14;
    double& SQ21 = cb_SPHCON.SQ21;
    double& SQ30 = cb_SPHCON.SQ30;
    double& SQ35 = cb_SPHCON.SQ35;
    double& SQ70 = cb_SPHCON.SQ70;
    double& SQ105 = cb_SPHCON.SQ105;
    FArr<double, 1> FACTSQ(cb_SPHCON.FACTSQ, 7);
    i64 I_{};
    i64 J{};
    i64 IIIC{};
    i64 KK{};
    i64 NN{};
    i64 K{};
    i64 KKK{};
    i64 JJJ{};
    i64 KKK1{};
    static double FACTR_s[7];
    FArr<double, 1> FACTR(FACTR_s, 7);
    double PI{};
    double PI32{};
    double AA{};
    double CC{};
    static const char FMT_144[] = "(' INCORRECT SYMBOL ',A1)";
    static bool data_done_ = false;
    if (!data_done_) {
        data_done_ = true;
        FACTR.at0(0) = 1.0e+00;
        FACTR.at0(1) = 1.0e+00;
        FACTR.at0(2) = 3.0e+00;
        FACTR.at0(3) = 1.5e+01;
        FACTR.at0(4) = 1.05e+02;
        FACTR.at0(5) = 9.45e+02;
        FACTR.at0(6) = 1.0395e+04;
    }
    for (I_ = 1; I_ <= 7; ++I_) {
        FACTSQ(I_) = 1.0e0 / std::sqrt(FACTR(I_));
    }
    PI = std::acos(-1.0e0);
    PI32 = PI * std::sqrt(PI);
    SQ7 = std::sqrt(7.0e0);
    IERR = 0;
    IPRM = 0;
    IIIC = 0;
    NN = 0;
    for (I_ = 1; I_ <= NATOM; ++I_) {
        for (KK = 1; KK <= KATOM(I_); ++KK) {
            NN = NN + 1;
            if ((fcmp(SYM(NN), lit("s")) == 0) || (fcmp(SYM(NN), lit("S")) == 0)) {
                K = 1;
                KKK = 1;
                goto L111;
            }
            if ((fcmp(SYM(NN), lit("p")) == 0) || (fcmp(SYM(NN), lit("P")) == 0)) {
                K = 3;
                KKK = 2;
                goto L111;
            }
            if ((fcmp(SYM(NN), lit("d")) == 0) || (fcmp(SYM(NN), lit("D")) == 0)) {
                K = 6;
                KKK = 3;
                goto L111;
            }
            if (NUMF != 0) {
                if ((fcmp(SYM(NN), lit("f")) == 0) || (fcmp(SYM(NN), lit("F")) == 0)) {
                    K = 10;
                    KKK = 4;
                    goto L111;
                }
                if ((fcmp(SYM(NN), lit("g")) == 0) || (fcmp(SYM(NN), lit("G")) == 0)) {
                    K = 15;
                    KKK = 5;
                    goto L111;
                }
                if ((fcmp(SYM(NN), lit("h")) == 0) || (fcmp(SYM(NN), lit("H")) == 0)) {
                    K = 21;
                    KKK = 6;
                    goto L111;
                }
                if ((fcmp(SYM(NN), lit("i")) == 0) || (fcmp(SYM(NN), lit("I")) == 0)) {
                    K = 28;
                    KKK = 7;
                    goto L111;
                }
            }
            {
                Out iow_(IOUTVB, FMT_144, nullptr);
                iow_ << SYM(NN);
            }
            IERR = 1;
            return;
            L111:;
            for (JJJ = 1; JJJ <= K; ++JJJ) {
                IIIC = IIIC + 1;
                for (J = 1; J <= NF(NN); ++J) {
                    IPRM = IPRM + 1;
                    JT(IPRM) = I_;
                    if (KKK == 1) IT(IPRM) = JJJ;
                    if (KKK == 2) IT(IPRM) = JJJ + 1;
                    if (KKK == 3) IT(IPRM) = JJJ + 4;
                    if (KKK == 4) IT(IPRM) = JJJ + 10;
                    if (KKK == 5) IT(IPRM) = JJJ + 20;
                    if (KKK == 6) IT(IPRM) = JJJ + 35;
                    if (KKK == 7) IT(IPRM) = JJJ + 56;
                    KKK1 = KKK;
                    XE(IPRM) = XEXP(NN, J);
                    AA = f_pow(XEXP(NN, J), (KKK1 + 0.5e+00)) * f_pow(2.0e+00, (KKK1 + KKK1 - 0.5e+00));
                    AA = AA / PI32;
                    CC = std::sqrt(AA) * COEFF(NN, J);
                    if (KKK == 3 && JJJ <= 3) CC = FACTSQ(3) * CC;
                    if (KKK == 4) {
                        if (JJJ < 4) CC = FACTSQ(4) * CC;
                        if (JJJ >= 4 && JJJ < 10) CC = FACTSQ(3) * CC;
                    }
                    if (KKK == 5) {
                    }
                    if (KKK == 6) {
                    }
                    if (KKK == 7) {
                    }
                    C(IPRM) = CC;
                    KT(IPRM) = IIIC;
                }
            }
        }
    }
    for (I_ = 1; I_ <= NBASIS; ++I_) {
        MT(I_) = 0;
    }
    for (J = 1; J <= IPRM; ++J) {
        MT(KT(J)) = MT(KT(J)) + 1;
    }
    for (I_ = 1; I_ <= NBASIS; ++I_) {
        for (J = 1; J <= IPRM; ++J) {
            if (KT(J) == I_) {
                MCT(I_) = J;
                goto L200;
            }
        }
        L200:;
    }
    if (IPRM >= MAXEXP) {
        SIZEABT(IPRM, lv<i64>(MAXEXP), lit("TOTAL PRIMS "), lit("MAXEXP"), IOUTVB, lv<lgc>(0));
        IERR = 1;
    }
    return;
}

void LINE(double* __restrict__ C1_p, double* __restrict__ C2_p, i64& __restrict__ NCRIT, i64& __restrict__ NP, i64& __restrict__ IPRM, lgc& __restrict__ LFIRST, double* __restrict__ XALL_p) {
    constexpr i64 MAXCEN = 200;
    constexpr i64 MAXEXP = 4400;
    constexpr i64 MAXBFN = 1350;
    constexpr i64 MAXSHL = 500;
    constexpr i64 MAXPRM = 15;
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    FArr<double, 1> XE(cb_CUBEC.XE, MAXEXP);
    FArr<double, 1> C(cb_CUBEC.C, MAXEXP);
    FArr<i64, 1> IT(cb_CUBEC.IT, MAXEXP);
    FArr<i64, 1> JT(cb_CUBEC.JT, MAXEXP);
    FArr<i64, 1> KT(cb_CUBEC.KT, MAXEXP);
    FArr<i64, 1> MT(cb_CUBEC.MT, MAXBFN);
    FArr<i64, 1> MCT(cb_CUBEC.MCT, MAXBFN);
    FArr<double, 2> XEXP(cb_SEEING.XEXP, MAXSHL, MAXPRM);
    FArr<double, 2> COEFF(cb_SEEING.COEFF, MAXSHL, MAXPRM);
    FArr<i64, 1> NF(cb_SEEING.NF, MAXSHL);
    FArr<i64, 1> KATOM(cb_SEEING.KATOM, MAXCEN);
    i64& IMOL = cb_SEEING.IMOL;
    i64& JMOL = cb_SEEING.JMOL;
    lgc& LOGMOL = cb_SEEING.LOGMOL;
    CArr<1> SYM(cb_SEEING.SYM, 1, MAXSHL);
    FArr<double, 2> C1(C1_p, 3, MAXCEN);
    FArr<double, 1> C2(C2_p, MAXEXP);
    FArr<double, 2> XALL(XALL_p, 3, 10);
    i64 J{};
    i64 I1{};
    i64 I2{};
    i64 I3{};
    i64 I4{};
    i64 L{};
    i64 K{};
    i64 N{};
    double X{};
    double Y{};
    double Z{};
    double SUM{};
    double XX_s[3];
    FArr<double, 1> XX(XX_s, 3);
    static const char FMT_105[] = "(I4,\",\",F15.10)";
    static const char FMT_106[] = "(\" Total number of points =\",I4,/)";
    for (J = 1; J <= 3; ++J) {
        XX(J) = (XALL(J, 3) - XALL(J, 2)) / (2 * NP);
        XALL(J, 1) = XALL(J, 2) - NP * XX(J);
        XALL(J, NCRIT + 2) = XALL(J, NCRIT + 1) + NP * XX(J);
    }
    L = 0;
    N = NCRIT + 1;
    I2 = 2 * NP + 1;
    I3 = 1;
    for (I4 = 1; I4 <= N; ++I4) {
        if (I4 == 3) I3 = 0;
        K = 2 * NP;
        if (I4 == 1 || I4 == N) K = NP;
        if (I4 == 2) K = I2;
        if (I4 > 2 && I4 < N) {
            XX(1) = (XALL(1, I4 + 1) - XALL(1, I4)) / (2 * NP);
            XX(2) = (XALL(2, I4 + 1) - XALL(2, I4)) / (2 * NP);
            XX(3) = (XALL(3, I4 + 1) - XALL(3, I4)) / (2 * NP);
        }
        for (I1 = 1; I1 <= K; ++I1) {
            L = L + 1;
            X = XALL(1, I4) + (I1 - I3) * XX(1);
            Y = XALL(2, I4) + (I1 - I3) * XX(2);
            Z = XALL(3, I4) + (I1 - I3) * XX(3);
            SUM = 0.0e0;
            ORBPT(SUM, C1.ptr(), C2.ptr(), XE.ptr(), X, Y, Z, JT.ptr(), IT.ptr(), lv<i64>(1), IPRM);
            {
                Out iow_(JMOL, FMT_105, nullptr);
                iow_ << L;
                iow_ << SUM;
            }
        }
    }
    if (LFIRST) {
        {
            Out iow_(IOUTVB, FMT_106, nullptr);
            iow_ << L;
        }
    }
    return;
}

void GMSORB(double* __restrict__ RWRK_p, i64& __restrict__ NCCC, i64& __restrict__ IVEC, FStr FSTR1, i64& __restrict__ ISTEP) {
    constexpr i64 MAXSHL = 500;
    constexpr i64 MAXCEN = 200;
    constexpr i64 MAXPRM = 15;
    constexpr i64 MAXBFN = 1350;
    FArr<double, 2> XEXP(cb_SEEING.XEXP, MAXSHL, MAXPRM);
    FArr<double, 2> COEFF(cb_SEEING.COEFF, MAXSHL, MAXPRM);
    FArr<i64, 1> NF(cb_SEEING.NF, MAXSHL);
    FArr<i64, 1> KATOM(cb_SEEING.KATOM, MAXCEN);
    i64& IMOL = cb_SEEING.IMOL;
    i64& JMOL = cb_SEEING.JMOL;
    lgc& LOGMOL = cb_SEEING.LOGMOL;
    CArr<1> SYM(cb_SEEING.SYM, 1, MAXSHL);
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
    CArr<1> ATMSYM(cb_ATOMSY.ATMSYM, 2, 92);
    FArr<double, 1> RWRK(RWRK_p, Dim(1, 0));
    char XY_s[2];
    FStr XY(XY_s, 2);
    XY.fill();
    char PLANE_s[8];
    FStr PLANE(PLANE_s, 8);
    PLANE.fill();
    char TITLE_s[64];
    FStr TITLE(TITLE_s, 64);
    TITLE.fill();
    char VECFILE_s[64];
    FStr VECFILE(VECFILE_s, 64);
    VECFILE.fill();
    i64 IAT1{};
    i64 IAT2{};
    i64 IAT3{};
    i64 KK{};
    i64 NN{};
    i64 NO{};
    i64 MAX_{};
    i64 MIN_{};
    i64 MODJ{};
    i64 I_{};
    i64 J{};
    i64 ID{};
    i64 IGMS{};
    i64 IA_s[20];
    FArr<i64, 1> IA(IA_s, 20);
    i64 IB_s[20];
    FArr<i64, 1> IB(IB_s, 20);
    i64 IC_s[20];
    FArr<i64, 1> IC(IC_s, 20);
    i64 NBONDS{};
    i64 NVBOS{};
    i64 IOENGI{};
    i64 IOK{};
    double PX_s[4];
    FArr<double, 1> PX(PX_s, 4);
    double XOFF{};
    char INPFILE_s[64];
    FStr INPFILE(INPFILE_s, 64);
    INPFILE.fill();
    i64 LEN{};
    static const char FMT_202[] = "('Final VB orbitals for MacMolPlt import',/,       'VB2000 VB orbital',/,' $VEC')";
    static const char FMT_203[] = "('VB Initial guess for MacMolPlt import',/,       'VB2000 initial orbitals',/,' $VEC')";
    static const char FMT_204[] = "('Molecular orbitals in VB2000 for MacMolPlt import',/,       'VB2000 MOs',/,' $VEC')";
    static const char FMT_205[] = "('VB2000 Localised orbitals for MacMolPlt import',/,       'VB2000 LMOs',/,' $VEC')";
    static const char FMT_206[] = "('In step',I3)";
    static const char FMT_303[] = "(\" WRITING VEC FILE FOR INITIAL GUESS: \", A64)";
    static const char FMT_304[] = "(\" WRITING VEC FILE FOR MOS: \", A64)";
    static const char FMT_305[] = "(\" WRITING VEC FILE FOR LMOS: \", A64)";
    static const char FMT_310[] = "(\" USED FOR MacMolPlt IMPORT.\",/)";
    static const char FMT_301[] = "(\" WRITING VEC & ORB FILE FOR PLTORB ANALYSIS\")";
    static const char FMT_302[] = "(\" WRITING VEC FILE FOR VBOS: \", A64)";
    static const char FMT_311[] = "(\" VEC FILE IS USEFUL FOR MacMolPlt IMPORT.\",/)";
    static const char FMT_1[] = "('NATOMS=',I4,'   NBONDS=',I4,'  NAOS=',I4,'   NMOS=',I4,'  NPLOTS=',I4,/,'PLANE=',A8,'  KOLOR=1 ANGSTROMS ')";
    static const char FMT_2[] = "(A2,3F20.10)";
    static const char FMT_3[] = "(A2)";
    static const char FMT_10[] = "(F8.4,/,4F8.4)";
    static const char FMT_4[] = "('BONDATOMS ',40I3)";
    static const char FMT_5[] = "('PLOTMOS ',20I3)";
    static const char FMT_6[] = "(A1,2I3)";
    static const char FMT_7[] = "(1P,5E14.6,:,' >')";
    static const char FMT_8[] = "(A40)";
    static const char FMT_9[] = "(I2,I3,1P,5E15.8)";
    static const char FMT_102[] = "(' $END')";
    static const char FMT_104[] = "(A2,I6)";
    IMOL = 96;
    JMOL = 97;
    LOGMOL = 1;
    GETIOUNIT(lit("IOENGI  "), IOENGI);
    f_rewind(IOENGI);
    if (IVEC == 3) {
        LOCTOR(IOENGI, lit("$VECINIT").p, lv<i64>(8), IOK, lv<i64>(0));
        if (IOK == 1) goto L200;
    }
    if (IVEC == 4) {
        LOCTOR(IOENGI, lit("$VECMOS").p, lv<i64>(7), IOK, lv<i64>(0));
        if (IOK == 1) goto L200;
    }
    if (IVEC == 5) {
        LOCTOR(IOENGI, lit("$VECLMOS").p, lv<i64>(8), IOK, lv<i64>(0));
        if (IOK == 1) goto L200;
    }
    if (IVEC <= 2) goto L200;
    return;
    L200:;
    if (ISTEP > 1) {
        LEN = LENFIL - 5;
    } else {
        LEN = LENFIL;
        FSTR1.assign(FSTR);
    }
    VECFILE.assign(cat(sub(FSTR1, 1, LEN), lit(".vec")));
    if (LOGMOL) {
        f_open(IMOL, OpenSpec().file(VECFILE).status(lit("UNKNOWN")).access(lit("SEQUENTIAL")).form(lit("FORMATTED")));
        LOGMOL = 0;
    }
    if (ISTEP > 1) {
        {
            Out iow_(IMOL, FMT_206, nullptr);
            iow_ << ISTEP;
        }
    }
    if (IVEC <= 2) {
        {
            Out iow_(IMOL, FMT_202, nullptr);
        }
    }
    if (IVEC == 3) {
        {
            Out iow_(IMOL, FMT_203, nullptr);
        }
    }
    if (IVEC == 4) {
        {
            Out iow_(IMOL, FMT_204, nullptr);
        }
    }
    if (IVEC == 5) {
        {
            Out iow_(IMOL, FMT_205, nullptr);
        }
    }
    IGMS = 0;
    if (IGMS == 1) goto L12;
    for (J = 1; J <= NCCC; ++J) {
        ID = 0;
        MAX_ = 0;
        L11:;
        MIN_ = MAX_ + 1;
        MAX_ = MAX_ + 5;
        ID = ID + 1;
        if (MAX_ > NBASIS) MAX_ = NBASIS;
        MODJ = f_mod(J, 100);
        {
            Out iow_(IMOL, FMT_9, nullptr);
            iow_ << MODJ;
            iow_ << ID;
            { i64 hi348_ = MAX_;
            for (I_ = MIN_; I_ <= hi348_; ++I_) {
                iow_ << RWRK(I_ + (J - 1) * NBASIS);
            }
            }
        }
        if (MAX_ < NBASIS) goto L11;
    }
    {
        Out iow_(IMOL, FMT_102, nullptr);
    }
    L12:;
    if (IVEC == 3) {
        {
            Out iow_(IOUTVB, FMT_303, nullptr);
            iow_ << VECFILE;
        }
    }
    if (IVEC == 4) {
        {
            Out iow_(IOUTVB, FMT_304, nullptr);
            iow_ << VECFILE;
        }
    }
    if (IVEC == 5) {
        {
            Out iow_(IOUTVB, FMT_305, nullptr);
            iow_ << VECFILE;
        }
    }
    if (IVEC > 2) {
        {
            Out iow_(IOUTVB, FMT_310, nullptr);
        }
    }
    if (IVEC > 2) return;
    GETIOUNIT(lit("IOENGI  "), IOENGI);
    f_rewind(IOENGI);
    LOCTOR(IOENGI, lit("$PLTORB").p, lv<i64>(7), IOK, lv<i64>(0));
    if (IOK == 1) {
        PLANE.assign(lit("        "));
        {
            In ior_(IOENGI, nullptr, nullptr);
            ior_ >> NBONDS;
            { i64 hi349_ = NBONDS;
            for (J = 1; J <= hi349_; ++J) {
                ior_ >> IA(J);
                ior_ >> IB(J);
            }
            }
        }
        {
            In ior_(IOENGI, nullptr, nullptr);
            ior_ >> NVBOS;
            { i64 hi350_ = NVBOS;
            for (J = 1; J <= hi350_; ++J) {
                ior_ >> IC(J);
            }
            }
        }
        {
            In ior_(IOENGI, nullptr, nullptr);
            ior_ >> PLANE;
        }
        if ((fcmp(PLANE, lit("SYMBOLIC")) == 0)) {
            {
                In ior_(IOENGI, nullptr, nullptr);
                ior_ >> XY;
            }
        }
        if ((fcmp(PLANE, lit("3ATOMS  ")) == 0)) {
            {
                In ior_(IOENGI, nullptr, nullptr);
                ior_ >> IAT1;
                ior_ >> IAT2;
                ior_ >> IAT3;
            }
        }
        {
            In ior_(IOENGI, nullptr, nullptr);
            ior_ >> XOFF;
        }
        {
            In ior_(IOENGI, nullptr, nullptr);
            { i64 hi351_ = 4;
            for (J = 1; J <= hi351_; ++J) {
                ior_ >> PX(J);
            }
            }
        }
        INPFILE.assign(cat(sub(FSTR, 1, LENFIL), lit(".orb")));
        f_open(JMOL, OpenSpec().file(INPFILE).status(lit("UNKNOWN")).access(lit("SEQUENTIAL")).form(lit("FORMATTED")));
        {
            Out iow_(JMOL, FMT_1, nullptr);
            iow_ << NATOM;
            iow_ << NBONDS;
            iow_ << NBASIS;
            iow_ << NCCC;
            iow_ << NVBOS;
            iow_ << PLANE;
        }
        {
            Out iow_(JMOL, lit("(\"FORMAT (5X,5E15.8)\")"), nullptr);
        }
        NO = 1;
        for (I_ = 1; I_ <= NATOM; ++I_) {
            {
                Out iow_(JMOL, FMT_2, nullptr);
                iow_ << ATMSYM(NATNUM(I_));
                { i64 hi352_ = 3;
                for (J = 1; J <= hi352_; ++J) {
                    iow_ << XYZ(J, I_);
                }
                }
            }
        }
        if ((fcmp(PLANE, lit("SYMBOLIC")) == 0)) {
            {
                Out iow_(JMOL, FMT_3, nullptr);
                iow_ << XY;
            }
        }
        if ((fcmp(PLANE, lit("3ATOMS  ")) == 0)) {
            {
                Out iow_(JMOL, lit("(3I3)"), nullptr);
                iow_ << IAT1;
                iow_ << IAT2;
                iow_ << IAT3;
            }
        }
        {
            Out iow_(JMOL, FMT_10, nullptr);
            iow_ << XOFF;
            { i64 hi353_ = 4;
            for (J = 1; J <= hi353_; ++J) {
                iow_ << PX(J);
            }
            }
        }
        {
            Out iow_(JMOL, FMT_4, nullptr);
            { i64 hi354_ = NBONDS;
            for (J = 1; J <= hi354_; ++J) {
                iow_ << IA(J);
                iow_ << IB(J);
            }
            }
        }
        {
            Out iow_(JMOL, FMT_5, nullptr);
            { i64 hi355_ = NVBOS;
            for (J = 1; J <= hi355_; ++J) {
                iow_ << IC(J);
            }
            }
        }
        NN = 0;
        for (I_ = 1; I_ <= NATOM; ++I_) {
            {
                Out iow_(JMOL, FMT_104, nullptr);
                iow_ << ATMSYM(NATNUM(I_));
                iow_ << KATOM(I_);
            }
            for (KK = 1; KK <= KATOM(I_); ++KK) {
                NN = NN + 1;
                {
                    Out iow_(JMOL, FMT_6, nullptr);
                    iow_ << SYM(NN);
                    iow_ << NF(NN);
                    iow_ << NO;
                }
                {
                    Out iow_(JMOL, FMT_7, nullptr);
                    { i64 hi356_ = NF(NN);
                    for (J = 1; J <= hi356_; ++J) {
                        iow_ << XEXP(NN, J);
                    }
                    }
                }
                {
                    Out iow_(JMOL, FMT_7, nullptr);
                    { i64 hi357_ = NF(NN);
                    for (J = 1; J <= hi357_; ++J) {
                        iow_ << COEFF(NN, J);
                    }
                    }
                }
            }
        }
        for (J = 1; J <= NVBOS; ++J) {
            {
                In ior_(IOENGI, lit("(A64)"), nullptr);
                ior_ >> TITLE;
            }
            {
                Out iow_(JMOL, FMT_8, nullptr);
                iow_ << TITLE;
            }
        }
    }
    if (IVEC == 1) {
        {
            Out iow_(IOUTVB, FMT_301, nullptr);
        }
    }
    if (IVEC == 2) {
        {
            Out iow_(IOUTVB, FMT_302, nullptr);
            iow_ << VECFILE;
        }
    }
    if (IVEC == 1 || IVEC == 2) {
        {
            Out iow_(IOUTVB, FMT_311, nullptr);
        }
    }
    f_close(JMOL, FStr());
    return;
}

void GMSPLT(char* ATMSYM_p) {
    constexpr i64 MAXSHL = 500;
    constexpr i64 MAXCEN = 200;
    constexpr i64 MAXPRM = 15;
    constexpr i64 MAXBFN = 1350;
    FArr<double, 2> XEXP(cb_SEEING.XEXP, MAXSHL, MAXPRM);
    FArr<double, 2> COEFF(cb_SEEING.COEFF, MAXSHL, MAXPRM);
    FArr<i64, 1> NF(cb_SEEING.NF, MAXSHL);
    FArr<i64, 1> KATOM(cb_SEEING.KATOM, MAXCEN);
    i64& IMOL = cb_SEEING.IMOL;
    i64& JMOL = cb_SEEING.JMOL;
    lgc& LOGMOL = cb_SEEING.LOGMOL;
    CArr<1> SYM(cb_SEEING.SYM, 1, MAXSHL);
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
    CArr<1> ATMSYM(ATMSYM_p, 2, 92);
    i64 IKINDS_s[92];
    FArr<i64, 1> IKINDS(IKINDS_s, 92);
    static i64 KOLORS_s[92];
    FArr<i64, 1> KOLORS(KOLORS_s, 92);
    i64 I_{};
    i64 J{};
    i64 NKINDS{};
    double CARBON{};
    double SIZE{};
    char INPFILE_s[64];
    FStr INPFILE(INPFILE_s, 64);
    INPFILE.fill();
    static const char FMT_101[] = "(A40)";
    static const char FMT_1[] = "(A2,4X,3F12.7)";
    static const char FMT_2[] = "('NATOMS=',I4,'   NKINDS=',I4)";
    static const char FMT_3[] = "(A2,I5,F5.2)";
    static bool data_done_ = false;
    if (!data_done_) {
        data_done_ = true;
        KOLORS.at0(0) = 5;
        KOLORS.at0(1) = 14;
        KOLORS.at0(2) = 11;
        KOLORS.at0(3) = 11;
        KOLORS.at0(4) = 10;
        KOLORS.at0(5) = 1;
        KOLORS.at0(6) = 4;
        KOLORS.at0(7) = 2;
        KOLORS.at0(8) = 15;
        KOLORS.at0(9) = 14;
        KOLORS.at0(10) = 11;
        KOLORS.at0(11) = 11;
        KOLORS.at0(12) = 10;
        KOLORS.at0(13) = 6;
        KOLORS.at0(14) = 9;
        KOLORS.at0(15) = 7;
        KOLORS.at0(16) = 3;
        KOLORS.at0(17) = 14;
        KOLORS.at0(18) = 11;
        KOLORS.at0(19) = 11;
        KOLORS.at0(20) = 8;
        KOLORS.at0(21) = 8;
        KOLORS.at0(22) = 8;
        KOLORS.at0(23) = 8;
        KOLORS.at0(24) = 8;
        KOLORS.at0(25) = 8;
        KOLORS.at0(26) = 8;
        KOLORS.at0(27) = 8;
        KOLORS.at0(28) = 8;
        KOLORS.at0(29) = 8;
        KOLORS.at0(30) = 10;
        KOLORS.at0(31) = 10;
        KOLORS.at0(32) = 10;
        KOLORS.at0(33) = 10;
        KOLORS.at0(34) = 9;
        KOLORS.at0(35) = 14;
        KOLORS.at0(36) = 11;
        KOLORS.at0(37) = 11;
        KOLORS.at0(38) = 8;
        KOLORS.at0(39) = 8;
        KOLORS.at0(40) = 8;
        KOLORS.at0(41) = 8;
        KOLORS.at0(42) = 8;
        KOLORS.at0(43) = 8;
        KOLORS.at0(44) = 8;
        KOLORS.at0(45) = 8;
        KOLORS.at0(46) = 8;
        KOLORS.at0(47) = 8;
        KOLORS.at0(48) = 10;
        KOLORS.at0(49) = 10;
        KOLORS.at0(50) = 10;
        KOLORS.at0(51) = 10;
        KOLORS.at0(52) = 12;
        KOLORS.at0(53) = 14;
        KOLORS.at0(54) = 11;
        KOLORS.at0(55) = 11;
        KOLORS.at0(56) = 13;
        KOLORS.at0(57) = 13;
        KOLORS.at0(58) = 13;
        KOLORS.at0(59) = 13;
        KOLORS.at0(60) = 13;
        KOLORS.at0(61) = 13;
        KOLORS.at0(62) = 13;
        KOLORS.at0(63) = 13;
        KOLORS.at0(64) = 13;
        KOLORS.at0(65) = 13;
        KOLORS.at0(66) = 13;
        KOLORS.at0(67) = 13;
        KOLORS.at0(68) = 13;
        KOLORS.at0(69) = 13;
        KOLORS.at0(70) = 8;
        KOLORS.at0(71) = 8;
        KOLORS.at0(72) = 8;
        KOLORS.at0(73) = 8;
        KOLORS.at0(74) = 8;
        KOLORS.at0(75) = 8;
        KOLORS.at0(76) = 8;
        KOLORS.at0(77) = 8;
        KOLORS.at0(78) = 8;
        KOLORS.at0(79) = 8;
        KOLORS.at0(80) = 10;
        KOLORS.at0(81) = 10;
        KOLORS.at0(82) = 10;
        KOLORS.at0(83) = 10;
        KOLORS.at0(84) = 10;
        KOLORS.at0(85) = 14;
        KOLORS.at0(86) = 11;
        KOLORS.at0(87) = 11;
        KOLORS.at0(88) = 13;
        KOLORS.at0(89) = 13;
        KOLORS.at0(90) = 13;
        KOLORS.at0(91) = 13;
    }
    for (I_ = 1; I_ <= 92; ++I_) {
        IKINDS(I_) = 0;
    }
    INPFILE.assign(cat(sub(FSTR, 1, LENFIL), lit(".mol")));
    f_open(JMOL, OpenSpec().file(INPFILE).status(lit("UNKNOWN")).access(lit("SEQUENTIAL")).form(lit("FORMATTED")));
    for (I_ = 1; I_ <= NATOM; ++I_) {
        IKINDS(NATNUM(I_)) = 1;
    }
    NKINDS = 0;
    for (I_ = 1; I_ <= 92; ++I_) {
        if (IKINDS(I_) == 1) NKINDS = NKINDS + 1;
    }
    {
        Out iow_(JMOL, FMT_2, nullptr);
        iow_ << NATOM;
        iow_ << NKINDS;
    }
    {
        Out iow_(JMOL, FMT_101, nullptr);
        iow_ << FSTR;
    }
    CARBON = 0.3e+00;
    for (I_ = 1; I_ <= 92; ++I_) {
        if (IKINDS(I_) == 1) {
            SIZE = 0.75e+00 * CARBON;
            if (I_ > 2) SIZE = CARBON;
            if (I_ > 10) SIZE = 1.6e+00 * CARBON;
            if (I_ > 18) SIZE = 1.7e+00 * CARBON;
            if (I_ > 36) SIZE = 1.9e+00 * CARBON;
            if (I_ > 54) SIZE = 2.0e+00 * CARBON;
            if (I_ > 86) SIZE = 2.1e+00 * CARBON;
            {
                Out iow_(JMOL, FMT_3, nullptr);
                iow_ << ATMSYM(I_);
                iow_ << KOLORS(I_);
                iow_ << SIZE;
            }
        }
    }
    for (I_ = 1; I_ <= NATOM; ++I_) {
        {
            Out iow_(JMOL, FMT_1, nullptr);
            iow_ << ATMSYM(NATNUM(I_));
            { i64 hi358_ = 3;
            for (J = 1; J <= hi358_; ++J) {
                iow_ << XYZ(J, I_);
            }
            }
        }
    }
    f_close(JMOL, FStr());
    return;
}

void XYZFILE(double* __restrict__ XYZ_p, i64& __restrict__ NATOM, i64* __restrict__ NATNUM_p, FStr TITLE, i64& __restrict__ JMOL) {
    constexpr i64 MAXCEN = 200;
    CArr<1> ATMSYM(cb_ATOMSY.ATMSYM, 2, 92);
    FArr<double, 2> XYZ(XYZ_p, 3, MAXCEN);
    FArr<i64, 1> NATNUM(NATNUM_p, MAXCEN);
    i64 I_{};
    i64 J{};
    static const char FMT_1[] = "(A2,3F12.7)";
    {
        Out iow_(JMOL, lit("(I4)"), nullptr);
        iow_ << NATOM;
    }
    {
        Out iow_(JMOL, lit("(A64)"), nullptr);
        iow_ << TITLE;
    }
    for (I_ = 1; I_ <= NATOM; ++I_) {
        {
            Out iow_(JMOL, FMT_1, nullptr);
            iow_ << ATMSYM(NATNUM(I_));
            { i64 hi359_ = 3;
            for (J = 1; J <= hi359_; ++J) {
                iow_ << XYZ(J, I_);
            }
            }
        }
    }
    return;
}

void MOLEKEL(double* __restrict__ RWRK_p, i64& __restrict__ IERR, lgc& __restrict__ LMOLK, i64& __restrict__ NCCC) {
    constexpr i64 MAXSHL = 500;
    constexpr i64 MAXPRM = 15;
    constexpr i64 MAXBFN = 1350;
    constexpr i64 MAXCEN = 200;
    constexpr i64 NEXTRA = 20;
    constexpr i64 MAXEXT = MAXBFN + NEXTRA;
    constexpr i64 MAXGRP = 49;
    FArr<double, 2> XEXP(cb_SEEING.XEXP, MAXSHL, MAXPRM);
    FArr<double, 2> COEFF(cb_SEEING.COEFF, MAXSHL, MAXPRM);
    FArr<i64, 1> NF(cb_SEEING.NF, MAXSHL);
    FArr<i64, 1> KATOM(cb_SEEING.KATOM, MAXCEN);
    i64& IMOL = cb_SEEING.IMOL;
    i64& JMOL = cb_SEEING.JMOL;
    lgc& LOGMOL = cb_SEEING.LOGMOL;
    CArr<1> SYM(cb_SEEING.SYM, 1, MAXSHL);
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
    CArr<1> ATMSYM(cb_ATOMSY.ATMSYM, 2, 92);
    FArr<double, 1> RWRK(RWRK_p, Dim(1, 0));
    double X{};
    double EIG_s[1000];
    FArr<double, 1> EIG(EIG_s, 1000);
    i64 ITOTCH{};
    i64 I_{};
    i64 J{};
    i64 MULTI{};
    i64 ICHARGE{};
    i64 NN{};
    i64 KK{};
    i64 K{};
    i64 IFIRST{};
    i64 ILAST{};
    i64 II{};
    lgc LMOLG{};
    char INPFILE_s[64];
    FStr INPFILE(INPFILE_s, 64);
    INPFILE.fill();
    i64 JT_s[1350];
    FArr<i64, 1> JT(JT_s, MAXBFN);
    static char FLAB_s[4];
    FStr FLAB(FLAB_s, 4);
    char BTEMP_s[12];
    FStr BTEMP(BTEMP_s, 12);
    BTEMP.fill();
    static const char FMT_3[] = "(A1,I6,F4.1)";
    static const char FMT_4[] = "(I3,3F12.7)";
    static const char FMT_5[] = "(I2,4X,A1,F7.1)";
    static const char FMT_6[] = "(4X,3F20.10)";
    static const char FMT_7[] = "(5(I2,2X))";
    static const char FMT_8[] = "(5F10.5)";
    static const char FMT_9[] = "(5F5.1)";
    static const char FMT_10[] = "(' INCORRECT SYMBOL ',A1,/ ' ABORTING WRITING MOLDEN molden FILE.'/)";
    static const char FMT_12[] = "(' INCORRECT SYMBOL ',A1,/ ' ABORTING WRITING MOLEKEL mkl FILE.'/)";
    static const char FMT_91[] = "(A2,2I5,1X,3F20.10)";
    static const char FMT_94[] = "(\" Sym=  \",I3,\"A\")";
    static const char FMT_95[] = "(\" Ene= \",F12.4)";
    static const char FMT_96[] = "(\" Spin= Alpha\")";
    static const char FMT_97[] = "(\" Occup= \",F10.6)";
    static const char FMT_98[] = "(I4,F16.11)";
    static const char FMT_105[] = "(A10)";
    static const char FMT_107[] = "(A6)";
    static const char FMT_108[] = "('$$')";
    static const char FMT_109[] = "(A10)";
    static const char FMT_110[] = "(A8)";
    static const char FMT_111[] = "(F8.5)";
    static const char FMT_120[] = "(\" BASIS SET INCLUDES H, SO MOLDEN FILE MAY FAIL\",/)";
    static bool data_done_ = false;
    if (!data_done_) {
        data_done_ = true;
        FLAB.assign(lit(" xxx"));
    }
    IERR = 0;
    LMOLG = 0;
    if (LMOLK) {
        INPFILE.assign(cat(sub(FSTR, 1, LENFIL), lit(".mkl")));
    } else {
        if (IMOLDEN == 1) {
            INPFILE.assign(cat(sub(FSTR, 1, LENFIL), lit(".molf")));
            {
                Out iow_(IOUTVB, lit("(\" MOLDEN OUTPUT FILE NAMED job.molf TO\",/     \" AVOID CONFUSION WITH READMOLDEN PRESENT.\",/)"), nullptr);
            }
        } else {
            INPFILE.assign(cat(sub(FSTR, 1, LENFIL), lit(".molden")));
        }
    }
    f_open(JMOL, OpenSpec().file(INPFILE).status(lit("UNKNOWN")).access(lit("SEQUENTIAL")).form(lit("FORMATTED")));
    if (LMOLK) {
        {
            Out iow_(JMOL, lit("(\"$MKL\")"), nullptr);
        }
        {
            Out iow_(JMOL, lit("(\"$COORD\")"), nullptr);
        }
        ITOTCH = 0;
        for (I_ = 1; I_ <= NATOM; ++I_) {
            {
                Out iow_(JMOL, FMT_4, nullptr);
                iow_ << NATNUM(I_);
                { i64 hi360_ = 3;
                for (J = 1; J <= hi360_; ++J) {
                    iow_ << XYZ(J, I_);
                }
                }
            }
            ITOTCH = ITOTCH + NATNUM(I_);
        }
        {
            Out iow_(JMOL, lit("(\"$END\")"), nullptr);
        }
        MULTI = NSPIN + 1;
        ICHARGE = ITOTCH - NELE;
        {
            Out iow_(JMOL, FMT_105, nullptr);
            iow_ << lit("$CHAR_MULT");
        }
        {
            Out iow_(JMOL, lit("(2I2)"), nullptr);
            iow_ << ICHARGE;
            iow_ << MULTI;
        }
        {
            Out iow_(JMOL, lit("(\"$END\")"), nullptr);
        }
        {
            Out iow_(JMOL, FMT_107, nullptr);
            iow_ << lit("$BASIS");
        }
    } else {
        {
            Out iow_(JMOL, lit("(\"[Molden Format]\")"), nullptr);
        }
        {
            Out iow_(JMOL, lit("(\"[Atoms] Angs\")"), nullptr);
        }
        for (I_ = 1; I_ <= NATOM; ++I_) {
            {
                Out iow_(JMOL, FMT_91, nullptr);
                iow_ << ATMSYM(NATNUM(I_));
                iow_ << I_;
                iow_ << NATNUM(I_);
                { i64 hi361_ = 3;
                for (J = 1; J <= hi361_; ++J) {
                    iow_ << XYZ(J, I_);
                }
                }
            }
        }
        {
            Out iow_(JMOL, lit("(\"[GTO]\")"), nullptr);
        }
    }
    NN = 0;
    II = 0;
    X = 1.0e0;
    for (I_ = 1; I_ <= NATOM; ++I_) {
        if (!LMOLK) {
            {
                Out iow_(JMOL, lit("(I4,I2)"), nullptr);
                iow_ << I_;
                iow_ << II;
            }
        }
        for (KK = 1; KK <= KATOM(I_); ++KK) {
            NN = NN + 1;
            if ((fcmp(SYM(NN), lit("s")) == 0) || (fcmp(SYM(NN), lit("S")) == 0)) {
                K = 1;
                goto L11;
            }
            if ((fcmp(SYM(NN), lit("p")) == 0) || (fcmp(SYM(NN), lit("P")) == 0)) {
                K = 3;
                goto L11;
            }
            if ((fcmp(SYM(NN), lit("d")) == 0) || (fcmp(SYM(NN), lit("D")) == 0)) {
                K = 6;
                goto L11;
            }
            if ((fcmp(SYM(NN), lit("f")) == 0) || (fcmp(SYM(NN), lit("F")) == 0)) {
                K = 10;
                goto L11;
            }
            if ((fcmp(SYM(NN), lit("g")) == 0) || (fcmp(SYM(NN), lit("G")) == 0)) {
                K = 15;
                goto L11;
            }
            if ((fcmp(SYM(NN), lit("h")) == 0) || (fcmp(SYM(NN), lit("H")) == 0)) {
                LMOLG = 1;
                K = 21;
                goto L11;
            }
            if ((fcmp(SYM(NN), lit("i")) == 0) || (fcmp(SYM(NN), lit("I")) == 0)) {
                K = 28;
                goto L11;
            }
            if (LMOLK) {
                {
                    Out iow_(IOUTVB, FMT_12, nullptr);
                    iow_ << SYM(NN);
                }
            } else {
                {
                    Out iow_(IOUTVB, FMT_10, nullptr);
                    iow_ << SYM(NN);
                }
            }
            IERR = 1;
            goto L1;
            L11:;
            if (LMOLK) {
                {
                    Out iow_(JMOL, FMT_5, nullptr);
                    iow_ << K;
                    iow_ << SYM(NN);
                    iow_ << X;
                }
            } else {
                {
                    Out iow_(JMOL, FMT_3, nullptr);
                    iow_ << SYM(NN);
                    iow_ << NF(NN);
                    iow_ << X;
                }
            }
            for (J = 1; J <= NF(NN); ++J) {
                {
                    Out iow_(JMOL, FMT_6, nullptr);
                    iow_ << XEXP(NN, J);
                    iow_ << COEFF(NN, J);
                }
            }
        }
        if (LMOLK) {
            if (I_ != NATOM) {
                {
                    Out iow_(JMOL, FMT_108, nullptr);
                }
            }
        } else {
            {
                Out iow_(JMOL, nullptr, nullptr);
            }
        }
    }
    for (I_ = 1; I_ <= NCCC; ++I_) {
        EIG(I_) = 2.0e0;
        if (LTEST != 1 && IBASIS(I_) > 1) EIG(I_) = 1.0e0;
    }
    if (LMOLK) {
        {
            Out iow_(JMOL, lit("(\"$END\")"), nullptr);
        }
        {
            Out iow_(JMOL, lit("(A12)"), nullptr);
            iow_ << lit("$COEFF_ALPHA");
        }
        IFIRST = 1;
        L14:;
        ILAST = IFIRST + 4;
        if (ILAST > NCCC) ILAST = NCCC;
        {
            Out iow_(JMOL, FMT_7, nullptr);
            { i64 hi362_ = ILAST;
            for (J = IFIRST; J <= hi362_; ++J) {
                iow_ << IBASIS(J);
            }
            }
        }
        {
            Out iow_(JMOL, FMT_9, nullptr);
            { i64 hi363_ = ILAST;
            for (J = IFIRST; J <= hi363_; ++J) {
                iow_ << EIG(J);
            }
            }
        }
        for (I_ = 1; I_ <= NBASIS; ++I_) {
            {
                Out iow_(JMOL, FMT_8, nullptr);
                { i64 hi364_ = ILAST;
                for (J = IFIRST; J <= hi364_; ++J) {
                    iow_ << RWRK(I_ + (J - 1) * NBASIS);
                }
                }
            }
        }
        IFIRST = IFIRST + 5;
        if (ILAST < NCCC) goto L14;
        {
            Out iow_(JMOL, lit("(\"$END\")"), nullptr);
        }
        {
            Out iow_(JMOL, FMT_109, nullptr);
            iow_ << lit("$OCC_ALPHA");
        }
        {
            Out iow_(JMOL, FMT_9, nullptr);
            { i64 hi365_ = NCCC;
            for (J = 1; J <= hi365_; ++J) {
                iow_ << EIG(J);
            }
            }
        }
        {
            Out iow_(JMOL, lit("(\"$END\")"), nullptr);
        }
        {
            Out iow_(JMOL, FMT_110, nullptr);
            iow_ << lit("$CHARGES");
        }
        for (I_ = 1; I_ <= NATOM; ++I_) {
            {
                Out iow_(JMOL, FMT_111, nullptr);
                iow_ << 0.0f;
            }
        }
        {
            Out iow_(JMOL, lit("(\"$END\")"), nullptr);
        }
    } else {
        I_ = 1;
        L200:;
        BTEMP.assign(BFLABE(I_));
        if ((fcmp(sub(BTEMP, 9, 12), FLAB) != 0)) {
            JT(I_) = I_;
            I_ = I_ + 1;
        } else {
            JT(I_) = I_;
            JT(I_ + 1) = I_ + 1;
            JT(I_ + 2) = I_ + 2;
            JT(I_ + 3) = I_ + 5;
            JT(I_ + 4) = I_ + 3;
            JT(I_ + 5) = I_ + 4;
            JT(I_ + 6) = I_ + 7;
            JT(I_ + 7) = I_ + 8;
            JT(I_ + 8) = I_ + 6;
            JT(I_ + 9) = I_ + 9;
            I_ = I_ + 10;
        }
        if (I_ <= NBASIS) goto L200;
        {
            Out iow_(JMOL, lit("(\"[MO]\")"), nullptr);
        }
        for (J = 1; J <= NCCC; ++J) {
            {
                Out iow_(JMOL, FMT_94, nullptr);
                iow_ << J;
            }
            {
                Out iow_(JMOL, FMT_95, nullptr);
                iow_ << 1.0e0;
            }
            {
                Out iow_(JMOL, FMT_96, nullptr);
            }
            {
                Out iow_(JMOL, FMT_97, nullptr);
                iow_ << EIG(J);
            }
            for (I_ = 1; I_ <= NBASIS; ++I_) {
                {
                    Out iow_(JMOL, FMT_98, nullptr);
                    iow_ << I_;
                    iow_ << RWRK(JT(I_) + (J - 1) * NBASIS);
                }
            }
        }
    }
    if (!LMOLK && LMOLG) {
        {
            Out iow_(IOUTVB, FMT_120, nullptr);
        }
    }
    L1:;
    f_close(JMOL, FStr());
    return;
}

void CUBE(double* __restrict__ C2_p, FStr TITLE, i64& __restrict__ NP, i64& __restrict__ KVB, i64& __restrict__ IPRM, lgc& __restrict__ LFIRST) {
    constexpr i64 MAXCEN = 200;
    constexpr i64 MAXEXP = 4400;
    constexpr i64 MAXBFN = 1350;
    constexpr i64 MAXSHL = 500;
    constexpr i64 MAXPRM = 15;
    FArr<double, 1> XE(cb_CUBEC.XE, MAXEXP);
    FArr<double, 1> C(cb_CUBEC.C, MAXEXP);
    FArr<i64, 1> IT(cb_CUBEC.IT, MAXEXP);
    FArr<i64, 1> JT(cb_CUBEC.JT, MAXEXP);
    FArr<i64, 1> KT(cb_CUBEC.KT, MAXEXP);
    FArr<i64, 1> MT(cb_CUBEC.MT, MAXBFN);
    FArr<i64, 1> MCT(cb_CUBEC.MCT, MAXBFN);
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
    FArr<double, 1> ATMCHG(cb_ATMCH.ATMCHG, MAXCEN);
    FArr<double, 1> C2(C2_p, MAXEXP);
    i64 I_{};
    i64 J{};
    i64 N{};
    i64 K{};
    i64 I1{};
    i64 I2{};
    i64 I3{};
    i64 L{};
    i64 NVB{};
    static double TOANG{};
    static double ZERO{};
    double X{};
    double Y{};
    double Z{};
    double SUM{};
    double XNORM{};
    double C1_s[600];
    FArr<double, 2> C1(C1_s, 3, MAXCEN);
    double XMIN_s[3];
    FArr<double, 1> XMIN(XMIN_s, 3);
    double XMAX_s[3];
    FArr<double, 1> XMAX(XMAX_s, 3);
    double XX_s[3];
    FArr<double, 1> XX(XX_s, 3);
    double XORB_s[100];
    FArr<double, 1> XORB(XORB_s, 100);
    static const char FMT_100[] = "(/,\" CUBE FILE HEADERS\",/)";
    static const char FMT_101[] = "(I4,4F12.6)";
    static const char FMT_102[] = "(1X,A40)";
    static const char FMT_103[] = "(' SCF Molecular Orbitals')";
    static const char FMT_104[] = "(10I4)";
    static const char FMT_105[] = "(6E13.5)";
    static bool data_done_ = false;
    if (!data_done_) {
        data_done_ = true;
        TOANG = 0.52917724924e0;
        ZERO = 0.0e00;
    }
    if (LFIRST) {
        {
            Out iow_(IOUTVB, FMT_100, nullptr);
        }
    }
    {
        Out iow_(JMOL, FMT_102, nullptr);
        iow_ << TITLE;
    }
    if (LFIRST) {
        {
            Out iow_(IOUTVB, FMT_102, nullptr);
            iow_ << TITLE;
        }
    }
    {
        Out iow_(JMOL, FMT_103, nullptr);
    }
    if (LFIRST) {
        {
            Out iow_(IOUTVB, FMT_103, nullptr);
        }
    }
    for (I_ = 1; I_ <= NATOM; ++I_) {
        for (J = 1; J <= 3; ++J) {
            C1(J, I_) = XYZ(J, I_) / TOANG;
        }
    }
    for (J = 1; J <= 3; ++J) {
        XMIN(J) = 1.0e8;
        XMAX(J) = -1.0e8;
        for (I_ = 1; I_ <= NATOM; ++I_) {
            if (C1(J, I_) < XMIN(J)) XMIN(J) = C1(J, I_);
            if (C1(J, I_) > XMAX(J)) XMAX(J) = C1(J, I_);
        }
        XMAX(J) = XMAX(J) + 6.0e0;
        XMIN(J) = XMIN(J) - 6.0e0;
        XX(J) = (XMAX(J) - XMIN(J)) / (NP - 1);
    }
    N = -NATOM;
    {
        Out iow_(JMOL, FMT_101, nullptr);
        iow_ << N;
        { i64 hi366_ = 3;
        for (K = 1; K <= hi366_; ++K) {
            iow_ << XMIN(K);
        }
        }
    }
    if (LFIRST) {
        {
            Out iow_(IOUTVB, FMT_101, nullptr);
            iow_ << N;
            { i64 hi367_ = 3;
            for (K = 1; K <= hi367_; ++K) {
                iow_ << XMIN(K);
            }
            }
        }
    }
    {
        Out iow_(JMOL, FMT_101, nullptr);
        iow_ << NP;
        iow_ << XX(1);
        iow_ << ZERO;
        iow_ << ZERO;
    }
    {
        Out iow_(JMOL, FMT_101, nullptr);
        iow_ << NP;
        iow_ << ZERO;
        iow_ << XX(2);
        iow_ << ZERO;
    }
    {
        Out iow_(JMOL, FMT_101, nullptr);
        iow_ << NP;
        iow_ << ZERO;
        iow_ << ZERO;
        iow_ << XX(3);
    }
    if (LFIRST) {
        {
            Out iow_(IOUTVB, FMT_101, nullptr);
            iow_ << NP;
            iow_ << XX(1);
            iow_ << ZERO;
            iow_ << ZERO;
        }
        {
            Out iow_(IOUTVB, FMT_101, nullptr);
            iow_ << NP;
            iow_ << ZERO;
            iow_ << XX(2);
            iow_ << ZERO;
        }
        {
            Out iow_(IOUTVB, FMT_101, nullptr);
            iow_ << NP;
            iow_ << ZERO;
            iow_ << ZERO;
            iow_ << XX(3);
        }
    }
    for (I_ = 1; I_ <= NATOM; ++I_) {
        {
            Out iow_(JMOL, FMT_101, nullptr);
            iow_ << NATNUM(I_);
            iow_ << ATMCHG(I_);
            { i64 hi368_ = 3;
            for (J = 1; J <= hi368_; ++J) {
                iow_ << C1(J, I_);
            }
            }
        }
        if (LFIRST) {
            {
                Out iow_(IOUTVB, FMT_101, nullptr);
                iow_ << NATNUM(I_);
                iow_ << ATMCHG(I_);
                { i64 hi369_ = 3;
                for (J = 1; J <= hi369_; ++J) {
                    iow_ << C1(J, I_);
                }
                }
            }
        }
    }
    NVB = 1;
    {
        Out iow_(JMOL, FMT_104, nullptr);
        iow_ << NVB;
        iow_ << KVB;
    }
    if (LFIRST) {
        {
            Out iow_(IOUTVB, FMT_104, nullptr);
            iow_ << NVB;
            iow_ << KVB;
        }
    }
    if (LFIRST) {
        {
            Out iow_(IOUTVB, nullptr, nullptr);
        }
    }
    XNORM = 0.0e0;
    { const i64 hi370_ = NP;
      for (I1 = 1; I1 <= hi370_; ++I1) {
        X = XMIN(1) + (I1 - 1) * XX(1);
        { const i64 hi371_ = NP;
          for (I2 = 1; I2 <= hi371_; ++I2) {
            Y = XMIN(2) + (I2 - 1) * XX(2);
            { const i64 hi372_ = NP;
              for (I3 = 1; I3 <= hi372_; ++I3) {
                Z = XMIN(3) + (I3 - 1) * XX(3);
                SUM = 0.0e0;
                ORBPT(SUM, C1.ptr(), C2.ptr(), XE.ptr(), X, Y, Z, JT.ptr(), IT.ptr(), lv<i64>(1), IPRM);
                XORB(I3) = SUM;
                XNORM = XNORM + SUM * SUM;
            }
            }
            {
                Out iow_(JMOL, FMT_105, nullptr);
                { i64 hi373_ = NP;
                for (L = 1; L <= hi373_; ++L) {
                    iow_ << XORB(L);
                }
                }
            }
        }
        }
    }
    }
    XNORM = XNORM * (XX(1) * XX(2) * XX(3));
    {
        Out iow_(IOUTVB, lit("(/,\" NORMALIZATION OF ORBITAL\",I3,\" IS:\",F12.6)"), nullptr);
        iow_ << KVB;
        iow_ << XNORM;
    }
    if (f_abs(XNORM - 1.0e0) > 2.0e-2) {
        {
            Out iow_(IOUTVB, lit("(\" NORMALIZATION SUGGESTS YOU NEED MORE CUBE POINTS,\",/  \" BUT VALUE WITH INNER CORE ELECTRONS CAN BE TOO LOW.\")"), nullptr);
        }
    }
    return;
}

void GENGRID(double* __restrict__ C2_p, FStr TITLE, i64& __restrict__ NP, i64& __restrict__ IGRD, i64& __restrict__ KVB, i64& __restrict__ IPRM) {
    constexpr i64 MAXCEN = 200;
    constexpr i64 MAXEXP = 4400;
    constexpr i64 MAXBFN = 1350;
    FArr<double, 1> XE(cb_CUBEC.XE, MAXEXP);
    FArr<double, 1> C(cb_CUBEC.C, MAXEXP);
    FArr<i64, 1> IT(cb_CUBEC.IT, MAXEXP);
    FArr<i64, 1> JT(cb_CUBEC.JT, MAXEXP);
    FArr<i64, 1> KT(cb_CUBEC.KT, MAXEXP);
    FArr<i64, 1> MT(cb_CUBEC.MT, MAXBFN);
    FArr<i64, 1> MCT(cb_CUBEC.MCT, MAXBFN);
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
    FArr<double, 1> C2(C2_p, MAXEXP);
    i64 NPX{};
    i64 NPY{};
    i64 NPZ{};
    i64 IXMIN{};
    i64 IYMIN{};
    i64 IZMIN{};
    i64 I_{};
    i64 J{};
    i64 I1{};
    i64 I2{};
    i64 I3{};
    double XL{};
    double YL{};
    double ZL{};
    double HALFPI{};
    double GRIDSIZE{};
    double GRIDX{};
    double XMIN0{};
    double YMIN0{};
    double ZMIN0{};
    double XNORM{};
    static double TOANG{};
    double X{};
    double Y{};
    double Z{};
    double SUM{};
    double C1_s[600];
    FArr<double, 2> C1(C1_s, 3, MAXCEN);
    double XMIN_s[3];
    FArr<double, 1> XMIN(XMIN_s, 3);
    double XMAX_s[3];
    FArr<double, 1> XMAX(XMAX_s, 3);
    static bool data_done_ = false;
    if (!data_done_) {
        data_done_ = true;
        TOANG = 0.52917724924e0;
    }
    GRIDSIZE = 8.0e0 / NP;
    HALFPI = 90.0e0;
    {
        Out iow_(IGRD, lit("(A64)"), nullptr);
        iow_ << TITLE;
    }
    for (I_ = 1; I_ <= NATOM; ++I_) {
        for (J = 1; J <= 3; ++J) {
            C1(J, I_) = XYZ(J, I_) / TOANG;
        }
    }
    for (J = 1; J <= 3; ++J) {
        XMIN(J) = 1.0e8;
        XMAX(J) = -1.0e8;
        for (I_ = 1; I_ <= NATOM; ++I_) {
            if (C1(J, I_) < XMIN(J)) XMIN(J) = C1(J, I_);
            if (C1(J, I_) > XMAX(J)) XMAX(J) = C1(J, I_);
        }
        XMAX(J) = XMAX(J) + 6.0e0;
        XMIN(J) = XMIN(J) - 6.0e0;
    }
    XL = (XMAX(1) - XMIN(1)) * TOANG;
    YL = (XMAX(2) - XMIN(2)) * TOANG;
    ZL = (XMAX(3) - XMIN(3)) * TOANG;
    NPX = 1 + i64(XL / GRIDSIZE);
    NPY = 1 + i64(YL / GRIDSIZE);
    NPZ = 1 + i64(ZL / GRIDSIZE);
    IXMIN = i64((TOANG * XMIN(1)) / GRIDSIZE);
    IYMIN = i64((TOANG * XMIN(2)) / GRIDSIZE);
    IZMIN = i64((TOANG * XMIN(3)) / GRIDSIZE);
    GRIDX = GRIDSIZE / TOANG;
    XMIN0 = IXMIN * GRIDX;
    YMIN0 = IYMIN * GRIDX;
    ZMIN0 = IZMIN * GRIDX;
    {
        Out iow_(IGRD, lit("(\"(1F15.10)\")"), nullptr);
    }
    {
        Out iow_(IGRD, lit("(6F8.3)"), nullptr);
        iow_ << XL;
        iow_ << YL;
        iow_ << ZL;
        iow_ << HALFPI;
        iow_ << HALFPI;
        iow_ << HALFPI;
    }
    {
        Out iow_(IGRD, lit("(3I5)"), nullptr);
        iow_ << NPX - 1;
        iow_ << NPY - 1;
        iow_ << NPZ - 1;
    }
    {
        Out iow_(IGRD, lit("(7I5)"), nullptr);
        iow_ << 1;
        iow_ << IXMIN;
        iow_ << 0;
        iow_ << IYMIN;
        iow_ << 0;
        iow_ << IZMIN;
        iow_ << 0;
    }
    XNORM = 0.0e0;
    for (I1 = 1; I1 <= NPZ; ++I1) {
        Z = ZMIN0 + (I1 - 1) * GRIDX;
        for (I2 = 1; I2 <= NPY; ++I2) {
            Y = YMIN0 + (I2 - 1) * GRIDX;
            for (I3 = 1; I3 <= NPX; ++I3) {
                X = XMIN0 + (I3 - 1) * GRIDX;
                SUM = 0.0e0;
                ORBPT(SUM, C1.ptr(), C2.ptr(), XE.ptr(), X, Y, Z, JT.ptr(), IT.ptr(), lv<i64>(1), IPRM);
                XNORM = XNORM + SUM * SUM;
                if (SUM > 9.9e0) SUM = 9.9e0;
                if (SUM < -9.9e0) SUM = -9.9e0;
                {
                    Out iow_(IGRD, lit("(F9.6)"), nullptr);
                    iow_ << SUM;
                }
            }
        }
    }
    XNORM = XNORM * f_pow(GRIDX, 3);
    {
        Out iow_(IOUTVB, lit("(/,\" NORMALIZATION OF ORBITAL\",I3,\" IS:\",F12.6)"), nullptr);
        iow_ << KVB;
        iow_ << XNORM;
    }
    if (f_abs(XNORM - 1.0e0) > 2.0e-2) {
        {
            Out iow_(IOUTVB, lit("(\" NORMALIZATION SUGGESTS YOU NEED MORE GRID POINTS,\",/  \" BUT VALUE WITH INNER CORE ELECTRONS CAN BE FAR FROM 1.00.\")"), nullptr);
        }
    }
    return;
}
