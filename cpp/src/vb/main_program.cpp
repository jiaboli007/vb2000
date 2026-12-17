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

// Main program, start-up, geometry alignment
// Translated from vb2000.f by tools/f2cpp (direct translation, Fortran names and
// semantics preserved).  Routines: VB2000, BANNER, CPRESTART, VBINIT, SETMEM, PATHST, REACTOR, FINDMAX, FINDMIN, ALIALL, ALITWO, FITROT, INTGEOM
#include "vb2000_decl.hpp"

void PROGRAM_VB2000() {
    constexpr i64 MAXBFN = 1350;
    constexpr i64 NEXTRA = 20;
    constexpr i64 MAXEXT = MAXBFN + NEXTRA;
    constexpr i64 MAXGRP = 49;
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
    i64& MEMWRK = cb_VB2MEM.MEMWRK;
    i64& MSCRATCH = cb_VB2MEM.MSCRATCH;
    i64& MHIGH = cb_VB2MEM.MHIGH;
    CArr<1> ATMSYM(cb_ATOMSY.ATMSYM, 2, 92);
    lgc LEX{};
    static char TEMPSYM_s[184];
    CArr<1> TEMPSYM(TEMPSYM_s, 2, 92);
    static char DMETH_s[24];
    CArr<1> DMETH(DMETH_s, 4, 6);
    char RECORD_s[50];
    FStr RECORD(RECORD_s, 50);
    RECORD.fill();
    char VBPATH_s[80];
    FStr VBPATH(VBPATH_s, 80);
    VBPATH.fill();
    char INPFILE_s[64];
    FStr INPFILE(INPFILE_s, 64);
    INPFILE.fill();
    char FILE__s[64];
    FStr FILE_(FILE__s, 64);
    FILE_.fill();
    i64 I_{};
    i64 IOTEMP{};
    i64 IOTEMPA{};
    i64 IOTEMPB{};
    i64 IOENGI{};
    i64 IOVBORB{};
    i64 IVBO2E{};
    i64 IOVBOLIB{};
    i64 IOVBIN{};
    i64 ISEED{};
    double X{};
    double ENERGY{};
    i64 IGMS{};
    i64 IOK{};
    i64 LHFLAG{};
    i64 MEMLIM{};
    static const char FMT_101[] = "(/,' VB2000 DIRECTORY IS: ',A80)";
    static const char FMT_102[] = "(/,' JOB NAME IS ',A64)";
    static const char FMT_103[] = "(' USING RESTARTFILE ',A64)";
    static const char FMT_106[] = "(\" FILE: \",A64,/,\" DOES NOT EXIST\")";
    static const char FMT_105[] = "(\" FILE: \",A64,/,\" IS EMPTY\")";
    static bool data_done_ = false;
    if (!data_done_) {
        data_done_ = true;
        TEMPSYM.at0(0).assign(lit(" H"));
        TEMPSYM.at0(1).assign(lit("He"));
        TEMPSYM.at0(2).assign(lit("Li"));
        TEMPSYM.at0(3).assign(lit("Be"));
        TEMPSYM.at0(4).assign(lit(" B"));
        TEMPSYM.at0(5).assign(lit(" C"));
        TEMPSYM.at0(6).assign(lit(" N"));
        TEMPSYM.at0(7).assign(lit(" O"));
        TEMPSYM.at0(8).assign(lit(" F"));
        TEMPSYM.at0(9).assign(lit("Ne"));
        TEMPSYM.at0(10).assign(lit("Na"));
        TEMPSYM.at0(11).assign(lit("Mg"));
        TEMPSYM.at0(12).assign(lit("Al"));
        TEMPSYM.at0(13).assign(lit("Si"));
        TEMPSYM.at0(14).assign(lit(" P"));
        TEMPSYM.at0(15).assign(lit(" S"));
        TEMPSYM.at0(16).assign(lit("Cl"));
        TEMPSYM.at0(17).assign(lit("Ar"));
        TEMPSYM.at0(18).assign(lit(" K"));
        TEMPSYM.at0(19).assign(lit("Ca"));
        TEMPSYM.at0(20).assign(lit("Sc"));
        TEMPSYM.at0(21).assign(lit("Ti"));
        TEMPSYM.at0(22).assign(lit(" V"));
        TEMPSYM.at0(23).assign(lit("Cr"));
        TEMPSYM.at0(24).assign(lit("Mn"));
        TEMPSYM.at0(25).assign(lit("Fe"));
        TEMPSYM.at0(26).assign(lit("Co"));
        TEMPSYM.at0(27).assign(lit("Ni"));
        TEMPSYM.at0(28).assign(lit("Cu"));
        TEMPSYM.at0(29).assign(lit("Zn"));
        TEMPSYM.at0(30).assign(lit("Ga"));
        TEMPSYM.at0(31).assign(lit("Ge"));
        TEMPSYM.at0(32).assign(lit("As"));
        TEMPSYM.at0(33).assign(lit("Se"));
        TEMPSYM.at0(34).assign(lit("Br"));
        TEMPSYM.at0(35).assign(lit("Kr"));
        TEMPSYM.at0(36).assign(lit("Rb"));
        TEMPSYM.at0(37).assign(lit("Sr"));
        TEMPSYM.at0(38).assign(lit(" Y"));
        TEMPSYM.at0(39).assign(lit("Zr"));
        TEMPSYM.at0(40).assign(lit("Nb"));
        TEMPSYM.at0(41).assign(lit("Mo"));
        TEMPSYM.at0(42).assign(lit("Tc"));
        TEMPSYM.at0(43).assign(lit("Ru"));
        TEMPSYM.at0(44).assign(lit("Rh"));
        TEMPSYM.at0(45).assign(lit("Pd"));
        TEMPSYM.at0(46).assign(lit("Ag"));
        TEMPSYM.at0(47).assign(lit("Cd"));
        TEMPSYM.at0(48).assign(lit("In"));
        TEMPSYM.at0(49).assign(lit("Sn"));
        TEMPSYM.at0(50).assign(lit("Sb"));
        TEMPSYM.at0(51).assign(lit("Te"));
        TEMPSYM.at0(52).assign(lit(" I"));
        TEMPSYM.at0(53).assign(lit("Xe"));
        TEMPSYM.at0(54).assign(lit("Cs"));
        TEMPSYM.at0(55).assign(lit("Ba"));
        TEMPSYM.at0(56).assign(lit("La"));
        TEMPSYM.at0(57).assign(lit("Ce"));
        TEMPSYM.at0(58).assign(lit("Pr"));
        TEMPSYM.at0(59).assign(lit("Nd"));
        TEMPSYM.at0(60).assign(lit("Pm"));
        TEMPSYM.at0(61).assign(lit("Sm"));
        TEMPSYM.at0(62).assign(lit("Eu"));
        TEMPSYM.at0(63).assign(lit("Gd"));
        TEMPSYM.at0(64).assign(lit("Tb"));
        TEMPSYM.at0(65).assign(lit("Dy"));
        TEMPSYM.at0(66).assign(lit("Ho"));
        TEMPSYM.at0(67).assign(lit("Er"));
        TEMPSYM.at0(68).assign(lit("Tm"));
        TEMPSYM.at0(69).assign(lit("Yb"));
        TEMPSYM.at0(70).assign(lit("Lu"));
        TEMPSYM.at0(71).assign(lit("Hf"));
        TEMPSYM.at0(72).assign(lit("Ta"));
        TEMPSYM.at0(73).assign(lit(" W"));
        TEMPSYM.at0(74).assign(lit("Re"));
        TEMPSYM.at0(75).assign(lit("Os"));
        TEMPSYM.at0(76).assign(lit("Ir"));
        TEMPSYM.at0(77).assign(lit("Pt"));
        TEMPSYM.at0(78).assign(lit("Au"));
        TEMPSYM.at0(79).assign(lit("Hg"));
        TEMPSYM.at0(80).assign(lit("Tl"));
        TEMPSYM.at0(81).assign(lit("Pb"));
        TEMPSYM.at0(82).assign(lit("Bi"));
        TEMPSYM.at0(83).assign(lit("Po"));
        TEMPSYM.at0(84).assign(lit("At"));
        TEMPSYM.at0(85).assign(lit("Rn"));
        TEMPSYM.at0(86).assign(lit("Fr"));
        TEMPSYM.at0(87).assign(lit("Ra"));
        TEMPSYM.at0(88).assign(lit("Ac"));
        TEMPSYM.at0(89).assign(lit("Th"));
        TEMPSYM.at0(90).assign(lit("Pa"));
        TEMPSYM.at0(91).assign(lit(" U"));
        DMETH.at0(0).assign(lit("DENS"));
        DMETH.at0(1).assign(lit("SPIN"));
        DMETH.at0(2).assign(lit("VBOS"));
        DMETH.at0(3).assign(lit("GRPS"));
        DMETH.at0(4).assign(lit("GMSD"));
        DMETH.at0(5).assign(lit("HPRT"));
    }
    IOCtl io_;
    for (I_ = 1; I_ <= 92; ++I_) {
        ATMSYM(I_).assign(TEMPSYM(I_));
    }
    SETIAA();
    IOVBINIT();
    GETIOUNIT(lit("IOTEMP  "), IOTEMP);
    GETIOUNIT(lit("IOTEMPA "), IOTEMPA);
    GETIOUNIT(lit("IOTEMPB "), IOTEMPB);
    GETIOUNIT(lit("IOENGI  "), IOENGI);
    GETIOUNIT(lit("IOVBORB "), IOVBORB);
    GETIOUNIT(lit("IVBO2E  "), IVBO2E);
    GETIOUNIT(lit("IOVBOLIB"), IOVBOLIB);
    IOVBIN = 5;
    IOUTVB = 6;
    IPNT = 0;
    MHIGH = 0;
    ISEED = 425001L;
    X = VBRAND(ISEED);
    ENERGY = X;
    ENERGY = 0.0e0;
    IGMS = 0;
    if (IGMS == 1) goto L20;
    GETARG(1, FSTR);
    for (I_ = 1; I_ <= 64; ++I_) {
        if ((fcmp(sub(FSTR, I_, I_), lit(" ")) == 0) || (fcmp(sub(FSTR, I_, I_), lit(".")) == 0)) {
            LENFIL = I_ - 1;
            goto L1;
        }
    }
    L1:;
    INPFILE.assign(cat(sub(FSTR, 1, LENFIL), lit(".inp")));
    f_open(IOVBIN, OpenSpec().file(INPFILE).status(lit("OLD")).access(lit("SEQUENTIAL")).form(lit("FORMATTED")));
    FILE_.assign(cat(cat(sub(FSTR, 1, LENFIL), lit(".")), FUNIT(10)));
    f_open(IOENGI, OpenSpec().file(FILE_).status(lit("UNKNOWN")).access(lit("SEQUENTIAL")).form(lit("FORMATTED")));
    VBINIT(IOVBIN, IOENGI);
    BANNER(IOUTVB);
    {
        Out iow_(IOUTVB, FMT_102, nullptr);
        iow_ << FSTR;
    }
    L20:;
    VBPATH.assign(lit(" "));
    GETENV(lit("VB2000PATH"), VBPATH);
    if ((fcmp(VBPATH, lit(" ")) == 0)) VBPATH.assign(lit(". "));
    {
        Out iow_(IOUTVB, FMT_101, nullptr);
        iow_ << VBPATH;
    }
    SETVBPATH(VBPATH);
    LOCFILE.assign(cat(sub(FSTR, 1, LENFIL), lit(".loc")));
    FILE_.assign(cat(cat(sub(FSTR, 1, LENFIL), lit(".")), FUNIT(4)));
    f_open(IOVBORB, OpenSpec().file(FILE_).status(lit("UNKNOWN")).access(lit("SEQUENTIAL")).form(lit("UNFORMATTED")));
    FILE_.assign(cat(cat(sub(FSTR, 1, LENFIL), lit(".")), FUNIT(5)));
    f_open(IVBO2E, OpenSpec().file(FILE_).status(lit("UNKNOWN")).access(lit("SEQUENTIAL")).form(lit("UNFORMATTED")));
    FILE_.assign(cat(cat(sub(FSTR, 1, LENFIL), lit(".")), FUNIT(6)));
    f_open(IOTEMPA, OpenSpec().file(FILE_).status(lit("UNKNOWN")).access(lit("SEQUENTIAL")).form(lit("UNFORMATTED")));
    FILE_.assign(cat(cat(sub(FSTR, 1, LENFIL), lit(".")), FUNIT(7)));
    f_open(IOTEMPB, OpenSpec().file(FILE_).status(lit("UNKNOWN")).access(lit("SEQUENTIAL")).form(lit("UNFORMATTED")));
    FILE_.assign(cat(cat(sub(FSTR, 1, LENFIL), lit(".")), FUNIT(9)));
    f_open(IOVBOLIB, OpenSpec().file(FILE_).status(lit("UNKNOWN")).access(lit("SEQUENTIAL")).form(lit("FORMATTED")));
    LDENS = 0;
    LTOT = 0;
    LSD = 0;
    LGRP = 0;
    f_rewind(IOENGI);
    LOCTOR(IOENGI, lit("$DENSCUBE").p, lv<i64>(9), IOK, lv<i64>(0));
    if (IOK == 1) {
        LDENS = 1;
        {
            In ior_(IOENGI, lit("(A50)"), nullptr);
            ior_ >> RECORD;
        }
        for (I_ = 1; I_ <= 47; ++I_) {
            if (!LTOT && (fcmp(sub(RECORD, I_, I_ + 3), DMETH(1)) == 0)) LTOT = 1;
            if (!LSD && (fcmp(sub(RECORD, I_, I_ + 3), DMETH(2)) == 0)) LSD = 1;
            if (!LGRP && (fcmp(sub(RECORD, I_, I_ + 3), DMETH(3)) == 0)) LGRP = 1;
            if (!LGRP && (fcmp(sub(RECORD, I_, I_ + 3), DMETH(4)) == 0)) LGRP = 1;
        }
        DENFILE.assign(cat(sub(FSTR, 1, LENFIL), lit(".den")));
        IDENS = 26;
    }
    LHFLAG = 0;
    LOCTOR(IOENGI, lit(" LHF/").p, lv<i64>(5), IOK, lv<i64>(0));
    if (IOK == 1) LHFLAG = 1;
    LOCTOR(IOENGI, lit(" LHF2").p, lv<i64>(5), IOK, lv<i64>(0));
    if (IOK == 1) LHFLAG = 2;
    LOCTOR(IOENGI, lit("$RESTARTFILE").p, lv<i64>(12), IOK, lv<i64>(0));
    if (IOK == 1) {
        {
            In ior_(IOENGI, nullptr, nullptr);
            ior_ >> FILE_;
        }
        f_inquire(InquireSpec().file(FILE_).exist(LEX));
        if (!LEX) {
            {
                Out iow_(IOUTVB, FMT_106, nullptr);
                iow_ << FILE_;
            }
            ABORT0(lit("MAIN0001  "));
        }
        f_open(IOTEMP, OpenSpec().file(FILE_).status(lit("UNKNOWN")).access(lit("SEQUENTIAL")).form(lit("UNFORMATTED")));
        {
            Out iow_(IOUTVB, FMT_103, nullptr);
            iow_ << FILE_;
        }
        f_rewind(IOTEMP);
        io_ = IOCtl();
        {
            UIn ior_(IOTEMP, -1, &io_);
            ior_ >> I_;
        }
        if (io_.end) goto L104;
        goto L107;
        L104:;
        {
            Out iow_(IOUTVB, FMT_105, nullptr);
            iow_ << FILE_;
        }
        ABORT0(lit("MAIN0002  "));
        L107:;
        f_rewind(IOTEMP);
        f_rewind(IOVBORB);
        CPRESTART(IOTEMP, IOVBORB, LHFLAG);
        f_close(IOTEMP, FStr());
    }
    // Limit on the scratch words of a job (not an allocation). 6e9 words suffice for 22 electrons.
    MEMLIM = 6000000000L;
    LOCTOR(IOENGI, lit("$MEMORY").p, lv<i64>(7), IOK, lv<i64>(0));
    if (IOK == 1) {
        {
            In ior_(IOENGI, nullptr, nullptr);
            ior_ >> MEMLIM;
        }
    }
    SETMEM(MEMLIM);
    MSCRATCH = MEMLIM;
    f_rewind(IOVBIN);
    LOCTOR(IOVBIN, lit("$REACTION").p, lv<i64>(9), IOK, lv<i64>(0));
    if (IOK != 1) LOCTOR(IOVBIN, lit("$reaction").p, lv<i64>(9), IOK, lv<i64>(0));
    if (IOK == 1) {
        REACTOR(IOVBIN, IOENGI);
    } else {
        VBENGINE(ENERGY);
    }
    f_close(IOVBORB, FStr());
    f_close(IVBO2E, FStr());
    f_close(IOVBOLIB, FStr());
    f_close(IOTEMPA, FStr());
    f_close(IOTEMPB, FStr());
    f_close(IOENGI, FStr());
    vb2000::releaseIntegralEngine();
}

void BANNER(i64& __restrict__ IIOUT) {
    constexpr i64 MM = vb2000::kMapRecordLimit;
    i64 I_{};
    i64 I1{};
    i64 J{};
    i64 LEN0{};
    i64 LEN1{};
    i64 LEN2{};
    i64 MAXMAP{};
    char TEMPCOMP1_s[128];
    FStr TEMPCOMP1(TEMPCOMP1_s, 128);
    TEMPCOMP1.fill();
    char TEMPCOMP2_s[60];
    FStr TEMPCOMP2(TEMPCOMP2_s, 60);
    TEMPCOMP2.fill();
    char COMPILER_s[60];
    FStr COMPILER(COMPILER_s, 60);
    COMPILER.fill();
    static const char FMT_1400[] = "(/' **************************************************************'/' *                                                            *'/' *                        V B 2 0 0 0                         *'/' *                                                            *'/' * An ab initio Valence-Bond Program Based on the Generalized *'/' *    Product Function Method and the Algebrant Algorithm     *'/' *                                                            *'/' *                 Version 3.0 September 2021                 *')";
    static const char FMT_1[] = "(' *                     Stand-alone Version                    *')";
    static const char FMT_3[] = "(' *',A60,'*')";
    static const char FMT_5[] = "(' *                                                            *'/' *',5X,'Memory =',I10,' for MAP file up to',I3,' electrons',5X,'*')";
    static const char FMT_2[] = "(' *                                                            *'/' *        Jiabo Li(1), Brian Duke(2), Roy McWeeny(3),         *'/' *      David W.O. de Sousa(4) and Rodrigo S. Bitzer(4)       *'/' *                                                            *'/' *        (1) ChemXAI Inc, 53 Barry Lane, Syosset             *'/' *                     NY 11791,  USA                         *'/' *                                                            *'/' * (2) Monash University Institute of Pharmaceutical Sciences,*'/' *          Monash University, 381 Royal Pde, Parkville,      *'/' *                    Victoria, 3052, Australia               *'/' *                                                            *'/' *      (3) Department of Chemistry, University of Pisa,      *'/' *                      56100 Pisa, Italy                     *'/' *                                                            *'/' *      (4) Instituto de Quimica, Universidade Federal do     *'/' *                    Rio de Janeiro, Brazil                  *')";
    static const char FMT_1401[] = "(' *                                                            *'/' *  Reference for the software:                               *'/' *    Jiabo Li, Brian Duke, Roy McWeeny, David W.O. de Sousa, *'/' *    and Rodrigo S. Bitzer, VB2000 Version  3.0,             *'/' *            ChemXAI Inc, New York, 2026.                   *'/' *                                                            *'/' *  References for the theory:                                *'/' *   General:                                                 *'/' *    Jiabo Li, and Roy McWeeny, \"VB2000: Pushing Valence     *'/' *    Bond Theory to New Limits\", Int. J. Quantum Chem.,      *'/' *    89(2002)208-216.                                        *'/' *                                                            *'/' *   Spin densities:-                                         *'/' *    Jiabo Li, Brian J. Duke, Thomas M. Klapoetke, and Roy   *'/' *    McWeeny, Spin-Density of Spin-Free Valence Bond Wave    *'/' *    Functions and Its Implementation in VB2000. J. Theor.   *'/' *    Comp. Chem. 7(2008)853-867.                             *'/' *                                                            *')";
    static const char FMT_1402[] = "(' *   Spin coupled - n electrons in m orbitals:-               *'/' *    Peter B. Karadakov, David L. Cooper, Brian J. Duke,     *'/' *    and Jiabo Li, Spin-Coupled Theory for N Electrons in    *'/' *    M Orbitals Active Spaces,  J. Phys. Chem. A, 116,       *'/' *    7238 - 7244, 2012                                       *'/' *                                                            *'/' *     Copyright (C) 2018 GNU General Public License          *'/' **************************************************************')";
    if (MM == 500000L) MAXMAP = 12;
    if (MM == 2500000L) MAXMAP = 14;
    if (MM == 12500000L) MAXMAP = 16;
    if (MM == 62500000L) MAXMAP = 18;
    if (MM == 600000000L) MAXMAP = 20;
    if (MM == 6000000000L) MAXMAP = 22;
    // MM = 3.25e9 records covers the MAP files up to 22 electrons (the Fortran leaves MAXMAP undefined here).
    if (MM == 3250000000L) MAXMAP = 22;
    COMPILER.assign(lit("                                                            "));
    TEMPCOMP2.assign(COMPILER);
    TEMPCOMP1.assign(f_compiler_version());
    sub(TEMPCOMP2, 1, 9).assign(lit("Compiler:"));
    for (I_ = 1; I_ <= 128; ++I_) {
        if ((fcmp(sub(TEMPCOMP1, I_, I_), lit(" ")) == 0)) {
            LEN1 = I_ - 1;
            break;
        }
    }
    sub(TEMPCOMP2, 11, 11 + LEN1).assign(sub(TEMPCOMP1, 1, LEN1));
    I1 = f_index(TEMPCOMP1, lit("ersion")) - 1;
    for (I_ = I1 + 8; I_ <= 128; ++I_) {
        if ((fcmp(sub(TEMPCOMP1, I_, I_), lit(" ")) == 0)) {
            LEN2 = I_ - 1;
            break;
        }
    }
    sub(TEMPCOMP2, 12 + LEN1, 12 + LEN1 + LEN2 - I1).assign(sub(TEMPCOMP1, I1, LEN2));
    for (I_ = 1; I_ <= 128; ++I_) {
        if ((fcmp(sub(TEMPCOMP2, I_, I_ + 1), lit("  ")) == 0)) {
            LEN0 = I_ - 1;
            break;
        }
    }
    J = 60 - LEN0;
    J = J / 2;
    I_ = J + LEN0;
    J = J + 1;
    sub(COMPILER, J, I_).assign(sub(TEMPCOMP2, 1, LEN0));
    {
        Out iow_(IIOUT, FMT_1400, nullptr);
    }
    {
        Out iow_(IIOUT, FMT_1, nullptr);
    }
    {
        Out iow_(IIOUT, FMT_3, nullptr);
        iow_ << COMPILER;
    }
    {
        Out iow_(IIOUT, FMT_5, nullptr);
        iow_ << MM;
        iow_ << MAXMAP;
    }
    {
        Out iow_(IIOUT, FMT_2, nullptr);
    }
    {
        Out iow_(IIOUT, FMT_1401, nullptr);
    }
    {
        Out iow_(IIOUT, FMT_1402, nullptr);
    }
    return;
}

void CPRESTART(i64& __restrict__ IOTEMP, i64& __restrict__ IOVBORB, i64& __restrict__ LHFLAG) {
    i64 MELEX_s[100];
    FArr<i64, 1> MELEX(MELEX_s, 100);
    i64 MLORBITX_s[100];
    FArr<i64, 1> MLORBITX(MLORBITX_s, 100);
    i64 METHODX_s[100];
    FArr<i64, 1> METHODX(METHODX_s, 100);
    char BFLABEX_s[12000];
    CArr<1> BFLABEX(BFLABEX_s, 12, 1000);
    static double BASISX_s[500000];
    FArr<double, 1> BASISX(BASISX_s, 500000L);
    static double DM1NONX_s[500000];
    FArr<double, 1> DM1NONX(DM1NONX_s, 500000L);
    i64 LMOATM_s[5000];
    FArr<i64, 2> LMOATM(LMOATM_s, 5, 1000);
    i64 NSUBX{};
    i64 NDM1X{};
    i64 I_{};
    i64 NBASISX{};
    i64 NATOMX{};
    i64 NORBX{};
    i64 J{};
    {
        UIn ior_(IOTEMP, -1, nullptr);
        ior_ >> NSUBX;
        ior_ >> NDM1X;
        { i64 hi1_ = NSUBX;
        for (I_ = 1; I_ <= hi1_; ++I_) {
            ior_ >> MELEX(I_);
        }
        }
        { i64 hi2_ = NSUBX;
        for (I_ = 1; I_ <= hi2_; ++I_) {
            ior_ >> MLORBITX(I_);
        }
        }
        { i64 hi3_ = NSUBX;
        for (I_ = 1; I_ <= hi3_; ++I_) {
            ior_ >> METHODX(I_);
        }
        }
    }
    {
        UOut iow_(IOVBORB, -1, nullptr);
        iow_ << NSUBX;
        iow_ << NDM1X;
        { i64 hi4_ = NSUBX;
        for (I_ = 1; I_ <= hi4_; ++I_) {
            iow_ << MELEX(I_);
        }
        }
        { i64 hi5_ = NSUBX;
        for (I_ = 1; I_ <= hi5_; ++I_) {
            iow_ << MLORBITX(I_);
        }
        }
        { i64 hi6_ = NSUBX;
        for (I_ = 1; I_ <= hi6_; ++I_) {
            iow_ << METHODX(I_);
        }
        }
    }
    {
        UIn ior_(IOTEMP, -1, nullptr);
        ior_ >> NBASISX;
        ior_ >> NATOMX;
        ior_ >> NORBX;
        { i64 hi7_ = NBASISX;
        for (I_ = 1; I_ <= hi7_; ++I_) {
            ior_ >> BFLABEX(I_);
        }
        }
    }
    {
        UOut iow_(IOVBORB, -1, nullptr);
        iow_ << NBASISX;
        iow_ << NATOMX;
        iow_ << NORBX;
        { i64 hi8_ = NBASISX;
        for (I_ = 1; I_ <= hi8_; ++I_) {
            iow_ << BFLABEX(I_);
        }
        }
    }
    {
        UIn ior_(IOTEMP, -1, nullptr);
        { i64 hi9_ = NBASISX * NORBX;
        for (I_ = 1; I_ <= hi9_; ++I_) {
            ior_ >> BASISX(I_);
        }
        }
    }
    {
        UOut iow_(IOVBORB, -1, nullptr);
        { i64 hi10_ = NBASISX * NORBX;
        for (I_ = 1; I_ <= hi10_; ++I_) {
            iow_ << BASISX(I_);
        }
        }
    }
    {
        UIn ior_(IOTEMP, -1, nullptr);
        { i64 hi11_ = NDM1X;
        for (I_ = 1; I_ <= hi11_; ++I_) {
            ior_ >> DM1NONX(I_);
        }
        }
    }
    {
        UOut iow_(IOVBORB, -1, nullptr);
        { i64 hi12_ = NDM1X;
        for (I_ = 1; I_ <= hi12_; ++I_) {
            iow_ << DM1NONX(I_);
        }
        }
    }
    if (LHFLAG >= 1) {
        {
            UIn ior_(IOTEMP, -1, nullptr);
            { i64 hi13_ = NORBX;
            for (J = 1; J <= hi13_; ++J) {
                { i64 hi14_ = 5;
                for (I_ = 1; I_ <= hi14_; ++I_) {
                    ior_ >> LMOATM(I_, J);
                }
                }
            }
            }
        }
        {
            UOut iow_(IOVBORB, -1, nullptr);
            { i64 hi15_ = NORBX;
            for (J = 1; J <= hi15_; ++J) {
                { i64 hi16_ = 5;
                for (I_ = 1; I_ <= hi16_; ++I_) {
                    iow_ << LMOATM(I_, J);
                }
                }
            }
            }
        }
    }
    return;
}

void VBINIT(i64& __restrict__ IOVBIN, i64& __restrict__ IOENGI) {
    i64 I_{};
    i64 J{};
    char CH_s[1];
    FStr CH(CH_s, 1);
    CH.fill();
    static char DOLLAR_s[1];
    FStr DOLLAR(DOLLAR_s, 1);
    char A_s[80];
    FStr A(A_s, 80);
    A.fill();
    static bool data_done_ = false;
    if (!data_done_) {
        data_done_ = true;
        DOLLAR.assign(lit("$"));
    }
    IOCtl io_;
    f_rewind(IOVBIN);
    L10:;
    io_ = IOCtl();
    {
        In ior_(IOVBIN, lit("(A80)"), &io_);
        ior_ >> A;
    }
    if (io_.end) goto L100;
    for (J = 1; J <= 10; ++J) {
        io_ = IOCtl();
        {
            In ior_(sub(A, J, J), lit("(A1)"), &io_);
            ior_ >> CH;
        }
        if (io_.end) goto L20;
        if (io_.err) goto L20;
        if ((fcmp(CH, DOLLAR) == 0)) {
            CONVCASE(A, lv<i64>(80), lv<i64>(1));
            goto L20;
        }
    }
    L20:;
    {
        Out iow_(IOENGI, lit("(A80)"), nullptr);
        iow_ << A;
    }
    goto L10;
    L100:;
    for (I_ = 1; I_ <= 80; ++I_) {
        sub(A, I_, I_).assign(lit(" "));
    }
    {
        Out iow_(IOENGI, lit("(A80)"), nullptr);
        iow_ << A;
    }
    f_rewind(IOENGI);
    return;
}

void SETMEM(i64& __restrict__ MEMLIM) {
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    i64& MEMWRK = cb_VB2MEM.MEMWRK;
    // $MEMORY is a limit on the words of scratch the VB code may use, not a preallocated block:
    // every phase allocates what it needs and checks it against this limit.
    if (MEMLIM <= 0) {
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit("MEMORY ALLOCATION FAILED. YOU MAY TRY WITH REDUCED MEMORY");
        }
        ABORT0(lit("SETMEM0001"));
    }
    MEMWRK = MEMLIM;
    return;
}

void PATHST(FStr FILEN, FStr IN1, FStr IN2, FStr IN3, i64& __restrict__ K) {
    i64 L{};
    i64 I_{};
    i64 II{};
    i64 KK{};
    i64 LL{};
    L = IN1.n;
    for (I_ = 2; I_ <= 16; ++I_) {
        if ((fcmp(sub(IN2, I_, I_), lit(" ")) == 0)) goto L1;
    }
    L1:;
    LL = I_ - 1;
    for (I_ = 1; I_ <= L; ++I_) {
        if ((fcmp(sub(IN1, I_, I_), lit(" ")) != 0)) {
            sub(FILEN, I_, I_).assign(sub(IN1, I_, I_));
        } else {
            II = I_ + LL - 1;
            sub(FILEN, I_, II).assign(IN2);
            II = II + 1;
            KK = II + K - 1;
            sub(FILEN, II, KK).assign(sub(IN3, 1, K));
            KK = KK + 1;
            sub(FILEN, KK, 80).assign(lit(" "));
            return;
        }
    }
    return;
}

void REACTOR(i64& __restrict__ IOVBIN, i64& __restrict__ IOENGI) {
    constexpr i64 NATMAX = 1000;
    constexpr i64 MAXPTS = 1000;
    constexpr i64 MAXCEN = 200;
    constexpr i64 MAXBFN = 1350;
    constexpr i64 NEXTRA = 20;
    constexpr i64 MAXEXT = MAXBFN + NEXTRA;
    constexpr i64 MAXGRP = 49;
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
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
    lgc LXYZ{};
    char TITLE_s[64];
    FStr TITLE(TITLE_s, 64);
    TITLE.fill();
    char INPFILE_s[64];
    FStr INPFILE(INPFILE_s, 64);
    INPFILE.fill();
    char CSTAR_s[80];
    FStr CSTAR(CSTAR_s, 80);
    CSTAR.fill();
    char CBLNK_s[80];
    FStr CBLNK(CBLNK_s, 80);
    CBLNK.fill();
    char ESTAR_s[80];
    FStr ESTAR(ESTAR_s, 80);
    ESTAR.fill();
    double RPFXYZ_s[3000];
    FArr<double, 2> RPFXYZ(RPFXYZ_s, 3, NATMAX);
    i64 NATNUM_s[1000];
    FArr<i64, 1> NATNUM(NATNUM_s, NATMAX);
    i64 INTDEX_s[4000];
    FArr<i64, 2> INTDEX(INTDEX_s, 4, MAXPTS);
    double XYZTMP_s[600];
    FArr<double, 2> XYZTMP(XYZTMP_s, 3, MAXCEN);
    double EPATH_s[1000];
    FArr<double, 1> EPATH(EPATH_s, MAXPTS);
    i64 IOK{};
    i64 IPOINT{};
    i64 NGEOMS{};
    i64 NATOMS{};
    i64 NAT{};
    i64 I_{};
    i64 J{};
    i64 NPT{};
    i64 IMOLR{};
    i64 NPT1{};
    i64 NPT2{};
    i64 IUNIT{};
    i64 NGRP{};
    i64 NEND{};
    i64 NST{};
    double EMAX{};
    double EMIN{};
    double DELTA{};
    double SCALE{};
    i64 NSTAR{};
    static const char FMT_101[] = "(/,' REACTOR POINT: ',I2,/)";
    static const char FMT_108[] = "(/,' CREATED MULTIPLE XYZ FILE OF MOLECULAR COORDINATES - ',A64/)";
    static const char FMT_1000[] = "(2X,I5,'|',A50)";
    static const char FMT_1100[] = "(//1X,'          Chemical Reaction Calculation'/       1X,'================================================')";
    static const char FMT_1200[] = "(1X,'Number of intermediate structures:      ',I5)";
    static const char FMT_1300[] = "(1X,'Number of LST points bewteen structures:',I5)";
    static const char FMT_1500[] = "(1X,'Energy profile')";
    static const char FMT_1600[] = "(1X,6I12)";
    static const char FMT_1700[] = "(1X,6F12.5)";
    IOCtl io_;
    CSTAR.assign(lit("********************************************************"));
    CBLNK.assign(lit("                                                        "));
    LXYZ = 0;
    f_rewind(IOVBIN);
    LOCTOR(IOVBIN, lit("$REACTION").p, lv<i64>(9), IOK, lv<i64>(0));
    if (IOK != 1) LOCTOR(IOVBIN, lit("$reaction").p, lv<i64>(9), IOK, lv<i64>(0));
    if (IOK == 1) {
        io_ = IOCtl();
        {
            In ior_(IOVBIN, nullptr, &io_);
            ior_ >> IPOINT;
            ior_ >> NGEOMS;
            ior_ >> NATOMS;
        }
        if (io_.err) goto L100;
        goto L110;
        L100:;
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit("ERROR IN READING IPOINT,NGEOMS,NATOMS");
        }
        ABORT0(lit("REACTOR01 "));
        L110:;
        {
            Out iow_(IOUTVB, FMT_1100, nullptr);
        }
    }
    if (IPOINT < 0 || NGEOMS < 0 || NATOMS < 0) {
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit("ERROR IN REACTION INPUT FOR IPOINT,NGEOMS OR NATOMS");
        }
        ABORT0(lit("REACTOR02 "));
    }
    {
        Out iow_(IOUTVB, FMT_1200, nullptr);
        iow_ << NGEOMS;
    }
    {
        Out iow_(IOUTVB, FMT_1300, nullptr);
        iow_ << IPOINT;
    }
    NAT = 0;
    for (I_ = 1; I_ <= NGEOMS; ++I_) {
        {
            In ior_(IOVBIN, nullptr, nullptr);
        }
        for (J = 1; J <= NATOMS; ++J) {
            NAT = NAT + 1;
            if (NAT > NATMAX) ABORT0(lit("REACTOR03 "));
            io_ = IOCtl();
            {
                In ior_(IOVBIN, nullptr, &io_);
                ior_ >> NATNUM(NAT);
                ior_ >> RPFXYZ(1, NAT);
                ior_ >> RPFXYZ(2, NAT);
                ior_ >> RPFXYZ(3, NAT);
            }
            if (io_.err) goto L200;
        }
    }
    ALIALL(&RPFXYZ(1, 1), NATOMS, NGEOMS);
    INTDEX(1, 1) = 1;
    INTDEX(2, 1) = IPOINT + 1;
    INTDEX(3, 1) = 2;
    INTDEX(4, 1) = 0;
    NPT = 0;
    for (I_ = 1; I_ <= NGEOMS - 1; ++I_) {
        NPT = NPT + 1;
        INTDEX(1, NPT) = I_;
        INTDEX(2, NPT) = IPOINT + 1;
        INTDEX(3, NPT) = I_;
        INTDEX(4, NPT) = 0;
        for (J = 1; J <= IPOINT; ++J) {
            NPT = NPT + 1;
            if (NPT > MAXPTS) {
                {
                    Out iow_(IOUTVB, nullptr, nullptr);
                    iow_ << lit("TOO MANY POINTS ( > 1000) ON THE REACTION PATH");
                }
                ABORT0(lit("REACTOR03 "));
            }
            INTDEX(1, NPT) = I_;
            INTDEX(2, NPT) = INTDEX(2, NPT - 1) - 1;
            INTDEX(3, NPT) = I_ + 1;
            INTDEX(4, NPT) = INTDEX(4, NPT - 1) + 1;
        }
    }
    NPT = NPT + 1;
    INTDEX(1, NPT) = NGEOMS;
    INTDEX(2, NPT) = IPOINT + 1;
    INTDEX(3, NPT) = NGEOMS;
    INTDEX(4, NPT) = 0;
    f_rewind(IOVBIN);
    LOCTOR(IOVBIN, lit("$XYZREACTION").p, lv<i64>(12), IOK, lv<i64>(0));
    if (IOK != 1) LOCTOR(IOVBIN, lit("$xyzreaction").p, lv<i64>(12), IOK, lv<i64>(0));
    if (IOK == 1) {
        IMOLR = 95;
        LXYZ = 1;
        INPFILE.assign(cat(sub(FSTR, 1, LENFIL), lit("-full.xyz")));
        f_open(IMOLR, OpenSpec().file(INPFILE).status(lit("UNKNOWN")).access(lit("SEQUENTIAL")).form(lit("FORMATTED")));
        sub(TITLE, 1, 27).assign(lit("REACTOR RUN - POINT NUMBER "));
        sub(TITLE, 30, 64).assign(lit("                                   "));
    }
    f_rewind(IOENGI);
    {
        Out iow_(IOUTVB, nullptr, nullptr);
        iow_ << lit("IRESTART IN REACTOR=");
        iow_ << IRESTART;
    }
    for (I_ = 1; I_ <= NPT; ++I_) {
        IPNT = I_;
        {
            Out iow_(IOUTVB, FMT_101, nullptr);
            iow_ << IPNT;
        }
        if (LXYZ) {
            {
                Out iow_(sub(TITLE, 28, 29), lit("(I2.2)"), nullptr);
                iow_ << IPNT;
            }
        }
        if (I_ > 1) IRESTART = 1;
        NPT1 = (INTDEX(1, I_) - 1) * NATOMS + 1;
        NPT2 = NPT1 + NATOMS;
        INTGEOM(&RPFXYZ(1, NPT1), &RPFXYZ(1, NPT2), INTDEX(2, I_), INTDEX(4, I_), &XYZTMP(1, 1), NATOMS);
        VBINPUT(IOVBIN, IOENGI, XYZTMP.ptr(), NATNUM.ptr(), NATOMS, IRESTART, IUNIT);
        VBENGINE(EPATH(I_));
        if (LXYZ) {
            sub(TITLE, 34, 41).assign(lit("ENERGY ="));
            {
                Out iow_(sub(TITLE, 43, 58), lit("(F16.8)"), nullptr);
                iow_ << EPATH(I_);
            }
            XYZFILE(XYZTMP.ptr(), NATOMS, NATNUM.ptr(), TITLE, IMOLR);
        }
    }
    if (LXYZ) {
        f_close(IMOLR, FStr());
        {
            Out iow_(IOUTVB, FMT_108, nullptr);
            iow_ << INPFILE;
        }
    }
    {
        Out iow_(IOUTVB, FMT_1500, nullptr);
    }
    NGRP = (NPT + 5) / 6;
    NEND = 0;
    for (I_ = 1; I_ <= NGRP; ++I_) {
        NST = NEND + 1;
        NEND = NST + 5;
        if (NEND > NPT) NEND = NPT;
        {
            Out iow_(IOUTVB, FMT_1600, nullptr);
            { i64 hi17_ = NEND;
            for (J = NST; J <= hi17_; ++J) {
                iow_ << J;
            }
            }
        }
        {
            Out iow_(IOUTVB, FMT_1700, nullptr);
            { i64 hi18_ = NEND;
            for (J = NST; J <= hi18_; ++J) {
                iow_ << EPATH(J);
            }
            }
        }
    }
    EMAX = FINDMAX(EPATH.ptr(), NPT);
    EMIN = FINDMIN(EPATH.ptr(), NPT);
    DELTA = EMAX - EMIN;
    {
        Out iow_(IOUTVB, nullptr, nullptr);
    }
    SCALE = 5.0e1 / DELTA;
    for (I_ = 1; I_ <= NPT; ++I_) {
        NSTAR = i64(SCALE * (EPATH(I_) - EMIN));
        ESTAR.assign(CBLNK);
        ESTAR.assign(sub(CSTAR, 1, NSTAR));
        {
            Out iow_(IOUTVB, FMT_1000, nullptr);
            iow_ << I_;
            iow_ << ESTAR;
        }
    }
    {
        Out iow_(IOUTVB, lit("(1X,/)"), nullptr);
    }
    return;
    L200:;
    ABORT0(lit("REACTOR03 "));
    return;
}

double FINDMAX(double* __restrict__ A_p, i64& __restrict__ N) {
    FArr<double, 1> A(A_p, Dim(1, 0));
    double result_{};
    i64 I_{};
    result_ = -1.0e+100;
    for (I_ = 1; I_ <= N; ++I_) {
        if (result_ < A(I_)) result_ = A(I_);
    }
    return result_;
    return result_;
}

double FINDMIN(double* __restrict__ A_p, i64& __restrict__ N) {
    FArr<double, 1> A(A_p, Dim(1, 0));
    double result_{};
    i64 I_{};
    result_ = 1.0e+100;
    for (I_ = 1; I_ <= N; ++I_) {
        if (result_ > A(I_)) result_ = A(I_);
    }
    return result_;
    return result_;
}

void ALIALL(double* __restrict__ XYZ_p, i64& __restrict__ NATOMS, i64& __restrict__ NGEOMS) {
    FArr<double, 2> XYZ(XYZ_p, 3, Dim(1, 0));
    double WT_s[1000];
    FArr<double, 1> WT(WT_s, 1000);
    i64 I_{};
    i64 NA1{};
    i64 NA2{};
    for (I_ = 1; I_ <= NATOMS; ++I_) {
        WT(I_) = 1.0e0;
    }
    { const i64 hi19_ = NGEOMS - 1;
      for (I_ = 1; I_ <= hi19_; ++I_) {
        NA1 = (I_ - 1) * NATOMS + 1;
        NA2 = NA1 + NATOMS;
        ALITWO(&XYZ(1, NA1), &XYZ(1, NA2), NATOMS, WT.ptr());
    }
    }
    return;
}

void ALITWO(double* __restrict__ Y_p, double* __restrict__ X_p, i64& __restrict__ NATOMS, double* __restrict__ WT_p) {
    FArr<double, 2> Y(Y_p, 3, Dim(1, 0));
    FArr<double, 2> X(X_p, 3, Dim(1, 0));
    FArr<double, 1> WT(WT_p, Dim(1, 0));
    double R_s[9];
    FArr<double, 2> R(R_s, 3, 3);
    double S_s[9];
    FArr<double, 2> S(S_s, 3, 3);
    double RR_s[9];
    FArr<double, 2> RR(RR_s, 3, 3);
    double U_s[9];
    FArr<double, 2> U(U_s, 3, 3);
    double CX_s[3];
    FArr<double, 1> CX(CX_s, 3);
    double CY_s[3];
    FArr<double, 1> CY(CY_s, 3);
    double A_s[9];
    FArr<double, 2> A(A_s, 3, 3);
    double B_s[9];
    FArr<double, 2> B(B_s, 3, 3);
    double E_s[10];
    FArr<double, 1> E(E_s, 10);
    double EPS{};
    i64 J{};
    double TWT{};
    i64 I_{};
    i64 K{};
    double TEMP{};
    double SUM{};
    double SCALE{};
    double PROD{};
    double TEMPX{};
    double TEMPY{};
    double TEMPZ{};
    EPS = 1.0e-15;
    for (J = 1; J <= 3; ++J) {
        CX(J) = 0.0e0;
        CY(J) = 0.0e0;
    }
    TWT = 0.0e0;
    for (I_ = 1; I_ <= NATOMS; ++I_) {
        for (J = 1; J <= 3; ++J) {
            CX(J) = CX(J) + X(J, I_) * WT(I_);
            CY(J) = CY(J) + Y(J, I_) * WT(I_);
        }
        TWT = TWT + WT(I_);
    }
    for (I_ = 1; I_ <= 3; ++I_) {
        CX(I_) = CX(I_) / TWT;
        CY(I_) = CY(I_) / TWT;
    }
    for (I_ = 1; I_ <= NATOMS; ++I_) {
        for (J = 1; J <= 3; ++J) {
            X(J, I_) = X(J, I_) - CX(J);
            Y(J, I_) = Y(J, I_) - CY(J);
        }
    }
    for (J = 1; J <= 3; ++J) {
        for (K = 1; K <= 3; ++K) {
            R(J, K) = 0.0e0;
            S(J, K) = 0.0e0;
        }
    }
    for (I_ = 1; I_ <= NATOMS; ++I_) {
        for (J = 1; J <= 3; ++J) {
            for (K = 1; K <= 3; ++K) {
                R(J, K) = R(J, K) + WT(I_) * Y(J, I_) * X(K, I_);
                S(J, K) = S(J, K) + WT(I_) * X(J, I_) * X(K, I_);
            }
        }
    }
    for (J = 1; J <= 3; ++J) {
        for (K = 1; K <= 3; ++K) {
            RR(J, K) = 0.0e0;
            for (I_ = 1; I_ <= 3; ++I_) {
                RR(J, K) = RR(J, K) + R(I_, J) * R(I_, K);
            }
        }
    }
    DIAG(RR.ptr(), A.ptr(), E.ptr(), lv<i64>(3), lv<i64>(3));
    TEMP = E(1);
    E(1) = E(3);
    E(3) = TEMP;
    for (I_ = 1; I_ <= 3; ++I_) {
        TEMP = A(I_, 1);
        A(I_, 1) = A(I_, 3);
        A(I_, 3) = TEMP;
    }
    A(1, 3) = A(2, 1) * A(3, 2) - A(2, 2) * A(3, 1);
    A(2, 3) = A(1, 2) * A(3, 1) - A(1, 1) * A(3, 2);
    A(3, 3) = A(1, 1) * A(2, 2) - A(1, 2) * A(2, 1);
    for (K = 1; K <= 3; ++K) {
        for (I_ = 1; I_ <= 3; ++I_) {
            B(I_, K) = 0.0e0;
            for (J = 1; J <= 3; ++J) {
                B(I_, K) = B(I_, K) + R(I_, J) * A(J, K);
            }
        }
    }
    if (E(1) < EPS) {
        B(1, 1) = 1.0e0;
        B(2, 1) = 0.0e0;
        B(3, 1) = 0.0e0;
        B(1, 2) = 0.0e0;
        B(2, 2) = 1.0e0;
        B(3, 2) = 0.0e0;
        B(1, 3) = 0.0e0;
        B(2, 3) = 0.0e0;
        B(3, 3) = 1.0e0;
    } else if (E(2) < EPS) {
        B(1, 2) = 1.0e0;
        B(2, 2) = 3.14159e0;
        B(3, 2) = 2.0e0;
        SUM = 0.0e0;
        for (I_ = 1; I_ <= 3; ++I_) {
            SUM = SUM + B(I_, 1) * B(I_, 1);
        }
        SCALE = 1.0e0 / std::sqrt(SUM);
        for (I_ = 1; I_ <= 3; ++I_) {
            B(I_, 1) = B(I_, 1) * SCALE;
        }
        PROD = B(1, 1) * B(1, 2) + B(2, 1) * B(2, 2) + B(3, 1) * B(3, 2);
        B(1, 2) = B(1, 2) - PROD * B(1, 1);
        B(2, 2) = B(2, 2) - PROD * B(2, 1);
        B(3, 2) = B(3, 2) - PROD * B(3, 1);
        SUM = 0.0e0;
        for (I_ = 1; I_ <= 3; ++I_) {
            SUM = SUM + B(I_, 2) * B(I_, 2);
        }
        SCALE = 1.0e0 / std::sqrt(SUM);
        for (I_ = 1; I_ <= 3; ++I_) {
            B(I_, 2) = B(I_, 2) * SCALE;
        }
    }
    for (K = 1; K <= 2; ++K) {
        SUM = 0.0e0;
        for (I_ = 1; I_ <= 3; ++I_) {
            SUM = SUM + B(I_, K) * B(I_, K);
        }
        SCALE = 1.0e0 / std::sqrt(SUM);
        for (I_ = 1; I_ <= 3; ++I_) {
            B(I_, K) = B(I_, K) * SCALE;
        }
    }
    B(1, 3) = B(2, 1) * B(3, 2) - B(2, 2) * B(3, 1);
    B(2, 3) = B(1, 2) * B(3, 1) - B(1, 1) * B(3, 2);
    B(3, 3) = B(1, 1) * B(2, 2) - B(1, 2) * B(2, 1);
    for (I_ = 1; I_ <= 3; ++I_) {
        for (J = 1; J <= 3; ++J) {
            U(I_, J) = 0.0e0;
        }
    }
    for (K = 1; K <= 3; ++K) {
        for (I_ = 1; I_ <= 3; ++I_) {
            for (J = 1; J <= 3; ++J) {
                U(I_, J) = U(I_, J) + B(I_, K) * A(J, K);
            }
        }
    }
    for (I_ = 1; I_ <= NATOMS; ++I_) {
        TEMPX = 0.0e0;
        for (J = 1; J <= 3; ++J) {
            TEMPX = TEMPX + U(1, J) * X(J, I_);
        }
        TEMPY = 0.0e0;
        for (J = 1; J <= 3; ++J) {
            TEMPY = TEMPY + U(2, J) * X(J, I_);
        }
        TEMPZ = 0.0e0;
        for (J = 1; J <= 3; ++J) {
            TEMPZ = TEMPZ + U(3, J) * X(J, I_);
        }
        X(1, I_) = TEMPX;
        X(2, I_) = TEMPY;
        X(3, I_) = TEMPZ;
    }
    return;
}

void FITROT(double* __restrict__ YY_p, double* __restrict__ XX_p, i64& __restrict__ NATOMS, double* __restrict__ WT_p, double* __restrict__ U_p) {
    FArr<double, 2> YY(YY_p, 3, Dim(1, 0));
    FArr<double, 2> XX(XX_p, 3, Dim(1, 0));
    FArr<double, 1> WT(WT_p, Dim(1, 0));
    FArr<double, 2> U(U_p, 3, 3);
    double R_s[9];
    FArr<double, 2> R(R_s, 3, 3);
    double S_s[9];
    FArr<double, 2> S(S_s, 3, 3);
    double RR_s[9];
    FArr<double, 2> RR(RR_s, 3, 3);
    double CX_s[3];
    FArr<double, 1> CX(CX_s, 3);
    double CY_s[3];
    FArr<double, 1> CY(CY_s, 3);
    double A_s[9];
    FArr<double, 2> A(A_s, 3, 3);
    double B_s[9];
    FArr<double, 2> B(B_s, 3, 3);
    double E_s[10];
    FArr<double, 1> E(E_s, 10);
    double X_s[300];
    FArr<double, 2> X(X_s, 3, 100);
    double Y_s[300];
    FArr<double, 2> Y(Y_s, 3, 100);
    double EPS{};
    i64 I_{};
    i64 J{};
    double TWT{};
    i64 K{};
    double TEMP{};
    double SUM{};
    double SCALE{};
    double PROD{};
    EPS = 1.0e-15;
    for (I_ = 1; I_ <= NATOMS; ++I_) {
        for (J = 1; J <= 3; ++J) {
            X(J, I_) = XX(J, I_);
            Y(J, I_) = YY(J, I_);
        }
    }
    for (J = 1; J <= 3; ++J) {
        CX(J) = 0.0e0;
        CY(J) = 0.0e0;
    }
    TWT = 0.0e0;
    for (I_ = 1; I_ <= NATOMS; ++I_) {
        for (J = 1; J <= 3; ++J) {
            CX(J) = CX(J) + X(J, I_) * WT(I_);
            CY(J) = CY(J) + Y(J, I_) * WT(I_);
        }
        TWT = TWT + WT(I_);
    }
    for (I_ = 1; I_ <= 3; ++I_) {
        CX(I_) = CX(I_) / TWT;
        CY(I_) = CY(I_) / TWT;
    }
    for (I_ = 1; I_ <= NATOMS; ++I_) {
        for (J = 1; J <= 3; ++J) {
            X(J, I_) = X(J, I_) - CX(J);
            Y(J, I_) = Y(J, I_) - CY(J);
        }
    }
    for (J = 1; J <= 3; ++J) {
        for (K = 1; K <= 3; ++K) {
            R(J, K) = 0.0e0;
            S(J, K) = 0.0e0;
        }
    }
    for (I_ = 1; I_ <= NATOMS; ++I_) {
        for (J = 1; J <= 3; ++J) {
            for (K = 1; K <= 3; ++K) {
                R(J, K) = R(J, K) + WT(I_) * Y(J, I_) * X(K, I_);
                S(J, K) = S(J, K) + WT(I_) * X(J, I_) * X(K, I_);
            }
        }
    }
    for (J = 1; J <= 3; ++J) {
        for (K = 1; K <= 3; ++K) {
            RR(J, K) = 0.0e0;
            for (I_ = 1; I_ <= 3; ++I_) {
                RR(J, K) = RR(J, K) + R(I_, J) * R(I_, K);
            }
        }
    }
    DIAG(RR.ptr(), A.ptr(), E.ptr(), lv<i64>(3), lv<i64>(3));
    TEMP = E(1);
    E(1) = E(3);
    E(3) = TEMP;
    for (I_ = 1; I_ <= 3; ++I_) {
        TEMP = A(I_, 1);
        A(I_, 1) = A(I_, 3);
        A(I_, 3) = TEMP;
    }
    A(1, 3) = A(2, 1) * A(3, 2) - A(2, 2) * A(3, 1);
    A(2, 3) = A(1, 2) * A(3, 1) - A(1, 1) * A(3, 2);
    A(3, 3) = A(1, 1) * A(2, 2) - A(1, 2) * A(2, 1);
    for (K = 1; K <= 3; ++K) {
        for (I_ = 1; I_ <= 3; ++I_) {
            B(I_, K) = 0.0e0;
            for (J = 1; J <= 3; ++J) {
                B(I_, K) = B(I_, K) + R(I_, J) * A(J, K);
            }
        }
    }
    if (E(1) < EPS) {
        B(1, 1) = 1.0e0;
        B(2, 1) = 0.0e0;
        B(3, 1) = 0.0e0;
        B(1, 2) = 0.0e0;
        B(2, 2) = 1.0e0;
        B(3, 2) = 0.0e0;
        B(1, 3) = 0.0e0;
        B(2, 3) = 0.0e0;
        B(3, 3) = 1.0e0;
    } else if (E(2) < EPS) {
        B(1, 2) = 1.0e0;
        B(2, 2) = 3.14159e0;
        B(3, 2) = 2.0e0;
        SUM = 0.0e0;
        for (I_ = 1; I_ <= 3; ++I_) {
            SUM = SUM + B(I_, 1) * B(I_, 1);
        }
        SCALE = 1.0e0 / std::sqrt(SUM);
        for (I_ = 1; I_ <= 3; ++I_) {
            B(I_, 1) = B(I_, 1) * SCALE;
        }
        PROD = B(1, 1) * B(1, 2) + B(2, 1) * B(2, 2) + B(3, 1) * B(3, 2);
        B(1, 2) = B(1, 2) - PROD * B(1, 1);
        B(2, 2) = B(2, 2) - PROD * B(2, 1);
        B(3, 2) = B(3, 2) - PROD * B(3, 1);
        SUM = 0.0e0;
        for (I_ = 1; I_ <= 3; ++I_) {
            SUM = SUM + B(I_, 2) * B(I_, 2);
        }
        SCALE = 1.0e0 / std::sqrt(SUM);
        for (I_ = 1; I_ <= 3; ++I_) {
            B(I_, 2) = B(I_, 2) * SCALE;
        }
    }
    for (K = 1; K <= 2; ++K) {
        SUM = 0.0e0;
        for (I_ = 1; I_ <= 3; ++I_) {
            SUM = SUM + B(I_, K) * B(I_, K);
        }
        SCALE = 1.0e0 / std::sqrt(SUM);
        for (I_ = 1; I_ <= 3; ++I_) {
            B(I_, K) = B(I_, K) * SCALE;
        }
    }
    B(1, 3) = B(2, 1) * B(3, 2) - B(2, 2) * B(3, 1);
    B(2, 3) = B(1, 2) * B(3, 1) - B(1, 1) * B(3, 2);
    B(3, 3) = B(1, 1) * B(2, 2) - B(1, 2) * B(2, 1);
    for (I_ = 1; I_ <= 3; ++I_) {
        for (J = 1; J <= 3; ++J) {
            U(I_, J) = 0.0e0;
        }
    }
    for (K = 1; K <= 3; ++K) {
        for (I_ = 1; I_ <= 3; ++I_) {
            for (J = 1; J <= 3; ++J) {
                U(I_, J) = U(I_, J) + B(I_, K) * A(J, K);
            }
        }
    }
    return;
}

void INTGEOM(double* __restrict__ XYZ1_p, double* __restrict__ XYZ2_p, i64& __restrict__ IWT1, i64& __restrict__ IWT2, double* __restrict__ XYZTMP_p, i64& __restrict__ NATOMS) {
    FArr<double, 2> XYZ1(XYZ1_p, 3, Dim(1, 0));
    FArr<double, 2> XYZ2(XYZ2_p, 3, Dim(1, 0));
    FArr<double, 2> XYZTMP(XYZTMP_p, 3, Dim(1, 0));
    double RATIO{};
    i64 I_{};
    i64 J{};
    RATIO = double(IWT1) / double(IWT1 + IWT2);
    for (I_ = 1; I_ <= NATOMS; ++I_) {
        for (J = 1; J <= 3; ++J) {
            XYZTMP(J, I_) = XYZ1(J, I_) * RATIO + XYZ2(J, I_) * (1.0e0 - RATIO);
        }
    }
    return;
}
