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

// I/O units, control values, VB input processing and restart
// Translated from vb2000.f by tools/f2cpp (direct translation, Fortran names and
// semantics preserved).  Routines: IOVBINIT, GETIOUNIT, GETVBPATH, SETVBPATH, GETCTLVAL, INPUTVB, LOOKLMODX, VBGRPA, VBGAPARSER, INIGDM, ININDM, VBOSYM, LMOTRN, MOLTRAN, ORBTRN, IGUESS, RESTARD, RESTACOMP
#include "vb2000_decl.hpp"

#include <vector>

void IOVBINIT() {
    i64& IAO1E = cb_IOUNIT.IAO1E;
    i64& IAO2E = cb_IOUNIT.IAO2E;
    i64& IOHFORB = cb_IOUNIT.IOHFORB;
    i64& IOVBORB = cb_IOUNIT.IOVBORB;
    i64& IVBO2E = cb_IOUNIT.IVBO2E;
    i64& IOMAP = cb_IOUNIT.IOMAP;
    i64& IOHES = cb_IOUNIT.IOHES;
    i64& IOVBOLIB = cb_IOUNIT.IOVBOLIB;
    i64& IOENGI = cb_IOUNIT.IOENGI;
    i64& IOTEMP = cb_IOUNIT.IOTEMP;
    i64& IOTEMPA = cb_IOUNIT.IOTEMPA;
    i64& IOTEMPB = cb_IOUNIT.IOTEMPB;
    FStr VBPATH(cb_IOUNIT.VBPATH, 80);
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    IAO1E = 81;
    FUNIT(1).assign(lit("V81"));
    IAO2E = 82;
    FUNIT(2).assign(lit("V82"));
    IOHFORB = 83;
    FUNIT(3).assign(lit("V83"));
    IOVBORB = 84;
    FUNIT(4).assign(lit("V84"));
    IVBO2E = 85;
    FUNIT(5).assign(lit("V85"));
    IOTEMPA = 86;
    FUNIT(6).assign(lit("V86"));
    IOTEMPB = 87;
    FUNIT(7).assign(lit("V87"));
    IOHES = 88;
    FUNIT(8).assign(lit("V88"));
    IOVBOLIB = 89;
    FUNIT(9).assign(lit("V89"));
    IOENGI = 80;
    FUNIT(10).assign(lit("V80"));
    IOTEMP = 78;
    IOMAP = 79;
    return;
}

void GETIOUNIT(FStr IONAME, i64& __restrict__ IOUNIT) {
    i64& IAO1E = cb_IOUNIT.IAO1E;
    i64& IAO2E = cb_IOUNIT.IAO2E;
    i64& IOHFORB = cb_IOUNIT.IOHFORB;
    i64& IOVBORB = cb_IOUNIT.IOVBORB;
    i64& IVBO2E = cb_IOUNIT.IVBO2E;
    i64& IOMAP = cb_IOUNIT.IOMAP;
    i64& IOHES = cb_IOUNIT.IOHES;
    i64& IOVBOLIB = cb_IOUNIT.IOVBOLIB;
    i64& IOENGI = cb_IOUNIT.IOENGI;
    i64& IOTEMP = cb_IOUNIT.IOTEMP;
    i64& IOTEMPA = cb_IOUNIT.IOTEMPA;
    i64& IOTEMPB = cb_IOUNIT.IOTEMPB;
    FStr VBPATH(cb_IOUNIT.VBPATH, 80);
    if ((fcmp(IONAME, lit("IAO1E   ")) == 0)) IOUNIT = IAO1E;
    if ((fcmp(IONAME, lit("IAO2E   ")) == 0)) IOUNIT = IAO2E;
    if ((fcmp(IONAME, lit("IOHFORB ")) == 0)) IOUNIT = IOHFORB;
    if ((fcmp(IONAME, lit("IOVBORB ")) == 0)) IOUNIT = IOVBORB;
    if ((fcmp(IONAME, lit("IVBO2E  ")) == 0)) IOUNIT = IVBO2E;
    if ((fcmp(IONAME, lit("IOMAP   ")) == 0)) IOUNIT = IOMAP;
    if ((fcmp(IONAME, lit("IOHES   ")) == 0)) IOUNIT = IOHES;
    if ((fcmp(IONAME, lit("IOVBOLIB")) == 0)) IOUNIT = IOVBOLIB;
    if ((fcmp(IONAME, lit("IOENGI  ")) == 0)) IOUNIT = IOENGI;
    if ((fcmp(IONAME, lit("IOTEMP  ")) == 0)) IOUNIT = IOTEMP;
    if ((fcmp(IONAME, lit("IOTEMPA ")) == 0)) IOUNIT = IOTEMPA;
    if ((fcmp(IONAME, lit("IOTEMPB ")) == 0)) IOUNIT = IOTEMPB;
    return;
}

void GETVBPATH(FStr VBPATHA) {
    i64& IAO1E = cb_IOUNIT.IAO1E;
    i64& IAO2E = cb_IOUNIT.IAO2E;
    i64& IOHFORB = cb_IOUNIT.IOHFORB;
    i64& IOVBORB = cb_IOUNIT.IOVBORB;
    i64& IVBO2E = cb_IOUNIT.IVBO2E;
    i64& IOMAP = cb_IOUNIT.IOMAP;
    i64& IOHES = cb_IOUNIT.IOHES;
    i64& IOVBOLIB = cb_IOUNIT.IOVBOLIB;
    i64& IOENGI = cb_IOUNIT.IOENGI;
    i64& IOTEMP = cb_IOUNIT.IOTEMP;
    i64& IOTEMPA = cb_IOUNIT.IOTEMPA;
    i64& IOTEMPB = cb_IOUNIT.IOTEMPB;
    FStr VBPATH(cb_IOUNIT.VBPATH, 80);
    VBPATHA.assign(VBPATH);
    return;
}

void SETVBPATH(FStr VBPATHA) {
    i64& IAO1E = cb_IOUNIT.IAO1E;
    i64& IAO2E = cb_IOUNIT.IAO2E;
    i64& IOHFORB = cb_IOUNIT.IOHFORB;
    i64& IOVBORB = cb_IOUNIT.IOVBORB;
    i64& IVBO2E = cb_IOUNIT.IVBO2E;
    i64& IOMAP = cb_IOUNIT.IOMAP;
    i64& IOHES = cb_IOUNIT.IOHES;
    i64& IOVBOLIB = cb_IOUNIT.IOVBOLIB;
    i64& IOENGI = cb_IOUNIT.IOENGI;
    i64& IOTEMP = cb_IOUNIT.IOTEMP;
    i64& IOTEMPA = cb_IOUNIT.IOTEMPA;
    i64& IOTEMPB = cb_IOUNIT.IOTEMPB;
    FStr VBPATH(cb_IOUNIT.VBPATH, 80);
    VBPATH.assign(VBPATHA);
    return;
}

void GETCTLVAL(FStr CTLNAME, double& __restrict__ CTLVAL, i64& __restrict__ INTCTL) {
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
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    if ((fcmp(CTLNAME, lit("LCIONLY   ")) == 0)) {
        INTCTL = LCIONLY;
        return;
    }
    if ((fcmp(CTLNAME, lit("SPINDEN   ")) == 0)) {
        INTCTL = KEY(13);
        return;
    }
    if ((fcmp(CTLNAME, lit("DIIS      ")) == 0)) {
        INTCTL = KEY(14);
        return;
    }
    CTLVAL = 0.0e0;
    {
        Out iow_(IOUTVB, nullptr, nullptr);
        iow_ << lit("UNKNOWN CONTROL NAME = ");
        iow_ << CTLNAME;
    }
    ABORT0(lit("GETCTLVAL1"));
    return;
}

void INPUTVB(std::vector<double>& state, i64& __restrict__ MSIZE) {
    constexpr i64 MAXSHL = 500;
    constexpr i64 MAXPRM = 15;
    constexpr i64 MAXEXP = 4400;
    constexpr i64 MAXCEN = 200;
    constexpr i64 MAXBFN = 1350;
    constexpr i64 MAXCUB = 100;
    constexpr i64 MAXST1 = 120000L;
    constexpr i64 MAXNOB = 200;
    constexpr i64 MAXGRP = 49;
    constexpr i64 MAXBLL = 12500;
    constexpr i64 NEXTRA = 20;
    constexpr i64 MAXEXT = MAXBFN + NEXTRA;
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
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    FArr<double, 2> CHAMAX(cb_LMOCHA.CHAMAX, 4, 1000);
    FArr<i64, 2> MAXCHA(cb_LMOCHA.MAXCHA, 4, 1000);
    FArr<double, 1> CSTRUC(cb_CSTRUC.CSTRUC, 5000);
    FArr<i64, 1> ISTRUC(cb_CSTRUC.ISTRUC, 100);
    i64& NUMD = cb_DORF.NUMD;
    i64& NUMF = cb_DORF.NUMF;
    FArr<double, 1> VMO(cb_LMODAT.VMO, MAXBF2);
    FArr<double, 1> VLMO(cb_LMODAT.VLMO, MAXBF2);
    FArr<i64, 2> LMOLAB(cb_LMODAT.LMOLAB, 2, MAXBFN);
    FArr<i64, 2> LMOATM(cb_LMODAT.LMOATM, 5, MAXBFN);
    FArr<double, 1> PGM(cb_LMODAT.PGM, MAXNAB);
    FArr<double, 1> ENGLMO(cb_LMODAT.ENGLMO, MAXBFN);
    CArr<1> BONDLAB(cb_LMODAT.BONDLAB, 8, MAXBFN);
    FArr<i64, 2> MCLMO(cb_LMODAT.MCLMO, 5, 80);
    i64& LHFLAG = cb_LMODAT.LHFLAG;
    std::vector<double> scratch;
    FArr<double, 1> W(scratch.data(), Dim(1, 0));
    char BUFF_s[80];
    FStr BUFF(BUFF_s, 80);
    BUFF.fill();
    char WORD_s[80];
    FStr WORD(WORD_s, 80);
    WORD.fill();
    char VBPATH_s[80];
    FStr VBPATH(VBPATH_s, 80);
    VBPATH.fill();
    char VBTEMP_s[80];
    FStr VBTEMP(VBTEMP_s, 80);
    VBTEMP.fill();
    char BAS_s[80];
    FStr BAS(BAS_s, 80);
    BAS.fill();
    char DUMMY_s[12];
    FStr DUMMY(DUMMY_s, 12);
    DUMMY.fill();
    char BASTEMP_s[20];
    FStr BASTEMP(BASTEMP_s, 20);
    BASTEMP.fill();
    char MOLDENDAT_s[64];
    FStr MOLDENDAT(MOLDENDAT_s, 64);
    MOLDENDAT.fill();
    double EIG_s[1000];
    FArr<double, 1> EIG(EIG_s, 1000);
    i64 LMOGRP_s[1000];
    FArr<i64, 1> LMOGRP(LMOGRP_s, 1000);
    i64 NAOST_s[1000];
    FArr<i64, 1> NAOST(NAOST_s, 1000);
    i64 IOLVBO{};
    i64 IOENGI{};
    i64 IOVBORB{};
    i64 NSUBX{};
    i64 J{};
    i64 I_{};
    double CSPLIT{};
    i64 IOK{};
    i64 NMO{};
    i64 NBASISTEMP{};
    i64 NATOMTEMP{};
    i64 NSS{};
    i64 NVV{};
    i64 NFF{};
    i64 IOTEMP{};
    i64 IGMS{};
    i64 K{};
    i64 IAO1E{};
    i64 IOHFORB{};
    i64 NOCCORB{};
    i64 NOCC5V{};
    i64 NCORE{};
    i64 LPTALLX{};
    i64 NNAB{};
    i64 METOTAL{};
    i64 NSHBAS{};
    i64 NTMP{};
    i64 ICURSOR{};
    i64 LENW{};
    i64 LENBUF{};
    i64 ITYPE{};
    i64 IBTYPE{};
    i64 IORBINDEX{};
    i64 LMOMD{};
    i64 JJ{};
    i64 MELEK{};
    i64 MORBK{};
    i64 ICOVA{};
    double RAT1{};
    i64 NORBT{};
    i64 NVIRX{};
    i64 IJ{};
    i64 NROTPAIR{};
    i64 NR1{};
    i64 NR2{};
    i64 NR3{};
    i64 NOB{};
    i64 NST{};
    i64 MSQ{};
    i64 MSIZE1{};
    static const char FMT_101[] = "(/,' VBO LIB NOT AVAILABLE FOR BASIS SET ',A80)";
    static const char FMT_102[] = "(' ALL FUNCTIONALITY RELATED TO LIB VBO WILL BE DISABLED')";
    static const char FMT_104[] = "(/,' VBO LIB IS: ',A80)";
    static const char FMT_106[] = "(' LMO# =',I2,' GROUP# =',I2)";
    static const char FMT_1000[] = "(/'      GENERAL CONTROLS ($GENCTL)'        /1X,38(1H=)/' Number of electron groups       =',I5                   /' Maximum macro-iterations        =',I5                   /' Energy threshold           = 10**(-',I2,')',                   /' Restart calculation(0/1/2)      =',I5)";
    static const char FMT_1005[] = "(' Group#                  ',I4,20I3)";
    static const char FMT_1010[] = "(' Num. of electrons       ',I4,20I3)";
    static const char FMT_1020[] = "(' Num. of spins           ',I4,20I3)";
    static const char FMT_1030[] = "(' Num. of orbitals        ',I4,20I3)";
    static const char FMT_1040[] = "(' Method#                 ',I4,20I3)";
    IOCtl io_;
    DUMMY.assign(lit("            "));
    ICON = 3;
    NEPS = 6;
    IMACRO = 12;
    IOLVBO = 0;
    BASTEMP.assign(lit("                    "));
    GETIOUNIT(lit("IOENGI  "), IOENGI);
    GETIOUNIT(lit("IOVBORB "), IOVBORB);
    f_rewind(IOVBORB);
    if (IPNT > 1) {
        {
            UIn ior_(IOVBORB, -1, nullptr);
            ior_ >> NSUBX;
            ior_ >> J;
            { i64 hi80_ = NSUBX;
            for (I_ = 1; I_ <= hi80_; ++I_) {
                ior_ >> MELE(I_);
            }
            }
            { i64 hi81_ = NSUBX;
            for (I_ = 1; I_ <= hi81_; ++I_) {
                ior_ >> MLORBIT(I_);
            }
            }
            { i64 hi82_ = NSUBX;
            for (I_ = 1; I_ <= hi82_; ++I_) {
                ior_ >> METHOD(I_);
            }
            }
        }
        for (I_ = 1; I_ <= NSUBX; ++I_) {
            if (METHOD(I_) == 1) MELE(I_) = MLORBIT(I_) * 2;
        }
        f_rewind(IOVBORB);
        goto L999;
    }
    GETVBPATH(VBPATH);
    CSPLIT = 0.15e0;
    if (MROT < 0) MROT = 1;
    LOCTOR(IOENGI, lit("$SPLITRATIO").p, lv<i64>(10), IOK, lv<i64>(0));
    if (IOK >= 1) {
        io_ = IOCtl();
        {
            In ior_(IOENGI, nullptr, &io_);
            ior_ >> CSPLIT;
        }
        if (io_.err) goto L9991;
    }
    for (I_ = 1; I_ <= 5000; ++I_) {
        CSTRUC(I_) = 1.0e0;
    }
    f_rewind(IOVBORB);
    if (LPTALL == 1) {
        {
            Out iow_(IOUTVB, lit("(/,\"                    PARAMETER LIMIT VALUES\")"), nullptr);
        }
        {
            Out iow_(IOUTVB, lit("(\" Max. no. of atoms                    MAXCEN =\",I7)"), nullptr);
            iow_ << MAXCEN;
        }
        {
            Out iow_(IOUTVB, lit("(\" Max. no. of basis functions          MAXBFN =\",I7)"), nullptr);
            iow_ << MAXBFN;
        }
        {
            Out iow_(IOUTVB, lit("(\" Max. no. of shells                   MAXSHL =\",I7)"), nullptr);
            iow_ << MAXSHL;
        }
        {
            Out iow_(IOUTVB, lit("(\" Max. no. of total primitives         MAXEXP =\",I7)"), nullptr);
            iow_ << MAXEXP;
        }
        {
            Out iow_(IOUTVB, lit("(\" Max. no. of primitives per orbital   MAXPRM =\",I7)"), nullptr);
            iow_ << MAXPRM;
        }
        {
            Out iow_(IOUTVB, lit("(\" Max. no. of atoms * no. of orbitals  MAXNAB =\",I7)"), nullptr);
            iow_ << MAXNAB;
        }
        {
            Out iow_(IOUTVB, lit("(\" Increase max basis set size by       NEXTRA =\",I7)"), nullptr);
            iow_ << NEXTRA;
        }
        {
            Out iow_(IOUTVB, lit("(\" Max. size for Rumer data             MAXST1 =\",I7)"), nullptr);
            iow_ << MAXST1;
        }
        {
            Out iow_(IOUTVB, lit("(\" Max. no. of orbitals in group        MAXNOB =\",I7)"), nullptr);
            iow_ << MAXNOB;
        }
        {
            Out iow_(IOUTVB, lit("(\" Max. no. of CUBE orbitals            MAXCUB =\",I7)"), nullptr);
            iow_ << MAXCUB;
        }
        {
            Out iow_(IOUTVB, lit("(\" Max. no. of groups                   MAXGRP =\",I7)"), nullptr);
            iow_ << MAXGRP;
        }
        {
            Out iow_(IOUTVB, lit("(\" BRILLMASK array sizes                MAXBLL =\",I7)"), nullptr);
            iow_ << MAXBLL;
        }
    }
    if (NBASIS >= MAXBFN) SIZEABT(NBASIS, lv<i64>(MAXBFN), lit("BASIS SIZE  "), lit("MAXBFN"), IOUTVB, lv<lgc>(1));
    for (I_ = 1; I_ <= NBASIS; ++I_) {
        BONDLAB(I_).assign(lit("        "));
    }
    NMO = (NELE + 1) / 2;
    if (MTHEORY == 1) IRESTART = -1;
    f_rewind(IOVBORB);
    GETIOUNIT(lit("IOVBORB "), IOVBORB);
    if (IRESTART >= 1) {
        f_rewind(IOVBORB);
        {
            UIn ior_(IOVBORB, -1, nullptr);
        }
        io_ = IOCtl();
        {
            UIn ior_(IOVBORB, -1, &io_);
            ior_ >> NBASISTEMP;
            ior_ >> NATOMTEMP;
        }
        if (io_.end) goto L100;
        if (io_.err) goto L100;
        if (NBASISTEMP != NBASIS || NATOMTEMP != NATOM) goto L100;
        goto L201;
        L100:;
        IRESTART = 0;
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit("THE RESTART FILE IS WRONG!");
        }
        L201:;
    }
    NSS = 1;
    NVV = NSS + NBASIS * (NBASIS + 1) / 2;
    NFF = NVV + NBASIS * NBASIS;
    NAOST(1) = 1;
    for (I_ = 1; I_ <= NATOM; ++I_) {
        NAOST(I_ + 1) = NAOST(I_) + NATBAS(I_);
    }
    INIMOLTOPOL();
    GETIOUNIT(lit("IOTEMP  "), IOTEMP);
    IOLVBO = IOTEMP;
    NUMD = 1;
    NUMF = 1;
    IGMS = 1;
    if (IGMS == 2) goto L137;
    LOCTOR(IOENGI, lit("$NEWLIB").p, lv<i64>(7), IOK, lv<i64>(0));
    if (IOK == 1) {
        BAS.assign(BASTEMP);
        {
            In ior_(IOENGI, lit("(A20)"), nullptr);
            ior_ >> BASTEMP;
        }
        for (I_ = 1; I_ <= 12; ++I_) {
            if ((fcmp(sub(BASTEMP, I_, I_), lit(" ")) != 0)) goto L138;
        }
        L138:;
        sub(BAS, 1, 20 - I_ + 1).assign(sub(BASTEMP, I_, 20));
        K = 20;
        {
            Out iow_(IOUTVB, lit("(/,\" $NEWLIB CHANGING VBOLIB BASIS TO: \",    A20)"), nullptr);
            iow_ << BAS;
        }
        if ((fcmp(BAS, lit("MIDI                ")) == 0)) goto L137;
        if ((fcmp(BAS, lit("6-311G              ")) == 0)) goto L137;
        if ((fcmp(BAS, lit("CCPVQZ              ")) == 0)) goto L137;
        if ((fcmp(BAS, lit("CCPVDZ              ")) == 0)) goto L137;
        if ((fcmp(BAS, lit("CCPVTZ              ")) == 0)) goto L137;
        if ((fcmp(BAS, lit("AUG-CC-PVQZ         ")) == 0)) goto L137;
        if ((fcmp(BAS, lit("AUG-CC-PVTZ         ")) == 0)) goto L137;
        if ((fcmp(BAS, lit("TZVP                ")) == 0)) goto L137;
        if ((fcmp(BAS, lit("STO-nG              ")) == 0)) goto L137;
        if ((fcmp(BAS, lit("D95                 ")) == 0)) goto L137;
        if ((fcmp(BAS, lit("MIDIX               ")) == 0)) goto L137;
        if ((fcmp(BAS, lit("3-21G               ")) == 0)) goto L137;
        if ((fcmp(BAS, lit("3-21GSTAR           ")) == 0)) goto L137;
        if ((fcmp(BAS, lit("6-31G               ")) == 0)) goto L137;
        if ((fcmp(BAS, lit("6-31G2STAR          ")) == 0)) goto L137;
        if ((fcmp(BAS, lit("6-31GSTAR           ")) == 0)) goto L137;
        if ((fcmp(BAS, lit("6-31PGSTAR          ")) == 0)) goto L137;
        if ((fcmp(BAS, lit("6-31PPG2STAR        ")) == 0)) goto L137;
        if ((fcmp(BAS, lit("AUG-CC-PVDZ         ")) == 0)) goto L137;
        {
            Out iow_(IOUTVB, FMT_101, nullptr);
            iow_ << BAS;
        }
        {
            Out iow_(IOUTVB, FMT_102, nullptr);
        }
        IOLVBO = 0;
        goto L137;
    }
    if ((fcmp(BASNAME, lit("D95")) == 0)) {
        BAS.assign(lit("D95"));
        K = 3;
    } else if ((fcmp(BASNAME, lit("MIDIX")) == 0) || (fcmp(BASNAME, lit("MIDI!")) == 0)) {
        BAS.assign(lit("MIDIX"));
        K = 5;
    } else if ((fcmp(BASNAME, lit("STO-3G")) == 0) || (fcmp(BASNAME, lit("STO-4G")) == 0) || (fcmp(BASNAME, lit("STO-6G")) == 0) || (fcmp(BASNAME, lit("GENNG")) == 0)) {
        BAS.assign(lit("STO-nG"));
        K = 6;
    } else if ((fcmp(BASNAME, lit("3-21G")) == 0)) {
        BAS.assign(lit("3-21G"));
        K = 5;
    } else if ((fcmp(BASNAME, lit("3-21GSTAR")) == 0) || (fcmp(BASNAME, lit("3-21G*")) == 0)) {
        BAS.assign(lit("3-21GSTAR"));
        K = 9;
    } else if ((fcmp(BASNAME, lit("6-31G")) == 0)) {
        BAS.assign(lit("6-31G"));
        K = 5;
    } else if ((fcmp(BASNAME, lit("6-31G*")) == 0) || (fcmp(BASNAME, lit("6-31GSTAR")) == 0) || (fcmp(BASNAME, lit("6-31G(D)")) == 0)) {
        BAS.assign(lit("6-31GSTAR"));
        K = 9;
    } else if ((fcmp(BASNAME, lit("6-31G2STAR")) == 0) || (fcmp(BASNAME, lit("6-31G**")) == 0) || (fcmp(BASNAME, lit("6-31G(DP)")) == 0)) {
        BAS.assign(lit("6-31G2STAR"));
        K = 10;
    } else if ((fcmp(BASNAME, lit("6-31PGSTAR")) == 0) || (fcmp(BASNAME, lit("6-31+G*")) == 0) || (fcmp(BASNAME, lit("6-3+G(D)")) == 0)) {
        BAS.assign(lit("6-31PGSTAR"));
        K = 10;
    } else if ((fcmp(BASNAME, lit("6-31PPG2STAR")) == 0) || (fcmp(BASNAME, lit("6-31++G**")) == 0) || (fcmp(BASNAME, lit("6-31++G(DP)")) == 0)) {
        BAS.assign(lit("6-31PPG2STAR"));
        K = 12;
    } else if ((fcmp(sub(BASNAME, 1, 5), lit("6-31G")) == 0)) {
        BAS.assign(lit("6-31G"));
        K = 5;
    } else if ((fcmp(sub(BASNAME, 1, 6), lit("6-311G")) == 0)) {
        BAS.assign(lit("6-311G"));
        K = 6;
    } else if ((fcmp(BASNAME, lit("TZVP")) == 0)) {
        BAS.assign(lit("TZVP"));
        K = 4;
    } else if ((fcmp(BASNAME, lit("CC-PVDZ")) == 0) || (fcmp(BASNAME, lit("CCPVDZ")) == 0)) {
        BAS.assign(lit("CCPVDZ"));
        K = 6;
    } else if ((fcmp(BASNAME, lit("AUG-CC-PVDZ")) == 0)) {
        BAS.assign(lit("AUG-CC-PVDZ"));
        K = 11;
    } else {
        {
            Out iow_(IOUTVB, FMT_101, nullptr);
            iow_ << BASNAME;
        }
        {
            Out iow_(IOUTVB, FMT_102, nullptr);
        }
        IOLVBO = 0;
    }
    L137:;
    if (IOLVBO != 0) {
        PATHST(VBTEMP, VBPATH, lit("/VBOLIB/VBOLIB  "), BAS, K);
        {
            Out iow_(IOUTVB, FMT_104, nullptr);
            iow_ << VBTEMP;
        }
        io_ = IOCtl();
        f_open(IOLVBO, OpenSpec().file(VBTEMP).status(lit("OLD")), &io_);
        if (io_.err) goto L135;
        LOCTOR(IOENGI, lit("$LSTVBOLIB").p, lv<i64>(10), IOK, lv<i64>(0));
        if (IOK == 1) {
            {
                Out iow_(IOUTVB, lit("(/,\" LISTING VBOLIB \",80A,/)"), nullptr);
                iow_ << VBTEMP;
            }
            L1:;
            io_ = IOCtl();
            {
                In ior_(IOLVBO, lit("(80A)"), &io_);
                ior_ >> BUFF;
            }
            if (io_.end) goto L2;
            {
                Out iow_(IOUTVB, lit("(80A)"), nullptr);
                iow_ << BUFF;
            }
            goto L1;
            L2:;
            f_rewind(IOLVBO);
            {
                Out iow_(IOUTVB, lit("(\" END OF VBOLIB \")"), nullptr);
            }
        }
        goto L136;
        L135:;
        IOLVBO = 0;
        {
            Out iow_(IOUTVB, FMT_101, nullptr);
            iow_ << BAS;
        }
        {
            Out iow_(IOUTVB, FMT_102, nullptr);
        }
    }
    L136:;
    GETIOUNIT(lit("IAO1E   "), IAO1E);
    GETIOUNIT(lit("IOHFORB "), IOHFORB);
    // Overlap, orbitals and localization work; sized for CHALMO/CANLMO (six NBASIS^2 blocks).
    scratch.assign(static_cast<size_t>(NFF - 1 + 6 * NBASIS * NBASIS), 0.0);
    W = FArr<double, 1>(scratch.data(), Dim(1, 0));
    READ1E(&W(NSS), &W(NVV));
    IMOLDEN = 0;
    LOCTOR(IOENGI, lit("$READMOLDEN").p, lv<i64>(11), IMOLDEN, lv<i64>(0));
    if (IMOLDEN == 1) {
        {
            In ior_(IOENGI, nullptr, nullptr);
            ior_ >> MOLDENDAT;
        }
        USEMOLDEN(MOLDENDAT, lv<i64>(4), IOHFORB, lv<i64>(0));
    }
    RDMORB(IOHFORB, &W(NVV), EIG.ptr(), NBASIS);
    NOCCORB = (NELE - NSPIN) / 2 + NSPIN;
    f_rewind(IOENGI);
    NOCC5V = NOCCORB + 5;
    if (NOCC5V > NBASIS) NOCC5V = NBASIS;
    if (IMOLDEN == 1 && LPTALL == 1 && IPNT <= 1) MPRINT(&W(NVV), EIG.ptr(), NBASIS, NOCC5V, lv<i64>(7), BFLABE.ptr(), DUMMY.p);
    NCORE = NOCCORB;
    LPTALLX = LPTALL;
    if (IRESTART < 1) LPTALLX = 0;
    CHALMO(NBASIS, NCORE, NATOM, NATBAS.ptr(), BFLABE.ptr(), &W(NVV), &W(NSS), PGM.ptr(), &W(NFF), EIG.ptr(), CHAMAX.ptr(), MAXCHA.ptr(), CSPLIT, LPTALLX);
    LMOLGN(NATOM, NBASIS, NATNUM.ptr(), XYZ.ptr(), NATBAS.ptr(), BFLABE.ptr(), &W(NVV), IOENGI);
    for (I_ = 1; I_ <= NCORE; ++I_) {
        ENGLMO(I_) = EIG(I_);
    }
    if (IRESTART < 1) {
        CANLMO(&W(NVV), &W(NSS), NCORE, NBASIS, CHAMAX.ptr(), MAXCHA.ptr(), &W(NFF), NATBAS.ptr(), CSPLIT, BFLABE.ptr(), NAOST.ptr(), IOLVBO, IOENGI, LPTALL);
    }
    for (I_ = 1; I_ <= NBASIS * NCORE; ++I_) {
        VLMO(I_) = W(NVV - 1 + I_);
    }
    RDMORB(IOHFORB, VMO.ptr(), EIG.ptr(), NBASIS);
    NNAB = NATOM * NBASIS;
    if (NNAB >= MAXNAB) SIZEABT(NNAB, lv<i64>(MAXNAB), lit("NATOM*NBASIS"), lit("MAXNAB"), IOUTVB, lv<lgc>(1));
    if (MELE(2) > NELE) {
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit("THE VB GROUP HAS ");
            iow_ << MELE(2);
            iow_ << lit(" ELECTRON(S)");
        }
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit("AND THE MOLECULE HAS ONLY ");
            iow_ << NELE;
            iow_ << lit(" ELECTRON(S)");
        }
        ABORT0(lit("INPUTVB03 "));
    }
    if (1 < MTHEORY && MTHEORY < 6) {
        if (MELE(2) == NELE) {
            NSUB = 1;
            MELE(1) = MELE(2);
            MLORBIT(1) = MLORBIT(2);
            METHOD(1) = METHOD(2);
        } else {
            NSUB = 2;
            MELE(1) = NELE - MELE(2);
            MLORBIT(1) = MELE(1) / 2;
            METHOD(1) = 1;
        }
    }
    if (MTHEORY >= 8) {
        NSUB = 1;
    }
    if (MTHEORY == 7) {
        METOTAL = 0;
        for (I_ = 2; I_ <= NGPF; ++I_) {
            METOTAL = METOTAL + MELE(I_);
        }
        if (METOTAL == NELE) {
            NSUB = NGPF - 1;
            for (I_ = 1; I_ <= NGPF - 1; ++I_) {
                MELE(I_) = MELE(I_ + 1);
                MLORBIT(I_) = MLORBIT(I_ + 1);
                METHOD(I_) = METHOD(I_ + 1);
            }
        } else {
            NSUB = NGPF;
            MELE(1) = NELE - METOTAL;
            MLORBIT(1) = MELE(1) / 2;
            METHOD(1) = 1;
        }
    }
    if (MTHEORY == 6) {
        NSUB = NGPF;
        for (I_ = 2; I_ <= NSUB; ++I_) {
            MELE(I_) = 2;
            METHOD(I_) = 2;
        }
        MELE(1) = NELE - 2 * (NSUB - 1);
        METHOD(1) = 1;
        MLORBIT(1) = MELE(1) / 2;
    }
    if (MTHEORY != 6) goto L110;
    LOCTOR(IOENGI, lit("$GENCTL").p, lv<i64>(7), IOK, lv<i64>(1));
    if (IOK == 0) {
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit("WARNING: GENCTL IS MISSING, GVB IS ASSUMED");
        }
    } else {
        io_ = IOCtl();
        {
            In ior_(IOENGI, nullptr, &io_);
            { i64 hi83_ = NSUB;
            for (I_ = 1; I_ <= hi83_; ++I_) {
                ior_ >> MELE(I_);
            }
            }
        }
        if (io_.err) goto L9992;
        io_ = IOCtl();
        {
            In ior_(IOENGI, nullptr, &io_);
            { i64 hi84_ = NSUB;
            for (I_ = 1; I_ <= hi84_; ++I_) {
                ior_ >> METHOD(I_);
            }
            }
        }
        if (io_.err) goto L9993;
        for (I_ = 1; I_ <= NSUB; ++I_) {
            if (METHOD(I_) == 1) MLORBIT(I_) = MELE(I_) / 2;
        }
    }
    L110:;
    if (KEY(15) == 1) {
        COUNTNSP(NBASIS, BFLABE.ptr(), NSHBAS);
        if (NSHBAS > 0) {
            NSUB = NSUB + 1;
            METHOD(NSUB) = 99;
            MLORBIT(NSUB) = NSHBAS;
            MNORBIT(NSUB) = NSHBAS;
            MELE(NSUB) = 0;
        }
    }
    for (I_ = 1; I_ <= NSUB; ++I_) {
        MSPIN(I_) = 0;
    }
    if (MELE(NSUB) > 0) MSPIN(NSUB) = NSPIN;
    if (MELE(NSUB) == 0) MSPIN(NSUB - 1) = NSPIN;
    for (I_ = 1; I_ <= NCORE; ++I_) {
        LMOGRP(I_) = 1;
    }
    for (I_ = NCORE + 1; I_ <= NBASIS; ++I_) {
        LMOGRP(I_) = 0;
    }
    NTMP = NCORE;
    for (I_ = NSUB; I_ >= 1; --I_) {
        { const i64 hi85_ = (MELE(I_) + MSPIN(I_)) / 2;
          for (J = 1; J <= hi85_; ++J) {
            if (NTMP <= 0) ABORT0(lit("INPUTVBTMP"));
            LMOGRP(NTMP) = I_;
            NTMP = NTMP - 1;
        }
        }
    }
    LOCTOR(IOENGI, lit("$LMOGROUP").p, lv<i64>(9), IOK, lv<i64>(0));
    if (IOK == 1) {
        L120:;
        io_ = IOCtl();
        {
            In ior_(IOENGI, lit("(A80)"), &io_);
            ior_ >> BUFF;
        }
        if (io_.end) goto L125;
        if (io_.err) goto L125;
        CONVCASE(BUFF, lv<i64>(80), lv<i64>(1));
        ICURSOR = 1;
        LENW = 0;
        LENBUF = 80;
        I_ = 0;
        J = 0;
        K = 0;
        ITYPE = 0;
        WORD.assign(lit(" "));
        READWDM(BUFF.p, WORD.p, LENW, ICURSOR, LENBUF);
        if ((fcmp(WORD, lit("BOND")) == 0)) {
            READNUM(BUFF.p, I_, LENW, ICURSOR, LENBUF);
            READNUM(BUFF.p, J, LENW, ICURSOR, LENBUF);
            READNUM(BUFF.p, K, LENW, ICURSOR, LENBUF);
            READNUM(BUFF.p, ITYPE, LENW, ICURSOR, LENBUF);
            if (I_ == 0 || J == 0 || K == 0) ABORT0(lit("INPUTVBIJK"));
            IBTYPE = ITYPE + 1;
            LOOKLMODX(I_, J, IBTYPE, LMOLAB.ptr(), NMO, IORBINDEX);
            if (IORBINDEX > 0) {
                LMOGRP(IORBINDEX) = K;
            } else {
                {
                    Out iow_(IOUTVB, nullptr, nullptr);
                    iow_ << lit("Invalid bond specification, discard it");
                }
            }
            goto L120;
        } else if ((fcmp(WORD, lit("LMO")) == 0)) {
            READNUM(BUFF.p, I_, LENW, ICURSOR, LENBUF);
            READNUM(BUFF.p, K, LENW, ICURSOR, LENBUF);
            if (I_ == 0 || K == 0) ABORT0(lit("INPUTVBIK "));
            LMOGRP(I_) = K;
            goto L120;
        } else {
            goto L125;
        }
    }
    L125:;
    VBGRPA(IOENGI, LMOGRP.ptr(), LMOLAB.ptr(), NMO);
    LOCTOR(IOENGI, lit("$LMOGRPMOD").p, lv<i64>(10), IOK, lv<i64>(0));
    if (IOK == 1) {
        {
            In ior_(IOENGI, nullptr, nullptr);
            ior_ >> LMOMD;
        }
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit("MODIFICATION OF LMO GROUP ASSIGNMENT:");
        }
        for (JJ = 1; JJ <= LMOMD; ++JJ) {
            io_ = IOCtl();
            {
                In ior_(IOENGI, nullptr, &io_);
                ior_ >> IORBINDEX;
                ior_ >> LMOGRP(IORBINDEX);
            }
            if (io_.err) goto L9994;
            {
                Out iow_(IOUTVB, FMT_106, nullptr);
                iow_ << IORBINDEX;
                iow_ << LMOGRP(IORBINDEX);
            }
        }
    }
    for (K = 1; K <= NSUB; ++K) {
        MELEK = 0;
        MORBK = 0;
        for (I_ = 1; I_ <= NCORE; ++I_) {
            if (LMOGRP(I_) == K) {
                ICOVA = 0;
                RAT1 = f_abs(CHAMAX(2, I_) / CHAMAX(1, I_));
                if (RAT1 > CSPLIT) ICOVA = 1;
                MELEK = MELEK + 2;
                MORBK = MORBK + 1;
                if (METHOD(K) > 1 && ICOVA == 1) MORBK = MORBK + 1;
            }
        }
        if (METHOD(K) == 2 && MTHEORY < 7) {
            MLORBIT(K) = MORBK;
        }
        if (MELEK != MELE(K)) {
            {
                Out iow_(IOUTVB, nullptr, nullptr);
                iow_ << lit("WARNING: MELEK != MELE(K)");
            }
        }
    }
    LOCTOR(IOENGI, lit("$GRPDIM").p, lv<i64>(7), IOK, lv<i64>(0));
    NSUBX = NSUB;
    if (MELE(NSUB) == 0) NSUBX = NSUB - 1;
    if (IOK == 1) {
        io_ = IOCtl();
        {
            In ior_(IOENGI, nullptr, &io_);
            { i64 hi86_ = NSUBX;
            for (K = 1; K <= hi86_; ++K) {
                ior_ >> MLORBIT(K);
            }
            }
        }
        if (io_.err) goto L9995;
    }
    L999:;
    LOCTOR(IOENGI, lit("$MACROITER").p, lv<i64>(10), IOK, lv<i64>(0));
    if (IOK == 0) LOCTOR(IOENGI, lit("$MACROITERA").p, lv<i64>(11), IOK, lv<i64>(0));
    if (IOK == 1) {
        io_ = IOCtl();
        {
            In ior_(IOENGI, nullptr, &io_);
            ior_ >> IMACRO;
        }
        if (io_.err) goto L9996;
    }
    LOCTOR(IOENGI, lit("$FROZEN").p, lv<i64>(7), IOK, lv<i64>(0));
    if (IOK == 1) {
        {
            In ior_(IOENGI, nullptr, nullptr);
            ior_ >> LFROZN;
        }
    }
    LOCTOR(IOENGI, lit("$CIONLY").p, lv<i64>(7), IOK, lv<i64>(0));
    if (IOK == 1) {
        {
            In ior_(IOENGI, nullptr, nullptr);
            ior_ >> LCIONLY;
        }
    }
    LOCTOR(IOENGI, lit("$NOBIAS").p, lv<i64>(7), IOK, lv<i64>(0));
    if (IOK == 1) {
        {
            In ior_(IOENGI, nullptr, nullptr);
            ior_ >> NOBIAS;
        }
    }
    LOCTOR(IOENGI, lit("$ROTATION").p, lv<i64>(9), IOK, lv<i64>(0));
    if (IOK == 1) {
        io_ = IOCtl();
        {
            In ior_(IOENGI, nullptr, &io_);
            ior_ >> MROT;
        }
        if (io_.err) goto L9997;
    }
    LOCTOR(IOENGI, lit("$ECONV").p, lv<i64>(6), IOK, lv<i64>(0));
    if (IOK == 1) {
        io_ = IOCtl();
        {
            In ior_(IOENGI, nullptr, &io_);
            ior_ >> NEPS;
        }
        if (io_.err) goto L9998;
    }
    LOCTOR(IOENGI, lit("$HYBRID").p, lv<i64>(7), IOK, lv<i64>(0));
    if (IOK == 1) {
        {
            In ior_(IOENGI, nullptr, nullptr);
            ior_ >> LHYBRD;
        }
    }
    LOCTOR(IOENGI, lit("$PRINTALL").p, lv<i64>(9), IOK, lv<i64>(0));
    if (IOK == 1) {
        {
            In ior_(IOENGI, nullptr, nullptr);
            ior_ >> LPTALL;
        }
    }
    for (I_ = 1; I_ <= NSUB; ++I_) {
        MNORBIT(I_) = MLORBIT(I_);
    }
    NORBT = 0;
    for (I_ = 1; I_ <= NSUB; ++I_) {
        NORBT = NORBT + MLORBIT(I_);
    }
    NVIRX = NBASIS - NORBT;
    for (I_ = 1; I_ <= NSUB * (NSUB + 1) / 2; ++I_) {
        NOTROT(I_) = 0;
    }
    for (I_ = 1; I_ <= NSUB; ++I_) {
        if (METHOD(I_) != 1) {
            MWIN(I_) = MLORBIT(I_);
        } else {
            IJ = NSUB * (NSUB - 1) / 2 + I_;
            MWIN(I_) = MLORBIT(I_) + NVIRX;
            NOTROT(IJ) = 1;
        }
    }
    IJ = 0;
    for (I_ = 1; I_ <= NSUB; ++I_) {
        for (J = 1; J <= I_ - 1; ++J) {
            IJ = IJ + 1;
            if ((METHOD(I_) == 1 || METHOD(J) == 1) && LFROZN == 1) NOTROT(IJ) = 1;
        }
    }
    IJ = 0;
    for (I_ = 1; I_ <= NSUB; ++I_) {
        for (J = 1; J <= I_ - 1; ++J) {
            IJ = IJ + 1;
            if (MELE(I_) == 0 || MELE(J) == 0) NOTROT(IJ) = 1;
            if (MELE(I_) == 0) {
                NOTROT(IJ00(I_, NSUB)) = 1;
            }
        }
    }
    LOCTOR(IOENGI, lit("$NOTROT").p, lv<i64>(7), IOK, lv<i64>(0));
    if (IOK == 1) {
        io_ = IOCtl();
        {
            In ior_(IOENGI, nullptr, &io_);
            ior_ >> NROTPAIR;
        }
        if (io_.err) goto L9999;
        for (I_ = 1; I_ <= NROTPAIR; ++I_) {
            io_ = IOCtl();
            {
                In ior_(IOENGI, nullptr, &io_);
                ior_ >> NR1;
                ior_ >> NR2;
            }
            if (io_.err) goto L9999;
            if (NR1 != NR2) {
                NR3 = NR2;
                if (NR1 > NR2) {
                    NR3 = NR1;
                    NR1 = NR2;
                }
                NOTROT(IJ00(NR1, lv<i64>(NR3 - 1))) = 1;
            }
        }
    }
    if (NSPIN == 0 && (NELE / 2) * 2 != NELE) {
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit("THE NUMBER OF ELECTRONS AND THE MULTIPLICITY IS");
        }
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit("INCONSISTANT");
        }
        ABORT0(lit("INPUTVB04 "));
    }
    NOB = 0;
    NST = 0;
    { const i64 hi87_ = NSUB;
      for (K = 1; K <= hi87_; ++K) {
        NST = NST + MSPIN(K);
        if (METHOD(K) == 1 && MELE(K) != MLORBIT(K) * 2) {
            {
                Out iow_(IOUTVB, nullptr, nullptr);
                iow_ << lit("K,MELE(K),MLORBIT(K) =");
                iow_ << K;
                iow_ << MELE(K);
                iow_ << MLORBIT(K);
            }
        }
        if (MELE(K) > MLORBIT(K) * 2) {
            {
                Out iow_(IOUTVB, nullptr, nullptr);
                iow_ << lit("THE NUMBER OF ELECTRONS IS MORE THAN THE DOUBLE OF ");
            }
            {
                Out iow_(IOUTVB, nullptr, nullptr);
                iow_ << lit("THE NUMBER OF ORBITALS IN THIS GROUP");
            }
            {
                Out iow_(IOUTVB, nullptr, nullptr);
                iow_ << lit("K,MELE(K),MLORBIT(K) = ");
                iow_ << K;
                iow_ << MELE(K);
                iow_ << MLORBIT(K);
            }
            ABORT0(lit("INPUTVB06 "));
        }
        for (I_ = 1; I_ <= MLORBIT(K); ++I_) {
            NOB = NOB + 1;
            if (METHOD(K) == 1) {
                NOCC(NOB) = 2;
            } else {
                NOCC(NOB) = 1;
            }
            IBASIS(NOB) = K;
        }
    }
    }
    if (NST != NSPIN) ABORT0(lit("INPUTVB07 "));
    for (I_ = NOB + 1; I_ <= NBASIS + NEXTRA; ++I_) {
        IBASIS(I_) = 0;
        NOCC(I_) = 0;
    }
    SCANVBO(NSUB, MLORBIT.ptr());
    NAOBAS = 1;
    LAOBAS = NAOBAS + (NEXTRA + NBASIS) * NBASIS;
    NOCBAS = LAOBAS + NBASIS * NBASIS;
    NB1ADD(1) = 1;
    NB2ADD(1) = 1;
    N1DADD(1) = 1;
    for (I_ = 1; I_ <= NSUB; ++I_) {
        NB1ADD(I_ + 1) = NB1ADD(I_) + MLORBIT(I_);
        NB2ADD(I_ + 1) = NB2ADD(I_) + MLORBIT(I_) * MLORBIT(I_);
    }
    for (I_ = 1; I_ <= NSUB; ++I_) {
        MSQ = MLORBIT(I_) * (MLORBIT(I_) + 1) / 2;
        N1DADD(I_ + 1) = N1DADD(I_) + MSQ;
    }
    N2DADD(1) = 1;
    NOCC5V = 0;
    for (I_ = 1; I_ <= NSUB; ++I_) {
        if (METHOD(I_) > 1) {
            MSQ = MLORBIT(I_) * (MLORBIT(I_) + 1) / 2;
            N2DADD(I_ + 1) = N2DADD(I_) + MSQ * (MSQ + 1) / 2;
        } else {
            N2DADD(I_ + 1) = N2DADD(I_) + 1;
        }
        NOCC5V = NOCC5V + MLORBIT(I_);
    }
    LOCBAS = NOCBAS + NB2ADD(NSUB + 1) - 1;
    ND1STA = LOCBAS + NB2ADD(NSUB + 1) - 1;
    ND2STA = ND1STA + N1DADD(NSUB + 1) - 1;
    LD1STA = ND2STA + N2DADD(NSUB + 1) - 1;
    LD2STA = LD1STA + N1DADD(NSUB + 1) - 1;
    LGDMP = LD2STA + N2DADD(NSUB + 1) - 1;
    MSIZE1 = MSIZE - ND2STA;
    if (MSIZE1 <= 0) {
        ABORT0(lit("INPUTVB08 "));
    }
    scratch = std::vector<double>();
    // Orbital and density state; everything past LGDMP is per-phase scratch.
    state.assign(static_cast<size_t>(LGDMP - 1), 0.0);
    IGUESS(&state[NAOBAS - 1], &state[ND1STA - 1], LMOGRP.ptr(), MSIZE1, IOLVBO);
    if (MTHEORY == 1) goto L998;
    {
        Out iow_(IOUTVB, FMT_1000, nullptr);
        iow_ << NSUB;
        iow_ << IMACRO;
        iow_ << NEPS;
        iow_ << IRESTART;
    }
    {
        Out iow_(IOUTVB, FMT_1005, nullptr);
        { i64 hi88_ = NSUB;
        for (I_ = 1; I_ <= hi88_; ++I_) {
            iow_ << I_;
        }
        }
    }
    {
        Out iow_(IOUTVB, FMT_1010, nullptr);
        { i64 hi89_ = NSUB;
        for (I_ = 1; I_ <= hi89_; ++I_) {
            iow_ << MELE(I_);
        }
        }
    }
    {
        Out iow_(IOUTVB, FMT_1020, nullptr);
        { i64 hi90_ = NSUB;
        for (I_ = 1; I_ <= hi90_; ++I_) {
            iow_ << MSPIN(I_);
        }
        }
    }
    {
        Out iow_(IOUTVB, FMT_1030, nullptr);
        { i64 hi91_ = NSUB;
        for (I_ = 1; I_ <= hi91_; ++I_) {
            iow_ << MLORBIT(I_);
        }
        }
    }
    {
        Out iow_(IOUTVB, FMT_1040, nullptr);
        { i64 hi92_ = NSUB;
        for (I_ = 1; I_ <= hi92_; ++I_) {
            iow_ << METHOD(I_);
        }
        }
    }
    FLUSH(IOUTVB);
    L998:;
    if (IOLVBO > 0) f_close(IOLVBO, FStr());
    return;
    L9991:;
    {
        Out iow_(IOUTVB, nullptr, nullptr);
        iow_ << lit("ERROR IN $SPLITRATIO");
    }
    ABRTVB();
    L9992:;
    {
        Out iow_(IOUTVB, nullptr, nullptr);
        iow_ << lit("ERROR IN $GENCTL: MELE(I)");
    }
    ABRTVB();
    L9993:;
    {
        Out iow_(IOUTVB, nullptr, nullptr);
        iow_ << lit("ERROR IN $GENCTL: METHOD(I)");
    }
    ABRTVB();
    L9994:;
    {
        Out iow_(IOUTVB, nullptr, nullptr);
        iow_ << lit("ERROR IN $LMOGRPMODIFY");
    }
    ABRTVB();
    L9995:;
    {
        Out iow_(IOUTVB, nullptr, nullptr);
        iow_ << lit("ERROR IN $GRPDIM");
    }
    ABRTVB();
    L9996:;
    {
        Out iow_(IOUTVB, nullptr, nullptr);
        iow_ << lit("ERROR IN $MACROITER");
    }
    ABRTVB();
    L9997:;
    {
        Out iow_(IOUTVB, nullptr, nullptr);
        iow_ << lit("ERROR IN $ROTATION");
    }
    ABRTVB();
    L9998:;
    {
        Out iow_(IOUTVB, nullptr, nullptr);
        iow_ << lit("ERROR IN $ECONV");
    }
    ABRTVB();
    L9999:;
    {
        Out iow_(IOUTVB, nullptr, nullptr);
        iow_ << lit("ERROR IN $NOTROT");
    }
    ABRTVB();
}

void LOOKLMODX(i64& __restrict__ NATOMI, i64& __restrict__ NATOMJ, i64& __restrict__ IBTYPE, i64* __restrict__ LMOLAB_p, i64& __restrict__ NLMO, i64& __restrict__ IORBINDEX) {
    FArr<i64, 2> LMOLAB(LMOLAB_p, 2, NLMO);
    i64 NAIJ{};
    i64 I_{};
    IORBINDEX = 0;
    if (NATOMI >= NATOMJ) {
        NAIJ = NATOMI * (NATOMI - 1) / 2 + NATOMJ;
    } else {
        NAIJ = NATOMJ * (NATOMJ - 1) / 2 + NATOMI;
    }
    for (I_ = 1; I_ <= NLMO; ++I_) {
        if (LMOLAB(1, I_) == NAIJ && LMOLAB(2, I_) == IBTYPE) {
            IORBINDEX = I_;
            return;
        }
    }
    return;
}

void VBGRPA(i64& __restrict__ IOENGI, i64* __restrict__ LMOGRP_p, i64* __restrict__ LMOLAB_p, i64& __restrict__ NLMO) {
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    FArr<i64, 1> LMOGRP(LMOGRP_p, Dim(1, 0));
    FArr<i64, 2> LMOLAB(LMOLAB_p, 2, Dim(1, 0));
    char BUFF_s[80];
    FStr BUFF(BUFF_s, 80);
    BUFF.fill();
    i64 NVBOCODE_s[20];
    FArr<i64, 1> NVBOCODE(NVBOCODE_s, 20);
    i64 IOK{};
    i64 I_{};
    i64 ICURSOR{};
    i64 LSTRING{};
    i64 IERR{};
    i64 NATOM1{};
    i64 NATOM2{};
    i64 IBTYPE{};
    i64 IBORDE{};
    i64 IGROUP{};
    i64 IORBINDEX{};
    IOCtl io_;
    LOCTOR(IOENGI, lit("$VBGROUPASSIGNMENT").p, lv<i64>(18), IOK, lv<i64>(0));
    if (IOK == 0) {
        LOCTOR(IOENGI, lit("$VBGA").p, lv<i64>(5), IOK, lv<i64>(0));
    }
    if (IOK == 1) {
        for (I_ = 1; I_ <= NLMO; ++I_) {
            LMOGRP(I_) = 1;
        }
        L120:;
        io_ = IOCtl();
        {
            In ior_(IOENGI, lit("(A80)"), &io_);
            ior_ >> BUFF;
        }
        if (io_.end) goto L200;
        if (io_.err) goto L200;
        CONVCASE(BUFF, lv<i64>(80), lv<i64>(1));
        ICURSOR = 1;
        LSTRING = 80;
        VBGAPARSER(BUFF.p, ICURSOR, LSTRING, NVBOCODE.ptr(), IERR);
        if (IERR == 1) goto L200;
        NATOM1 = NVBOCODE(1);
        NATOM2 = NVBOCODE(2);
        IBTYPE = NVBOCODE(3);
        IBORDE = NVBOCODE(4);
        IGROUP = NVBOCODE(5);
        if (IBTYPE == 3) {
            NATOM2 = NATOM1;
            LOOKLMODX(NATOM1, NATOM2, IBORDE, LMOLAB.ptr(), NLMO, IORBINDEX);
            if (IORBINDEX > 0) {
                LMOGRP(IORBINDEX) = IGROUP;
            } else {
                {
                    Out iow_(IOUTVB, nullptr, nullptr);
                    iow_ << lit("!!! NO LP IS FOUND ON THIS ATOM !!!");
                }
            }
        } else if (IBTYPE == 4) {
            LOOKLMODX(NATOM1, NATOM2, IBORDE, LMOLAB.ptr(), NLMO, IORBINDEX);
            if (IORBINDEX > 0) {
                LMOGRP(IORBINDEX) = IGROUP;
            } else {
                {
                    Out iow_(IOUTVB, nullptr, nullptr);
                    iow_ << lit("!!! NO BOND FOUND ON THE ATOM PAIR !!!");
                }
            }
        } else if (IBTYPE == 5) {
            IBORDE = 1;
            LOOKLMODX(NATOM1, NATOM2, IBORDE, LMOLAB.ptr(), NLMO, IORBINDEX);
            if (IORBINDEX > 0) {
                LMOGRP(IORBINDEX) = IGROUP;
            } else {
                {
                    Out iow_(IOUTVB, nullptr, nullptr);
                    iow_ << lit("!!! NO SIGMA BOND FOUND ON THE ATOM PAIR !!!");
                }
            }
            IBORDE = 2;
            LOOKLMODX(NATOM1, NATOM2, IBORDE, LMOLAB.ptr(), NLMO, IORBINDEX);
            if (IORBINDEX > 0) {
                LMOGRP(IORBINDEX) = IGROUP;
            } else {
                {
                    Out iow_(IOUTVB, nullptr, nullptr);
                    iow_ << lit("!!! NO PI BOND FOUND ON THE ATOM PAIR !!!");
                }
            }
        } else if (IBTYPE == 6) {
            IBORDE = 1;
            LOOKLMODX(NATOM1, NATOM2, IBORDE, LMOLAB.ptr(), NLMO, IORBINDEX);
            if (IORBINDEX > 0) {
                LMOGRP(IORBINDEX) = IGROUP;
            } else {
                {
                    Out iow_(IOUTVB, nullptr, nullptr);
                    iow_ << lit("!!! NO SIGMA FOUND ON THE ATOM PAIR !!!");
                }
            }
            IBORDE = 2;
            LOOKLMODX(NATOM1, NATOM2, IBORDE, LMOLAB.ptr(), NLMO, IORBINDEX);
            if (IORBINDEX > 0) {
                LMOGRP(IORBINDEX) = IGROUP;
            } else {
                {
                    Out iow_(IOUTVB, nullptr, nullptr);
                    iow_ << lit("!!! NO FIRST PI BOND FOUND ON THE ATOM PAIR !!!");
                }
            }
            IBORDE = 3;
            LOOKLMODX(NATOM1, NATOM2, IBORDE, LMOLAB.ptr(), NLMO, IORBINDEX);
            if (IORBINDEX > 0) {
                LMOGRP(IORBINDEX) = IGROUP;
            } else {
                {
                    Out iow_(IOUTVB, nullptr, nullptr);
                    iow_ << lit("!!! NO SECOND PI BOND FOUND ON THE ATOM PAIR !!!");
                }
            }
            LMOGRP(IORBINDEX) = IGROUP;
        } else if (IBTYPE == 7) {
            LOOKLMODX(lv<i64>(0), lv<i64>(0), IBORDE, LMOLAB.ptr(), NLMO, IORBINDEX);
            if (IORBINDEX > 0) {
                LMOGRP(IORBINDEX) = IGROUP;
            } else {
                {
                    Out iow_(IOUTVB, nullptr, nullptr);
                    iow_ << lit("!!! NO MC BOND FOUND !!!");
                }
            }
            LMOGRP(IORBINDEX) = IGROUP;
        } else {
            {
                Out iow_(IOUTVB, nullptr, nullptr);
                iow_ << lit("ERROR IN VB GROUP ASSIGNMENT");
            }
            ABORT0(lit("VBGRPA01  "));
        }
        if (IERR == 0) goto L120;
    }
    L200:;
    return;
}

void VBGAPARSER(char* BUFF_p, i64& __restrict__ ICURSOR, i64& __restrict__ LSTRING, i64* __restrict__ NVBOCODE_p, i64& __restrict__ IERR) {
    CArr<1> BUFF(BUFF_p, 1, Dim(1, 0));
    FArr<i64, 1> NVBOCODE(NVBOCODE_p, Dim(1, 0));
    i64 I_{};
    double RNUMBER{};
    i64 INTCODE{};
    VBOCRD(BUFF.ptr(), ICURSOR, LSTRING, NVBOCODE.ptr(), IERR);
    if (IERR == 1) return;
    for (I_ = ICURSOR; I_ <= LSTRING; ++I_) {
        if ((fcmp(BUFF(I_), lit("=")) == 0) && (fcmp(BUFF(I_ + 1), lit(">")) == 0)) {
            ICURSOR = I_ + 2;
            goto L100;
        }
    }
    L100:;
    RNUMRD(BUFF.ptr(), RNUMBER, ICURSOR, LSTRING, INTCODE, IERR);
    if (IERR == 1 || INTCODE != 1) {
        IERR = 1;
        return;
    }
    NVBOCODE(5) = i64(RNUMBER + 1.0e-6);
    return;
}

void INIGDM(i64& __restrict__ NBASIS, i64& __restrict__ NSUB, i64* __restrict__ MLORBIT_p, i64* __restrict__ ISPLIT_p, i64* __restrict__ NGP_p, i64& __restrict__ NATOM) {
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    FArr<i64, 1> MLORBIT(MLORBIT_p, Dim(1, 0));
    FArr<i64, 1> ISPLIT(ISPLIT_p, Dim(1, 0));
    FArr<i64, 1> NGP(NGP_p, Dim(1, 0));
    i64 NLMO{};
    i64 K{};
    i64 NGPCOUNT{};
    i64 L{};
    i64 NOB{};
    i64 NUNSPL{};
    i64 NCT{};
    i64 LMO{};
    i64 KS{};
    i64 NGROUP{};
    i64 I_{};
    i64 KT{};
    static const char FMT_900[] = "(/' PARTITIONING OF LMOs INTO GROUPS ($LMOGRPMODIFY)'/ 1X,48(1H=))";
    static const char FMT_1000[] = "( ' LMO#   ',20I3)";
    static const char FMT_1100[] = "( ' Group# ',20I3)";
    static const char FMT_1200[] = "( ' Split  ',20I3)";
    NLMO = 0;
    for (K = 1; K <= NSUB; ++K) {
        NGPCOUNT = 0;
        for (L = 1; L <= NBASIS; ++L) {
            if (NGP(L) == K) NGPCOUNT = NGPCOUNT + 1;
        }
        NOB = MLORBIT(K);
        NUNSPL = 2 * NGPCOUNT - NOB;
        NCT = 0;
        for (L = 1; L <= NBASIS; ++L) {
            if (NGP(L) == K) {
                NLMO = NLMO + 1;
                NCT = NCT + 1;
                ISPLIT(L) = 0;
                if (NCT > NUNSPL && NATOM > 1) ISPLIT(L) = 1;
            }
        }
    }
    LMO = NLMO;
    KS = 1;
    NGROUP = (LMO + 19) / 20;
    {
        Out iow_(IOUTVB, FMT_900, nullptr);
    }
    for (I_ = 1; I_ <= NGROUP; ++I_) {
        KT = KS + 19;
        if (KT > LMO) KT = LMO;
        {
            Out iow_(IOUTVB, FMT_1000, nullptr);
            { i64 hi93_ = KT;
            for (K = KS; K <= hi93_; ++K) {
                iow_ << K;
            }
            }
        }
        {
            Out iow_(IOUTVB, FMT_1100, nullptr);
            { i64 hi94_ = KT;
            for (K = KS; K <= hi94_; ++K) {
                iow_ << NGP(K);
            }
            }
        }
        {
            Out iow_(IOUTVB, FMT_1200, nullptr);
            { i64 hi95_ = KT;
            for (K = KS; K <= hi95_; ++K) {
                iow_ << ISPLIT(K);
            }
            }
        }
        KS = KS + 20;
    }
    {
        Out iow_(IOUTVB, nullptr, nullptr);
    }
    return;
}

void ININDM(i64& __restrict__ NSUB, i64* __restrict__ MELE_p, i64* __restrict__ MLORBIT_p, double* __restrict__ DM1NON_p) {
    FArr<i64, 1> MELE(MELE_p, Dim(1, 0));
    FArr<i64, 1> MLORBIT(MLORBIT_p, Dim(1, 0));
    FArr<double, 1> DM1NON(DM1NON_p, Dim(1, 0));
    i64 NODADD{};
    i64 K{};
    i64 KSQ{};
    i64 L{};
    double OCC{};
    i64 LL{};
    NODADD = 0;
    for (K = 1; K <= NSUB; ++K) {
        KSQ = MLORBIT(K) * (MLORBIT(K) + 1) / 2;
        for (L = 1; L <= KSQ; ++L) {
            DM1NON(NODADD + L) = 0.0e0;
        }
        OCC = double(MELE(K)) / double(MLORBIT(K));
        for (L = 1; L <= MLORBIT(K); ++L) {
            LL = L * (L + 1) / 2;
            DM1NON(NODADD + LL) = OCC;
        }
        NODADD = NODADD + KSQ;
    }
    return;
}

void VBOSYM(i64& __restrict__ NBASIS, double* __restrict__ BASIS_p) {
    FArr<double, 2> BASIS(BASIS_p, NBASIS, Dim(1, 0));
    i64 NP_s[1000];
    FArr<i64, 1> NP(NP_s, 1000);
    double CP_s[1000];
    FArr<double, 1> CP(CP_s, 1000);
    i64 NPAIR_s[200];
    FArr<i64, 2> NPAIR(NPAIR_s, 2, 100);
    i64 IOENGI{};
    i64 IOK{};
    i64 NPA{};
    i64 I_{};
    i64 NMOD{};
    i64 J{};
    GETIOUNIT(lit("IOENGI  "), IOENGI);
    LOCTOR(IOENGI, lit("$VBOSYM").p, lv<i64>(7), IOK, lv<i64>(0));
    if (IOK == 0) return;
    {
        In ior_(IOENGI, nullptr, nullptr);
        ior_ >> NPA;
        { i64 hi96_ = NPA;
        for (I_ = 1; I_ <= hi96_; ++I_) {
            ior_ >> NPAIR(1, I_);
            ior_ >> NPAIR(2, I_);
        }
        }
    }
    {
        In ior_(IOENGI, nullptr, nullptr);
        ior_ >> NMOD;
        { i64 hi97_ = NMOD;
        for (I_ = 1; I_ <= hi97_; ++I_) {
            ior_ >> NP(I_);
        }
        }
    }
    for (I_ = 1; I_ <= NPA; ++I_) {
        {
            In ior_(IOENGI, nullptr, nullptr);
            ior_ >> NMOD;
            { i64 hi98_ = NMOD;
            for (J = 1; J <= hi98_; ++J) {
                ior_ >> CP(J);
            }
            }
        }
        for (J = 1; J <= NMOD; ++J) {
            BASIS(J, NPAIR(1, I_)) = BASIS(NP(J), NPAIR(2, I_)) * CP(J);
        }
    }
    return;
}

void LMOTRN(i64& __restrict__ NBASIS, double* __restrict__ BASIS_p, double* __restrict__ W_p, i64& __restrict__ NATOM, double* __restrict__ PGM_p, double* __restrict__ EIG_p, double* __restrict__ PM_p) {
    FArr<double, 2> BASIS(BASIS_p, NBASIS, Dim(1, 0));
    FArr<double, 2> W(W_p, NBASIS, Dim(1, 0));
    FArr<double, 2> PGM(PGM_p, NATOM, Dim(1, 0));
    FArr<double, 1> EIG(EIG_p, Dim(1, 0));
    FArr<double, 2> PM(PM_p, NATOM, Dim(1, 0));
    i64 LMO_s[100];
    FArr<i64, 1> LMO(LMO_s, 100);
    i64 KMO_s[100];
    FArr<i64, 1> KMO(KMO_s, 100);
    double C_s[100];
    FArr<double, 1> C(C_s, 100);
    double EIGW_s[5000];
    FArr<double, 1> EIGW(EIGW_s, 5000);
    i64 IOENGI{};
    i64 I_{};
    i64 IOK{};
    i64 NTRAN{};
    i64 NMO{};
    i64 K{};
    i64 J{};
    double SUM{};
    GETIOUNIT(lit("IOENGI  "), IOENGI);
    for (I_ = 1; I_ <= NBASIS; ++I_) {
        EIGW(I_) = EIG(I_);
    }
    LOCTOR(IOENGI, lit("$LMOTRAN").p, lv<i64>(8), IOK, lv<i64>(0));
    if (IOK == 0) return;
    {
        In ior_(IOENGI, nullptr, nullptr);
        ior_ >> NTRAN;
    }
    {
        In ior_(IOENGI, nullptr, nullptr);
        { i64 hi99_ = NTRAN;
        for (I_ = 1; I_ <= hi99_; ++I_) {
            ior_ >> LMO(I_);
        }
        }
    }
    for (I_ = 1; I_ <= NTRAN; ++I_) {
        {
            In ior_(IOENGI, nullptr, nullptr);
            ior_ >> NMO;
        }
        {
            In ior_(IOENGI, nullptr, nullptr);
            { i64 hi100_ = NMO;
            for (K = 1; K <= hi100_; ++K) {
                ior_ >> KMO(K);
            }
            }
        }
        {
            In ior_(IOENGI, nullptr, nullptr);
            { i64 hi101_ = NMO;
            for (K = 1; K <= hi101_; ++K) {
                ior_ >> C(K);
            }
            }
        }
        for (J = 1; J <= NATOM; ++J) {
            PM(J, I_) = 0.0e0;
            for (K = 1; K <= NMO; ++K) {
                PM(J, I_) = PM(J, I_) + C(K) * C(K) * PGM(J, KMO(K));
            }
        }
        SUM = 0.0e0;
        EIGW(I_) = 0.0e0;
        for (K = 1; K <= NMO; ++K) {
            SUM = SUM + C(K) * C(K);
            EIGW(I_) = EIGW(I_) + C(K) * C(K) * EIG(KMO(K));
        }
        EIGW(I_) = EIGW(I_) / SUM;
        for (J = 1; J <= NBASIS; ++J) {
            W(J, I_) = 0.0e0;
            for (K = 1; K <= NMO; ++K) {
                W(J, I_) = W(J, I_) + C(K) * BASIS(J, KMO(K));
            }
        }
    }
    for (J = 1; J <= NBASIS; ++J) {
        for (I_ = 1; I_ <= NTRAN; ++I_) {
            BASIS(J, LMO(I_)) = W(J, I_);
        }
    }
    for (J = 1; J <= NATOM; ++J) {
        for (I_ = 1; I_ <= NTRAN; ++I_) {
            PGM(J, LMO(I_)) = PM(J, I_);
        }
    }
    for (I_ = 1; I_ <= NTRAN; ++I_) {
        EIG(LMO(I_)) = EIGW(I_);
    }
    return;
}

void MOLTRAN(double* __restrict__ R3D_p, double* __restrict__ TRANP_p, double* __restrict__ TRAND_p, double* __restrict__ TRANF_p) {
    FArr<double, 2> R3D(R3D_p, 3, 3);
    FArr<double, 2> TRANP(TRANP_p, 3, 3);
    FArr<double, 2> TRAND(TRAND_p, 6, 6);
    FArr<double, 2> TRANF(TRANF_p, 10, 10);
    i64 I_{};
    i64 J{};
    double R11{};
    double R12{};
    double R13{};
    double R21{};
    double R22{};
    double R23{};
    double R31{};
    double R32{};
    double R33{};
    for (I_ = 1; I_ <= 3; ++I_) {
        for (J = 1; J <= 3; ++J) {
            TRANP(I_, J) = R3D(I_, J);
        }
    }
    R11 = TRANP(1, 1);
    R12 = TRANP(2, 1);
    R13 = TRANP(3, 1);
    R21 = TRANP(1, 2);
    R22 = TRANP(2, 2);
    R23 = TRANP(3, 2);
    R31 = TRANP(1, 3);
    R32 = TRANP(2, 3);
    R33 = TRANP(3, 3);
    TRAND(1, 1) = R11 * R11;
    TRAND(2, 1) = R12 * R12;
    TRAND(3, 1) = R13 * R13;
    TRAND(4, 1) = R11 * R12 + R12 * R11;
    TRAND(5, 1) = R11 * R13 + R13 * R11;
    TRAND(6, 1) = R12 * R13 + R13 * R12;
    TRAND(1, 2) = R21 * R21;
    TRAND(2, 2) = R22 * R22;
    TRAND(3, 2) = R23 * R23;
    TRAND(4, 2) = R21 * R22 + R22 * R21;
    TRAND(5, 2) = R21 * R23 + R23 * R21;
    TRAND(6, 2) = R22 * R23 + R23 * R22;
    TRAND(1, 3) = R31 * R31;
    TRAND(2, 3) = R32 * R32;
    TRAND(3, 3) = R33 * R33;
    TRAND(4, 3) = R31 * R32 + R32 * R31;
    TRAND(5, 3) = R31 * R33 + R33 * R31;
    TRAND(6, 3) = R32 * R33 + R33 * R32;
    TRAND(1, 4) = R11 * R21;
    TRAND(2, 4) = R12 * R22;
    TRAND(3, 4) = R13 * R23;
    TRAND(4, 4) = R11 * R22 + R12 * R21;
    TRAND(5, 4) = R11 * R23 + R13 * R21;
    TRAND(6, 4) = R12 * R23 + R13 * R22;
    TRAND(1, 5) = R11 * R31;
    TRAND(2, 5) = R12 * R32;
    TRAND(3, 5) = R13 * R33;
    TRAND(4, 5) = R11 * R32 + R12 * R31;
    TRAND(5, 5) = R11 * R33 + R13 * R31;
    TRAND(6, 5) = R12 * R33 + R13 * R32;
    TRAND(1, 6) = R21 * R31;
    TRAND(2, 6) = R22 * R32;
    TRAND(3, 6) = R23 * R33;
    TRAND(4, 6) = R21 * R32 + R22 * R31;
    TRAND(5, 6) = R21 * R33 + R23 * R31;
    TRAND(6, 6) = R22 * R33 + R23 * R32;
    TRANF(1, 1) = 1.0e0;
    return;
}

void ORBTRN(i64& __restrict__ NDIM, i64& __restrict__ NORB, char* BFLABE_p, double* __restrict__ ORBINP_p, double* __restrict__ R3D_p, double* __restrict__ ORBOUT_p) {
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    CArr<1> BFLABE(BFLABE_p, 12, Dim(1, 0));
    FArr<double, 2> ORBINP(ORBINP_p, NDIM, NORB);
    FArr<double, 2> R3D(R3D_p, 3, 3);
    FArr<double, 2> ORBOUT(ORBOUT_p, NDIM, NORB);
    char ATMPY_s[12];
    FStr ATMPY(ATMPY_s, 12);
    ATMPY.fill();
    char ATMPZ_s[12];
    FStr ATMPZ(ATMPZ_s, 12);
    ATMPZ.fill();
    char ATMP_s[12];
    FStr ATMP(ATMP_s, 12);
    ATMP.fill();
    double TT_s[20];
    FArr<double, 1> TT(TT_s, 20);
    double TRANP_s[9];
    FArr<double, 2> TRANP(TRANP_s, 3, 3);
    double TRAND_s[36];
    FArr<double, 2> TRAND(TRAND_s, 6, 6);
    double TRANF_s[100];
    FArr<double, 2> TRANF(TRANF_s, 10, 10);
    i64 NPTRAN_s[2000];
    FArr<i64, 2> NPTRAN(NPTRAN_s, 2, 1000);
    double ORBTMP_s[1000];
    FArr<double, 1> ORBTMP(ORBTMP_s, 1000);
    i64 NP{};
    i64 NPB{};
    i64 ICART{};
    i64 I_{};
    i64 NBLK{};
    i64 NBB{};
    i64 KKK{};
    double FACTORX{};
    i64 J{};
    MOLTRAN(R3D.ptr(), TRANP.ptr(), TRAND.ptr(), TRANF.ptr());
    NP = 0;
    NPB = 0;
    L100:;
    ICART = 1;
    ATMP.assign(BFLABE(NPB + 1));
    if ((fcmp(sub(ATMP, 11, 12), lit(" s")) == 0)) {
        NP = NP + 1;
        NPTRAN(1, NP) = 1;
        NPTRAN(2, NP) = NPB + 1;
        NPB = NPB + 1;
    } else if ((fcmp(sub(ATMP, 11, 12), lit(" x")) == 0)) {
        NP = NP + 1;
        NPTRAN(1, NP) = 2;
        NPTRAN(2, NP) = NPB + 1;
        ATMPY.assign(BFLABE(NPB + 2));
        ATMPZ.assign(BFLABE(NPB + 3));
        NPB = NPB + 3;
        if ((fcmp(sub(ATMPY, 11, 12), lit(" y")) != 0) || (fcmp(sub(ATMPZ, 11, 12), lit(" z")) != 0)) {
            ABORT0(lit("MOTRAN01  "));
        }
    } else if ((fcmp(sub(ATMP, 10, 12), lit(" xx")) == 0)) {
        NP = NP + 1;
        NPTRAN(1, NP) = 3;
        NPTRAN(2, NP) = NPB + 1;
        NPB = NPB + 6;
    } else if ((fcmp(sub(ATMP, 10, 12), lit("d 0")) == 0)) {
        ICART = 0;
        NP = NP + 1;
        NPTRAN(1, NP) = 3;
        NPTRAN(2, NP) = NPB + 1;
        NPB = NPB + 5;
    } else if ((fcmp(sub(ATMP, 9, 12), lit(" xxx")) == 0)) {
        NP = NP + 1;
        NPTRAN(1, NP) = 4;
        NPTRAN(2, NP) = NPB + 1;
        NPB = NPB + 10;
    } else if ((fcmp(sub(ATMP, 10, 12), lit("f 0")) == 0)) {
        ICART = 0;
        NP = NP + 1;
        NPTRAN(1, NP) = 4;
        NPTRAN(2, NP) = NPB + 1;
        NPB = NPB + 7;
    } else if ((fcmp(sub(ATMP, 9, 12), lit("xxxx")) == 0)) {
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit("G orbital found");
        }
        NP = NP + 1;
        NPTRAN(1, NP) = 5;
        NPTRAN(2, NP) = NPB + 1;
        NPB = NPB + 15;
    } else if ((fcmp(sub(ATMP, 10, 12), lit("g 0")) == 0)) {
        ICART = 0;
        NP = NP + 1;
        NPTRAN(1, NP) = 5;
        NPTRAN(2, NP) = NPB + 1;
        NPB = NPB + 9;
    } else {
        ABORT0(lit("MOTRAN04  "));
    }
    if (NPB < NDIM) goto L100;
    { const i64 hi102_ = NORB;
      for (I_ = 1; I_ <= hi102_; ++I_) {
        for (NBLK = 1; NBLK <= NP; ++NBLK) {
            NBB = NPTRAN(2, NBLK);
            if (NPTRAN(1, NBLK) == 1) {
                ORBTMP(NBB) = ORBINP(NBB, I_);
            } else if (NPTRAN(1, NBLK) == 2) {
                MATMUL2(lv<i64>(3), lv<i64>(3), lv<i64>(1), TRANP.ptr(), &ORBINP(NBB, I_), &ORBTMP(NBB));
            } else if (NPTRAN(1, NBLK) == 3 && ICART == 1) {
                for (KKK = 1; KKK <= 6; ++KKK) {
                    TT(KKK) = ORBINP(NBB - 1 + KKK, I_);
                }
                FACTORX = std::sqrt(1.0e0 / 3.0e0);
                TT(4) = TT(4) / FACTORX;
                TT(5) = TT(5) / FACTORX;
                TT(6) = TT(6) / FACTORX;
                MATMUL2(lv<i64>(6), lv<i64>(6), lv<i64>(1), TRAND.ptr(), TT.ptr(), &ORBTMP(NBB));
                ORBTMP(NBB + 3) = ORBTMP(NBB + 3) * FACTORX;
                ORBTMP(NBB + 4) = ORBTMP(NBB + 4) * FACTORX;
                ORBTMP(NBB + 5) = ORBTMP(NBB + 5) * FACTORX;
            } else if (NPTRAN(1, NBLK) == 3 && ICART == 0) {
                for (KKK = 1; KKK <= 5; ++KKK) {
                    ORBTMP(NBB - 1 + KKK) = ORBINP(NBB - 1 + KKK, I_);
                    if (f_abs(ORBTMP(NBB - 1 + KKK)) > 1.0e6) ABORT0(lit("5DNOTDONE0"));
                }
            } else if (NPTRAN(1, NBLK) == 4 && ICART == 1) {
                for (KKK = 1; KKK <= 10; ++KKK) {
                    ORBTMP(NBB - 1 + KKK) = 0.0e0;
                }
            } else if (NPTRAN(1, NBLK) == 4 && ICART == 0) {
                for (KKK = 1; KKK <= 7; ++KKK) {
                    ORBTMP(NBB - 1 + KKK) = 0.0e0;
                }
            } else if (NPTRAN(1, NBLK) == 5 && ICART == 1) {
                for (KKK = 1; KKK <= 16; ++KKK) {
                    ORBTMP(NBB - 1 + KKK) = 0.0e0;
                }
            }
        }
        for (J = 1; J <= NDIM; ++J) {
            ORBOUT(J, I_) = ORBTMP(J);
        }
    }
    }
    return;
}

void IGUESS(double* __restrict__ BASIS_p, double* __restrict__ DM1NON_p, i64* __restrict__ NGP_p, i64& __restrict__ MSIZE, i64& __restrict__ IOLVBO) {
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
    FArr<double, 1> VMO(cb_LMODAT.VMO, MAXBF2);
    FArr<double, 1> VLMO(cb_LMODAT.VLMO, MAXBF2);
    FArr<i64, 2> LMOLAB(cb_LMODAT.LMOLAB, 2, MAXBFN);
    FArr<i64, 2> LMOATM(cb_LMODAT.LMOATM, 5, MAXBFN);
    FArr<double, 1> PGM(cb_LMODAT.PGM, MAXNAB);
    FArr<double, 1> ENGLMO(cb_LMODAT.ENGLMO, MAXBFN);
    CArr<1> BONDLAB(cb_LMODAT.BONDLAB, 8, MAXBFN);
    FArr<i64, 2> MCLMO(cb_LMODAT.MCLMO, 5, 80);
    i64& LHFLAG = cb_LMODAT.LHFLAG;
    FArr<double, 1> BASIS(BASIS_p, Dim(1, 0));
    FArr<double, 1> DM1NON(DM1NON_p, Dim(1, 0));
    std::vector<double> scratch;
    FArr<double, 1> W(scratch.data(), Dim(1, 0));
    FArr<i64, 1> NGP(NGP_p, Dim(1, 0));
    char VBOLAB_s[8000];
    CArr<1> VBOLAB(VBOLAB_s, 8, 1000);
    double EIG_s[5000];
    FArr<double, 1> EIG(EIG_s, 5000);
    i64 ISPLIT_s[5000];
    FArr<i64, 1> ISPLIT(ISPLIT_s, 5000);
    double CNORM_s[5000];
    FArr<double, 1> CNORM(CNORM_s, 5000);
    static i64 NBONDALIST_s[10000];
    FArr<i64, 2> NBONDALIST(NBONDALIST_s, 10, 1000);
    static i64 NBONDTYPE_s[10000];
    FArr<i64, 2> NBONDTYPE(NBONDTYPE_s, 10, 1000);
    i64 NSSS{};
    i64 NWK0{};
    i64 NWK1{};
    i64 NWK2{};
    i64 NWK3{};
    i64 NWK4{};
    i64 MSIZE1{};
    i64 NLOCAL{};
    double DISCON{};
    i64 NORBI{};
    i64 I_{};
    i64 IAO1E{};
    i64 IOENGI{};
    i64 IOHFORB{};
    i64 IOVBORB{};
    i64 IOTEMP{};
    i64 IOK{};
    i64 K{};
    i64 NCORE{};
    i64 NBOALL{};
    i64 J{};
    double XXX{};
    i64 II{};
    i64 IJ{};
    i64 NSP{};
    i64 MSUB{};
    i64 MMSUB{};
    i64 NNSP{};
    i64 NSPH{};
    i64 IISUB{};
    i64 NT{};
    i64 NX{};
    i64 NL{};
    i64 MMM1{};
    i64 MMM2{};
    NSSS = 1;
    NWK0 = NSSS + NBASIS * (NBASIS + 1) / 2;
    NWK1 = NWK0 + NBASIS * NBASIS;
    NWK2 = NWK1 + NBASIS * NBASIS;
    NWK3 = NWK2 + NBASIS * NBASIS;
    NWK4 = NWK3 + NBASIS * NBASIS;
    MSIZE1 = MSIZE - NWK3 - NBASIS * NBASIS + 1;
    if (MSIZE1 <= 0) ABORT0(lit("IGUESS01  "));
    // Overlap, Hamiltonian and four NBASIS^2 work matrices, plus the largest helper work area (INIBAS).
    scratch.assign(static_cast<size_t>(NWK4 - 1 + 3 * NBASIS * NBASIS), 0.0);
    W = FArr<double, 1>(scratch.data(), Dim(1, 0));
    if (NATOM * NBASIS > 500000L) ABORT0(lit("IGUESS02  "));
    NLOCAL = (NELE + 1) / 2;
    DISCON = 1.0e0;
    NORBI = 0;
    for (I_ = 1; I_ <= NSUB; ++I_) {
        NORBI = NORBI + MLORBIT(I_);
    }
    INIMOLTOPOL();
    FINDNB(NATOM, NATNUM.ptr(), XYZ.ptr(), NBONDALIST.ptr(), NBONDTYPE.ptr());
    GETIOUNIT(lit("IAO1E   "), IAO1E);
    GETIOUNIT(lit("IOENGI  "), IOENGI);
    GETIOUNIT(lit("IOHFORB "), IOHFORB);
    GETIOUNIT(lit("IOVBORB "), IOVBORB);
    GETIOUNIT(lit("IOTEMP  "), IOTEMP);
    READ1E(&W(NSSS), &W(NWK0));
    if (IRESTART <= 0) {
        LOCTOR(IOENGI, lit("$LMODISTORTION").p, lv<i64>(14), IOK, lv<i64>(0));
        if (IOK == 0) LOCTOR(IOENGI, lit("$DISCON").p, lv<i64>(7), IOK, lv<i64>(0));
        if (IOK != 0) {
            {
                In ior_(IOENGI, nullptr, nullptr);
                ior_ >> DISCON;
            }
        }
        RDMORB(IOHFORB, BASIS.ptr(), EIG.ptr(), NBASIS);
        for (K = 1; K <= NBASIS + NEXTRA; ++K) {
            VBOLAB(K).assign(lit("       "));
        }
        if (LHYBRD == 0) {
            for (K = 1; K <= NBASIS * NLOCAL; ++K) {
                BASIS(K) = VLMO(K);
            }
            for (K = 1; K <= NLOCAL; ++K) {
                VBOLAB(K).assign(BONDLAB(K));
            }
            if (IRESTART < 0) return;
            INIGDM(NBASIS, NSUB, MLORBIT.ptr(), ISPLIT.ptr(), NGP.ptr(), NATOM);
            DISLMO(NBASIS, NSUB, MLORBIT.ptr(), ISPLIT.ptr(), NGP.ptr(), NATOM, NATBAS.ptr(), BASIS.ptr(), &W(NWK0), PGM.ptr(), DISCON, BONDLAB.ptr(), VBOLAB.ptr());
            NCORE = 0;
            NBOALL = 0;
            for (I_ = 1; I_ <= NSUB; ++I_) {
                for (J = 1; J <= MLORBIT(I_); ++J) {
                    NBOALL = NBOALL + 1;
                    NOCC(NBOALL) = 1;
                    if (METHOD(I_) == 1) {
                        NCORE = NCORE + 1;
                        NOCC(NBOALL) = 2;
                    }
                }
            }
            PIVBO(NBASIS, BASIS.ptr(), NB1ADD.ptr());
            LPIVBO(BASIS.ptr(), NB1ADD.ptr(), IOLVBO, NBONDALIST.ptr(), NSUB, VBOLAB.ptr());
            VBOLIB(BASIS.ptr(), NB1ADD.ptr(), IOLVBO, NSUB, VBOLAB.ptr());
        } else {
            GUESS2(NATOM, NATBAS.ptr(), NBASIS, BASIS.ptr(), &W(NSSS), &W(NWK0), NELE);
            NCORE = 0;
            NBOALL = 0;
            for (I_ = 1; I_ <= NSUB; ++I_) {
                for (J = 1; J <= MLORBIT(I_); ++J) {
                    NBOALL = NBOALL + 1;
                    NOCC(NBOALL) = 1;
                    if (METHOD(I_) == 1) {
                        NCORE = NCORE + 1;
                        NOCC(NBOALL) = 2;
                    }
                }
            }
        }
        for (I_ = NBOALL + 1; I_ <= NBASIS + NEXTRA; ++I_) {
            for (J = 1; J <= NBASIS; ++J) {
                XXX = VBRAND(lv<i64>(0));
                BASIS(NBASIS * (I_ - 1) + J) = XXX;
            }
        }
        RDGUES(NBASIS, BASIS.ptr(), IOTEMP, IOENGI);
        WTGUES(NBASIS, BASIS.ptr(), NBOALL, IOTEMP, IOENGI);
        READVEC(NBASIS, BASIS.ptr(), IOTEMP, IOENGI, VBOLAB.ptr());
    } else {
        for (K = 1; K <= NBASIS + NEXTRA; ++K) {
            VBOLAB(K).assign(lit("       "));
        }
        for (K = 1; K <= NLOCAL; ++K) {
            VBOLAB(K).assign(BONDLAB(K));
        }
        RESTARD(IOVBORB, IOENGI, NATOM, NSUB, MLORBIT.ptr(), METHOD.ptr(), NBASIS, BASIS.ptr(), DM1NON.ptr(), LHFLAG, LMOATM.ptr());
    }
    LOCVBO(NBASIS, BASIS.ptr(), NATOM, NATBAS.ptr(), IOENGI, &W(NSSS), &W(NWK0));
    for (I_ = 1; I_ <= NBASIS; ++I_) {
        II = (I_ - 1) * NBASIS - 1;
        for (J = 1; J <= NBASIS; ++J) {
            IJ = II + J;
            W(NWK1 + IJ) = W(NSSS - 1 + IJ00(I_, J));
        }
    }
    NSP = 0;
    MSUB = 1;
    for (I_ = 1; I_ <= NSUB; ++I_) {
        if (MELE(I_) == 0) {
            NSP = I_;
            MMSUB = MSUB;
            METHOD(I_) = 99;
        }
        MSUB = MSUB + MLORBIT(I_) * NBASIS;
    }
    if (NSP == 0) goto L111;
    GETSPH(NBASIS, BFLABE.ptr(), &W(NWK1), &W(NWK2), &W(NWK3), &W(NWK4), NNSP);
    NSPH = NBASIS - NNSP;
    for (J = 1; J <= NBASIS * NNSP; ++J) {
        BASIS(MMSUB - 1 + J) = W(NWK3 - 1 + J);
    }
    IISUB = 1;
    { const i64 hi103_ = NSUB;
      for (I_ = 1; I_ <= hi103_; ++I_) {
        if (I_ != NSP) {
            PROJEC(NBASIS, MLORBIT(I_), NSPH, &W(NWK1), &BASIS(IISUB), &W(NWK2), &W(NWK3), &W(NWK4));
        }
        IISUB = IISUB + MLORBIT(I_) * NBASIS;
    }
    }
    PROJEC(NBASIS, NSPH, NSPH, &W(NWK1), &BASIS(IISUB), &W(NWK2), &W(NWK3), &W(NWK4));
    L111:;
    NCORE = 0;
    NT = 0;
    for (I_ = 1; I_ <= NBASIS; ++I_) {
        II = (I_ - 1) * NBASIS;
        if (IBASIS(I_) > 0) {
            if (METHOD(IBASIS(I_)) == 1) {
                NCORE = NCORE + 1;
                for (J = 1; J <= NBASIS; ++J) {
                    W(NWK2 + NT) = BASIS(II + J);
                    NT = NT + 1;
                }
            }
        }
    }
    ORTHAB(NBASIS, NCORE, lv<i64>(NBASIS + NEXTRA), &W(NWK1), &W(NWK2), BASIS.ptr(), &W(NWK3));
    NT = 0;
    for (I_ = 1; I_ <= NBASIS + NEXTRA; ++I_) {
        II = (I_ - 1) * NBASIS;
        if (IBASIS(I_) > 0) {
            if (METHOD(IBASIS(I_)) == 1) {
                for (J = 1; J <= NBASIS; ++J) {
                    BASIS(II + J) = W(NWK2 + NT);
                    NT = NT + 1;
                }
            }
        }
    }
    SETNORB(NBASIS, NSUB, MLORBIT.ptr(), MNORBIT.ptr(), BASIS.ptr(), &W(NWK1), &W(NWK0), &W(NWK2));
    NX = 0;
    NL = 0;
    for (I_ = 1; I_ <= NSUB; ++I_) {
        if (MELE(I_) == 0) MNORBIT(I_) = MLORBIT(I_);
        NX = NX + MNORBIT(I_);
        NL = NL + MLORBIT(I_);
    }
    NVIR = NBASIS - NX;
    MBASIS = NL + NVIR;
    for (I_ = 1; I_ <= NSUB; ++I_) {
        if (METHOD(I_) == 1) {
            MWIN(I_) = MLORBIT(I_) + NVIR;
        }
    }
    for (I_ = 1; I_ <= NVIR; ++I_) {
        MMM1 = NWK0 - 1 + (NX + I_ - 1) * NBASIS;
        MMM2 = (NL + I_ - 1) * NBASIS;
        for (J = 1; J <= NBASIS; ++J) {
            W(MMM1 + J) = BASIS(MMM2 + J);
        }
    }
    INIBAS(NBASIS, NSUB, MLORBIT.ptr(), MNORBIT.ptr(), METHOD.ptr(), NBASIS, BASIS.ptr(), &W(NSSS), &W(NWK0), &W(NWK1), CNORM.ptr());
    if (IRESTART <= 0) ININDM(NSUB, MELE.ptr(), MLORBIT.ptr(), DM1NON.ptr());
    if (LPTALL == 1) MPRINT(BASIS.ptr(), W.ptr(), NBASIS, NORBI, lv<i64>(3), BFLABE.ptr(), VBOLAB.ptr());
    return;
}

void RESTARD(i64& __restrict__ IOVBORB, i64& __restrict__ IOENGI, i64& __restrict__ NATOM, i64& __restrict__ NSUB, i64* __restrict__ MLORBIT_p, i64* __restrict__ METHOD_p, i64& __restrict__ NBASIS, double* __restrict__ BASIS_p, double* __restrict__ DM1NON_p, i64& __restrict__ LHFLAG, i64* __restrict__ LMOATM_p) {
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    FArr<i64, 1> MLORBIT(MLORBIT_p, Dim(1, 0));
    FArr<i64, 1> METHOD(METHOD_p, Dim(1, 0));
    FArr<double, 1> BASIS(BASIS_p, Dim(1, 0));
    FArr<double, 1> DM1NON(DM1NON_p, Dim(1, 0));
    FArr<i64, 2> LMOATM(LMOATM_p, 5, Dim(1, 0));
    char BFLABEX_s[12000];
    CArr<1> BFLABEX(BFLABEX_s, 12, 1000);
    i64 MAPHF_s[100];
    FArr<i64, 1> MAPHF(MAPHF_s, 100);
    i64 MAPGRP_s[100];
    FArr<i64, 1> MAPGRP(MAPGRP_s, 100);
    i64 NORBST_s[100];
    FArr<i64, 1> NORBST(NORBST_s, 100);
    i64 NORBSTX_s[100];
    FArr<i64, 1> NORBSTX(NORBSTX_s, 100);
    i64 N1DADD_s[100];
    FArr<i64, 1> N1DADD(N1DADD_s, 100);
    i64 N1DADDX_s[100];
    FArr<i64, 1> N1DADDX(N1DADDX_s, 100);
    i64 MELEX_s[100];
    FArr<i64, 1> MELEX(MELEX_s, 100);
    static double BASISX_s[500000];
    FArr<double, 1> BASISX(BASISX_s, 500000L);
    static double DM1NONX_s[100000];
    FArr<double, 1> DM1NONX(DM1NONX_s, 100000L);
    i64 MLORBITX_s[99];
    FArr<i64, 1> MLORBITX(MLORBITX_s, 99);
    i64 METHODX_s[99];
    FArr<i64, 1> METHODX(METHODX_s, 99);
    i64 NSUBX{};
    i64 NDM1X{};
    i64 I_{};
    i64 NBASISX{};
    i64 NATOMX{};
    i64 NORBX{};
    i64 J{};
    i64 IEQ{};
    i64 IOK{};
    i64 NMAPHF{};
    i64 NORBT{};
    i64 NORB{};
    i64 NADD{};
    i64 JJ{};
    i64 NNORBT{};
    i64 K{};
    i64 NORB2{};
    i64 NORBP{};
    i64 JORBST{};
    i64 NADDJ{};
    i64 L{};
    i64 KL{};
    i64 KK{};
    i64 LL{};
    i64 KL2{};
    f_rewind(IOVBORB);
    {
        UIn ior_(IOVBORB, -1, nullptr);
        ior_ >> NSUBX;
        ior_ >> NDM1X;
        { i64 hi104_ = NSUBX;
        for (I_ = 1; I_ <= hi104_; ++I_) {
            ior_ >> MELEX(I_);
        }
        }
        { i64 hi105_ = NSUBX;
        for (I_ = 1; I_ <= hi105_; ++I_) {
            ior_ >> MLORBITX(I_);
        }
        }
        { i64 hi106_ = NSUBX;
        for (I_ = 1; I_ <= hi106_; ++I_) {
            ior_ >> METHODX(I_);
        }
        }
    }
    {
        UIn ior_(IOVBORB, -1, nullptr);
        ior_ >> NBASISX;
        ior_ >> NATOMX;
        ior_ >> NORBX;
        { i64 hi107_ = NBASISX;
        for (I_ = 1; I_ <= hi107_; ++I_) {
            ior_ >> BFLABEX(I_);
        }
        }
    }
    {
        UIn ior_(IOVBORB, -1, nullptr);
        { i64 hi108_ = NBASISX * NORBX;
        for (I_ = 1; I_ <= hi108_; ++I_) {
            ior_ >> BASISX(I_);
        }
        }
    }
    {
        UIn ior_(IOVBORB, -1, nullptr);
        { i64 hi109_ = NDM1X;
        for (I_ = 1; I_ <= hi109_; ++I_) {
            ior_ >> DM1NONX(I_);
        }
        }
    }
    if (LHFLAG >= 1) {
        {
            UIn ior_(IOVBORB, -1, nullptr);
            { i64 hi110_ = NORBX;
            for (J = 1; J <= hi110_; ++J) {
                { i64 hi111_ = 5;
                for (I_ = 1; I_ <= hi111_; ++I_) {
                    ior_ >> LMOATM(I_, J);
                }
                }
            }
            }
        }
    }
    if (NATOM > 10000000L) {
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << MELEX(1);
            iow_ << BFLABEX(1);
        }
    }
    if (NATOMX != NATOM || NBASIS != NBASISX) {
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit("THE RESTART FILE DOES NOT MATCH THE CURRENT ");
        }
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit("CALCULATION");
        }
        ABORT0(lit("RESTARD01 "));
    }
    NORBSTX(1) = 1;
    N1DADDX(1) = 1;
    for (I_ = 2; I_ <= NSUBX + 1; ++I_) {
        NORBSTX(I_) = NORBSTX(I_ - 1) + MLORBITX(I_ - 1);
        N1DADDX(I_) = N1DADDX(I_ - 1) + MLORBITX(I_ - 1) * (MLORBITX(I_ - 1) + 1) / 2;
    }
    NORBST(1) = 1;
    N1DADD(1) = 1;
    for (I_ = 2; I_ <= NSUB + 1; ++I_) {
        NORBST(I_) = NORBST(I_ - 1) + MLORBIT(I_ - 1);
        N1DADD(I_) = N1DADD(I_ - 1) + MLORBIT(I_ - 1) * (MLORBIT(I_ - 1) + 1) / 2;
    }
    for (I_ = 1; I_ <= N1DADD(NSUB + 1) - 1; ++I_) {
        DM1NON(I_) = 0.0e0;
    }
    RESTACOMP(NSUB, MLORBIT.ptr(), METHOD.ptr(), NSUBX, MLORBITX.ptr(), METHODX.ptr(), IEQ);
    for (I_ = 1; I_ <= NBASIS * NORBX; ++I_) {
        BASIS(I_) = BASISX(I_);
    }
    for (I_ = 1; I_ <= NDM1X; ++I_) {
        DM1NON(I_) = DM1NONX(I_);
    }
    if (IEQ == 1) {
        return;
    } else {
        LOCTOR(IOENGI, lit("$RESTARTMAPPING").p, lv<i64>(15), IOK, lv<i64>(0));
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit("SEARCH FOR RESTARTMAPPING");
        }
        if (IOK != 1) {
            {
                Out iow_(IOUTVB, nullptr, nullptr);
                iow_ << lit("A RESTART MAPPING FILE IS NEEDED");
            }
            {
                Out iow_(IOUTVB, nullptr, nullptr);
                iow_ << lit("IT CAN BE A INPUT ERROR");
            }
            ABORT0(lit("RESTARD02 "));
        }
        NMAPHF = 0;
        if (METHODX(1) == 1) NMAPHF = MLORBITX(1);
        for (I_ = 1; I_ <= NMAPHF; ++I_) {
            MAPHF(I_) = 1;
        }
        for (I_ = 1; I_ <= NSUBX; ++I_) {
            MAPGRP(I_) = I_;
        }
        if (NMAPHF > 0) {
            {
                In ior_(IOENGI, nullptr, nullptr);
                { i64 hi112_ = NMAPHF;
                for (I_ = 1; I_ <= hi112_; ++I_) {
                    ior_ >> MAPHF(I_);
                }
                }
            }
        }
        {
            In ior_(IOENGI, nullptr, nullptr);
            { i64 hi113_ = NSUBX;
            for (I_ = 1; I_ <= hi113_; ++I_) {
                ior_ >> MAPGRP(I_);
            }
            }
        }
        NORBT = 0;
        { const i64 hi114_ = NSUB;
          for (I_ = 1; I_ <= hi114_; ++I_) {
            NORB = 0;
            NADD = N1DADD(I_) - 1;
            for (J = 1; J <= NMAPHF; ++J) {
                JJ = (J - 1) * NBASIS;
                if (MAPHF(J) == I_) {
                    NORB = NORB + 1;
                    NORBT = NORBT + 1;
                    NNORBT = (NORBT - 1) * NBASIS;
                    for (K = 1; K <= NBASIS; ++K) {
                        BASIS(NNORBT + K) = BASISX(JJ + K);
                    }
                    NORB2 = NORB * (NORB + 1) / 2;
                    DM1NON(NADD + NORB2) = 2.0e0;
                }
            }
            for (J = 1; J <= NSUBX; ++J) {
                NORBP = NORB;
                JORBST = NORBSTX(J) - 1;
                NADDJ = N1DADDX(J) - 1;
                if (METHODX(J) != 1 && MAPGRP(J) == I_) {
                    for (K = 1; K <= MLORBITX(J); ++K) {
                        JJ = (JORBST + K - 1) * NBASIS;
                        NORB = NORB + 1;
                        NORBT = NORBT + 1;
                        NNORBT = (NORBT - 1) * NBASIS;
                        for (L = 1; L <= NBASIS; ++L) {
                            BASIS(NNORBT + L) = BASISX(JJ + L);
                        }
                    }
                    for (K = 1; K <= MLORBITX(J); ++K) {
                        for (L = 1; L <= K; ++L) {
                            KL = K * (K - 1) / 2 + L;
                            KK = NORBP + K;
                            LL = NORBP + L;
                            KL2 = KK * (KK - 1) / 2 + LL;
                            DM1NON(NADD + KL2) = DM1NONX(NADDJ + KL);
                        }
                    }
                }
            }
            if (NORB != MLORBIT(I_)) ABORT0(lit("RESTARD03 "));
        }
        }
    }
    return;
}

void RESTACOMP(i64& __restrict__ NSUB, i64* __restrict__ MLORBIT_p, i64* __restrict__ METHOD_p, i64& __restrict__ NSUBX, i64* __restrict__ MLORBITX_p, i64* __restrict__ METHODX_p, i64& __restrict__ IEQ) {
    FArr<i64, 1> MLORBIT(MLORBIT_p, Dim(1, 0));
    FArr<i64, 1> METHOD(METHOD_p, Dim(1, 0));
    FArr<i64, 1> MLORBITX(MLORBITX_p, Dim(1, 0));
    FArr<i64, 1> METHODX(METHODX_p, Dim(1, 0));
    i64 I_{};
    IEQ = 0;
    if (NSUB != NSUBX) return;
    for (I_ = 1; I_ <= NSUB; ++I_) {
        if (MLORBITX(I_) != MLORBIT(I_) || (METHOD(I_) == 1 && METHODX(I_) > 1) || (METHOD(I_) > 1 && METHODX(I_) == 1)) return;
    }
    IEQ = 1;
    return;
}
