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

// Input, atom data, symmetry and derivatives
// Translated from vb2000ints.f by tools/f2cpp (direct translation, Fortran names and
// semantics preserved).  Routines: START, CHKFIL, PACK2, ATOMS, READAT, PTGRP, READP, GETFIL, READA, READA4, PACK8, PACK4, READC, READF, READI, REREAD, RIJ, MOVORG, HELFEY, NUCDER, LENSEC, LENINT, DVINT, TIMIT, INPUT, OUTINT, RD2E00, IJKLG0, GETDON
#include "vb2000_decl.hpp"

void START() {
    constexpr i64 MAXCEN = 200;
    constexpr i64 MAXN3 = 600;
    constexpr i64 MAXEXP = 4400;
    constexpr i64 MAXBFN = 1350;
    constexpr i64 MAXSHL = 500;
    constexpr i64 MAXEX4 = MAXEXP * 4;
    constexpr i64 MAXSH1 = MAXSHL + 1;
    constexpr i64 MAXSH7 = (MAXSHL * 7 + 1) / 2 + 1;
    constexpr i64 MAXINA = (29 * MAXCEN) / 2 + 8;
    constexpr i64 MAXINB = 5 * MAXCEN + MAXBFN;
    constexpr i64 MAXSYM = 251 + 12 * MAXSHL;
    i64& ISEL = *reinterpret_cast<i64*>(cb_DISC + 0);
    i64& ISELR = *reinterpret_cast<i64*>(cb_DISC + 8);
    i64& ISELW = *reinterpret_cast<i64*>(cb_DISC + 16);
    i64& IREP = *reinterpret_cast<i64*>(cb_DISC + 24);
    i64& ICHEK = *reinterpret_cast<i64*>(cb_DISC + 32);
    FArr<i64, 1> IPOS(reinterpret_cast<i64*>(cb_DISC + 40), 16);
    FArr<i64, 1> IBLKSZ(reinterpret_cast<i64*>(cb_DISC + 168), 16);
    CArr<1> NAM((cb_DISCB + 0), 64, 16);
    double& TSTART = *reinterpret_cast<double*>(cb_TIMEX + 0);
    double& TI = *reinterpret_cast<double*>(cb_TIMEX + 8);
    double& TX = *reinterpret_cast<double*>(cb_TIMEX + 16);
    double& TIM = *reinterpret_cast<double*>(cb_TIMEX + 24);
    double& TTGO = *reinterpret_cast<double*>(cb_TIMEX + 32);
    double& TIMMAX = *reinterpret_cast<double*>(cb_TIMEX + 40);
    i64& JREC = *reinterpret_cast<i64*>(cb_WORK + 0);
    i64& JUMP = *reinterpret_cast<i64*>(cb_WORK + 8);
    FArr<i64, 1> ISTT(reinterpret_cast<i64*>(cb_WORK + 16), 40);
    FArr<i64, 1> INUMB(reinterpret_cast<i64*>(cb_WORK + 336), 40);
    i64& IWIDTH = *reinterpret_cast<i64*>(cb_WORK + 656);
    CArr<1> IAAA((cb_WORKB + 0), 1, 80);
    i64& ISECD1 = *reinterpret_cast<i64*>(cb_PRPSEC + 0);
    i64& ITYPD1 = *reinterpret_cast<i64*>(cb_PRPSEC + 8);
    i64& ISECD2 = *reinterpret_cast<i64*>(cb_PRPSEC + 16);
    i64& ITYPD2 = *reinterpret_cast<i64*>(cb_PRPSEC + 24);
    lgc& LMOS = *reinterpret_cast<lgc*>(cb_PRPSEC + 32);
    i64& ISECV = *reinterpret_cast<i64*>(cb_PRPSEC + 40);
    i64& ITYPV = *reinterpret_cast<i64*>(cb_PRPSEC + 48);
    i64& ISECD3 = *reinterpret_cast<i64*>(cb_PRPSEC + 56);
    i64& ITYPD3 = *reinterpret_cast<i64*>(cb_PRPSEC + 64);
    lgc& LNUCL = *reinterpret_cast<lgc*>(cb_PRPSEC + 72);
    double& GX = *reinterpret_cast<double*>(cb_PRPSEC + 80);
    double& GY = *reinterpret_cast<double*>(cb_PRPSEC + 88);
    double& GZ = *reinterpret_cast<double*>(cb_PRPSEC + 96);
    double& EN = *reinterpret_cast<double*>(cb_SCFBLK + 0);
    double& ETOT = *reinterpret_cast<double*>(cb_SCFBLK + 8);
    double& EHF = *reinterpret_cast<double*>(cb_SCFBLK + 16);
    FArr<double, 1> SH1(reinterpret_cast<double*>(cb_SCFBLK + 24), 2);
    FArr<double, 1> SH2(reinterpret_cast<double*>(cb_SCFBLK + 40), 2);
    FArr<double, 1> GAP1(reinterpret_cast<double*>(cb_SCFBLK + 56), 2);
    FArr<double, 1> GAP2(reinterpret_cast<double*>(cb_SCFBLK + 72), 2);
    double& D12 = *reinterpret_cast<double*>(cb_SCFBLK + 88);
    double& D13 = *reinterpret_cast<double*>(cb_SCFBLK + 96);
    double& D23 = *reinterpret_cast<double*>(cb_SCFBLK + 104);
    double& CANA = *reinterpret_cast<double*>(cb_SCFBLK + 112);
    double& CANB = *reinterpret_cast<double*>(cb_SCFBLK + 120);
    double& CANC = *reinterpret_cast<double*>(cb_SCFBLK + 128);
    lgc& FIXED = *reinterpret_cast<lgc*>(cb_SCFBLK + 136);
    lgc& LEX = *reinterpret_cast<lgc*>(cb_SCFBLK + 144);
    lgc& LDAM12 = *reinterpret_cast<lgc*>(cb_SCFBLK + 152);
    lgc& LDAM13 = *reinterpret_cast<lgc*>(cb_SCFBLK + 160);
    lgc& LDAM23 = *reinterpret_cast<lgc*>(cb_SCFBLK + 168);
    lgc& LDIIS = *reinterpret_cast<lgc*>(cb_SCFBLK + 176);
    i64& NCYC = *reinterpret_cast<i64*>(cb_SCFBLK + 184);
    i64& ISCHM = *reinterpret_cast<i64*>(cb_SCFBLK + 192);
    i64& LOCK = *reinterpret_cast<i64*>(cb_SCFBLK + 200);
    i64& MAXIT = *reinterpret_cast<i64*>(cb_SCFBLK + 208);
    i64& NCONV = *reinterpret_cast<i64*>(cb_SCFBLK + 216);
    i64& LOKCYC = *reinterpret_cast<i64*>(cb_SCFBLK + 224);
    FArr<i64, 2> ISWOP(reinterpret_cast<i64*>(cb_GESBLK + 0), 2, 25);
    i64& NSWOP = *reinterpret_cast<i64*>(cb_GESBLK + 400);
    i64& IFILVA = *reinterpret_cast<i64*>(cb_GESBLK + 408);
    i64& IBLKA1 = *reinterpret_cast<i64*>(cb_GESBLK + 416);
    i64& NAT = *reinterpret_cast<i64*>(cb_INFOA + 0);
    i64& ICH = *reinterpret_cast<i64*>(cb_INFOA + 8);
    i64& MUL = *reinterpret_cast<i64*>(cb_INFOA + 16);
    i64& NUM = *reinterpret_cast<i64*>(cb_INFOA + 24);
    i64& NX = *reinterpret_cast<i64*>(cb_INFOA + 32);
    i64& NE = *reinterpret_cast<i64*>(cb_INFOA + 40);
    i64& NA = *reinterpret_cast<i64*>(cb_INFOA + 48);
    i64& NB = *reinterpret_cast<i64*>(cb_INFOA + 56);
    FArr<double, 1> ZAN(reinterpret_cast<double*>(cb_INFOA + 64), MAXCEN);
    FArr<double, 2> C(reinterpret_cast<double*>(cb_INFOA + 1664), 3, MAXCEN);
    i64& NVAR = *reinterpret_cast<i64*>(cb_INFOA + 6464);
    i64& NPAR = *reinterpret_cast<i64*>(cb_INFOA + 6472);
    i64& NVAL = *reinterpret_cast<i64*>(cb_INFOA + 6480);
    i64& NUQ = *reinterpret_cast<i64*>(cb_INFOA + 6488);
    double& CFR = *reinterpret_cast<double*>(cb_INFOA + 6496);
    double& CFA = *reinterpret_cast<double*>(cb_INFOA + 6504);
    FArr<i64, 1> KONTYP(reinterpret_cast<i64*>(cb_INFOA + 6512), MAXCEN);
    FArr<i64, 1> P1(reinterpret_cast<i64*>(cb_INFOA + 8112), MAXCEN);
    FArr<i64, 1> P2(reinterpret_cast<i64*>(cb_INFOA + 9712), MAXCEN);
    FArr<i64, 1> P3(reinterpret_cast<i64*>(cb_INFOA + 11312), MAXCEN);
    FArr<i64, 1> KR(reinterpret_cast<i64*>(cb_INFOA + 12912), MAXCEN);
    FArr<i64, 1> KA(reinterpret_cast<i64*>(cb_INFOA + 14512), MAXCEN);
    FArr<i64, 1> KB(reinterpret_cast<i64*>(cb_INFOA + 16112), MAXCEN);
    FArr<double, 1> PARVAL(reinterpret_cast<double*>(cb_INFOA + 17712), MAXN3);
    FArr<double, 1> ZIN(reinterpret_cast<double*>(cb_INFOA + 22512), MAXCEN);
    FArr<double, 1> X(reinterpret_cast<double*>(cb_INFOA + 24112), MAXN3);
    CArr<1> ANAM((cb_INFOB + 0), 8, MAXCEN);
    CArr<1> BFLAB((cb_INFOB + 1600), 12, MAXBFN);
    CArr<1> PARNAM((cb_INFOB + 17800), 8, MAXN3);
    CArr<1> ATNAME((cb_INFOB + 22600), 8, MAXCEN);
    FArr<double, 1> EX(reinterpret_cast<double*>(cb_NSHEL + 0), MAXEXP);
    FArr<double, 1> CS(reinterpret_cast<double*>(cb_NSHEL + 35200), MAXEXP);
    FArr<double, 1> CP(reinterpret_cast<double*>(cb_NSHEL + 70400), MAXEXP);
    FArr<double, 1> CD(reinterpret_cast<double*>(cb_NSHEL + 105600), MAXEXP);
    FArr<i64, 1> KSTART(reinterpret_cast<i64*>(cb_NSHEL + 140800), MAXSHL);
    FArr<i64, 1> KATOM(reinterpret_cast<i64*>(cb_NSHEL + 144800), MAXSHL);
    FArr<i64, 1> KTYPE(reinterpret_cast<i64*>(cb_NSHEL + 148800), MAXSHL);
    FArr<i64, 1> KNG(reinterpret_cast<i64*>(cb_NSHEL + 152800), MAXSHL);
    FArr<i64, 1> KLOC(reinterpret_cast<i64*>(cb_NSHEL + 156800), MAXSHL);
    FArr<i64, 1> KMIN(reinterpret_cast<i64*>(cb_NSHEL + 160800), MAXSHL);
    FArr<i64, 1> KMAX(reinterpret_cast<i64*>(cb_NSHEL + 164800), MAXSHL);
    i64& NSHELL = *reinterpret_cast<i64*>(cb_NSHEL + 168800);
    i64& NSEL2 = *reinterpret_cast<i64*>(cb_NSHEL + 168808);
    FArr<double, 1> T(reinterpret_cast<double*>(cb_SYMTRY + 0), 216);
    FArr<i64, 2> ISO(reinterpret_cast<i64*>(cb_SYMTRY + 1728), MAXSH1, 24);
    i64& NT = *reinterpret_cast<i64*>(cb_SYMTRY + 97920);
    i64& NT2 = *reinterpret_cast<i64*>(cb_SYMTRY + 97928);
    FArr<double, 1> XXX(reinterpret_cast<double*>(cb_SYMTRY + 97936), 21);
    i64& INDEX = *reinterpret_cast<i64*>(cb_SYMTRY + 98104);
    i64& NAXIS = *reinterpret_cast<i64*>(cb_SYMTRY + 98112);
    FStr GROUP((cb_SYMTRB + 0), 8);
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
    CArr<1> TITLE((cb_OPTNSB + 0), 8, 10);
    FStr SCFTYP((cb_OPTNSB + 80), 8);
    FStr RUNTYP((cb_OPTNSB + 88), 8);
    FStr GUESS((cb_OPTNSB + 96), 8);
    FStr CONF((cb_OPTNSB + 104), 8);
    i64& NUM3 = *reinterpret_cast<i64*>(cb_SECTOR + 0);
    i64& IBLK3 = *reinterpret_cast<i64*>(cb_SECTOR + 8);
    FArr<i64, 1> IODA(reinterpret_cast<i64*>(cb_SECTOR + 16), 24);
    FArr<i64, 1> ICLASS(reinterpret_cast<i64*>(cb_SECTOR + 208), 24);
    FArr<i64, 1> ILEN(reinterpret_cast<i64*>(cb_SECTOR + 400), 24);
    i64& MAXB = *reinterpret_cast<i64*>(cb_SECTOR + 592);
    i64& KBLKLA = *reinterpret_cast<i64*>(cb_SECTOR + 600);
    lgc& REVISE = *reinterpret_cast<lgc*>(cb_SECTOR + 608);
    FArr<double, 1> AMS(reinterpret_cast<double*>(cb_ATMWT + 0), 37);
    FArr<double, 1> AMASS(reinterpret_cast<double*>(cb_ATMWT + 296), MAXCEN);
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
    char* eq0_ = reinterpret_cast<char*>(&NAT) - 0;
    FArr<double, 1> ATDAT(reinterpret_cast<double*>(eq0_ + 0), 2);
    lgc LBASIS{};
    lgc LCM{};
    static char BFNAM_s[40];
    CArr<1> BFNAM(BFNAM_s, 4, 10);
    static char ATNAM_s[148];
    CArr<1> ATNAM(ATNAM_s, 4, 37);
    char IFILEV_s[4];
    FStr IFILEV(IFILEV_s, 4);
    IFILEV.fill();
    static char ANG_s[8];
    FStr ANG(ANG_s, 8);
    static char BLANK_s[8];
    FStr BLANK(BLANK_s, 8);
    static char DEG_s[8];
    FStr DEG(DEG_s, 8);
    char BUFF_s[8];
    FStr BUFF(BUFF_s, 8);
    BUFF.fill();
    char CHECK_s[8];
    FStr CHECK(CHECK_s, 8);
    CHECK.fill();
    static char COMMNT_s[8];
    FStr COMMNT(COMMNT_s, 8);
    static char FIX_s[8];
    FStr FIX(FIX_s, 8);
    static char STOP_s[8];
    FStr STOP(STOP_s, 8);
    static char ALTER_s[8];
    FStr ALTER(ALTER_s, 8);
    static char NO_s[8];
    FStr NO(NO_s, 8);
    static char OFF_s[8];
    FStr OFF(OFF_s, 8);
    static char YES_s[8];
    FStr YES(YES_s, 8);
    static char ON_s[8];
    FStr ON(ON_s, 8);
    static char CLOSED_s[8];
    FStr CLOSED(CLOSED_s, 8);
    static char OSCF_s[8];
    FStr OSCF(OSCF_s, 8);
    char WORDS_s[488];
    CArr<1> WORDS(WORDS_s, 8, 61);
    static char OPTS_s[408];
    CArr<1> OPTS(OPTS_s, 8, 51);
    static char TYPES_s[80];
    CArr<1> TYPES(TYPES_s, 8, 10);
    double R_s[500];
    FArr<double, 1> R(R_s, MAXSHL);
    static double ONE{};
    static double BOHR{};
    i64 I_{};
    i64 IBLOK{};
    i64 KEY{};
    i64 J{};
    i64 ITOLI{};
    i64 ICUTI{};
    i64 NNNN{};
    i64 LLLL{};
    i64 K{};
    i64 IZ{};
    i64 NITEMS{};
    i64 NFILE{};
    i64 ITEM{};
    double Z{};
    i64 IBLKA2{};
    i64 IB2V1{};
    i64 IB2V2{};
    double SHB{};
    double SHD{};
    double SHA{};
    double SHC{};
    i64 N{};
    i64 II{};
    i64 IAT{};
    i64 MINI{};
    i64 MAXI{};
    i64 IPASS{};
    double FAC{};
    i64 MAX_{};
    i64 MIN_{};
    i64 NDOUB{};
    i64 NSINA{};
    i64 NSINB{};
    i64 LBLOK{};
    static const char FMT_70[] = "(10A8)";
    static const char FMT_80[] = "(1H0/10A8//)";
    static const char FMT_250[] = "(1H0/10X, 'JOB RESTORED FROM DUMPFILE ', A4    ///10X,'ORIGINAL TITLE WAS  ',//10A8    ///10X,'RUN NUMBER  ',I4)";
    static const char FMT_1481[] = "(1H ,'You cannot move the origin before reading the',' geometry.')";
    static const char FMT_1060[] = "(///////    /1X,'MAIN FILE ON   ',2X,A40,' STARTING AT BLOCK',I4//    /1H0, 'START')";
    static const char FMT_1070[] = "(/' TIME LIMIT = ',F10.3 /    ' OUTPUT OPTION = ',I5/    ' PREFACTOR TOLERANCE FOR INTEGRALS = 1.0D-',I2/    ' INTEGRAL CUTOFF = 1.0D-',I2/    ' OPTION FOR NORMALIZATION OF BASIS FUNCTIONS = ',I5/    ' OPTION FOR UNNORMALIZATION OF PRIMITIVES = ',I5/    ' RESTART OPTION = ',I5//    ' STARTING SHELLS FOR 2E-INTEGRALS = ',4I5/    ' RECORD NUMBER = ',I10/    ' LOCATION OF FIRST INTEGRAL IN THIS RECORD = ',I5)";
    static const char FMT_1100[] = "(/10X,'INTERNUCLEAR DISTANCES ( A.U.)'/10X,30(1H-))";
    static const char FMT_1130[] = "(1H )";
    static const char FMT_1140[] = "(17X,5(3X,A8,4X))";
    static const char FMT_1160[] = "(I3,2X,A8,2X,5F13.6)";
    static const char FMT_1180[] = "(/10X,'INTERNUCLEAR DISTANCES (ANGS.)'/10X,30(1H-))";
    static const char FMT_1200[] = "(/' TOTAL NUMBER OF SHELLS                      =',I5/    ' TOTAL NUMBER OF BASIS FUNCTIONS             =',I5/    ' NUMBER OF ELECTRONS                         =',I5/    ' CHARGE OF MOLECULE                          =',I5/    ' STATE MULTIPLICITY                          =',I5/    ' NUMBER OF DOUBLY OCCUPIED ORBITALS          =',I5/    ' NO OF SINGLY OCCUPIED ORBITALS (ALPHA)      =',I5/    ' NO OF SINGLY OCCUPIED ORBITALS (BETA)       =',I5/    ' TOTAL NUMBER OF ATOMS                       =',I5)";
    static const char FMT_1291[] = "(1H ,'MULTIPLICITY NOT ONE WITH SCF CLOSED')";
    static const char FMT_1290[] = "(' Multiplicity inconsistent with number of electrons'    /' JOB ABANDONED')";
    static const char FMT_1310[] = "(' SCFTYP = ',A8   / ' RUNTYP = ',A8     /'  GUESS = ',A8)";
    static bool data_done_ = false;
    if (!data_done_) {
        data_done_ = true;
        BFNAM.at0(0).assign(lit(" s"));
        BFNAM.at0(1).assign(lit(" x"));
        BFNAM.at0(2).assign(lit(" y"));
        BFNAM.at0(3).assign(lit(" z"));
        BFNAM.at0(4).assign(lit("xx"));
        BFNAM.at0(5).assign(lit("yy"));
        BFNAM.at0(6).assign(lit("zz"));
        BFNAM.at0(7).assign(lit("xy"));
        BFNAM.at0(8).assign(lit("xz"));
        BFNAM.at0(9).assign(lit("yz"));
        ATNAM.at0(0).assign(lit(" H"));
        ATNAM.at0(1).assign(lit("He"));
        ATNAM.at0(2).assign(lit("Li"));
        ATNAM.at0(3).assign(lit("Be"));
        ATNAM.at0(4).assign(lit(" B"));
        ATNAM.at0(5).assign(lit(" C"));
        ATNAM.at0(6).assign(lit(" N"));
        ATNAM.at0(7).assign(lit(" O"));
        ATNAM.at0(8).assign(lit(" F"));
        ATNAM.at0(9).assign(lit("Ne"));
        ATNAM.at0(10).assign(lit("Na"));
        ATNAM.at0(11).assign(lit("Mg"));
        ATNAM.at0(12).assign(lit("Al"));
        ATNAM.at0(13).assign(lit("Si"));
        ATNAM.at0(14).assign(lit(" P"));
        ATNAM.at0(15).assign(lit(" S"));
        ATNAM.at0(16).assign(lit("Cl"));
        ATNAM.at0(17).assign(lit("Ar"));
        ATNAM.at0(18).assign(lit(" K"));
        ATNAM.at0(19).assign(lit("Ca"));
        ATNAM.at0(20).assign(lit("Sc"));
        ATNAM.at0(21).assign(lit("Ti"));
        ATNAM.at0(22).assign(lit(" V"));
        ATNAM.at0(23).assign(lit("Cr"));
        ATNAM.at0(24).assign(lit("Mn"));
        ATNAM.at0(25).assign(lit("Fe"));
        ATNAM.at0(26).assign(lit("Co"));
        ATNAM.at0(27).assign(lit("Ni"));
        ATNAM.at0(28).assign(lit("Cu"));
        ATNAM.at0(29).assign(lit("Zn"));
        ATNAM.at0(30).assign(lit("Ga"));
        ATNAM.at0(31).assign(lit("Ge"));
        ATNAM.at0(32).assign(lit("As"));
        ATNAM.at0(33).assign(lit("Se"));
        ATNAM.at0(34).assign(lit("Br"));
        ATNAM.at0(35).assign(lit("Kr"));
        ATNAM.at0(36).assign(lit("  "));
        BLANK.assign(lit("        "));
        ONE = 1.0e0;
        BOHR = 0.52917724924e0;
        OSCF.assign(lit("OSCF"));
        CLOSED.assign(lit("CLOSED"));
        OPTS.at0(0).assign(lit("TITLE"));
        OPTS.at0(1).assign(lit("SYMMETRY"));
        OPTS.at0(2).assign(lit("PRINT"));
        OPTS.at0(3).assign(lit("ACCURACY"));
        OPTS.at0(4).assign(lit("NORM"));
        OPTS.at0(5).assign(lit("LEVEL"));
        OPTS.at0(6).assign(lit("RESTORE"));
        OPTS.at0(7).assign(lit("CHARGE"));
        OPTS.at0(8).assign(lit("MULTIPLI"));
        OPTS.at0(9).assign(lit("SCFTYP"));
        OPTS.at0(10).assign(lit(" OSCF"));
        OPTS.at0(11).assign(lit("ANGSTROM"));
        OPTS.at0(12).assign(lit("MAINFILE"));
        OPTS.at0(13).assign(lit("DUMPFILE"));
        OPTS.at0(14).assign(lit("SCRATCHF"));
        OPTS.at0(15).assign(lit("WEIGHTS"));
        OPTS.at0(16).assign(lit("GEOMETRY"));
        OPTS.at0(17).assign(lit("ATOMS"));
        OPTS.at0(18).assign(lit("MAXIT"));
        OPTS.at0(19).assign(lit("CONVERGE"));
        OPTS.at0(20).assign(lit("GUESS"));
        OPTS.at0(21).assign(lit("START"));
        OPTS.at0(22).assign(lit("RUNTYP"));
        OPTS.at0(23).assign(lit("SHIFT"));
        OPTS.at0(24).assign(lit("DIIS"));
        OPTS.at0(25).assign(lit("LOCK"));
        OPTS.at0(26).assign(lit("TIME"));
        OPTS.at0(27).assign(lit("SKIP"));
        OPTS.at0(28).assign(lit("IMPTPRIN"));
        OPTS.at0(29).assign(lit(" END"));
        OPTS.at0(30).assign(lit("FINISH"));
        OPTS.at0(31).assign(lit("VARIABLE"));
        OPTS.at0(32).assign(lit("CONSTANT"));
        OPTS.at0(33).assign(lit("NOTE"));
        OPTS.at0(34).assign(lit("NCOORB"));
        OPTS.at0(35).assign(lit("SWAP"));
        OPTS.at0(36).assign(lit("EXTRAPOL"));
        OPTS.at0(37).assign(lit("CANONICA"));
        OPTS.at0(38).assign(lit("WIDTH"));
        OPTS.at0(39).assign(lit("GRADTOL"));
        OPTS.at0(40).assign(lit("DAMP12"));
        OPTS.at0(41).assign(lit("DAMP13"));
        OPTS.at0(42).assign(lit("DAMP23"));
        OPTS.at0(43).assign(lit("STEPSIZE"));
        OPTS.at0(44).assign(lit("NPOINTS"));
        OPTS.at0(45).assign(lit("DENSITY"));
        OPTS.at0(46).assign(lit("MOS"));
        OPTS.at0(47).assign(lit("NONUCLEA"));
        OPTS.at0(48).assign(lit("ORIGIN"));
        OPTS.at0(49).assign(lit("GAUGE"));
        OPTS.at0(50).assign(lit("        "));
        TYPES.at0(0).assign(lit("HFSCF"));
        TYPES.at0(1).assign(lit("CHECK"));
        TYPES.at0(2).assign(lit("INTEGRAL"));
        TYPES.at0(3).assign(lit("SCF"));
        TYPES.at0(4).assign(lit("GRADIENT"));
        TYPES.at0(5).assign(lit("GRADONE"));
        TYPES.at0(6).assign(lit("OPTIMIZE"));
        TYPES.at0(7).assign(lit("FORCE"));
        TYPES.at0(8).assign(lit("PROPERTY"));
        TYPES.at0(9).assign(lit("        "));
        FIX.assign(lit("FIXED"));
        STOP.assign(lit("END"));
        ALTER.assign(lit("ALTER"));
        YES.assign(lit("YES"));
        ON.assign(lit("ON"));
        NO.assign(lit("NO"));
        OFF.assign(lit("OFF"));
        COMMNT.assign(lit("NOTE"));
        ANG.assign(lit("A"));
        DEG.assign(lit("D"));
    }
    for (I_ = 1; I_ <= 51; ++I_) {
        WORDS(I_).assign(OPTS(I_));
    }
    for (I_ = 52; I_ <= 61; ++I_) {
        WORDS(I_).assign(TYPES(I_ - 51));
    }
    IBLOK = 0;
    KEY = 1;
    LBASIS = 0;
    L20:;
    READC();
    if (JUMP == 0) goto L20;
    READA(BUFF);
    for (I_ = 1; I_ <= 51; ++I_) {
        if ((fcmp(BUFF, WORDS(I_)) == 0)) {
            switch (I_) {
                case 1: goto L60;
                case 2: goto L90;
                case 3: goto L200;
                case 4: goto L210;
                case 5: goto L220;
                case 6: goto L750;
                case 7: goto L240;
                case 8: goto L270;
                case 9: goto L280;
                case 10: goto L710;
                case 11: goto L720;
                case 12: goto L290;
                case 13: goto L310;
                case 14: goto L320;
                case 15: goto L330;
                case 16: goto L610;
                case 17: goto L370;
                case 18: goto L380;
                case 19: goto L410;
                case 20: goto L420;
                case 21: goto L440;
                case 22: goto L1050;
                case 23: goto L620;
                case 24: goto L750;
                case 25: goto L960;
                case 26: goto L770;
                case 27: goto L45;
                case 28: goto L700;
                case 29: goto L650;
                case 30: goto L40;
                case 31: goto L40;
                case 32: goto L800;
                case 33: goto L830;
                case 34: goto L20;
                case 35: goto L160;
                case 36: goto L780;
                case 37: goto L100;
                case 38: goto L340;
                case 39: goto L50;
                case 40: goto L910;
                case 41: goto L110;
                case 42: goto L120;
                case 43: goto L130;
                case 44: goto L930;
                case 45: goto L940;
                case 46: goto L1460;
                case 47: goto L1470;
                case 48: goto L1450;
                case 49: goto L1480;
                case 50: goto L1490;
                case 51: goto L20;
                case 52: goto L1040;
                case 53: goto L30;
                case 54: goto L1040;
                case 55: goto L1040;
                case 56: goto L1040;
                case 57: goto L1040;
                case 58: goto L1040;
                case 59: goto L1040;
                case 60: goto L1040;
                case 61: goto L20;
                default: break;
            }
        }
        L30:;
    }
    HONDER(lv<i64>(1));
    L40:;
    RUNTYP.assign(WORDS(31));
    return;
    L45:;
    READF(TIMLIM);
    TIMMAX = TIMLIM;
    goto L20;
    L50:;
    READI(IWIDTH);
    goto L20;
    L60:;
    {
        In ior_(IR, FMT_70, nullptr);
        { i64 hi474_ = 10;
        for (I_ = 1; I_ <= hi474_; ++I_) {
            ior_ >> TITLE(I_);
        }
        }
    }
    {
        Out iow_(IW, FMT_80, nullptr);
        { i64 hi475_ = 10;
        for (J = 1; J <= hi475_; ++J) {
            iow_ << TITLE(J);
        }
        }
    }
    goto L20;
    L90:;
    PTGRP(NPRINT, IW);
    goto L20;
    L100:;
    LEX = 1;
    READA(BUFF);
    if ((fcmp(BUFF, NO) == 0) || (fcmp(BUFF, OFF) == 0)) LEX = 0;
    goto L20;
    L110:;
    READF(D12);
    LDAM12 = 1;
    goto L20;
    L120:;
    READF(D13);
    LDAM13 = 1;
    goto L20;
    L130:;
    READF(D23);
    LDAM23 = 1;
    goto L20;
    L340:;
    READF(CANA);
    READF(CANB);
    READF(CANC);
    goto L20;
    L160:;
    READI(NCOORB);
    goto L20;
    L200:;
    READI(NPRINT);
    goto L20;
    L210:;
    READI(ITOL);
    READI(ICUT);
    READI(ITOLI);
    READI(ICUTI);
    if (ITOLI == 0) ITOLI = ITOL;
    if (ICUTI == 0) ICUTI = ICUT;
    goto L20;
    L220:;
    READI(NORMF);
    READI(NORMP);
    goto L20;
    L240:;
    if (JUMP > 1) GETFIL(NNNN, &IBLKD, &LLLL, &IFILD);
    NUM3 = IFILD;
    IBLK3 = IBLKD;
    SECINI(IBLKD, IFILD);
    SECGET(ISEX(4), lv<i64>(4), IBLOK);
    READQ(&VIBSIZ, lv<i64>(50), IBLOK, IFILD);
    SECGET(ISEX(24), lv<i64>(24), IBLOK);
    READQC(TITLE.ptr(), lv<i64>(14), IBLOK, IFILD);
    SECGET(ISEX(1), lv<i64>(1), IBLOK);
    READQ(T.ptr(), LDA(ISEX(1)), IBLOK, IFILD);
    SECGET(ISEX(21), lv<i64>(21), IBLOK);
    READQC(GROUP.p, LDA(ISEX(21)), IBLOK, IFILD);
    SECGET(ISEX(2), lv<i64>(2), IBLOK);
    READQ(ATDAT.ptr(), LDA(ISEX(2)), IBLOK, IFILD);
    SECGET(ISEX(22), lv<i64>(22), IBLOK);
    READQC(ANAM.ptr(), LDA(ISEX(22)), IBLOK, IFILD);
    SECGET(ISEX(3), lv<i64>(3), IBLOK);
    READQ(EX.ptr(), LDA(ISEX(3)), IBLOK, IFILD);
    SECGET(ISEX(13), lv<i64>(13), IBLOK);
    READQ(&EN, LDA(ISEX(13)), IBLOK, IFILD);
    {
        Out iow_(IW, FMT_250, nullptr);
        iow_ << NAM(IFILD);
        { i64 hi476_ = 10;
        for (K = 1; K <= hi476_; ++K) {
            iow_ << TITLE(K);
        }
        }
        iow_ << NRUNS;
    }
    NRUNS = NRUNS + 1;
    for (I_ = 1; I_ <= NAT; ++I_) {
        IZ = std::trunc(ZAN(I_) + 0.1f);
        if (IZ <= 0 || IZ > 36) IZ = 37;
        AMASS(I_) = AMS(IZ);
    }
    goto L20;
    L270:;
    READI(ICH);
    goto L20;
    L280:;
    READI(NMUL(1));
    READI(NMUL(2));
    if (NMUL(2) == 0) NMUL(2) = 1;
    MUL = NMUL(1) + NMUL(2) - 1;
    goto L20;
    L290:;
    CFR = 1e0 / BOHR;
    goto L20;
    L1460:;
    READI(ISECD1);
    READI(ITYPD1);
    if (NITEMS == 3) goto L20;
    READI(ISECD2);
    READI(ITYPD2);
    if (NITEMS == 5) goto L20;
    READI(ISECD3);
    READI(ITYPD3);
    goto L20;
    L1470:;
    LMOS = 1;
    READI(ISECV);
    READI(ITYPV);
    goto L20;
    L1450:;
    LNUCL = 0;
    goto L20;
    L1480:;
    if (NAT == 0) {
        {
            Out iow_(6, FMT_1481, nullptr);
        }
    }
    if (NAT == 0) {
        {
            Out iow_(IW, FMT_1481, nullptr);
        }
    }
    if (NAT == 0) f_stop();
    MOVORG();
    goto L20;
    L1490:;
    READF(GX);
    READF(GY);
    READF(GZ);
    goto L20;
    L310:;
    GETFIL(NFILE, &IBLKM, &MBLKM, &IFILM);
    goto L20;
    L320:;
    GETFIL(NNNN, &IBLKD, &LLLL, &IFILD);
    NUM3 = IFILD;
    IBLK3 = IBLKD;
    goto L20;
    L330:;
    GETFIL(NNNN, &IBLKS, &LLLL, &IFILS);
    goto L20;
    L370:;
    LBASIS = 1;
    L380:;
    ATOMS(LBASIS);
    LBASIS = 0;
    STRUCT(NAT, C.ptr(), ZAN.ptr());
    for (I_ = 1; I_ <= NAT; ++I_) {
        IZ = std::trunc(ZAN(I_) + 0.1f);
        if (IZ <= 0 || IZ > 36) IZ = 37;
        AMASS(I_) = AMS(IZ);
    }
    goto L20;
    L610:;
    READC();
    READA(BUFF);
    if ((fcmp(BUFF, STOP) == 0)) goto L20;
    ITEM = 0;
    READI(IZ);
    READF(Z);
    AMASS(IZ) = Z;
    goto L610;
    L410:;
    READI(MAXIT);
    goto L20;
    L420:;
    READI(NCONV);
    goto L20;
    L440:;
    READA(GUESS);
    if ((fcmp(GUESS, WORDS(7)) == 0)) goto L450;
    goto L20;
    L450:;
    if (JUMP > 2) goto L460;
    IFILVA = IFILD;
    IBLKA1 = 0;
    IBLKA2 = 0;
    goto L20;
    L460:;
    READA4(IFILEV);
    for (I_ = 1; I_ <= 16; ++I_) {
        if ((fcmp(IFILEV, NAM(I_)) == 0)) IFILVA = I_;
    }
    READI(IBLKA1);
    READI(IBLKA2);
    if (JREC >= JUMP) goto L20;
    READA4(IFILEV);
    READI(IB2V1);
    READI(IB2V2);
    goto L20;
    L710:;
    READA(SCFTYP);
    goto L20;
    L720:;
    SCFTYP.assign(BUFF);
    goto L20;
    L620:;
    READA(RUNTYP);
    for (KEY = 1; KEY <= 10; ++KEY) {
        if ((fcmp(WORDS(51 + KEY), RUNTYP) == 0)) goto L640;
    }
    HONDER(lv<i64>(15));
    L640:;
    goto L20;
    L650:;
    READI(I_);
    if (I_ == 0) goto L20;
    if (I_ < 1 || I_ > 15) HONDER(lv<i64>(8));
    goto L650;
    L700:;
    LSKIP = 1;
    goto L20;
    L750:;
    SHB = 0.0e0;
    SHD = 0.0e0;
    READF(SHA);
    if (JUMP >= 6) READF(SHB);
    READI(NCYC);
    READF(SHC);
    if (JUMP >= 6) READF(SHD);
    READA(BUFF);
    if ((fcmp(BUFF, FIX) == 0)) goto L760;
    FIXED = 0;
    GAP1(1) = SHA;
    GAP1(2) = SHB;
    GAP2(1) = SHC;
    GAP2(2) = SHD;
    SH1(1) = 0.5e0;
    SH1(2) = 0.5e0;
    goto L20;
    L760:;
    FIXED = 1;
    SH1(1) = SHA;
    SH1(2) = SHB;
    SH2(1) = SHC;
    SH2(2) = SHD;
    goto L20;
    L770:;
    LOCK = 1;
    READI(LOKCYC);
    goto L20;
    L780:;
    NSWOP = 0;
    CONF.assign(BLANK);
    L790:;
    READC();
    READA(BUFF);
    if ((fcmp(BUFF, STOP) == 0)) goto L20;
    CONF.assign(ALTER);
    JREC = 0;
    NSWOP = NSWOP + 1;
    READI(ISWOP(1, NSWOP));
    READI(ISWOP(2, NSWOP));
    goto L790;
    L800:;
    if (NVAR == 0) goto L820;
    I_ = 0;
    L810:;
    I_ = I_ + 1;
    if (I_ + NVAR > NPAR) goto L820;
    PARNAM(I_).assign(PARNAM(I_ + NVAR));
    PARVAL(I_) = PARVAL(I_ + NVAR);
    goto L810;
    L820:;
    READC();
    READA(BUFF);
    if ((fcmp(BUFF, COMMNT) == 0) || (fcmp(BUFF, BLANK) == 0)) goto L820;
    if ((fcmp(BUFF, STOP) == 0)) goto L20;
    NVAR = NVAR + 1;
    NPAR = NPAR + 1;
    NVAL = NPAR;
    PARNAM(NPAR).assign(PARNAM(NVAR));
    PARVAL(NPAR) = PARVAL(NVAR);
    PARNAM(NVAR).assign(BUFF);
    READF(PARVAL(NVAR));
    READA(BUFF);
    if ((fcmp(BUFF, ANG) == 0)) PARVAL(NVAR) = PARVAL(NVAR) / BOHR;
    if ((fcmp(BUFF, BLANK) == 0)) PARVAL(NVAR) = PARVAL(NVAR) * CFR;
    if ((fcmp(BUFF, DEG) == 0)) PARVAL(NVAR) = PARVAL(NVAR) * CFA;
    goto L820;
    L830:;
    NPAR = NVAR;
    L840:;
    READC();
    READA(BUFF);
    if ((fcmp(BUFF, COMMNT) == 0) || (fcmp(BUFF, BLANK) == 0)) goto L840;
    if ((fcmp(BUFF, STOP) == 0)) goto L20;
    NPAR = NPAR + 1;
    NVAL = NPAR;
    PARNAM(NPAR).assign(BUFF);
    READF(PARVAL(NPAR));
    READA(BUFF);
    if ((fcmp(BUFF, ANG) == 0)) PARVAL(NPAR) = PARVAL(NPAR) / BOHR;
    if ((fcmp(BUFF, BLANK) == 0)) PARVAL(NPAR) = PARVAL(NPAR) * CFR;
    if ((fcmp(BUFF, DEG) == 0)) PARVAL(NPAR) = PARVAL(NPAR) * CFA;
    goto L840;
    L910:;
    READI(NOPT);
    if (NOPT == 0) NOPT = 3;
    goto L20;
    L930:;
    READF(VIBSIZ);
    goto L20;
    L940:;
    READI(NVIB);
    goto L20;
    L960:;
    READA(BUFF);
    if ((fcmp(BUFF, YES) == 0) || (fcmp(BUFF, ON) == 0)) LDIIS = 1;
    if ((fcmp(BUFF, OFF) == 0) || (fcmp(BUFF, NO) == 0)) LDIIS = 0;
    READF(DIISE);
    if (DIISE == 0.0f) DIISE = 0.05f;
    READF(DIISD);
    if (DIISD == 0.0f) DIISD = 1.0e-08;
    READI(MINVEC);
    if (MINVEC == 0) MINVEC = 4;
    goto L20;
    L1040:;
    RUNTYP.assign(BUFF);
    KEY = I_ - 51;
    goto L20;
    L1050:;
    if (JUMP == 2) READI(IREST);
    if (KEY == 4) goto L1350;
    {
        Out iow_(IW, FMT_1060, nullptr);
        iow_ << NAM(IFILD);
        iow_ << IBLKD;
    }
    CHKFIL(IFILD);
    {
        Out iow_(IW, FMT_1070, nullptr);
        iow_ << TIMLIM;
        iow_ << NPRINT;
        iow_ << ITOL;
        iow_ << ICUT;
        iow_ << NORMF;
        iow_ << NORMP;
        iow_ << IREST;
        iow_ << IST;
        iow_ << JST;
        iow_ << KST;
        iow_ << LST;
        iow_ << NREC;
        iow_ << INTLOC;
    }
    if (IREST >= 0) goto L1190;
    N = 0;
    { const i64 hi477_ = NSHELL;
      for (II = 1; II <= hi477_; ++II) {
        IAT = KATOM(II);
        J = std::trunc(ZAN(IAT) + 0.01e0);
        if (J <= 0 || J >= 37) J = 37;
        MINI = KMIN(II);
        MAXI = KMAX(II);
        for (I_ = MINI; I_ <= MAXI; ++I_) {
            N = N + 1;
            PACK2(BFLAB(N), ATNAM(J).p, BFNAM(I_).p, IAT);
            BFLABE(N).assign(BFLAB(N));
        }
    }
    }
    if (NPRINT == -1) goto L1190;
    IPASS = 1;
    FAC = ONE;
    {
        Out iow_(IW, FMT_1100, nullptr);
    }
    L1110:;
    MAX_ = 0;
    L1120:;
    MIN_ = MAX_ + 1;
    MAX_ = MAX_ + 5;
    if (MAX_ > NAT) MAX_ = NAT;
    {
        Out iow_(IW, FMT_1130, nullptr);
    }
    {
        Out iow_(IW, FMT_1140, nullptr);
        { i64 hi478_ = MAX_;
        for (J = MIN_; J <= hi478_; ++J) {
            iow_ << ANAM(J);
        }
        }
    }
    {
        Out iow_(IW, FMT_1130, nullptr);
    }
    for (I_ = 1; I_ <= NAT; ++I_) {
        for (J = MIN_; J <= MAX_; ++J) {
            R(J) = FAC * RIJ(C.ptr(), I_, J);
        }
        {
            Out iow_(IW, FMT_1160, nullptr);
            iow_ << I_;
            iow_ << ANAM(I_);
            { i64 hi479_ = MAX_;
            for (J = MIN_; J <= hi479_; ++J) {
                iow_ << R(J);
            }
            }
        }
    }
    if (MAX_ < NAT) goto L1120;
    if (IPASS == 2) goto L1190;
    IPASS = 2;
    FAC = BOHR;
    {
        Out iow_(IW, FMT_1180, nullptr);
    }
    goto L1110;
    L1190:;
    if ((fcmp(SCFTYP, CLOSED) == 0) && MUL != 1) {
        {
            Out iow_(IW, FMT_1291, nullptr);
        }
    }
    NE = -ICH;
    for (I_ = 1; I_ <= NAT; ++I_) {
        NE = NE + std::trunc(ZAN(I_) + 0.1e0);
    }
    LCM = f_mod(NE + MUL, 2) == 1;
    NA = (NE + MUL - 1) / 2;
    NB = (NE - MUL + 1) / 2;
    if ((fcmp(SCFTYP, OSCF) == 0)) NA = (NE - MUL + 1) / 2;
    if ((fcmp(SCFTYP, OSCF) == 0)) NB = NA + (MUL - 1);
    NDOUB = NA;
    NSINA = 0;
    if ((fcmp(SCFTYP, OSCF) == 0)) NSINA = NB - NA;
    NSINB = 0;
    {
        Out iow_(IW, FMT_1200, nullptr);
        iow_ << NSHELL;
        iow_ << NUM;
        iow_ << NE;
        iow_ << ICH;
        iow_ << MUL;
        iow_ << NDOUB;
        iow_ << NSINA;
        iow_ << NSINB;
        iow_ << NAT;
    }
    if (LCM) goto L1300;
    {
        Out iow_(IW, FMT_1290, nullptr);
    }
    L1300:;
    {
        Out iow_(IW, FMT_1310, nullptr);
        iow_ << SCFTYP;
        iow_ << RUNTYP;
        iow_ << GUESS;
    }
    if (IREST == -1) IREST = 0;
    L1350:;
    SECPUT(ISEX(4), lv<i64>(4), lv<i64>(1), IBLOK);
    LDA(ISEX(4)) = 50;
    WRT3(&VIBSIZ, lv<i64>(50), IBLOK, IFILD);
    SECPUT(ISEX(24), lv<i64>(24), lv<i64>(1), IBLOK);
    LDA(ISEX(24)) = 14;
    WRT3C(TITLE.ptr(), lv<i64>(14), IBLOK, IFILD);
    LDA(ISEX(1)) = MAXSYM;
    LBLOK = LENSEC(lv<i64>(MAXSYM));
    SECPUT(ISEX(1), lv<i64>(1), LBLOK, IBLOK);
    WRT3(T.ptr(), LDA(ISEX(1)), IBLOK, IFILD);
    SECPUT(ISEX(21), lv<i64>(21), lv<i64>(1), IBLOK);
    LDA(ISEX(21)) = 1;
    WRT3C(GROUP.p, lv<i64>(1), IBLOK, IFILD);
    LDA(ISEX(2)) = MAXINA;
    LBLOK = LENSEC(lv<i64>(MAXINA));
    SECPUT(ISEX(2), lv<i64>(2), LBLOK, IBLOK);
    WRT3(ATDAT.ptr(), LDA(ISEX(2)), IBLOK, IFILD);
    LDA(ISEX(22)) = MAXINB;
    LBLOK = (MAXINB - 1) / 127 + 1;
    SECPUT(ISEX(22), lv<i64>(22), LBLOK, IBLOK);
    WRT3C(ANAM.ptr(), LDA(ISEX(22)), IBLOK, IFILD);
    LDA(ISEX(3)) = MAXEX4 + MAXSH7;
    LBLOK = LENSEC(lv<i64>(MAXEX4 + MAXSH7));
    SECPUT(ISEX(3), lv<i64>(3), LBLOK, IBLOK);
    WRT3(EX.ptr(), LDA(ISEX(3)), IBLOK, IFILD);
    SECPUT(ISEX(13), lv<i64>(13), lv<i64>(1), IBLOK);
    LDA(ISEX(13)) = 23;
    WRT3(&EN, lv<i64>(23), IBLOK, IFILD);
    LDA(ISEX(20)) = 879;
    REVIND();
    TIMIT(lv<i64>(3));
    return;
}

void CHKFIL(i64& __restrict__ IFIL) {
    FArr<i64, 1> ISEL(reinterpret_cast<i64*>(cb_DISC + 0), 5);
    FArr<i64, 1> IPOS(reinterpret_cast<i64*>(cb_DISC + 40), 32);
    CArr<1> NAM((cb_DISCB + 0), 64, 16);
    static const char FMT_10[] = "(//10X,'FILE ',A4,' HAS NOT BEEN OPENED')";
    if (IPOS(IFIL) >= 0) return;
    {
        Out iow_(97, FMT_10, nullptr);
        iow_ << NAM(IFIL);
    }
    f_stop();
}

void PACK2(FStr CHAR, char* K_p, char* L_p, i64& __restrict__ IAT) {
    CArr<1> K(K_p, 2, Dim(1, 0));
    CArr<1> L(L_p, 2, Dim(1, 0));
    alignas(8) char eq0_s[12];
    char* eq0_ = eq0_s;
    FStr A((eq0_ + 0), 12);
    CArr<1> I_((eq0_ + 0), 2, 6);
    char NAT1_s[2];
    FStr NAT1(NAT1_s, 2);
    NAT1.fill();
    char NAT2_s[2];
    FStr NAT2(NAT2_s, 2);
    NAT2.fill();
    char NUMBER_s[80];
    FStr NUMBER(NUMBER_s, 80);
    NUMBER.fill();
    i64 NC1{};
    i64 NC2{};
    NUMBER.assign(lit("0123456789"));
    NC1 = 1 + IAT / 10;
    NC2 = 1 + IAT - 10 * (NC1 - 1);
    sub(NAT1, 1, 1).assign(lit(" "));
    sub(NAT1, 2, 2).assign(sub(NUMBER, NC1, NC1));
    if (NC1 == 1) sub(NAT1, 2, 2).assign(lit(" "));
    sub(NAT2, 1, 1).assign(sub(NUMBER, NC2, NC2));
    sub(NAT2, 2, 2).assign(lit(" "));
    I_(1).assign(NAT1);
    I_(2).assign(NAT2);
    I_(3).assign(K(1));
    I_(4).assign(lit("  "));
    I_(5).assign(lit("  "));
    I_(6).assign(L(1));
    CHAR.assign(A);
    return;
}

void ATOMS(lgc& __restrict__ LBASIS) {
    constexpr i64 MAXCEN = 200;
    constexpr i64 MAXN3 = 600;
    constexpr i64 MAXEXP = 4400;
    constexpr i64 MAXBFN = 1350;
    constexpr i64 MAXSHL = 500;
    constexpr i64 MAXNX = (MAXBFN * (MAXBFN + 1)) / 2;
    constexpr i64 MXBIGG = 3 * MAXNX + 1040;
    constexpr i64 JKBIGG = MXBIGG - 4096;
    constexpr i64 MXBIGK = MAXNX;
    constexpr i64 MAXBIG = 2 * MAXN3 * MAXN3 + 3 * MAXN3;
    constexpr i64 JNKBIG = MAXBIG - 28 - 3 * MAXEXP - 27 * MAXSHL / 2;
    i64& JREC = *reinterpret_cast<i64*>(cb_WORK + 0);
    i64& JUMP = *reinterpret_cast<i64*>(cb_WORK + 8);
    FArr<i64, 1> ISTRT(reinterpret_cast<i64*>(cb_WORK + 16), 40);
    FArr<i64, 1> INUMB(reinterpret_cast<i64*>(cb_WORK + 336), 40);
    i64& IWIDTH = *reinterpret_cast<i64*>(cb_WORK + 656);
    CArr<1> IAAA((cb_WORKB + 0), 1, 80);
    double& SC = *reinterpret_cast<double*>(cb_BIG + 0);
    FArr<double, 1> SCC(reinterpret_cast<double*>(cb_BIG + 8), 3);
    FArr<double, 1> CSINP(reinterpret_cast<double*>(cb_BIG + 32), MAXEXP);
    FArr<double, 1> CPINP(reinterpret_cast<double*>(cb_BIG + 35232), MAXEXP);
    FArr<double, 1> CDINP(reinterpret_cast<double*>(cb_BIG + 70432), MAXEXP);
    FArr<i64, 1> INTYP(reinterpret_cast<i64*>(cb_BIG + 105632), MAXSHL);
    FArr<i64, 1> NS(reinterpret_cast<i64*>(cb_BIG + 109632), MAXSHL);
    FArr<double, 1> EXX(reinterpret_cast<double*>(cb_BIG + 113632), 6);
    FArr<double, 1> CSS(reinterpret_cast<double*>(cb_BIG + 113680), 6);
    FArr<double, 1> CPP(reinterpret_cast<double*>(cb_BIG + 113728), 6);
    FArr<double, 1> CDD(reinterpret_cast<double*>(cb_BIG + 113776), 6);
    FArr<i64, 2> ICT(reinterpret_cast<i64*>(cb_BIG + 113824), MAXSHL, 24);
    FArr<i64, 1> KS(reinterpret_cast<i64*>(cb_BIG + 209824), MAXSHL);
    FArr<double, 1> XJUNK(reinterpret_cast<double*>(cb_BIG + 213824), JNKBIG);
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
    i64& NAT = *reinterpret_cast<i64*>(cb_INFOA + 0);
    i64& ICH = *reinterpret_cast<i64*>(cb_INFOA + 8);
    i64& MUL = *reinterpret_cast<i64*>(cb_INFOA + 16);
    i64& NUM = *reinterpret_cast<i64*>(cb_INFOA + 24);
    i64& NX = *reinterpret_cast<i64*>(cb_INFOA + 32);
    i64& NE = *reinterpret_cast<i64*>(cb_INFOA + 40);
    i64& NA = *reinterpret_cast<i64*>(cb_INFOA + 48);
    i64& NB = *reinterpret_cast<i64*>(cb_INFOA + 56);
    FArr<double, 1> ZAN(reinterpret_cast<double*>(cb_INFOA + 64), MAXCEN);
    FArr<double, 2> C(reinterpret_cast<double*>(cb_INFOA + 1664), 3, MAXCEN);
    i64& NVAR = *reinterpret_cast<i64*>(cb_INFOA + 6464);
    i64& NPAR = *reinterpret_cast<i64*>(cb_INFOA + 6472);
    i64& NVAL = *reinterpret_cast<i64*>(cb_INFOA + 6480);
    i64& NUQ = *reinterpret_cast<i64*>(cb_INFOA + 6488);
    double& CFR = *reinterpret_cast<double*>(cb_INFOA + 6496);
    double& CFA = *reinterpret_cast<double*>(cb_INFOA + 6504);
    FArr<i64, 1> KONTYP(reinterpret_cast<i64*>(cb_INFOA + 6512), MAXCEN);
    FArr<i64, 1> P1(reinterpret_cast<i64*>(cb_INFOA + 8112), MAXCEN);
    FArr<i64, 1> P2(reinterpret_cast<i64*>(cb_INFOA + 9712), MAXCEN);
    FArr<i64, 1> P3(reinterpret_cast<i64*>(cb_INFOA + 11312), MAXCEN);
    FArr<i64, 1> KR(reinterpret_cast<i64*>(cb_INFOA + 12912), MAXCEN);
    FArr<i64, 1> KA(reinterpret_cast<i64*>(cb_INFOA + 14512), MAXCEN);
    FArr<i64, 1> KB(reinterpret_cast<i64*>(cb_INFOA + 16112), MAXCEN);
    FArr<double, 1> PARVAL(reinterpret_cast<double*>(cb_INFOA + 17712), MAXN3);
    FArr<double, 1> ZIN(reinterpret_cast<double*>(cb_INFOA + 22512), MAXCEN);
    FArr<double, 2> X(reinterpret_cast<double*>(cb_INFOA + 24112), 3, MAXCEN);
    CArr<1> ANAM((cb_INFOB + 0), 8, MAXCEN);
    CArr<1> BFLAB((cb_INFOB + 1600), 12, MAXBFN);
    CArr<1> PARNAM((cb_INFOB + 17800), 8, MAXN3);
    CArr<1> ATNAME((cb_INFOB + 22600), 8, MAXCEN);
    FArr<double, 1> EX(reinterpret_cast<double*>(cb_NSHEL + 0), MAXEXP);
    FArr<double, 1> CS(reinterpret_cast<double*>(cb_NSHEL + 35200), MAXEXP);
    FArr<double, 1> CP(reinterpret_cast<double*>(cb_NSHEL + 70400), MAXEXP);
    FArr<double, 1> CD(reinterpret_cast<double*>(cb_NSHEL + 105600), MAXEXP);
    FArr<i64, 1> KSTART(reinterpret_cast<i64*>(cb_NSHEL + 140800), MAXSHL);
    FArr<i64, 1> KATOM(reinterpret_cast<i64*>(cb_NSHEL + 144800), MAXSHL);
    FArr<i64, 1> KTYPE(reinterpret_cast<i64*>(cb_NSHEL + 148800), MAXSHL);
    FArr<i64, 1> KNG(reinterpret_cast<i64*>(cb_NSHEL + 152800), MAXSHL);
    FArr<i64, 1> KLOC(reinterpret_cast<i64*>(cb_NSHEL + 156800), MAXSHL);
    FArr<i64, 1> KMIN(reinterpret_cast<i64*>(cb_NSHEL + 160800), MAXSHL);
    FArr<i64, 1> KMAX(reinterpret_cast<i64*>(cb_NSHEL + 164800), MAXSHL);
    i64& NSHELL = *reinterpret_cast<i64*>(cb_NSHEL + 168800);
    i64& NSEL2 = *reinterpret_cast<i64*>(cb_NSHEL + 168808);
    FArr<double, 1> T(reinterpret_cast<double*>(cb_SYMTRY + 0), 216);
    FArr<i64, 1> INVT(reinterpret_cast<i64*>(cb_SYMTRY + 1728), 24);
    FArr<i64, 2> NEWSH(reinterpret_cast<i64*>(cb_SYMTRY + 1920), MAXSHL, 24);
    i64& NT = *reinterpret_cast<i64*>(cb_SYMTRY + 97920);
    i64& NT2 = *reinterpret_cast<i64*>(cb_SYMTRY + 97928);
    double& XOLD = *reinterpret_cast<double*>(cb_SYMTRY + 97936);
    double& YOLD = *reinterpret_cast<double*>(cb_SYMTRY + 97944);
    double& ZOLD = *reinterpret_cast<double*>(cb_SYMTRY + 97952);
    double& XNEW = *reinterpret_cast<double*>(cb_SYMTRY + 97960);
    double& YNEW = *reinterpret_cast<double*>(cb_SYMTRY + 97968);
    double& ZNEW = *reinterpret_cast<double*>(cb_SYMTRY + 97976);
    double& XP = *reinterpret_cast<double*>(cb_SYMTRY + 97984);
    double& YP = *reinterpret_cast<double*>(cb_SYMTRY + 97992);
    double& ZP = *reinterpret_cast<double*>(cb_SYMTRY + 98000);
    double& U1 = *reinterpret_cast<double*>(cb_SYMTRY + 98008);
    double& U2 = *reinterpret_cast<double*>(cb_SYMTRY + 98016);
    double& U3 = *reinterpret_cast<double*>(cb_SYMTRY + 98024);
    double& V1 = *reinterpret_cast<double*>(cb_SYMTRY + 98032);
    double& V2 = *reinterpret_cast<double*>(cb_SYMTRY + 98040);
    double& V3 = *reinterpret_cast<double*>(cb_SYMTRY + 98048);
    double& W1 = *reinterpret_cast<double*>(cb_SYMTRY + 98056);
    double& W2 = *reinterpret_cast<double*>(cb_SYMTRY + 98064);
    double& W3 = *reinterpret_cast<double*>(cb_SYMTRY + 98072);
    double& X0 = *reinterpret_cast<double*>(cb_SYMTRY + 98080);
    double& Y0 = *reinterpret_cast<double*>(cb_SYMTRY + 98088);
    double& Z0 = *reinterpret_cast<double*>(cb_SYMTRY + 98096);
    i64& INDEX = *reinterpret_cast<i64*>(cb_SYMTRY + 98104);
    i64& NAXIS = *reinterpret_cast<i64*>(cb_SYMTRY + 98112);
    double& GROUP = *reinterpret_cast<double*>(cb_SYMTRB + 0);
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
    static char ALABEL_s[44];
    CArr<1> ALABEL(ALABEL_s, 4, 11);
    char TYPE_s[4];
    FStr TYPE(TYPE_s, 4);
    TYPE.fill();
    char ATOM1_s[8];
    FStr ATOM1(ATOM1_s, 8);
    ATOM1.fill();
    static char OSCF_s[8];
    FStr OSCF(OSCF_s, 8);
    static char CLOSED_s[8];
    FStr CLOSED(CLOSED_s, 8);
    static char FINI_s[8];
    FStr FINI(FINI_s, 8);
    static char COMMNT_s[8];
    FStr COMMNT(COMMNT_s, 8);
    static char BLANK_s[8];
    FStr BLANK(BLANK_s, 8);
    char BUFF_s[8];
    FStr BUFF(BUFF_s, 8);
    BUFF.fill();
    char BASIS_s[8];
    FStr BASIS(BASIS_s, 8);
    BASIS.fill();
    static i64 NBFS_s[11];
    FArr<i64, 1> NBFS(NBFS_s, 11);
    static i64 MINF_s[11];
    FArr<i64, 1> MINF(MINF_s, 11);
    static i64 MAXF_s[11];
    FArr<i64, 1> MAXF(MAXF_s, 11);
    static i64 NANGM_s[11];
    FArr<i64, 1> NANGM(NANGM_s, 11);
    static double PI32{};
    static double TOL{};
    double ZERO{};
    i64 NATOLD{};
    i64 I_{};
    i64 LOC{};
    i64 NGAUSS{};
    i64 ISHELL{};
    i64 IGAUSS{};
    i64 ITYP{};
    i64 K1{};
    i64 K2{};
    i64 K{};
    i64 KDUM{};
    double C1{};
    double C2{};
    i64 IG{};
    double EE{};
    double FACS{};
    double A4{};
    double FACP{};
    double FACD{};
    i64 JG{};
    double FAC{};
    double DUMS{};
    double DUMP{};
    double DUMD{};
    double XS{};
    double YS{};
    double ZS{};
    i64 NAT0{};
    i64 IT{};
    i64 NN{};
    i64 IAT{};
    double TEST{};
    i64 NUAT{};
    i64 NS1{};
    i64 J{};
    i64 JJ{};
    double CX{};
    double CY{};
    double CZ{};
    i64 NS2{};
    i64 ICTR{};
    i64 NS3{};
    i64 ISH{};
    i64 I1{};
    i64 I2{};
    double C3{};
    double C4{};
    static const char FMT_10[] = "(/10X,20(1H*)//10X,'MOLECULAR BASIS SET'//    10X,20(1H*))";
    static const char FMT_20[] = "(//1H ,39(2H**)//1X,' ATOM     NUCLEAR',15X,    'COORDINATES',17X,'NUMBER OF'/11X,'CHARGE',7X,'X',13X,    'Y',14X,'Z',7X,'SHELLS'//1H ,39(2H**))";
    static const char FMT_30[] = "(/1X,A8,2X,F5.1,3(F12.7,3X),I2)";
    static const char FMT_40[] = "(/1H ,78(1H*)//' CONTRACTED PRIMITIVE FUNCTIONS'//    ' Atom Shell Type Primitive  Exponents   ',    9X,'Contraction coefficients')";
    static const char FMT_50[] = "(6X,I3,4X,A4,3X,I3,1X,2F15.6,3H  (,F10.6,2H ))";
    static const char FMT_60[] = "(' EXCESSIVE NUMBER OF ATOMS')";
    static const char FMT_70[] = "(' EXCESSIVE NUMBER OF SHELLS')";
    static const char FMT_80[] = "(' EXCESSIVE NUMBER OF BASIS FUNCTIONS')";
    static const char FMT_90[] = "(' EXCESSIVE NUMBER OF CONTRACTED PRIMITIVE FUNCTIONS')";
    static const char FMT_100[] = "(' EXCESSIVE CONTRACTION INTO SHELL')";
    static const char FMT_110[] = "(65X,3A4)";
    static const char FMT_120[] = "(/1X,5H*****,' TRANSFORMATION TABLE OF ATOMS',    5H*****/30X,' ROWS ARE ATOMS'/30X,    ' COLUMNS ARE SYMMETRY OPERATIONS')";
    static const char FMT_130[] = "(//)";
    static const char FMT_140[] = "(1X,16A8)";
    static const char FMT_150[] = "(1X,A8,15(2X,I2,3X,1H*))";
    static const char FMT_160[] = "(1X,16(2X,I2,3X,1H*))";
    static const char FMT_170[] = "(/1X,5H*****,' TRANSFORMATION TABLE OF SHELLS',    5H*****/30X,' ROWS ARE SHELLS'/30X,    ' COLUMNS ARE SYMMETRY OPERATIONS')";
    static const char FMT_180[] = "(' THE CONTRACTED PRIMITIVE FUNCTIONS HAVE BEEN ',    'UNNORMALIZED')";
    static const char FMT_190[] = "(1H1)";
    static const char FMT_200[] = "(/)";
    static const char FMT_210[] = "(/1X,5H*****,' INVERSE TRANSFORMATIONS ',5H*****/)";
    static const char FMT_220[] = "(' THE CONTRACTED BASIS FUNCTIONS ARE NOW NORMALIZED TO',    ' UNITY')";
    static const char FMT_230[] = "(65X,I3,4X,A4,3X,I3,1X,2F14.6,2H (,F10.6,2H ),    F14.6,2H (,F10.6,2H ))";
    static const char FMT_240[] = "(/1X,A8)";
    static bool data_done_ = false;
    if (!data_done_) {
        data_done_ = true;
        OSCF.assign(lit("OSCF"));
        CLOSED.assign(lit("CLOSED"));
        FINI.assign(lit("END"));
        COMMNT.assign(lit("NOTE"));
        ALABEL.at0(0).assign(lit("1S"));
        ALABEL.at0(1).assign(lit("2S"));
        ALABEL.at0(2).assign(lit("2P"));
        ALABEL.at0(3).assign(lit("2SP"));
        ALABEL.at0(4).assign(lit("3S"));
        ALABEL.at0(5).assign(lit("3P"));
        ALABEL.at0(6).assign(lit("3SP"));
        ALABEL.at0(7).assign(lit("3D"));
        ALABEL.at0(8).assign(lit("S"));
        ALABEL.at0(9).assign(lit("P"));
        ALABEL.at0(10).assign(lit("D"));
        NBFS.at0(0) = 1;
        NBFS.at0(1) = 1;
        NBFS.at0(2) = 3;
        NBFS.at0(3) = 4;
        NBFS.at0(4) = 1;
        NBFS.at0(5) = 3;
        NBFS.at0(6) = 4;
        NBFS.at0(7) = 6;
        NBFS.at0(8) = 1;
        NBFS.at0(9) = 3;
        NBFS.at0(10) = 6;
        MINF.at0(0) = 1;
        MINF.at0(1) = 1;
        MINF.at0(2) = 2;
        MINF.at0(3) = 1;
        MINF.at0(4) = 1;
        MINF.at0(5) = 2;
        MINF.at0(6) = 1;
        MINF.at0(7) = 5;
        MINF.at0(8) = 1;
        MINF.at0(9) = 2;
        MINF.at0(10) = 5;
        MAXF.at0(0) = 1;
        MAXF.at0(1) = 1;
        MAXF.at0(2) = 4;
        MAXF.at0(3) = 4;
        MAXF.at0(4) = 1;
        MAXF.at0(5) = 4;
        MAXF.at0(6) = 4;
        MAXF.at0(7) = 10;
        MAXF.at0(8) = 1;
        MAXF.at0(9) = 4;
        MAXF.at0(10) = 10;
        NANGM.at0(0) = 1;
        NANGM.at0(1) = 1;
        NANGM.at0(2) = 2;
        NANGM.at0(3) = 2;
        NANGM.at0(4) = 1;
        NANGM.at0(5) = 2;
        NANGM.at0(6) = 2;
        NANGM.at0(7) = 3;
        NANGM.at0(8) = 1;
        NANGM.at0(9) = 2;
        NANGM.at0(10) = 3;
        PI32 = 5.56832799683170e+00;
        TOL = 1.0e-10;
        BLANK.assign(lit("        "));
    }
    ZERO = 0.0e+00;
    if (LBASIS) NATOLD = NAT;
    NAT = 0;
    NUQ = 0;
    if (LBASIS) goto L340;
    for (I_ = 1; I_ <= 110; ++I_) {
        EX(I_) = ZERO;
        CS(I_) = ZERO;
        CP(I_) = ZERO;
        CD(I_) = ZERO;
        CSINP(I_) = ZERO;
        CPINP(I_) = ZERO;
        CDINP(I_) = ZERO;
    }
    NSHELL = 0;
    LOC = 0;
    NGAUSS = 0;
    L340:;
    READAT(ATOM1);
    if ((fcmp(ATOM1, FINI) == 0)) goto L590;
    NAT = NAT + 1;
    NATBAS(NAT) = 0;
    if (NAT > MAXCEN) goto L801;
    ANAM(NAT).assign(ATOM1);
    if (LBASIS && ZAN(NAT) != ZIN(NUQ)) HONDER(lv<i64>(2));
    ZAN(NAT) = ZIN(NUQ);
    for (I_ = 1; I_ <= 3; ++I_) {
        C(I_, NAT) = X(I_, NUQ);
    }
    if (LBASIS) goto L540;
    ISHELL = 0;
    IGAUSS = 0;
    NS(NAT) = 0;
    KS(NAT) = NSHELL + 1;
    L360:;
    READC();
    READA(BUFF);
    if ((fcmp(BUFF, BLANK) == 0) || (fcmp(BUFF, COMMNT) == 0)) goto L360;
    if ((fcmp(BUFF, FINI) == 0)) goto L540;
    JREC = 0;
    READI(ISHELL);
    READA4(TYPE);
    READI(IGAUSS);
    READA(BASIS);
    READF(SC);
    READF(SCC(1));
    READF(SCC(2));
    READF(SCC(3));
    if (IGAUSS <= 20) goto L380;
    {
        Out iow_(IW, FMT_100, nullptr);
    }
    f_stop();
    L380:;
    for (I_ = 1; I_ <= 11; ++I_) {
        if ((fcmp(TYPE, ALABEL(I_)) != 0)) goto L390;
        ITYP = I_;
        goto L400;
        L390:;
    }
    HONDER(lv<i64>(4));
    L400:;
    NSHELL = NSHELL + 1;
    if (NSHELL > MAXSHL) goto L811;
    KMIN(NSHELL) = MINF(ITYP);
    KMAX(NSHELL) = MAXF(ITYP);
    KSTART(NSHELL) = NGAUSS + 1;
    KATOM(NSHELL) = NAT;
    KTYPE(NSHELL) = NANGM(ITYP);
    INTYP(NSHELL) = ITYP;
    KNG(NSHELL) = IGAUSS;
    KLOC(NSHELL) = LOC + 1;
    NGAUSS = NGAUSS + IGAUSS;
    LOC = LOC + NBFS(ITYP);
    NATBAS(NAT) = NATBAS(NAT) + NBFS(ITYP);
    K1 = KSTART(NSHELL);
    K2 = K1 + KNG(NSHELL) - 1;
    if (K2 > MAXEXP) goto L831;
    NS(NAT) = NS(NAT) + 1;
    if (ITYP <= 7) HONDER(lv<i64>(5));
    for (K = K1; K <= K2; ++K) {
        L420:;
        READC();
        READA(BUFF);
        if ((fcmp(BUFF, BLANK) == 0) || (fcmp(BUFF, COMMNT) == 0)) goto L420;
        JREC = 0;
        READI(KDUM);
        READF(EX(K));
        READF(C1);
        READF(C2);
        if ((fcmp(TYPE, ALABEL(9)) == 0)) CSINP(K) = C1;
        if ((fcmp(TYPE, ALABEL(10)) == 0)) CPINP(K) = C1;
        if ((fcmp(TYPE, ALABEL(11)) == 0)) CDINP(K) = C1;
        CS(K) = CSINP(K);
        CD(K) = CDINP(K);
        CP(K) = CPINP(K);
    }
    if (NORMP == 1) goto L500;
    for (IG = K1; IG <= K2; ++IG) {
        EE = EX(IG) + EX(IG);
        FACS = PI32 / (EE * std::sqrt(EE));
        A4 = EE + EE;
        FACP = FACS / A4;
        FACD = 3.0f * FACP / A4;
        CS(IG) = CS(IG) / std::sqrt(FACS);
        CP(IG) = CP(IG) / std::sqrt(FACP);
        CD(IG) = CD(IG) / std::sqrt(FACD);
    }
    L500:;
    if (NORMF == 1) goto L360;
    FACS = ZERO;
    FACP = ZERO;
    FACD = ZERO;
    for (IG = K1; IG <= K2; ++IG) {
        for (JG = K1; JG <= IG; ++JG) {
            EE = EX(IG) + EX(JG);
            FAC = EE * std::sqrt(EE);
            DUMS = CS(IG) * CS(JG) / FAC;
            A4 = EE + EE;
            DUMP = CP(IG) * CP(JG) / (A4 * FAC);
            DUMD = 3.0f * CD(IG) * CD(JG) / (A4 * A4 * FAC);
            if (IG == JG) goto L510;
            DUMS = DUMS + DUMS;
            DUMP = DUMP + DUMP;
            DUMD = DUMD + DUMD;
            L510:;
            FACS = FACS + DUMS;
            FACP = FACP + DUMP;
            FACD = FACD + DUMD;
        }
    }
    for (IG = K1; IG <= K2; ++IG) {
        if (FACS > TOL) CS(IG) = CS(IG) / std::sqrt(FACS * PI32);
        if (FACP > TOL) CP(IG) = CP(IG) / std::sqrt(FACP * PI32);
        if (FACD > TOL) CD(IG) = CD(IG) / std::sqrt(FACD * PI32);
    }
    goto L360;
    L540:;
    if (NT == 1) goto L340;
    XS = U1 * (C(1, NAT) - X0) + U2 * (C(2, NAT) - Y0) + U3 * (C(3, NAT) - Z0);
    YS = V1 * (C(1, NAT) - X0) + V2 * (C(2, NAT) - Y0) + V3 * (C(3, NAT) - Z0);
    ZS = W1 * (C(1, NAT) - X0) + W2 * (C(2, NAT) - Y0) + W3 * (C(3, NAT) - Z0);
    NAT0 = NAT;
    for (IT = 2; IT <= NT; ++IT) {
        NN = 9 * (IT - 1);
        XNEW = XS * T(NN + 1) + YS * T(NN + 2) + ZS * T(NN + 3);
        YNEW = XS * T(NN + 4) + YS * T(NN + 5) + ZS * T(NN + 6);
        ZNEW = XS * T(NN + 7) + YS * T(NN + 8) + ZS * T(NN + 9);
        XP = X0 + U1 * XNEW + V1 * YNEW + W1 * ZNEW;
        YP = Y0 + U2 * XNEW + V2 * YNEW + W2 * ZNEW;
        ZP = Z0 + U3 * XNEW + V3 * YNEW + W3 * ZNEW;
        for (IAT = 1; IAT <= NAT; ++IAT) {
            TEST = f_pow((XP - C(1, IAT)), 2) + f_pow((YP - C(2, IAT)), 2) + f_pow((ZP - C(3, IAT)), 2);
            if (TEST <= TOL) goto L570;
        }
        NUAT = NAT;
        NAT = NAT + 1;
        if (NAT > MAXCEN) goto L801;
        C(1, NAT) = C(1, NUAT);
        C(2, NAT) = C(2, NUAT);
        C(3, NAT) = C(3, NUAT);
        C(1, NUAT) = XP;
        C(2, NUAT) = YP;
        C(3, NUAT) = ZP;
        if (LBASIS) goto L570;
        NS(NAT) = NS(NAT0);
        KS(NAT) = KS(NAT - 1) + NS(NAT0);
        ANAM(NAT).assign(ANAM(NAT0));
        ZAN(NAT) = ZAN(NAT0);
        NSHELL = NSHELL + NS(NAT);
        NS1 = NS(NAT);
        if (NS1 == 0) goto L570;
        for (K = 1; K <= NS1; ++K) {
            J = KS(NAT0) + K - 1;
            JJ = KS(NAT) + K - 1;
            KMIN(JJ) = KMIN(J);
            KMAX(JJ) = KMAX(J);
            KSTART(JJ) = KSTART(J);
            KTYPE(JJ) = KTYPE(J);
            KNG(JJ) = KNG(J);
            KATOM(JJ) = NAT;
            KLOC(JJ) = LOC + 1;
            INTYP(JJ) = INTYP(J);
            LOC = LOC + NBFS(INTYP(JJ));
        }
        NATBAS(NAT) = NATBAS(NAT) + NBFS(INTYP(JJ));
        L570:;
    }
    goto L340;
    L590:;
    if (LBASIS && NAT != NATOLD) HONDER(lv<i64>(2));
    if (LBASIS) return;
    if (NORMP != 1) {
        {
            Out iow_(IW, FMT_180, nullptr);
        }
    }
    if (NORMF != 1) {
        {
            Out iow_(IW, FMT_220, nullptr);
        }
    }
    for (IAT = 1; IAT <= NAT; ++IAT) {
        CX = C(1, IAT);
        CY = C(2, IAT);
        CZ = C(3, IAT);
        NS1 = KS(IAT) - 1;
        NS2 = NS(IAT);
        if (NS2 == 0) goto L640;
        XS = U1 * (CX - X0) + U2 * (CY - Y0) + U3 * (CZ - Z0);
        YS = V1 * (CX - X0) + V2 * (CY - Y0) + V3 * (CZ - Z0);
        ZS = W1 * (CX - X0) + W2 * (CY - Y0) + W3 * (CZ - Z0);
        for (IT = 1; IT <= NT; ++IT) {
            NN = 9 * (IT - 1);
            XNEW = XS * T(NN + 1) + YS * T(NN + 2) + ZS * T(NN + 3);
            YNEW = XS * T(NN + 4) + YS * T(NN + 5) + ZS * T(NN + 6);
            ZNEW = XS * T(NN + 7) + YS * T(NN + 8) + ZS * T(NN + 9);
            XP = X0 + U1 * XNEW + V1 * YNEW + W1 * ZNEW;
            YP = Y0 + U2 * XNEW + V2 * YNEW + W2 * ZNEW;
            ZP = Z0 + U3 * XNEW + V3 * YNEW + W3 * ZNEW;
            for (I_ = 1; I_ <= NAT; ++I_) {
                TEST = f_pow((XP - C(1, I_)), 2) + f_pow((YP - C(2, I_)), 2) + f_pow((ZP - C(3, I_)), 2);
                if (TEST > TOL) goto L600;
                ICTR = I_;
                goto L610;
                L600:;
            }
            L610:;
            ICT(IAT, IT) = ICTR;
            NS3 = KS(ICTR) - 1;
            for (ISH = 1; ISH <= NS2; ++ISH) {
                NEWSH(NS1 + ISH, IT) = NS3 + ISH;
            }
        }
        L640:;
    }
    if (NPRINT == 6) goto L800;
    {
        Out iow_(IW, FMT_10, nullptr);
    }
    {
        Out iow_(IW, FMT_20, nullptr);
    }
    for (IAT = 1; IAT <= NAT; ++IAT) {
        {
            Out iow_(IW, FMT_30, nullptr);
            iow_ << ANAM(IAT);
            iow_ << ZAN(IAT);
            iow_ << C(1, IAT);
            iow_ << C(2, IAT);
            iow_ << C(3, IAT);
            iow_ << NS(IAT);
        }
        if (NS(IAT) == 0) goto L650;
        NS1 = KS(IAT);
        NS2 = NS1 + NS(IAT) - 1;
        {
            Out iow_(IW, FMT_110, nullptr);
            { i64 hi480_ = NS2;
            for (ISH = NS1; ISH <= hi480_; ++ISH) {
                iow_ << ALABEL(INTYP(ISH));
            }
            }
        }
        L650:;
    }
    {
        Out iow_(IW, FMT_40, nullptr);
    }
    for (IAT = 1; IAT <= NAT; ++IAT) {
        for (IT = 1; IT <= NT; ++IT) {
            if (ICT(IAT, IT) > IAT) goto L740;
        }
        {
            Out iow_(IW, FMT_240, nullptr);
            iow_ << ANAM(IAT);
        }
        NS1 = KS(IAT);
        NS2 = NS1 + NS(IAT) - 1;
        if (NS(IAT) == 0) goto L740;
        for (ISH = NS1; ISH <= NS2; ++ISH) {
            {
                Out iow_(IW, FMT_200, nullptr);
            }
            I1 = KSTART(ISH);
            I2 = I1 + KNG(ISH) - 1;
            ITYP = INTYP(ISH);
            for (IG = I1; IG <= I2; ++IG) {
                switch (ITYP) {
                    case 1: goto L670;
                    case 2: goto L670;
                    case 3: goto L680;
                    case 4: goto L700;
                    case 5: goto L670;
                    case 6: goto L680;
                    case 7: goto L700;
                    case 8: goto L690;
                    case 9: goto L670;
                    case 10: goto L680;
                    case 11: goto L690;
                    default: break;
                }
                L670:;
                C1 = CS(IG);
                C2 = CSINP(IG);
                goto L710;
                L680:;
                C1 = CP(IG);
                C2 = CPINP(IG);
                goto L710;
                L690:;
                C1 = CD(IG);
                C2 = CDINP(IG);
                goto L710;
                L700:;
                C1 = CS(IG);
                C2 = CSINP(IG);
                C3 = CP(IG);
                C4 = CPINP(IG);
                {
                    Out iow_(IW, FMT_230, nullptr);
                    iow_ << ISH;
                    iow_ << ALABEL(ITYP);
                    iow_ << IG;
                    iow_ << EX(IG);
                    iow_ << C1;
                    iow_ << C2;
                    iow_ << C3;
                    iow_ << C4;
                }
                goto L720;
                L710:;
                {
                    Out iow_(IW, FMT_50, nullptr);
                    iow_ << ISH;
                    iow_ << ALABEL(ITYP);
                    iow_ << IG;
                    iow_ << EX(IG);
                    iow_ << C1;
                    iow_ << C2;
                }
                L720:;
            }
        }
        L740:;
    }
    L800:;
    if (NAT <= MAXCEN) goto L810;
    L801:;
    {
        Out iow_(IW, FMT_60, nullptr);
    }
    HONDER(lv<i64>(7));
    L810:;
    if (NSHELL <= MAXSHL) goto L820;
    L811:;
    {
        Out iow_(IW, FMT_70, nullptr);
    }
    HONDER(lv<i64>(7));
    L820:;
    if (LOC <= MAXBFN) goto L830;
    {
        Out iow_(IW, FMT_80, nullptr);
    }
    HONDER(lv<i64>(7));
    L830:;
    if (NGAUSS <= MAXEXP) goto L840;
    L831:;
    {
        Out iow_(IW, FMT_90, nullptr);
    }
    HONDER(lv<i64>(7));
    L840:;
    NUM = LOC;
    NX = NUM * (NUM + 1) / 2;
    return;
}

void READAT(FStr ATOM) {
    constexpr i64 MAXCEN = 200;
    constexpr i64 MAXN3 = 600;
    constexpr i64 MAXEXP = 4400;
    constexpr i64 MAXBFN = 1350;
    constexpr i64 MAXSHL = 500;
    FArr<double, 1> TT(reinterpret_cast<double*>(cb_SYMTRY + 0), 216);
    FArr<i64, 1> INVT(reinterpret_cast<i64*>(cb_SYMTRY + 1728), 24);
    FArr<i64, 2> ISO(reinterpret_cast<i64*>(cb_SYMTRY + 1920), MAXSHL, 24);
    i64& NT = *reinterpret_cast<i64*>(cb_SYMTRY + 97920);
    i64& NT2 = *reinterpret_cast<i64*>(cb_SYMTRY + 97928);
    double& XSMAL = *reinterpret_cast<double*>(cb_SYMTRY + 97936);
    double& YSMAL = *reinterpret_cast<double*>(cb_SYMTRY + 97944);
    double& ZSMAL = *reinterpret_cast<double*>(cb_SYMTRY + 97952);
    double& XNEW = *reinterpret_cast<double*>(cb_SYMTRY + 97960);
    double& YNEW = *reinterpret_cast<double*>(cb_SYMTRY + 97968);
    double& ZNEW = *reinterpret_cast<double*>(cb_SYMTRY + 97976);
    double& XP = *reinterpret_cast<double*>(cb_SYMTRY + 97984);
    double& YP = *reinterpret_cast<double*>(cb_SYMTRY + 97992);
    double& ZP = *reinterpret_cast<double*>(cb_SYMTRY + 98000);
    double& U1 = *reinterpret_cast<double*>(cb_SYMTRY + 98008);
    double& U2 = *reinterpret_cast<double*>(cb_SYMTRY + 98016);
    double& U3 = *reinterpret_cast<double*>(cb_SYMTRY + 98024);
    double& V1 = *reinterpret_cast<double*>(cb_SYMTRY + 98032);
    double& V2 = *reinterpret_cast<double*>(cb_SYMTRY + 98040);
    double& V3 = *reinterpret_cast<double*>(cb_SYMTRY + 98048);
    double& W1 = *reinterpret_cast<double*>(cb_SYMTRY + 98056);
    double& W2 = *reinterpret_cast<double*>(cb_SYMTRY + 98064);
    double& W3 = *reinterpret_cast<double*>(cb_SYMTRY + 98072);
    double& X0 = *reinterpret_cast<double*>(cb_SYMTRY + 98080);
    double& Y0 = *reinterpret_cast<double*>(cb_SYMTRY + 98088);
    double& Z0 = *reinterpret_cast<double*>(cb_SYMTRY + 98096);
    i64& INDEX = *reinterpret_cast<i64*>(cb_SYMTRY + 98104);
    i64& NAXIS = *reinterpret_cast<i64*>(cb_SYMTRY + 98112);
    FStr GROUP((cb_SYMTRB + 0), 8);
    i64& NAT = *reinterpret_cast<i64*>(cb_INFOA + 0);
    i64& ICH = *reinterpret_cast<i64*>(cb_INFOA + 8);
    i64& MUL = *reinterpret_cast<i64*>(cb_INFOA + 16);
    i64& NUM = *reinterpret_cast<i64*>(cb_INFOA + 24);
    i64& NX = *reinterpret_cast<i64*>(cb_INFOA + 32);
    i64& NE = *reinterpret_cast<i64*>(cb_INFOA + 40);
    i64& NA = *reinterpret_cast<i64*>(cb_INFOA + 48);
    i64& NB = *reinterpret_cast<i64*>(cb_INFOA + 56);
    FArr<double, 1> ZAN(reinterpret_cast<double*>(cb_INFOA + 64), MAXCEN);
    FArr<double, 2> C(reinterpret_cast<double*>(cb_INFOA + 1664), 3, MAXCEN);
    i64& NVAR = *reinterpret_cast<i64*>(cb_INFOA + 6464);
    i64& NPAR = *reinterpret_cast<i64*>(cb_INFOA + 6472);
    i64& NVAL = *reinterpret_cast<i64*>(cb_INFOA + 6480);
    i64& NUQ = *reinterpret_cast<i64*>(cb_INFOA + 6488);
    double& CFR = *reinterpret_cast<double*>(cb_INFOA + 6496);
    double& CFA = *reinterpret_cast<double*>(cb_INFOA + 6504);
    FArr<i64, 1> KONTYP(reinterpret_cast<i64*>(cb_INFOA + 6512), MAXCEN);
    FArr<i64, 2> P(reinterpret_cast<i64*>(cb_INFOA + 8112), MAXCEN, 3);
    FArr<i64, 1> KR(reinterpret_cast<i64*>(cb_INFOA + 12912), MAXCEN);
    FArr<i64, 1> KA(reinterpret_cast<i64*>(cb_INFOA + 14512), MAXCEN);
    FArr<i64, 1> KB(reinterpret_cast<i64*>(cb_INFOA + 16112), MAXCEN);
    FArr<double, 1> PARVAL(reinterpret_cast<double*>(cb_INFOA + 17712), MAXN3);
    FArr<double, 1> ZIN(reinterpret_cast<double*>(cb_INFOA + 22512), MAXCEN);
    FArr<double, 2> X(reinterpret_cast<double*>(cb_INFOA + 24112), 3, MAXCEN);
    CArr<1> ANAM((cb_INFOB + 0), 8, MAXCEN);
    CArr<1> BFLAB((cb_INFOB + 1600), 12, MAXBFN);
    CArr<1> PARNAM((cb_INFOB + 17800), 8, MAXN3);
    CArr<1> ATNAME((cb_INFOB + 22600), 8, MAXCEN);
    alignas(8) char eq0_s[24];
    char* eq0_ = eq0_s;
    i64& IAT1 = *reinterpret_cast<i64*>(eq0_ + 0);
    FArr<i64, 1> IATCON(reinterpret_cast<i64*>(eq0_ + 0), 3);
    i64& IAT2 = *reinterpret_cast<i64*>(eq0_ + 8);
    i64& IAT3 = *reinterpret_cast<i64*>(eq0_ + 16);
    i64 P1{};
    i64 P2{};
    i64 P3{};
    static char ACONX_s[16];
    CArr<1> ACONX(ACONX_s, 8, 2);
    static char COMMNT_s[8];
    FStr COMMNT(COMMNT_s, 8);
    static char FINI_s[8];
    FStr FINI(FINI_s, 8);
    static char SEP_s[8];
    FStr SEP(SEP_s, 8);
    static char BLANK_s[8];
    FStr BLANK(BLANK_s, 8);
    char BCONX_s[8];
    FStr BCONX(BCONX_s, 8);
    BCONX.fill();
    double ZNUC{};
    i64 KCONX{};
    i64 K{};
    double R{};
    double THETA{};
    double PHI{};
    static bool data_done_ = false;
    if (!data_done_) {
        data_done_ = true;
        COMMNT.assign(lit("NOTE"));
        ACONX.at0(0).assign(lit("XYZ"));
        ACONX.at0(1).assign(lit("POL"));
        FINI.assign(lit("END"));
        SEP.assign(lit("NEXT"));
        BLANK.assign(lit("        "));
    }
    if (NUQ == 0) NVAL = NPAR;
    L10:;
    READC();
    READA(ATOM);
    if ((fcmp(ATOM, BLANK) == 0) || (fcmp(ATOM, COMMNT) == 0)) goto L10;
    if ((fcmp(ATOM, FINI) == 0) || (fcmp(ATOM, SEP) == 0)) return;
    NUQ = NUQ + 1;
    ATNAME(NUQ).assign(ATOM);
    READF(ZNUC);
    ZIN(NUQ) = ZNUC;
    READA(BCONX);
    KCONX = 0;
    for (K = 1; K <= 2; ++K) {
        if ((fcmp(BCONX, ACONX(K)) == 0)) KCONX = K;
    }
    KONTYP(NUQ) = KCONX;
    if (KCONX == 0) REREAD(lv<i64>(-1));
    if (KCONX == 2) goto L30;
    READP(X(1, NUQ), KR(NUQ), CFR);
    READP(X(2, NUQ), KA(NUQ), CFR);
    READP(X(3, NUQ), KB(NUQ), CFR);
    goto L210;
    L30:;
    READP(R, KR(NUQ), CFR);
    READP(THETA, KA(NUQ), CFA);
    READP(PHI, KB(NUQ), CFA);
    X(3, NUQ) = R * std::cos(THETA);
    X(1, NUQ) = R * std::sin(THETA) * std::cos(PHI);
    X(2, NUQ) = R * std::sin(THETA) * std::sin(PHI);
    L210:;
    if (ZIN(NUQ) < 0) goto L10;
    return;
}

void PTGRP(i64& __restrict__ NPRINT, i64& __restrict__ IW) {
    constexpr i64 MAXCEN = 200;
    constexpr i64 MAXN3 = 600;
    constexpr i64 MAXEXP = 4400;
    constexpr i64 MAXBFN = 1350;
    constexpr i64 MAXSHL = 500;
    i64& NIRR = *reinterpret_cast<i64*>(cb_BLKIN + 0);
    FArr<i64, 2> MULT(reinterpret_cast<i64*>(cb_BLKIN + 8), 8, 8);
    FArr<i64, 1> IRR(reinterpret_cast<i64*>(cb_BLKIN + 520), MAXBFN + 1);
    double& AGROUP = *reinterpret_cast<double*>(cb_BLKIN + 11328);
    FArr<double, 1> XJNK(reinterpret_cast<double*>(cb_BLKIN + 11336), 114);
    FArr<double, 1> T(reinterpret_cast<double*>(cb_SYMTRY + 0), 216);
    FArr<i64, 1> INVT(reinterpret_cast<i64*>(cb_SYMTRY + 1728), 24);
    FArr<i64, 2> ISO(reinterpret_cast<i64*>(cb_SYMTRY + 1920), MAXSHL, 24);
    i64& NT = *reinterpret_cast<i64*>(cb_SYMTRY + 97920);
    i64& NT2 = *reinterpret_cast<i64*>(cb_SYMTRY + 97928);
    double& XSMAL = *reinterpret_cast<double*>(cb_SYMTRY + 97936);
    double& YSMAL = *reinterpret_cast<double*>(cb_SYMTRY + 97944);
    double& ZSMAL = *reinterpret_cast<double*>(cb_SYMTRY + 97952);
    double& XNEW = *reinterpret_cast<double*>(cb_SYMTRY + 97960);
    double& YNEW = *reinterpret_cast<double*>(cb_SYMTRY + 97968);
    double& ZNEW = *reinterpret_cast<double*>(cb_SYMTRY + 97976);
    double& XP = *reinterpret_cast<double*>(cb_SYMTRY + 97984);
    double& YP = *reinterpret_cast<double*>(cb_SYMTRY + 97992);
    double& ZP = *reinterpret_cast<double*>(cb_SYMTRY + 98000);
    double& U1 = *reinterpret_cast<double*>(cb_SYMTRY + 98008);
    double& U2 = *reinterpret_cast<double*>(cb_SYMTRY + 98016);
    double& U3 = *reinterpret_cast<double*>(cb_SYMTRY + 98024);
    double& V1 = *reinterpret_cast<double*>(cb_SYMTRY + 98032);
    double& V2 = *reinterpret_cast<double*>(cb_SYMTRY + 98040);
    double& V3 = *reinterpret_cast<double*>(cb_SYMTRY + 98048);
    double& W1 = *reinterpret_cast<double*>(cb_SYMTRY + 98056);
    double& W2 = *reinterpret_cast<double*>(cb_SYMTRY + 98064);
    double& W3 = *reinterpret_cast<double*>(cb_SYMTRY + 98072);
    double& X0 = *reinterpret_cast<double*>(cb_SYMTRY + 98080);
    double& Y0 = *reinterpret_cast<double*>(cb_SYMTRY + 98088);
    double& Z0 = *reinterpret_cast<double*>(cb_SYMTRY + 98096);
    i64& INDEX = *reinterpret_cast<i64*>(cb_SYMTRY + 98104);
    i64& NAXIS = *reinterpret_cast<i64*>(cb_SYMTRY + 98112);
    FStr GROUP((cb_SYMTRB + 0), 8);
    i64& JREC = *reinterpret_cast<i64*>(cb_WORK + 0);
    i64& JUMP = *reinterpret_cast<i64*>(cb_WORK + 8);
    FArr<i64, 1> ISTRT(reinterpret_cast<i64*>(cb_WORK + 16), 40);
    FArr<i64, 1> INUMB(reinterpret_cast<i64*>(cb_WORK + 336), 40);
    i64& IWIDTH = *reinterpret_cast<i64*>(cb_WORK + 656);
    CArr<1> IA((cb_WORKB + 0), 1, 80);
    static char GRP_s[128];
    CArr<1> GRP(GRP_s, 8, 16);
    static char DRC_s[16];
    CArr<1> DRC(DRC_s, 8, 2);
    static char FINI_s[8];
    FStr FINI(FINI_s, 8);
    char DIRECT_s[8];
    FStr DIRECT(DIRECT_s, 8);
    DIRECT.fill();
    char GUFF_s[8];
    FStr GUFF(GUFF_s, 8);
    GUFF.fill();
    char BUFF_s[8];
    FStr BUFF(BUFF_s, 8);
    BUFF.fill();
    static double ZERO{};
    static double PT5{};
    static double ONE{};
    static double TOL{};
    static double PI2{};
    i64 I_{};
    double X1{};
    double Y1{};
    double Z1{};
    double X2{};
    double Y2{};
    double Z2{};
    double RHO{};
    double WW{};
    double X02{};
    double Y02{};
    double Z02{};
    double DUM{};
    double UU{};
    double U{};
    i64 NN{};
    i64 N{};
    double ALPHA{};
    double ALPH{};
    double COSA{};
    double SINA{};
    i64 II{};
    i64 N1{};
    i64 N2{};
    i64 J{};
    double BETA{};
    double X3{};
    double Y3{};
    double Z3{};
    double COSB{};
    double SINB{};
    double SIGN{};
    i64 ITR{};
    i64 IT{};
    double TEST{};
    static const char FMT_10[] = "(' LINEAR MOLECULE , POINT GROUP IS CINFV OR DINFH ',/, ' PLEASE USE GROUP CNV OR DNH...')";
    static const char FMT_20[] = "(' ILLEGAL POINT GROUP INPUT. STOP..')";
    static const char FMT_30[] = "(/,' THE POINT GROUP OF THE MOLECULE IS ...',A8,/, ' THE ORDER OF THE PRINCIPAL AXIS IS ...',I5)";
    static const char FMT_40[] = "(/,' THE ORIGIN OF THE LOCAL FRAME IS AT X =  ',F10.5, ' Y = ',F10.5,' Z = ',F10.5,/, ' DIRECTOR COSINES OF THE NEW AXES ',/,34X,3(5X,F10.5),/,34X, 3(5X,F10.5),/,34X,3(5X,F10.5))";
    static const char FMT_50[] = "(' ROTATIONS ABOUT PRINCIPAL AXIS')";
    static const char FMT_60[] = "(' SIGMA-H FOLLOWED BY ROTATIONS')";
    static const char FMT_70[] = "(' C2 FOLLOWED BY ROTATIONS ')";
    static const char FMT_80[] = "(' SIGMA-D FOLLOWED BY ROTATIONS')";
    static const char FMT_90[] = "(' SIGMA-V FOLLOWED BY ROTATIONS')";
    static const char FMT_100[] = "(/,10X,' CENTER OF SYMMETRY AT X = ',F10.5,' Y = ',F10.5, ' Z = ',F10.5)";
    static const char FMT_110[] = "(/,' PLANE OF SYMMETRY DEFINED BY ITS NORMAL U = ',F10.5, ' V = ',F10.5,' W = ',F10.5)";
    static const char FMT_120[] = "(/,10X,3F15.9,/,10X,3F15.9,/,10X,3F15.9)";
    static const char FMT_130[] = "(' C2 FOLLOWED BY SIGMA-H FOLLOWED BY ROTATIONS')";
    static const char FMT_140[] = "(' SIGMA-D FOLLOWED BY C2 FOLLOWED BY ROTATIONS')";
    static const char FMT_150[] = "(' S2N ROTATION FOLLOWED BY ROTATIONS')";
    static bool data_done_ = false;
    if (!data_done_) {
        data_done_ = true;
        GRP.at0(0).assign(lit("C1"));
        GRP.at0(1).assign(lit("CS"));
        GRP.at0(2).assign(lit("CI"));
        GRP.at0(3).assign(lit("CN"));
        GRP.at0(4).assign(lit("S2N"));
        GRP.at0(5).assign(lit("CNH"));
        GRP.at0(6).assign(lit("CNV"));
        GRP.at0(7).assign(lit("DN"));
        GRP.at0(8).assign(lit("DNH"));
        GRP.at0(9).assign(lit("DND"));
        GRP.at0(10).assign(lit("CINFV"));
        GRP.at0(11).assign(lit("DINFH"));
        GRP.at0(12).assign(lit("T"));
        GRP.at0(13).assign(lit("TH"));
        GRP.at0(14).assign(lit("TD"));
        GRP.at0(15).assign(lit("O"));
        DRC.at0(0).assign(lit("NORMAL"));
        DRC.at0(1).assign(lit("PARALLEL"));
        ZERO = 0.0e+00;
        PT5 = 0.5e+00;
        ONE = 1.0e+00;
        TOL = 1.0e-10;
        FINI.assign(lit("END"));
        PI2 = 6.28318530717958e+00;
    }
    READC();
    READA(GROUP);
    READI(NAXIS);
    INDEX = 17;
    for (I_ = 1; I_ <= 16; ++I_) {
        if ((fcmp(GROUP, GRP(I_)) == 0)) INDEX = I_;
    }
    {
        Out iow_(IW, FMT_30, nullptr);
        iow_ << GROUP;
        iow_ << NAXIS;
    }
    if (INDEX <= 17) goto L190;
    {
        Out iow_(IW, FMT_20, nullptr);
    }
    HONDER(lv<i64>(2));
    L190:;
    if (INDEX <= 3) goto L410;
    if (INDEX == 11 || INDEX == 12) NAXIS = 2;
    if (INDEX == 11) INDEX = 7;
    if (INDEX == 12) INDEX = 9;
    READC();
    READA(GUFF);
    if ((fcmp(GUFF, FINI) == 0)) goto L200;
    JREC = 0;
    READF(X0);
    READF(Y0);
    READF(Z0);
    READF(X1);
    READF(Y1);
    READF(Z1);
    READC();
    READA(GUFF);
    if ((fcmp(GUFF, FINI) == 0)) HONDER(lv<i64>(2));
    JREC = 0;
    READF(X2);
    READF(Y2);
    READF(Z2);
    READA(DIRECT);
    RHO = std::sqrt(f_pow((X1 - X0), 2) + f_pow((Y1 - Y0), 2) + f_pow((Z1 - Z0), 2));
    READC();
    READA(GUFF);
    if ((fcmp(GUFF, FINI) != 0)) HONDER(lv<i64>(2));
    goto L210;
    L200:;
    X0 = ZERO;
    Y0 = ZERO;
    Z0 = ZERO;
    X1 = ZERO;
    Y1 = ZERO;
    Y2 = ZERO;
    Z2 = ZERO;
    Z1 = ONE;
    X2 = ONE;
    DIRECT.assign(DRC(2));
    RHO = ONE;
    L210:;
    if ((fcmp(DIRECT, DRC(1)) != 0)) DIRECT.assign(DRC(2));
    W1 = (X1 - X0) / RHO;
    W2 = (Y1 - Y0) / RHO;
    W3 = (Z1 - Z0) / RHO;
    WW = W1 * W1 + W2 * W2 + W3 * W3;
    X02 = X2 - X0;
    Y02 = Y2 - Y0;
    Z02 = Z2 - Z0;
    RHO = (W1 * X02 + W2 * Y02 + W3 * Z02) / WW;
    DUM = RHO * W1;
    X0 = X0 + DUM;
    X02 = X02 - DUM;
    DUM = RHO * W2;
    Y0 = Y0 + DUM;
    Y02 = Y02 - DUM;
    DUM = RHO * W3;
    Z0 = Z0 + DUM;
    Z02 = Z02 - DUM;
    UU = (X02 * X02 + Y02 * Y02 + Z02 * Z02);
    U = std::sqrt(UU);
    U1 = X02 / U;
    U2 = Y02 / U;
    U3 = Z02 / U;
    V3 = W1 * U2 - W2 * U1;
    V2 = W3 * U1 - W1 * U3;
    V1 = W2 * U3 - W3 * U2;
    if ((fcmp(DIRECT, DRC(2)) == 0)) goto L220;
    DUM = U1;
    U1 = V1;
    V1 = -DUM;
    DUM = U2;
    U2 = V2;
    V2 = -DUM;
    DUM = U3;
    U3 = V3;
    V3 = -DUM;
    L220:;
    if (NPRINT != 1) goto L230;
    {
        Out iow_(IW, FMT_40, nullptr);
        iow_ << X0;
        iow_ << Y0;
        iow_ << Z0;
        iow_ << U1;
        iow_ << V1;
        iow_ << W1;
        iow_ << U2;
        iow_ << V2;
        iow_ << W2;
        iow_ << U3;
        iow_ << V3;
        iow_ << W3;
    }
    L230:;
    if (INDEX >= 13) goto L410;
    NN = 0;
    N = NAXIS;
    ALPHA = ZERO;
    ALPH = PI2 / float(N);
    L240:;
    NN = NN + 1;
    if (NN > N) goto L250;
    COSA = std::cos(ALPHA);
    SINA = std::sin(ALPHA);
    I_ = 9 * (NN - 1);
    T(I_ + 1) = COSA;
    T(I_ + 5) = COSA;
    T(I_ + 2) = -SINA;
    T(I_ + 4) = SINA;
    T(I_ + 3) = ZERO;
    T(I_ + 6) = ZERO;
    T(I_ + 7) = ZERO;
    T(I_ + 8) = ZERO;
    T(I_ + 9) = ONE;
    ALPHA = ALPHA + ALPH;
    goto L240;
    L250:;
    NT = N;
    II = 9 * NT;
    if (NPRINT != 1) goto L260;
    {
        Out iow_(IW, FMT_50, nullptr);
    }
    N1 = 1;
    N2 = NAXIS;
    PRINT(N1, N2, IW);
    L260:;
    if (INDEX == 4) goto L630;
    if (INDEX == 5) goto L500;
    if (INDEX == 7) goto L380;
    if (INDEX != 6 && INDEX != 9) goto L310;
    NN = 0;
    L270:;
    NN = NN + 1;
    if (NN > NT) goto L290;
    I_ = II + 9 * (NN - 1);
    for (J = 1; J <= 8; ++J) {
        T(I_ + J) = T(I_ + J - II);
    }
    T(I_ + 9) = -T(I_ + 9 - II);
    goto L270;
    L290:;
    NT = NT + NT;
    II = 9 * NT;
    if (NPRINT != 1) goto L300;
    {
        Out iow_(IW, FMT_60, nullptr);
    }
    N1 = N2 + 1;
    N2 = N2 + NAXIS;
    PRINT(N1, N2, IW);
    L300:;
    if (INDEX == 6) goto L630;
    L310:;
    NN = 0;
    L320:;
    NN = NN + 1;
    if (NN > NT) goto L330;
    I_ = II + 9 * (NN - 1);
    T(I_ + 1) = T(I_ + 1 - II);
    T(I_ + 2) = -T(I_ + 2 - II);
    T(I_ + 3) = -T(I_ + 3 - II);
    T(I_ + 4) = T(I_ + 4 - II);
    T(I_ + 5) = -T(I_ + 5 - II);
    T(I_ + 6) = -T(I_ + 6 - II);
    T(I_ + 7) = T(I_ + 7 - II);
    T(I_ + 8) = -T(I_ + 8 - II);
    T(I_ + 9) = -T(I_ + 9 - II);
    goto L320;
    L330:;
    NT = NT + NT;
    II = 9 * NT;
    if (NPRINT != 1) goto L340;
    {
        Out iow_(IW, FMT_70, nullptr);
    }
    N1 = N2 + 1;
    N2 = N2 + NAXIS;
    PRINT(N1, N2, IW);
    if (INDEX != 9) goto L340;
    {
        Out iow_(IW, FMT_130, nullptr);
    }
    N1 = N2 + 1;
    N2 = N2 + NAXIS;
    PRINT(N1, N2, IW);
    L340:;
    if (INDEX == 8 || INDEX == 9) goto L630;
    BETA = PT5 * ALPH;
    COSA = std::cos(BETA);
    SINA = std::sin(BETA);
    NN = 0;
    L350:;
    NN = NN + 1;
    if (NN > NT) goto L360;
    I_ = II + 9 * (NN - 1);
    T(I_ + 1) = COSA * T(I_ + 1 - II) + SINA * T(I_ + 2 - II);
    T(I_ + 2) = SINA * T(I_ + 1 - II) - COSA * T(I_ + 2 - II);
    T(I_ + 3) = T(I_ + 3 - II);
    T(I_ + 4) = COSA * T(I_ + 4 - II) + SINA * T(I_ + 5 - II);
    T(I_ + 5) = SINA * T(I_ + 4 - II) - COSA * T(I_ + 5 - II);
    T(I_ + 6) = T(I_ + 6 - II);
    T(I_ + 7) = COSA * T(I_ + 7 - II) + SINA * T(I_ + 8 - II);
    T(I_ + 8) = SINA * T(I_ + 7 - II) - COSA * T(I_ + 8 - II);
    T(I_ + 9) = T(I_ + 9 - II);
    goto L350;
    L360:;
    NT = NT + NT;
    II = 9 * NT;
    if (NPRINT != 1) goto L370;
    {
        Out iow_(IW, FMT_80, nullptr);
    }
    N1 = N2 + 1;
    N2 = N2 + NAXIS;
    PRINT(N1, N2, IW);
    {
        Out iow_(IW, FMT_140, nullptr);
    }
    N1 = N2 + 1;
    N2 = N2 + NAXIS;
    PRINT(N1, N2, IW);
    L370:;
    goto L630;
    L380:;
    NN = 0;
    L390:;
    NN = NN + 1;
    if (NN > NT) goto L400;
    I_ = II + 9 * (NN - 1);
    T(I_ + 1) = T(I_ + 1 - II);
    T(I_ + 2) = -T(I_ + 2 - II);
    T(I_ + 3) = T(I_ + 3 - II);
    T(I_ + 4) = T(I_ + 4 - II);
    T(I_ + 5) = -T(I_ + 5 - II);
    T(I_ + 6) = T(I_ + 6 - II);
    T(I_ + 7) = T(I_ + 7 - II);
    T(I_ + 8) = -T(I_ + 8 - II);
    T(I_ + 9) = T(I_ + 9 - II);
    goto L390;
    L400:;
    NT = NT + NT;
    II = 9 * NT;
    if (NPRINT != 1) goto L630;
    {
        Out iow_(IW, FMT_90, nullptr);
    }
    N1 = N2 + 1;
    N2 = N2 + NAXIS;
    PRINT(N1, N2, IW);
    goto L630;
    L410:;
    T(1) = ONE;
    T(5) = ONE;
    T(9) = ONE;
    T(2) = ZERO;
    T(3) = ZERO;
    T(4) = ZERO;
    T(6) = ZERO;
    T(7) = ZERO;
    T(8) = ZERO;
    if (INDEX == 1) goto L420;
    if (INDEX == 2) goto L430;
    if (INDEX == 3) goto L460;
    if (INDEX == 11 || INDEX == 12) goto L490;
    goto L530;
    L420:;
    NT = 1;
    X0 = ZERO;
    Y0 = ZERO;
    Z0 = ZERO;
    U1 = ONE;
    V2 = ONE;
    W3 = ONE;
    U2 = ZERO;
    U3 = ZERO;
    V1 = ZERO;
    V3 = ZERO;
    W1 = ZERO;
    W2 = ZERO;
    READC();
    READA(BUFF);
    if ((fcmp(BUFF, FINI) != 0)) HONDER(lv<i64>(2));
    goto L630;
    L430:;
    READC();
    READA(GUFF);
    if ((fcmp(GUFF, FINI) == 0)) goto L440;
    JREC = 0;
    READF(X1);
    READF(Y1);
    READF(Z1);
    READF(X2);
    READF(Y2);
    READF(Z2);
    READC();
    READA(GUFF);
    if ((fcmp(GUFF, FINI) == 0)) HONDER(lv<i64>(2));
    JREC = 0;
    READF(X3);
    READF(Y3);
    READF(Z3);
    RHO = f_pow((X2 - X1), 2) + f_pow((Y2 - Y1), 2) + f_pow((Z2 - Z1), 2);
    READC();
    READA(GUFF);
    if ((fcmp(GUFF, FINI) != 0)) HONDER(lv<i64>(2));
    goto L450;
    L440:;
    X1 = ZERO;
    Y1 = ZERO;
    Z1 = ZERO;
    X2 = ZERO;
    Y2 = ZERO;
    Z2 = ONE;
    X3 = ONE;
    Y3 = ZERO;
    Z3 = ZERO;
    L450:;
    NT = 2;
    W1 = (Y2 - Y1) * (Z3 - Z1) - (Y3 - Y1) * (Z2 - Z1);
    W2 = (Z2 - Z1) * (X3 - X1) - (Z3 - Z1) * (X2 - X1);
    W3 = (X2 - X1) * (Y3 - Y1) - (X3 - X1) * (Y2 - Y1);
    RHO = std::sqrt(W1 * W1 + W2 * W2 + W3 * W3);
    W1 = W1 / RHO;
    W2 = W2 / RHO;
    W3 = W3 / RHO;
    U1 = X2 - X1;
    U2 = Y2 - Y1;
    U3 = Z2 - Z1;
    RHO = std::sqrt(U1 * U1 + U2 * U2 + U3 * U3);
    U1 = U1 / RHO;
    U2 = U2 / RHO;
    U3 = U3 / RHO;
    V1 = W2 * U3 - W3 * U2;
    V2 = W3 * U1 - W1 * U3;
    V3 = W1 * U2 - W2 * U1;
    X0 = X1;
    Y0 = Y1;
    Z0 = Z1;
    T(10) = ONE;
    T(14) = ONE;
    T(18) = -ONE;
    T(11) = ZERO;
    T(12) = ZERO;
    T(13) = ZERO;
    T(15) = ZERO;
    T(16) = ZERO;
    T(17) = ZERO;
    if (NPRINT != 1) goto L630;
    {
        Out iow_(IW, FMT_110, nullptr);
        iow_ << W1;
        iow_ << W2;
        iow_ << W3;
    }
    {
        Out iow_(IW, FMT_120, nullptr);
        iow_ << U1;
        iow_ << V1;
        iow_ << W1;
        iow_ << U2;
        iow_ << V2;
        iow_ << W2;
        iow_ << U3;
        iow_ << V3;
        iow_ << W3;
    }
    goto L630;
    L460:;
    X0 = ZERO;
    Y0 = ZERO;
    Z0 = ZERO;
    READC();
    READA(GUFF);
    if ((fcmp(GUFF, FINI) == 0)) goto L480;
    JREC = 0;
    READF(X0);
    READF(Y0);
    READF(Z0);
    READC();
    READA(GUFF);
    if ((fcmp(GUFF, FINI) != 0)) HONDER(lv<i64>(2));
    L480:;
    if (NPRINT == 3) {
        {
            Out iow_(IW, FMT_100, nullptr);
            iow_ << X0;
            iow_ << Y0;
            iow_ << Z0;
        }
    }
    T(10) = -ONE;
    T(14) = -ONE;
    T(18) = -ONE;
    T(11) = ZERO;
    T(12) = ZERO;
    T(13) = ZERO;
    T(15) = ZERO;
    T(16) = ZERO;
    T(17) = ZERO;
    NT = 2;
    U1 = ONE;
    V2 = ONE;
    W3 = ONE;
    U2 = ZERO;
    U3 = ZERO;
    V1 = ZERO;
    V3 = ZERO;
    W1 = ZERO;
    W2 = ZERO;
    goto L630;
    L490:;
    {
        Out iow_(IW, FMT_10, nullptr);
    }
    f_stop();
    L500:;
    NN = 0;
    BETA = PT5 * ALPH;
    COSB = std::cos(BETA);
    SINB = std::sin(BETA);
    L510:;
    NN = NN + 1;
    if (NN > NT) goto L520;
    I_ = II + 9 * (NN - 1);
    T(I_ + 1) = COSB * T(I_ + 1 - II) + SINB * T(I_ + 2 - II);
    T(I_ + 2) = -(SINB * T(I_ + 1 - II)) + COSB * T(I_ + 2 - II);
    T(I_ + 3) = -T(I_ + 3 - II);
    T(I_ + 4) = COSB * T(I_ + 4 - II) + SINB * T(I_ + 5 - II);
    T(I_ + 5) = -(SINB * T(I_ + 4 - II)) + COSB * T(I_ + 5 - II);
    T(I_ + 6) = -T(I_ + 6 - II);
    T(I_ + 7) = COSB * T(I_ + 7 - II) + SINB * T(I_ + 8 - II);
    T(I_ + 8) = -(SINB * T(I_ + 7 - II)) + COSB * T(I_ + 8 - II);
    T(I_ + 9) = -T(I_ + 9 - II);
    goto L510;
    L520:;
    NT = NT + NT;
    II = 9 * NT;
    if (NPRINT != 1) goto L630;
    {
        Out iow_(IW, FMT_150, nullptr);
    }
    N1 = N2 + 1;
    N2 = N2 + NAXIS;
    PRINT(N1, N2, IW);
    goto L630;
    L530:;
    for (I_ = 10; I_ <= 36; ++I_) {
        T(I_) = ZERO;
    }
    T(10) = ONE;
    T(23) = ONE;
    T(36) = ONE;
    T(14) = -ONE;
    T(18) = -ONE;
    T(19) = -ONE;
    T(27) = -ONE;
    T(28) = -ONE;
    T(32) = -ONE;
    for (II = 5; II <= 12; ++II) {
        I_ = 9 * (II - 1);
        J = 9 * (II - 5);
        T(I_ + 1) = T(J + 7);
        T(I_ + 2) = T(J + 8);
        T(I_ + 3) = T(J + 9);
        T(I_ + 4) = T(J + 1);
        T(I_ + 5) = T(J + 2);
        T(I_ + 6) = T(J + 3);
        T(I_ + 7) = T(J + 4);
        T(I_ + 8) = T(J + 5);
        T(I_ + 9) = T(J + 6);
    }
    NT = 12;
    if (INDEX == 13) goto L630;
    if (INDEX == 14) goto L560;
    if (INDEX == 15) goto L590;
    goto L580;
    L560:;
    I_ = 9 * NT;
    for (J = 1; J <= I_; ++J) {
        T(J + I_) = -T(J);
    }
    NT = NT + NT;
    goto L630;
    L580:;
    SIGN = -ONE;
    goto L600;
    L590:;
    SIGN = ONE;
    L600:;
    for (II = 13; II <= 24; ++II) {
        I_ = 9 * (II - 1);
        J = 9 * (II - 13);
        T(I_ + 1) = T(J + 4) * SIGN;
        T(I_ + 2) = T(J + 5) * SIGN;
        T(I_ + 3) = T(J + 6) * SIGN;
        T(I_ + 4) = T(J + 1);
        T(I_ + 5) = T(J + 2);
        T(I_ + 6) = T(J + 3);
        T(I_ + 7) = T(J + 7);
        T(I_ + 8) = T(J + 8);
        T(I_ + 9) = T(J + 9);
    }
    NT = 24;
    L630:;
    for (ITR = 1; ITR <= NT; ++ITR) {
        NN = 9 * (ITR - 1);
        for (IT = 1; IT <= NT; ++IT) {
            II = 9 * (IT - 1);
            TEST = T(NN + 1) * T(II + 1) + T(NN + 2) * T(II + 4) + T(NN + 3) * T(II + 7) + T(NN + 4) * T(II + 2) + T(NN + 5) * T(II + 5) + T(NN + 6) * T(II + 8) + T(NN + 7) * T(II + 3) + T(NN + 8) * T(II + 6) + T(NN + 9) * T(II + 9) - 3.0e+00;
            if (f_abs(TEST) > TOL) goto L640;
            INVT(ITR) = IT;
            goto L650;
            L640:;
        }
        L650:;
    }
    return;
}

void READP(double& __restrict__ Q, i64& __restrict__ K, double& __restrict__ CF) {
    constexpr i64 MAXCEN = 200;
    constexpr i64 MAXN3 = 600;
    constexpr i64 MAXEXP = 4400;
    constexpr i64 MAXBFN = 1350;
    constexpr i64 MAXSHL = 500;
    i64& NAT = *reinterpret_cast<i64*>(cb_INFOA + 0);
    i64& ICH = *reinterpret_cast<i64*>(cb_INFOA + 8);
    i64& MUL = *reinterpret_cast<i64*>(cb_INFOA + 16);
    i64& NUM = *reinterpret_cast<i64*>(cb_INFOA + 24);
    i64& NX = *reinterpret_cast<i64*>(cb_INFOA + 32);
    i64& NE = *reinterpret_cast<i64*>(cb_INFOA + 40);
    i64& NA = *reinterpret_cast<i64*>(cb_INFOA + 48);
    i64& NB = *reinterpret_cast<i64*>(cb_INFOA + 56);
    FArr<double, 1> ZAN(reinterpret_cast<double*>(cb_INFOA + 64), MAXCEN);
    FArr<double, 2> C(reinterpret_cast<double*>(cb_INFOA + 1664), 3, MAXCEN);
    i64& NVAR = *reinterpret_cast<i64*>(cb_INFOA + 6464);
    i64& NPAR = *reinterpret_cast<i64*>(cb_INFOA + 6472);
    i64& NVAL = *reinterpret_cast<i64*>(cb_INFOA + 6480);
    i64& NUQ = *reinterpret_cast<i64*>(cb_INFOA + 6488);
    double& CFR = *reinterpret_cast<double*>(cb_INFOA + 6496);
    double& CFA = *reinterpret_cast<double*>(cb_INFOA + 6504);
    FArr<i64, 1> KONTYP(reinterpret_cast<i64*>(cb_INFOA + 6512), MAXCEN);
    FArr<i64, 1> P1(reinterpret_cast<i64*>(cb_INFOA + 8112), MAXCEN);
    FArr<i64, 1> P2(reinterpret_cast<i64*>(cb_INFOA + 9712), MAXCEN);
    FArr<i64, 1> P3(reinterpret_cast<i64*>(cb_INFOA + 11312), MAXCEN);
    FArr<i64, 1> KR(reinterpret_cast<i64*>(cb_INFOA + 12912), MAXCEN);
    FArr<i64, 1> KA(reinterpret_cast<i64*>(cb_INFOA + 14512), MAXCEN);
    FArr<i64, 1> KB(reinterpret_cast<i64*>(cb_INFOA + 16112), MAXCEN);
    FArr<double, 1> PARVAL(reinterpret_cast<double*>(cb_INFOA + 17712), MAXN3);
    FArr<double, 1> ZIN(reinterpret_cast<double*>(cb_INFOA + 22512), MAXCEN);
    FArr<double, 1> X(reinterpret_cast<double*>(cb_INFOA + 24112), MAXN3);
    CArr<1> ANAM((cb_INFOB + 0), 8, MAXCEN);
    CArr<1> BFLAB((cb_INFOB + 1600), 12, MAXBFN);
    CArr<1> PARNAM((cb_INFOB + 17800), 8, MAXN3);
    CArr<1> ATNAME((cb_INFOB + 22600), 8, MAXCEN);
    static char BLANK_s[8];
    FStr BLANK(BLANK_s, 8);
    static char S_s[8];
    FStr S(S_s, 8);
    char B_s[8];
    FStr B(B_s, 8);
    B.fill();
    i64 KS{};
    i64 I_{};
    i64 N1{};
    static bool data_done_ = false;
    if (!data_done_) {
        data_done_ = true;
        S.assign(lit("-"));
        BLANK.assign(lit("        "));
    }
    KS = -1;
    L10:;
    KS = -KS;
    READA(B);
    if ((fcmp(B, S) == 0)) goto L10;
    for (I_ = 1; I_ <= NPAR; ++I_) {
        if ((fcmp(B, PARNAM(I_)) == 0)) goto L50;
    }
    REREAD(lv<i64>(-1));
    READF(Q);
    if (Q == 0e0) goto L60;
    if (Q < 0e0) KS = -KS;
    Q = f_abs(Q) * CF;
    N1 = NVAR + 1;
    for (I_ = N1; I_ <= NVAL; ++I_) {
        if (Q == PARVAL(I_)) goto L50;
    }
    NVAL = NVAL + 1;
    if (NVAL > MAXN3) HONDER(lv<i64>(13));
    PARNAM(NVAL).assign(BLANK);
    PARVAL(NVAL) = Q;
    I_ = NVAL;
    L50:;
    K = I_ * KS;
    Q = KS * PARVAL(I_);
    return;
    L60:;
    K = 0;
    return;
}

void GETFIL(i64& __restrict__ NFILE, i64* __restrict__ IBLK_p, i64* __restrict__ LBLK_p, i64* __restrict__ NOTAPE_p) {
    i64& IR = *reinterpret_cast<i64*>(cb_STREAM + 0);
    i64& IW = *reinterpret_cast<i64*>(cb_STREAM + 8);
    i64& JREC = *reinterpret_cast<i64*>(cb_WORK + 0);
    i64& JUMP = *reinterpret_cast<i64*>(cb_WORK + 8);
    FArr<i64, 1> INUMB(reinterpret_cast<i64*>(cb_WORK + 16), 80);
    i64& IWIDTH = *reinterpret_cast<i64*>(cb_WORK + 656);
    CArr<1> IA((cb_WORKB + 0), 1, 80);
    FArr<i64, 1> ISELL(reinterpret_cast<i64*>(cb_DISC + 0), 5);
    FArr<i64, 1> IPOS(reinterpret_cast<i64*>(cb_DISC + 40), 16);
    FArr<i64, 1> IBLKSZ(reinterpret_cast<i64*>(cb_DISC + 168), 16);
    CArr<1> IED((cb_DISCB + 0), 4, 256);
    FArr<i64, 1> IBLK(IBLK_p, 4);
    FArr<i64, 1> LBLK(LBLK_p, 4);
    FArr<i64, 1> NOTAPE(NOTAPE_p, 4);
    char ITEST_s[4];
    FStr ITEST(ITEST_s, 4);
    ITEST.fill();
    i64 I_{};
    i64 ISEL{};
    i64 III{};
    static const char FMT_20[] = "(//1X,'No files specified')";
    static const char FMT_30[] = "(/1X,'Last card read '/1X,80A1)";
    static const char FMT_100[] = "(//1X,'Illegal file name')";
    static const char FMT_120[] = "(//1X,'ED7 is reserved for the Scratchfile')";
    static const char FMT_140[] = "(/1X,'File has not been opened')";
    if (JUMP > 13) JUMP = 13;
    switch (JUMP) {
        case 1: goto L10;
        case 2: goto L40;
        case 3: goto L40;
        case 4: goto L40;
        case 5: goto L50;
        case 6: goto L50;
        case 7: goto L50;
        case 8: goto L60;
        case 9: goto L60;
        case 10: goto L60;
        case 11: goto L70;
        case 12: goto L70;
        case 13: goto L70;
        default: break;
    }
    L10:;
    {
        Out iow_(IW, FMT_20, nullptr);
    }
    {
        Out iow_(IW, FMT_30, nullptr);
        for (i64 k_ = 0; k_ < IA.size(); ++k_) iow_ << IA.at0(k_);
    }
    f_stop();
    L40:;
    NFILE = 1;
    goto L80;
    L50:;
    NFILE = 2;
    goto L80;
    L60:;
    NFILE = 3;
    goto L80;
    L70:;
    NFILE = 4;
    L80:;
    { const i64 hi481_ = NFILE;
      for (I_ = 1; I_ <= hi481_; ++I_) {
        READA4(ITEST);
        for (ISEL = 1; ISEL <= 16; ++ISEL) {
            if ((fcmp(ITEST, IED(ISEL)) == 0)) goto L110;
        }
        {
            Out iow_(IW, FMT_100, nullptr);
        }
        {
            Out iow_(IW, FMT_30, nullptr);
            for (i64 k_ = 0; k_ < IA.size(); ++k_) iow_ << IA.at0(k_);
        }
        f_stop();
        L110:;
        if (ISEL != 8) goto L130;
        {
            Out iow_(IW, FMT_120, nullptr);
        }
        {
            Out iow_(IW, FMT_30, nullptr);
            for (i64 k_ = 0; k_ < IA.size(); ++k_) iow_ << IA.at0(k_);
        }
        f_stop();
        L130:;
        if (IPOS(ISEL) >= 0) goto L150;
        {
            Out iow_(IW, FMT_140, nullptr);
        }
        {
            Out iow_(IW, FMT_30, nullptr);
            for (i64 k_ = 0; k_ < IA.size(); ++k_) iow_ << IA.at0(k_);
        }
        f_stop();
        L150:;
        NOTAPE(I_) = ISEL;
        READI(III);
        if (III == 0) III = 1;
        IBLK(I_) = III;
        READI(LBLK(I_));
    }
    }
    return;
}

void READA(FStr BUFF) {
    i64& JREC = *reinterpret_cast<i64*>(cb_WORK + 0);
    i64& JUMP = *reinterpret_cast<i64*>(cb_WORK + 8);
    FArr<i64, 1> ISTRT(reinterpret_cast<i64*>(cb_WORK + 16), 40);
    FArr<i64, 1> INUMB(reinterpret_cast<i64*>(cb_WORK + 336), 40);
    i64& IWIDTH = *reinterpret_cast<i64*>(cb_WORK + 656);
    CArr<1> IA((cb_WORKB + 0), 1, 80);
    static char IBLNK_s[1];
    FStr IBLNK(IBLNK_s, 1);
    char IBUF_s[8];
    CArr<1> IBUF(IBUF_s, 1, 8);
    i64 I_{};
    i64 N{};
    i64 NSTRT{};
    static bool data_done_ = false;
    if (!data_done_) {
        data_done_ = true;
        IBLNK.assign(lit(" "));
    }
    for (I_ = 1; I_ <= 8; ++I_) {
        IBUF(I_).assign(IBLNK);
    }
    JREC = JREC + 1;
    if (JREC > JUMP) goto L30;
    N = INUMB(JREC);
    NSTRT = ISTRT(JREC);
    if (N > 8) N = 8;
    for (I_ = 1; I_ <= N; ++I_) {
        IBUF(I_).assign(IA(NSTRT));
        NSTRT = NSTRT + 1;
    }
    L30:;
    PACK8(BUFF, IBUF.ptr());
    return;
}

void READA4(FStr BUFF) {
    i64& JREC = *reinterpret_cast<i64*>(cb_WORK + 0);
    i64& JUMP = *reinterpret_cast<i64*>(cb_WORK + 8);
    FArr<i64, 1> ISTRT(reinterpret_cast<i64*>(cb_WORK + 16), 40);
    FArr<i64, 1> INUMB(reinterpret_cast<i64*>(cb_WORK + 336), 40);
    i64& IWIDTH = *reinterpret_cast<i64*>(cb_WORK + 656);
    CArr<1> IA((cb_WORKB + 0), 1, 80);
    static char IBLNK_s[1];
    FStr IBLNK(IBLNK_s, 1);
    char IBUF_s[4];
    CArr<1> IBUF(IBUF_s, 1, 4);
    i64 I_{};
    i64 N{};
    i64 NSTRT{};
    static bool data_done_ = false;
    if (!data_done_) {
        data_done_ = true;
        IBLNK.assign(lit(" "));
    }
    for (I_ = 1; I_ <= 4; ++I_) {
        IBUF(I_).assign(IBLNK);
    }
    JREC = JREC + 1;
    if (JREC > JUMP) goto L30;
    N = INUMB(JREC);
    NSTRT = ISTRT(JREC);
    if (N > 4) N = 4;
    for (I_ = 1; I_ <= N; ++I_) {
        IBUF(I_).assign(IA(NSTRT));
        NSTRT = NSTRT + 1;
    }
    L30:;
    PACK4(BUFF, IBUF.ptr());
    return;
}

void PACK8(FStr BUFF, char* IBUF_p) {
    CArr<1> IBUF(IBUF_p, 1, 8);
    alignas(8) char eq0_s[8];
    char* eq0_ = eq0_s;
    FStr A((eq0_ + 0), 8);
    CArr<1> LBUF((eq0_ + 0), 1, 8);
    i64 I_{};
    for (I_ = 1; I_ <= 8; ++I_) {
        LBUF(I_).assign(IBUF(I_));
    }
    BUFF.assign(A);
    return;
}

void PACK4(FStr BUFF, char* IBUF_p) {
    CArr<1> IBUF(IBUF_p, 1, 4);
    alignas(8) char eq0_s[8];
    char* eq0_ = eq0_s;
    FStr A((eq0_ + 0), 4);
    CArr<1> LBUF((eq0_ + 0), 1, 4);
    i64 I_{};
    for (I_ = 1; I_ <= 4; ++I_) {
        LBUF(I_).assign(IBUF(I_));
    }
    BUFF.assign(A);
    return;
}

void READC() {
    i64& IR = *reinterpret_cast<i64*>(cb_STREAM + 0);
    i64& IW = *reinterpret_cast<i64*>(cb_STREAM + 8);
    i64& ITEM = *reinterpret_cast<i64*>(cb_WORK + 0);
    i64& NITEMS = *reinterpret_cast<i64*>(cb_WORK + 8);
    FArr<i64, 1> ISTRT(reinterpret_cast<i64*>(cb_WORK + 16), 40);
    FArr<i64, 1> INUMB(reinterpret_cast<i64*>(cb_WORK + 336), 40);
    i64& IWIDTH = *reinterpret_cast<i64*>(cb_WORK + 656);
    CArr<1> IA((cb_WORKB + 0), 1, 80);
    static char IBLNK_s[1];
    FStr IBLNK(IBLNK_s, 1);
    lgc INITEM{};
    i64 J{};
    i64 I_{};
    static const char FMT_10[] = "(80A1)";
    static const char FMT_60[] = "(' End of data file')";
    static bool data_done_ = false;
    if (!data_done_) {
        data_done_ = true;
        IBLNK.assign(lit(" "));
    }
    IOCtl io_;
    NITEMS = 0;
    ITEM = 0;
    INITEM = 0;
    io_ = IOCtl();
    {
        In ior_(IR, FMT_10, &io_);
        { i64 hi482_ = 80;
        for (J = 1; J <= hi482_; ++J) {
            ior_ >> IA(J);
        }
        }
    }
    if (io_.end) goto L50;
    for (I_ = 1; I_ <= IWIDTH; ++I_) {
        if ((fcmp(IA(I_), IBLNK) == 0)) goto L30;
        if (INITEM) goto L20;
        NITEMS = NITEMS + 1;
        ISTRT(NITEMS) = I_;
        INUMB(NITEMS) = 0;
        INITEM = 1;
        L20:;
        INUMB(NITEMS) = INUMB(NITEMS) + 1;
        goto L40;
        L30:;
        INITEM = 0;
        L40:;
    }
    return;
    L50:;
    {
        Out iow_(IW, FMT_60, nullptr);
    }
    f_stop();
}

void READF(double& __restrict__ BUFF) {
    i64& JREC = *reinterpret_cast<i64*>(cb_WORK + 0);
    i64& JUMP = *reinterpret_cast<i64*>(cb_WORK + 8);
    FArr<i64, 1> ISTRT(reinterpret_cast<i64*>(cb_WORK + 16), 40);
    FArr<i64, 1> INUMB(reinterpret_cast<i64*>(cb_WORK + 336), 40);
    i64& IWIDTH = *reinterpret_cast<i64*>(cb_WORK + 656);
    CArr<1> IA((cb_WORKB + 0), 1, 80);
    static char ICHAR_s[13];
    CArr<1> ICHAR(ICHAR_s, 1, 13);
    char ITEMP_s[1];
    FStr ITEMP(ITEMP_s, 1);
    ITEMP.fill();
    i64 LIMIT{};
    i64 IFACT2{};
    i64 N{};
    double FACT{};
    i64 IST{};
    i64 NSTRT{};
    i64 I_{};
    i64 J{};
    static bool data_done_ = false;
    if (!data_done_) {
        data_done_ = true;
        ICHAR.at0(0).assign(lit("0"));
        ICHAR.at0(1).assign(lit("1"));
        ICHAR.at0(2).assign(lit("2"));
        ICHAR.at0(3).assign(lit("3"));
        ICHAR.at0(4).assign(lit("4"));
        ICHAR.at0(5).assign(lit("5"));
        ICHAR.at0(6).assign(lit("6"));
        ICHAR.at0(7).assign(lit("7"));
        ICHAR.at0(8).assign(lit("8"));
        ICHAR.at0(9).assign(lit("9"));
        ICHAR.at0(10).assign(lit("+"));
        ICHAR.at0(11).assign(lit("-"));
        ICHAR.at0(12).assign(lit("."));
    }
    BUFF = 0.0e0;
    JREC = JREC + 1;
    if (JREC > JUMP) goto L80;
    LIMIT = 13;
    IFACT2 = 0;
    N = INUMB(JREC);
    FACT = 1.0e0;
    IST = ISTRT(JREC);
    NSTRT = IST + N - 1;
    for (I_ = 1; I_ <= N; ++I_) {
        ITEMP.assign(IA(NSTRT));
        for (J = 1; J <= LIMIT; ++J) {
            if ((fcmp(ICHAR(J), ITEMP) == 0)) goto L30;
        }
        L20:;
        HONDER(lv<i64>(68));
        L30:;
        if (J < 11) goto L50;
        if (J < 13) goto L40;
        IFACT2 = I_ - 1;
        LIMIT = 12;
        goto L60;
        L40:;
        if (NSTRT != IST) goto L20;
        if (J == 12) BUFF = -BUFF;
        goto L70;
        L50:;
        BUFF = BUFF + (J - 1) * FACT;
        FACT = FACT * 10.0e0;
        L60:;
        NSTRT = NSTRT - 1;
    }
    L70:;
    BUFF = BUFF / f_pow(10e0, IFACT2);
    L80:;
    return;
}

void READI(i64& __restrict__ JBUF) {
    i64& JREC = *reinterpret_cast<i64*>(cb_WORK + 0);
    i64& JUMP = *reinterpret_cast<i64*>(cb_WORK + 8);
    FArr<i64, 1> ISTRT(reinterpret_cast<i64*>(cb_WORK + 16), 40);
    FArr<i64, 1> INUMB(reinterpret_cast<i64*>(cb_WORK + 336), 40);
    i64& IWIDTH = *reinterpret_cast<i64*>(cb_WORK + 656);
    CArr<1> IA((cb_WORKB + 0), 1, 80);
    char ITEMP_s[1];
    FStr ITEMP(ITEMP_s, 1);
    ITEMP.fill();
    static char ICHAR_s[12];
    CArr<1> ICHAR(ICHAR_s, 1, 12);
    i64 N{};
    i64 IFACT{};
    i64 IST{};
    i64 NSTRT{};
    i64 I_{};
    i64 J{};
    static bool data_done_ = false;
    if (!data_done_) {
        data_done_ = true;
        ICHAR.at0(0).assign(lit("0"));
        ICHAR.at0(1).assign(lit("1"));
        ICHAR.at0(2).assign(lit("2"));
        ICHAR.at0(3).assign(lit("3"));
        ICHAR.at0(4).assign(lit("4"));
        ICHAR.at0(5).assign(lit("5"));
        ICHAR.at0(6).assign(lit("6"));
        ICHAR.at0(7).assign(lit("7"));
        ICHAR.at0(8).assign(lit("8"));
        ICHAR.at0(9).assign(lit("9"));
        ICHAR.at0(10).assign(lit("-"));
        ICHAR.at0(11).assign(lit("+"));
    }
    JBUF = 0;
    JREC = JREC + 1;
    if (JREC > JUMP) goto L60;
    N = INUMB(JREC);
    IFACT = 1;
    IST = ISTRT(JREC);
    NSTRT = IST + N - 1;
    for (I_ = 1; I_ <= N; ++I_) {
        ITEMP.assign(IA(NSTRT));
        for (J = 1; J <= 12; ++J) {
            if ((fcmp(ICHAR(J), ITEMP) == 0)) goto L30;
        }
        L20:;
        HONDER(lv<i64>(69));
        L30:;
        if (J < 11) goto L40;
        if (NSTRT != IST) goto L20;
        if (J == 11) JBUF = -JBUF;
        goto L60;
        L40:;
        JBUF = JBUF + (J - 1) * IFACT;
        IFACT = IFACT * 10;
        NSTRT = NSTRT - 1;
    }
    L60:;
    return;
}

void REREAD(i64& __restrict__ K) {
    i64& JREC = *reinterpret_cast<i64*>(cb_WORK + 0);
    i64& JUMP = *reinterpret_cast<i64*>(cb_WORK + 8);
    FArr<i64, 1> ISTRT(reinterpret_cast<i64*>(cb_WORK + 16), 40);
    FArr<i64, 1> INUMB(reinterpret_cast<i64*>(cb_WORK + 336), 40);
    i64& IWIDTH = *reinterpret_cast<i64*>(cb_WORK + 656);
    CArr<1> IA((cb_WORKB + 0), 1, 80);
    if (K > 0) JREC = K - 1;
    if (K < 0) JREC = JREC + K;
    return;
}

double RIJ(double* __restrict__ C_p, i64& __restrict__ I_, i64& __restrict__ J) {
    constexpr i64 MAXCEN = 200;
    constexpr i64 MAXN3 = 600;
    constexpr i64 MAXEXP = 4400;
    constexpr i64 MAXBFN = 1350;
    constexpr i64 MAXSHL = 500;
    FArr<double, 2> C(C_p, 3, MAXCEN);
    double result_{};
    double RIJSQ{};
    RIJSQ = f_pow((C(1, I_) - C(1, J)), 2) + f_pow((C(2, I_) - C(2, J)), 2) + f_pow((C(3, I_) - C(3, J)), 2);
    result_ = std::sqrt(RIJSQ);
    return result_;
    return result_;
}

void MOVORG() {
    constexpr i64 MAXCEN = 200;
    constexpr i64 MAXN3 = 600;
    constexpr i64 MAXEXP = 4400;
    constexpr i64 MAXBFN = 1350;
    constexpr i64 MAXSHL = 500;
    i64& NAT = *reinterpret_cast<i64*>(cb_INFOA + 0);
    i64& ICH = *reinterpret_cast<i64*>(cb_INFOA + 8);
    i64& MUL = *reinterpret_cast<i64*>(cb_INFOA + 16);
    i64& NUM = *reinterpret_cast<i64*>(cb_INFOA + 24);
    i64& NX = *reinterpret_cast<i64*>(cb_INFOA + 32);
    i64& NE = *reinterpret_cast<i64*>(cb_INFOA + 40);
    i64& NA = *reinterpret_cast<i64*>(cb_INFOA + 48);
    i64& NB = *reinterpret_cast<i64*>(cb_INFOA + 56);
    FArr<double, 1> ZAN(reinterpret_cast<double*>(cb_INFOA + 64), MAXCEN);
    FArr<double, 2> C(reinterpret_cast<double*>(cb_INFOA + 1664), 3, MAXCEN);
    i64& NVAR = *reinterpret_cast<i64*>(cb_INFOA + 6464);
    i64& NPAR = *reinterpret_cast<i64*>(cb_INFOA + 6472);
    i64& NVAL = *reinterpret_cast<i64*>(cb_INFOA + 6480);
    i64& NUQ = *reinterpret_cast<i64*>(cb_INFOA + 6488);
    double& CFR = *reinterpret_cast<double*>(cb_INFOA + 6496);
    double& CFA = *reinterpret_cast<double*>(cb_INFOA + 6504);
    FArr<i64, 1> KONTYP(reinterpret_cast<i64*>(cb_INFOA + 6512), MAXCEN);
    FArr<i64, 1> P1(reinterpret_cast<i64*>(cb_INFOA + 8112), MAXCEN);
    FArr<i64, 1> P2(reinterpret_cast<i64*>(cb_INFOA + 9712), MAXCEN);
    FArr<i64, 1> P3(reinterpret_cast<i64*>(cb_INFOA + 11312), MAXCEN);
    FArr<i64, 1> KR(reinterpret_cast<i64*>(cb_INFOA + 12912), MAXCEN);
    FArr<i64, 1> KA(reinterpret_cast<i64*>(cb_INFOA + 14512), MAXCEN);
    FArr<i64, 1> KB(reinterpret_cast<i64*>(cb_INFOA + 16112), MAXCEN);
    FArr<double, 1> PARVAL(reinterpret_cast<double*>(cb_INFOA + 17712), MAXN3);
    FArr<double, 1> ZIN(reinterpret_cast<double*>(cb_INFOA + 22512), MAXCEN);
    FArr<double, 1> XUNK(reinterpret_cast<double*>(cb_INFOA + 24112), MAXN3);
    CArr<1> ANAM((cb_INFOB + 0), 8, MAXCEN);
    CArr<1> BFLAB((cb_INFOB + 1600), 12, MAXBFN);
    CArr<1> PARNAM((cb_INFOB + 17800), 8, MAXN3);
    CArr<1> ATNAME((cb_INFOB + 22600), 8, MAXCEN);
    FArr<double, 1> AMS(reinterpret_cast<double*>(cb_ATMWT + 0), 37);
    FArr<double, 1> AMASS(reinterpret_cast<double*>(cb_ATMWT + 296), MAXCEN);
    char B_s[8];
    FStr B(B_s, 8);
    B.fill();
    static char COM_s[8];
    FStr COM(COM_s, 8);
    static char COC_s[8];
    FStr COC(COC_s, 8);
    char BUFF_s[8];
    FStr BUFF(BUFF_s, 8);
    BUFF.fill();
    static double BOHR{};
    i64 ITYPE{};
    double X{};
    double Y{};
    double Z{};
    double AT{};
    i64 N{};
    i64 IZ{};
    double AM{};
    double XA{};
    double YA{};
    double ZA{};
    static const char FMT_10[] = "(/1X,'Origin to be moved to centre of mass'//)";
    static const char FMT_20[] = "(/1X,'Origin to be moved to centre of charge'//)";
    static const char FMT_30[] = "(/1X,'Origin to be moved to the point',3F16.8)";
    static const char FMT_67[] = "(/1X,'Current position of centre of mass is' /10X,3F16.8,'  atomic units' /10X,3F16.8,'  angstrom')";
    static const char FMT_66[] = "(/1X,'Current position of centre of charge is' /10X,3F16.8,'  atomic units' /10X,3F16.8,'  angstrom')";
    static const char FMT_47[] = "(//1X,'New geometry in atomic units'//)";
    static const char FMT_46[] = "(10X,3F16.8)";
    static const char FMT_48[] = "(//1X,'in angstrom'//)";
    static bool data_done_ = false;
    if (!data_done_) {
        data_done_ = true;
        BOHR = 0.52917724924e0;
        COM.assign(lit("COM"));
        COC.assign(lit("COC"));
    }
    READA(BUFF);
    if ((fcmp(BUFF, COM) == 0)) {
        ITYPE = 1;
        {
            Out iow_(6, FMT_10, nullptr);
        }
        {
            Out iow_(97, FMT_10, nullptr);
        }
    } else {
        if ((fcmp(BUFF, COC) == 0)) {
            ITYPE = 2;
            {
                Out iow_(6, FMT_20, nullptr);
            }
            {
                Out iow_(97, FMT_20, nullptr);
            }
        } else {
            REREAD(lv<i64>(-1));
            READF(X);
            READF(Y);
            READF(Z);
            {
                Out iow_(6, FMT_30, nullptr);
                iow_ << X;
                iow_ << Y;
                iow_ << Z;
            }
            {
                Out iow_(97, FMT_30, nullptr);
                iow_ << X;
                iow_ << Y;
                iow_ << Z;
            }
            ITYPE = 3;
        }
    }
    switch (ITYPE) {
        case 1: goto L21;
        case 2: goto L22;
        case 3: goto L23;
        default: break;
    }
    L21:;
    X = 0.0e0;
    Y = 0.0e0;
    Z = 0.0e0;
    AT = 0.0e0;
    for (N = 1; N <= NAT; ++N) {
        IZ = i64(ZAN(N) + 0.1e0);
        if (IZ < 1) goto L31;
        AM = AMS(IZ);
        AT = AT + AM;
        X = X + AM * C(1, N);
        Y = Y + AM * C(2, N);
        Z = Z + AM * C(3, N);
        L31:;
    }
    X = X / AT;
    Y = Y / AT;
    Z = Z / AT;
    XA = X * BOHR;
    YA = Y * BOHR;
    ZA = Z * BOHR;
    {
        Out iow_(97, FMT_67, nullptr);
        iow_ << X;
        iow_ << Y;
        iow_ << Z;
        iow_ << XA;
        iow_ << YA;
        iow_ << ZA;
    }
    {
        Out iow_(6, FMT_67, nullptr);
        iow_ << X;
        iow_ << Y;
        iow_ << Z;
        iow_ << XA;
        iow_ << YA;
        iow_ << ZA;
    }
    goto L23;
    L22:;
    X = 0.0e0;
    Y = 0.0e0;
    Z = 0.0e0;
    AT = 0.0e0;
    for (N = 1; N <= NAT; ++N) {
        AM = ZAN(N);
        if (AM < 0.9999e0) goto L32;
        AT = AT + AM;
        X = X + AM * C(1, N);
        Y = Y + AM * C(2, N);
        Z = Z + AM * C(3, N);
        L32:;
    }
    X = X / AT;
    Y = Y / AT;
    Z = Z / AT;
    XA = X * BOHR;
    YA = Y * BOHR;
    ZA = Z * BOHR;
    {
        Out iow_(97, FMT_66, nullptr);
        iow_ << X;
        iow_ << Y;
        iow_ << Z;
        iow_ << XA;
        iow_ << YA;
        iow_ << ZA;
    }
    {
        Out iow_(6, FMT_66, nullptr);
        iow_ << X;
        iow_ << Y;
        iow_ << Z;
        iow_ << XA;
        iow_ << YA;
        iow_ << ZA;
    }
    {
        Out iow_(6, FMT_47, nullptr);
    }
    L23:;
    {
        Out iow_(97, FMT_47, nullptr);
    }
    for (N = 1; N <= NAT; ++N) {
        C(1, N) = C(1, N) - X;
        C(2, N) = C(2, N) - Y;
        C(3, N) = C(3, N) - Z;
        {
            Out iow_(6, FMT_46, nullptr);
            iow_ << C(1, N);
            iow_ << C(2, N);
            iow_ << C(3, N);
        }
        {
            Out iow_(97, FMT_46, nullptr);
            iow_ << C(1, N);
            iow_ << C(2, N);
            iow_ << C(3, N);
        }
    }
    {
        Out iow_(6, FMT_48, nullptr);
    }
    {
        Out iow_(97, FMT_48, nullptr);
    }
    for (N = 1; N <= NAT; ++N) {
        XA = C(1, N) * BOHR;
        YA = C(2, N) * BOHR;
        ZA = C(3, N) * BOHR;
        {
            Out iow_(6, FMT_46, nullptr);
            iow_ << XA;
            iow_ << YA;
            iow_ << ZA;
        }
        {
            Out iow_(97, FMT_46, nullptr);
            iow_ << XA;
            iow_ << YA;
            iow_ << ZA;
        }
    }
    return;
}

void HELFEY() {
    constexpr i64 MAXCEN = 200;
    constexpr i64 MAXN3 = 600;
    constexpr i64 MAXEXP = 4400;
    constexpr i64 MAXBFN = 1350;
    constexpr i64 MAXSHL = 500;
    constexpr i64 MAXBF1 = MAXBFN + 1;
    constexpr i64 MAXNX = (MAXBFN * (MAXBFN + 1)) / 2;
    constexpr i64 MAXNX2 = MAXNX * 2;
    constexpr i64 MXBIGG = 3 * MAXNX + 1040;
    constexpr i64 JKBIGG = MXBIGG - MAXNX2;
    constexpr i64 MXBIGK = MAXNX;
    constexpr i64 MAXBIG = 2 * MAXN3 * MAXN3 + 3 * MAXN3;
    constexpr i64 JNKBIG = MAXBIG - 1521 - MAXN3 * 36;
    double& XX = *reinterpret_cast<double*>(cb_RTWT + 0);
    FArr<double, 1> U(reinterpret_cast<double*>(cb_RTWT + 8), 12);
    FArr<double, 1> W(reinterpret_cast<double*>(cb_RTWT + 104), 12);
    i64& NROOTS = *reinterpret_cast<i64*>(cb_RTWT + 200);
    i64& NJUNK = *reinterpret_cast<i64*>(cb_RTWT + 208);
    FArr<double, 1> ZJUNK(reinterpret_cast<double*>(cb_RTWT + 216), 60);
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
    i64& NAT = *reinterpret_cast<i64*>(cb_INFOA + 0);
    i64& ICH = *reinterpret_cast<i64*>(cb_INFOA + 8);
    i64& MUL = *reinterpret_cast<i64*>(cb_INFOA + 16);
    i64& NUM = *reinterpret_cast<i64*>(cb_INFOA + 24);
    i64& NNP = *reinterpret_cast<i64*>(cb_INFOA + 32);
    i64& NE = *reinterpret_cast<i64*>(cb_INFOA + 40);
    i64& NA = *reinterpret_cast<i64*>(cb_INFOA + 48);
    i64& NB = *reinterpret_cast<i64*>(cb_INFOA + 56);
    FArr<double, 1> ZAN(reinterpret_cast<double*>(cb_INFOA + 64), MAXCEN);
    FArr<double, 2> C(reinterpret_cast<double*>(cb_INFOA + 1664), 3, MAXCEN);
    i64& NVAR = *reinterpret_cast<i64*>(cb_INFOA + 6464);
    i64& NPAR = *reinterpret_cast<i64*>(cb_INFOA + 6472);
    i64& NVAL = *reinterpret_cast<i64*>(cb_INFOA + 6480);
    i64& NUQ = *reinterpret_cast<i64*>(cb_INFOA + 6488);
    double& CFR = *reinterpret_cast<double*>(cb_INFOA + 6496);
    double& CFA = *reinterpret_cast<double*>(cb_INFOA + 6504);
    FArr<i64, 1> KONTYP(reinterpret_cast<i64*>(cb_INFOA + 6512), MAXCEN);
    FArr<i64, 1> P1(reinterpret_cast<i64*>(cb_INFOA + 8112), MAXCEN);
    FArr<i64, 1> P2(reinterpret_cast<i64*>(cb_INFOA + 9712), MAXCEN);
    FArr<i64, 1> P3(reinterpret_cast<i64*>(cb_INFOA + 11312), MAXCEN);
    FArr<i64, 1> KR(reinterpret_cast<i64*>(cb_INFOA + 12912), MAXCEN);
    FArr<i64, 1> KA(reinterpret_cast<i64*>(cb_INFOA + 14512), MAXCEN);
    FArr<i64, 1> KB(reinterpret_cast<i64*>(cb_INFOA + 16112), MAXCEN);
    FArr<double, 1> PARVAL(reinterpret_cast<double*>(cb_INFOA + 17712), MAXN3);
    FArr<double, 1> ZZIN(reinterpret_cast<double*>(cb_INFOA + 22512), MAXCEN);
    FArr<double, 1> X(reinterpret_cast<double*>(cb_INFOA + 24112), MAXN3);
    CArr<1> ANAM((cb_INFOB + 0), 8, MAXCEN);
    CArr<1> BFLAB((cb_INFOB + 1600), 12, MAXBFN);
    CArr<1> PARNAM((cb_INFOB + 17800), 8, MAXN3);
    CArr<1> ATNAME((cb_INFOB + 22600), 8, MAXCEN);
    FArr<double, 1> EX(reinterpret_cast<double*>(cb_NSHEL + 0), MAXEXP);
    FArr<double, 1> CS(reinterpret_cast<double*>(cb_NSHEL + 35200), MAXEXP);
    FArr<double, 1> CP(reinterpret_cast<double*>(cb_NSHEL + 70400), MAXEXP);
    FArr<double, 1> CD(reinterpret_cast<double*>(cb_NSHEL + 105600), MAXEXP);
    FArr<i64, 1> KSTART(reinterpret_cast<i64*>(cb_NSHEL + 140800), MAXSHL);
    FArr<i64, 1> KATOM(reinterpret_cast<i64*>(cb_NSHEL + 144800), MAXSHL);
    FArr<i64, 1> KTYPE(reinterpret_cast<i64*>(cb_NSHEL + 148800), MAXSHL);
    FArr<i64, 1> KNG(reinterpret_cast<i64*>(cb_NSHEL + 152800), MAXSHL);
    FArr<i64, 1> KLOC(reinterpret_cast<i64*>(cb_NSHEL + 156800), MAXSHL);
    FArr<i64, 1> KMIN(reinterpret_cast<i64*>(cb_NSHEL + 160800), MAXSHL);
    FArr<i64, 1> KMAX(reinterpret_cast<i64*>(cb_NSHEL + 164800), MAXSHL);
    i64& NSHELL = *reinterpret_cast<i64*>(cb_NSHEL + 168800);
    i64& NSEL2 = *reinterpret_cast<i64*>(cb_NSHEL + 168808);
    double& XINT = *reinterpret_cast<double*>(cb_BIG + 0);
    double& YINT = *reinterpret_cast<double*>(cb_BIG + 8);
    double& ZINT = *reinterpret_cast<double*>(cb_BIG + 16);
    double& T = *reinterpret_cast<double*>(cb_BIG + 24);
    double& X0 = *reinterpret_cast<double*>(cb_BIG + 32);
    double& Y0 = *reinterpret_cast<double*>(cb_BIG + 40);
    double& Z0 = *reinterpret_cast<double*>(cb_BIG + 48);
    double& XI = *reinterpret_cast<double*>(cb_BIG + 56);
    double& YI = *reinterpret_cast<double*>(cb_BIG + 64);
    double& ZI = *reinterpret_cast<double*>(cb_BIG + 72);
    double& XJ = *reinterpret_cast<double*>(cb_BIG + 80);
    double& YJ = *reinterpret_cast<double*>(cb_BIG + 88);
    double& ZJ = *reinterpret_cast<double*>(cb_BIG + 96);
    i64& NI = *reinterpret_cast<i64*>(cb_BIG + 104);
    i64& NJ = *reinterpret_cast<i64*>(cb_BIG + 112);
    double& CX = *reinterpret_cast<double*>(cb_BIG + 120);
    double& CY = *reinterpret_cast<double*>(cb_BIG + 128);
    double& CZ = *reinterpret_cast<double*>(cb_BIG + 136);
    FArr<i64, 1> IJN(reinterpret_cast<i64*>(cb_BIG + 144), 400);
    FArr<i64, 1> IJX(reinterpret_cast<i64*>(cb_BIG + 3344), 36);
    FArr<i64, 1> IJY(reinterpret_cast<i64*>(cb_BIG + 3632), 36);
    FArr<i64, 1> IJZ(reinterpret_cast<i64*>(cb_BIG + 3920), 36);
    FArr<double, 1> XIN(reinterpret_cast<double*>(cb_BIG + 4208), 150);
    FArr<double, 1> YIN(reinterpret_cast<double*>(cb_BIG + 5408), 150);
    FArr<double, 1> ZIN(reinterpret_cast<double*>(cb_BIG + 6608), 150);
    FArr<double, 1> DFAC(reinterpret_cast<double*>(cb_BIG + 7808), 400);
    FArr<double, 1> DIJ(reinterpret_cast<double*>(cb_BIG + 11008), 400);
    FArr<double, 3> HELF(reinterpret_cast<double*>(cb_BIG + 14208), 36, MAXCEN, 3);
    FArr<double, 1> DD(reinterpret_cast<double*>(cb_BIG + 187008), JNKBIG);
    FArr<double, 1> DDV(reinterpret_cast<double*>(cb_BIGG + 0), MAXNX2);
    FArr<double, 1> DDE(reinterpret_cast<double*>(cb_BIGG + 14590800), JKBIGG);
    FArr<i64, 1> IA(reinterpret_cast<i64*>(cb_MAPPER + 0), MAXBF1);
    FArr<double, 2> DE(reinterpret_cast<double*>(cb_GRAD + 0), 3, MAXCEN);
    FArr<double, 1> GOUT(reinterpret_cast<double*>(cb_BLKIN + 0), 510);
    i64& NINTH = *reinterpret_cast<i64*>(cb_BLKIN + 4080);
    i64& NJUNK1 = *reinterpret_cast<i64*>(cb_BLKIN + 4088);
    lgc IANDJ{};
    lgc OUT{};
    lgc NORM{};
    lgc DOUBLE{};
    lgc ALLOUT{};
    static char DNAM_s[24];
    CArr<1> DNAM(DNAM_s, 8, 3);
    static i64 NDIM{};
    static double PI212{};
    static double ZERO{};
    static double ONE{};
    static double TWO{};
    double TOL{};
    i64 I_{};
    i64 N{};
    i64 II{};
    i64 I1{};
    i64 I2{};
    i64 LIT{};
    i64 MINI{};
    i64 MAXI{};
    i64 LOCI{};
    i64 JJ{};
    i64 J{};
    i64 J1{};
    i64 J2{};
    i64 LJT{};
    i64 MINJ{};
    i64 MAXJ{};
    i64 LOCJ{};
    i64 ND2{};
    i64 ND2R{};
    double RR{};
    i64 IJ{};
    i64 MAX_{};
    i64 K{};
    i64 JGMAX{};
    i64 IG{};
    double AI{};
    double ARRI{};
    double AXI{};
    double AYI{};
    double AZI{};
    double CSI{};
    double CPI{};
    double CDI{};
    i64 JG{};
    double AJ{};
    double AA{};
    double AAINV{};
    double DUM{};
    double FAC{};
    double CSJ{};
    double CPJ{};
    double CDJ{};
    double AX{};
    double AY{};
    double AZ{};
    double AAX{};
    double AAY{};
    double AAZ{};
    i64 IC{};
    double ZNUC{};
    i64 MM{};
    double UU{};
    double WW{};
    double TT{};
    double TINV{};
    i64 IN{};
    i64 JN{};
    i64 NX{};
    i64 NY{};
    i64 NZ{};
    double DUMX{};
    double DUMY{};
    double DUMZ{};
    i64 IIJ{};
    i64 IP{};
    i64 JP{};
    i64 MIN_{};
    static const char FMT_10[] = "(/,10X,26(1H-),/,10X,'Hellmann-Feynman integrals', /,10X,26(1H-))";
    static const char FMT_11[] = "(//5X,'I',4X,'J',4X,'K',15X,'Ex',18X,'Ey',18X,'Ez',18X, 'Dij')";
    static const char FMT_270[] = "(1X,3I5,5X,4F20.8)";
    static const char FMT_360[] = "(/)";
    static const char FMT_370[] = "(5X,'ATOM',5(6X,I2,6X))";
    static const char FMT_380[] = "(7X,A3,5D14.7)";
    static const char FMT_390[] = "(/,' ...... END OF HELLMANN-FEYNMAN FORCE ......',/)";
    static bool data_done_ = false;
    if (!data_done_) {
        data_done_ = true;
        NDIM = 5;
        DNAM.at0(0).assign(lit("E'X"));
        DNAM.at0(1).assign(lit("E'Y"));
        DNAM.at0(2).assign(lit("E'Z"));
        PI212 = 1.1283791670955e0;
        ZERO = 0.0e0;
        ONE = 1.0e0;
        TWO = 2.0e0;
    }
    OUT = NPRINT == -3;
    ALLOUT = NPRINT == -10;
    ALLOUT = 1;
    TOL = 2.30258e0 * ITOL;
    for (I_ = 1; I_ <= 3; ++I_) {
        for (N = 1; N <= NAT; ++N) {
            DE(I_, N) = ZERO;
        }
    }
    NINTH = 1;
    NORM = NORMF != 1 || NORMP != 1;
    { const i64 hi483_ = NSHELL;
      for (II = 1; II <= hi483_; ++II) {
        I_ = KATOM(II);
        XI = C(1, I_);
        YI = C(2, I_);
        ZI = C(3, I_);
        I1 = KSTART(II);
        I2 = I1 + KNG(II) - 1;
        LIT = KTYPE(II);
        MINI = KMIN(II);
        MAXI = KMAX(II);
        LOCI = KLOC(II) - MINI;
        for (JJ = 1; JJ <= II; ++JJ) {
            J = KATOM(JJ);
            XJ = C(1, J);
            YJ = C(2, J);
            ZJ = C(3, J);
            J1 = KSTART(JJ);
            J2 = J1 + KNG(JJ) - 1;
            LJT = KTYPE(JJ);
            MINJ = KMIN(JJ);
            MAXJ = KMAX(JJ);
            LOCJ = KLOC(JJ) - MINJ;
            NROOTS = (LIT + LJT + 1) / 2;
            ND2 = NDIM * NDIM;
            ND2R = ND2 * NROOTS;
            RR = f_pow((XI - XJ), 2) + f_pow((YI - YJ), 2) + f_pow((ZI - ZJ), 2);
            IANDJ = II == JJ;
            IJ = 0;
            MAX_ = MAXJ;
            for (I_ = MINI; I_ <= MAXI; ++I_) {
                if (IANDJ) MAX_ = I_;
                for (J = MINJ; J <= MAX_; ++J) {
                    IJ = IJ + 1;
                    IJN(IJ) = IA(LOCI + I_) + LOCJ + J;
                    DFAC(IJ) = TWO;
                    if (IANDJ && I_ == J) DFAC(IJ) = ONE;
                }
            }
            INDXA(IJX.ptr(), IJY.ptr(), IJZ.ptr(), IJ, MINI, MAXI, MINJ, MAXJ, IANDJ, NDIM, lv<i64>(1), lv<i64>(1));
            for (I_ = 1; I_ <= IJ; ++I_) {
                for (J = 1; J <= NAT; ++J) {
                    for (K = 1; K <= 3; ++K) {
                        HELF(I_, J, K) = ZERO;
                    }
                }
            }
            JGMAX = J2;
            for (IG = I1; IG <= I2; ++IG) {
                AI = EX(IG);
                ARRI = AI * RR;
                AXI = AI * XI;
                AYI = AI * YI;
                AZI = AI * ZI;
                CSI = CS(IG);
                CPI = CP(IG);
                CDI = CD(IG);
                if (IANDJ) JGMAX = IG;
                for (JG = J1; JG <= JGMAX; ++JG) {
                    AJ = EX(JG);
                    AA = AI + AJ;
                    AAINV = ONE / AA;
                    DUM = AJ * ARRI * AAINV;
                    if (DUM > TOL) goto L250;
                    FAC = std::exp(-DUM);
                    CSJ = CS(JG) * FAC;
                    CPJ = CP(JG) * FAC;
                    CDJ = CD(JG) * FAC;
                    AX = (AXI + AJ * XJ) * AAINV;
                    AY = (AYI + AJ * YJ) * AAINV;
                    AZ = (AZI + AJ * ZJ) * AAINV;
                    DOUBLE = IANDJ && IG != JG;
                    DENFAN(DIJ.ptr(), CSI, CPI, CDI, CSJ, CPJ, CDJ, MINI, MAXI, MINJ, MAXJ, IANDJ, DOUBLE, NORM);
                    DUM = PI212 / AA;
                    DUM = DUM + DUM;
                    for (I_ = 1; I_ <= IJ; ++I_) {
                        DIJ(I_) = DIJ(I_) * DUM;
                    }
                    AAX = AA * AX;
                    AAY = AA * AY;
                    AAZ = AA * AZ;
                    { const i64 hi484_ = NAT;
                      for (IC = 1; IC <= hi484_; ++IC) {
                        ZNUC = -ZAN(IC);
                        CX = C(1, IC);
                        CY = C(2, IC);
                        CZ = C(3, IC);
                        XX = AA * (f_pow((AX - CX), 2) + f_pow((AY - CY), 2) + f_pow((AZ - CZ), 2));
                        ROOTS();
                        MM = 0;
                        { const i64 hi485_ = NROOTS;
                          for (K = 1; K <= hi485_; ++K) {
                            UU = AA * U(K);
                            WW = W(K) * ZNUC;
                            WW = WW * UU;
                            TT = AA + UU;
                            T = std::sqrt(TT);
                            TINV = ONE / TT;
                            X0 = (AAX + UU * CX) * TINV;
                            Y0 = (AAY + UU * CY) * TINV;
                            Z0 = (AAZ + UU * CZ) * TINV;
                            IN = -NDIM + MM;
                            for (I_ = 1; I_ <= LIT; ++I_) {
                                IN = IN + NDIM;
                                NI = I_;
                                for (J = 1; J <= LJT; ++J) {
                                    JN = IN + J;
                                    NJ = J;
                                    STVINT();
                                    XIN(JN) = XINT;
                                    YIN(JN) = YINT;
                                    ZIN(JN) = ZINT * WW;
                                    DVINT();
                                    XIN(JN + ND2R) = XINT;
                                    YIN(JN + ND2R) = YINT;
                                    ZIN(JN + ND2R) = ZINT * WW;
                                }
                            }
                            MM = MM + ND2;
                        }
                        }
                        for (I_ = 1; I_ <= IJ; ++I_) {
                            NX = IJX(I_);
                            NY = IJY(I_);
                            NZ = IJZ(I_);
                            DUMX = ZERO;
                            DUMY = ZERO;
                            DUMZ = ZERO;
                            MM = 0;
                            for (K = 1; K <= NROOTS; ++K) {
                                DUMX = DUMX + XIN(NX + MM + ND2R) * YIN(NY + MM) * ZIN(NZ + MM);
                                DUMY = DUMY + XIN(NX + MM) * YIN(NY + MM + ND2R) * ZIN(NZ + MM);
                                DUMZ = DUMZ + XIN(NX + MM) * YIN(NY + MM) * ZIN(NZ + MM + ND2R);
                                MM = MM + ND2;
                            }
                            DUM = DIJ(I_);
                            DUMX = DUMX * DUM;
                            DUMY = DUMY * DUM;
                            DUMZ = DUMZ * DUM;
                            HELF(I_, IC, 1) = HELF(I_, IC, 1) + DUMX;
                            HELF(I_, IC, 2) = HELF(I_, IC, 2) + DUMY;
                            HELF(I_, IC, 3) = HELF(I_, IC, 3) + DUMZ;
                            DUM = DD(IJN(I_)) * DFAC(I_);
                            DE(1, IC) = DE(1, IC) + DUM * DUMX;
                            DE(2, IC) = DE(2, IC) + DUM * DUMY;
                            DE(3, IC) = DE(3, IC) + DUM * DUMZ;
                        }
                    }
                    }
                    L250:;
                }
            }
            if (!ALLOUT) goto L280;
            IIJ = 0;
            for (I_ = MINI; I_ <= MAXI; ++I_) {
                MAX_ = MAXJ;
                if (IANDJ) MAX_ = I_;
                IP = LOCI + I_;
                for (J = MINJ; J <= MAX_; ++J) {
                    IIJ = IIJ + 1;
                    JP = LOCJ + J;
                    for (K = 1; K <= NAT; ++K) {
                    }
                }
            }
            L280:;
        }
    }
    }
    if (!OUT) goto L350;
    MAX_ = 0;
    L330:;
    MIN_ = MAX_ + 1;
    MAX_ = MAX_ + 5;
    if (MAX_ > NAT) MAX_ = NAT;
    {
        Out iow_(IW, FMT_360, nullptr);
    }
    {
        Out iow_(IW, FMT_370, nullptr);
        { i64 hi486_ = MAX_;
        for (I_ = MIN_; I_ <= hi486_; ++I_) {
            iow_ << I_;
        }
        }
    }
    {
        Out iow_(IW, FMT_360, nullptr);
    }
    for (N = 1; N <= 3; ++N) {
        {
            Out iow_(IW, FMT_380, nullptr);
            iow_ << DNAM(N);
            { i64 hi487_ = MAX_;
            for (I_ = MIN_; I_ <= hi487_; ++I_) {
                iow_ << DE(N, I_);
            }
            }
        }
    }
    if (MAX_ < NAT) goto L330;
    L350:;
    NUCDER(NPRINT, IW);
    if (OUT) WHTPS();
    {
        Out iow_(IW, FMT_390, nullptr);
    }
    return;
}

void NUCDER(i64& __restrict__ NPRINT, i64& __restrict__ IW) {
    constexpr i64 MAXCEN = 200;
    constexpr i64 MAXN3 = 600;
    constexpr i64 MAXEXP = 4400;
    constexpr i64 MAXBFN = 1350;
    constexpr i64 MAXSHL = 500;
    constexpr i64 MAXNX = (MAXBFN * (MAXBFN + 1)) / 2;
    constexpr i64 MAXNX2 = MAXNX * 2;
    constexpr i64 MXBIGG = 3 * MAXNX + 1040;
    constexpr i64 JKBIGG = MXBIGG - MAXNX2;
    constexpr i64 MXBIGK = MAXNX;
    constexpr i64 MAXBIG = 2 * MAXN3 * MAXN3 + 3 * MAXN3;
    constexpr i64 JNKBIG = MAXBIG - MAXCEN * MAXCEN - MAXN3;
    i64& NAT = *reinterpret_cast<i64*>(cb_INFOA + 0);
    i64& ICH = *reinterpret_cast<i64*>(cb_INFOA + 8);
    i64& MUL = *reinterpret_cast<i64*>(cb_INFOA + 16);
    i64& NUM = *reinterpret_cast<i64*>(cb_INFOA + 24);
    i64& NX = *reinterpret_cast<i64*>(cb_INFOA + 32);
    i64& NE = *reinterpret_cast<i64*>(cb_INFOA + 40);
    i64& NA = *reinterpret_cast<i64*>(cb_INFOA + 48);
    i64& NB = *reinterpret_cast<i64*>(cb_INFOA + 56);
    FArr<double, 1> ZAN(reinterpret_cast<double*>(cb_INFOA + 64), MAXCEN);
    FArr<double, 2> C(reinterpret_cast<double*>(cb_INFOA + 1664), 3, MAXCEN);
    i64& NVAR = *reinterpret_cast<i64*>(cb_INFOA + 6464);
    i64& NPAR = *reinterpret_cast<i64*>(cb_INFOA + 6472);
    i64& NVAL = *reinterpret_cast<i64*>(cb_INFOA + 6480);
    i64& NUQ = *reinterpret_cast<i64*>(cb_INFOA + 6488);
    double& CFR = *reinterpret_cast<double*>(cb_INFOA + 6496);
    double& CFA = *reinterpret_cast<double*>(cb_INFOA + 6504);
    FArr<i64, 1> KONTYP(reinterpret_cast<i64*>(cb_INFOA + 6512), MAXCEN);
    FArr<i64, 1> P1(reinterpret_cast<i64*>(cb_INFOA + 8112), MAXCEN);
    FArr<i64, 1> P2(reinterpret_cast<i64*>(cb_INFOA + 9712), MAXCEN);
    FArr<i64, 1> P3(reinterpret_cast<i64*>(cb_INFOA + 11312), MAXCEN);
    FArr<i64, 1> KR(reinterpret_cast<i64*>(cb_INFOA + 12912), MAXCEN);
    FArr<i64, 1> KA(reinterpret_cast<i64*>(cb_INFOA + 14512), MAXCEN);
    FArr<i64, 1> KB(reinterpret_cast<i64*>(cb_INFOA + 16112), MAXCEN);
    FArr<double, 1> PARVAL(reinterpret_cast<double*>(cb_INFOA + 17712), MAXN3);
    FArr<double, 1> ZIN(reinterpret_cast<double*>(cb_INFOA + 22512), MAXCEN);
    FArr<double, 1> X(reinterpret_cast<double*>(cb_INFOA + 24112), MAXN3);
    CArr<1> ANAM((cb_INFOB + 0), 8, MAXCEN);
    CArr<1> BFLAB((cb_INFOB + 1600), 12, MAXBFN);
    CArr<1> PARNAM((cb_INFOB + 17800), 8, MAXN3);
    CArr<1> ATNAME((cb_INFOB + 22600), 8, MAXCEN);
    FArr<double, 2> DRG(reinterpret_cast<double*>(cb_BIG + 0), MAXCEN, MAXCEN);
    FArr<double, 2> DNUC(reinterpret_cast<double*>(cb_BIG + 320000), 3, MAXCEN);
    FArr<double, 1> XJUNK(reinterpret_cast<double*>(cb_BIG + 324800), JNKBIG);
    FArr<double, 2> DE(reinterpret_cast<double*>(cb_GRAD + 0), 3, MAXCEN);
    lgc OUT{};
    static char DNAM_s[24];
    CArr<1> DNAM(DNAM_s, 8, 3);
    static double ZERO{};
    static double ONE{};
    i64 K{};
    i64 KK{};
    i64 K1{};
    i64 L{};
    double RKL{};
    i64 I_{};
    double ZAK{};
    i64 KM1{};
    double ZAL{};
    double PKL{};
    i64 NAT1{};
    i64 KP1{};
    i64 MAX_{};
    i64 MIN_{};
    i64 N{};
    i64 J{};
    static const char FMT_80[] = "(///10X,'NUCLEAR CONTIBUTION TO GRADIENT'//)";
    static const char FMT_140[] = "(/)";
    static const char FMT_150[] = "(5X,'ATOM',5(6X,I2,6X))";
    static const char FMT_160[] = "(7X,A3,5F14.7)";
    static const char FMT_170[] = "(/,10X,22(1H-),/,10X,'HELLMANN-FEYNMAN FORCE', /,10X,22(1H-))";
    static bool data_done_ = false;
    if (!data_done_) {
        data_done_ = true;
        DNAM.at0(0).assign(lit("E'X"));
        DNAM.at0(1).assign(lit("E'Y"));
        DNAM.at0(2).assign(lit("E'Z"));
        ZERO = 0.0e0;
        ONE = 1.0e0;
    }
    OUT = NPRINT == -3 || NPRINT == -10;
    OUT = 1;
    for (K = 1; K <= NAT; ++K) {
        for (KK = 1; KK <= 3; ++KK) {
            DNUC(KK, K) = ZERO;
        }
    }
    DRG(1, 1) = ZERO;
    for (K = 2; K <= NAT; ++K) {
        DRG(K, K) = ZERO;
        K1 = K - 1;
        for (L = 1; L <= K1; ++L) {
            RKL = ZERO;
            for (I_ = 1; I_ <= 3; ++I_) {
                RKL = RKL + f_pow((C(I_, K) - C(I_, L)), 2);
            }
            DRG(K, L) = -(ONE / RKL);
            DRG(L, K) = std::sqrt(RKL);
        }
    }
    for (KK = 1; KK <= 3; ++KK) {
        for (K = 2; K <= NAT; ++K) {
            ZAK = ZAN(K);
            KM1 = K - 1;
            for (L = 1; L <= KM1; ++L) {
                ZAL = ZAN(L);
                PKL = (C(KK, K) - C(KK, L)) / DRG(L, K);
                DNUC(KK, K) = DNUC(KK, K) + PKL * DRG(K, L) * ZAK * ZAL;
            }
        }
        NAT1 = NAT - 1;
        for (K = 1; K <= NAT1; ++K) {
            ZAK = ZAN(K);
            KP1 = K + 1;
            for (L = KP1; L <= NAT; ++L) {
                ZAL = ZAN(L);
                PKL = (C(KK, K) - C(KK, L)) / DRG(K, L);
                DNUC(KK, K) = DNUC(KK, K) + PKL * DRG(L, K) * ZAK * ZAL;
            }
        }
    }
    for (K = 1; K <= NAT; ++K) {
        for (KK = 1; KK <= 3; ++KK) {
            DE(KK, K) = DE(KK, K) + DNUC(KK, K);
        }
    }
    if (!OUT) goto L110;
    MAX_ = 0;
    L90:;
    MIN_ = MAX_ + 1;
    MAX_ = MAX_ + 5;
    if (MAX_ > NAT) MAX_ = NAT;
    {
        Out iow_(IW, FMT_140, nullptr);
    }
    {
        Out iow_(IW, FMT_150, nullptr);
        { i64 hi488_ = MAX_;
        for (I_ = MIN_; I_ <= hi488_; ++I_) {
            iow_ << I_;
        }
        }
    }
    {
        Out iow_(IW, FMT_140, nullptr);
    }
    for (N = 1; N <= 3; ++N) {
        {
            Out iow_(IW, FMT_160, nullptr);
            iow_ << DNAM(N);
            { i64 hi489_ = MAX_;
            for (I_ = MIN_; I_ <= hi489_; ++I_) {
                iow_ << DNUC(N, I_);
            }
            }
        }
    }
    if (MAX_ < NAT) goto L90;
    L110:;
    {
        Out iow_(IW, FMT_170, nullptr);
    }
    MAX_ = 0;
    L120:;
    MIN_ = MAX_ + 1;
    MAX_ = MAX_ + 5;
    if (MAX_ > NAT) MAX_ = NAT;
    {
        Out iow_(IW, FMT_140, nullptr);
    }
    {
        Out iow_(IW, FMT_150, nullptr);
        { i64 hi490_ = MAX_;
        for (I_ = MIN_; I_ <= hi490_; ++I_) {
            iow_ << I_;
        }
        }
    }
    {
        Out iow_(IW, FMT_140, nullptr);
    }
    for (N = 1; N <= 3; ++N) {
        {
            Out iow_(IW, FMT_160, nullptr);
            iow_ << DNAM(N);
            { i64 hi491_ = MAX_;
            for (I_ = MIN_; I_ <= hi491_; ++I_) {
                iow_ << DE(N, I_);
            }
            }
        }
    }
    if (MAX_ < NAT) goto L120;
    for (I_ = 1; I_ <= NAT; ++I_) {
        for (J = 1; J <= 3; ++J) {
        }
    }
    return;
}

i64 LENSEC(i64& __restrict__ N) {
    i64 result_{};
    result_ = (N - 1) / 511 + 1;
    return result_;
    return result_;
}

i64 LENINT(i64& __restrict__ N) {
    i64 result_{};
    result_ = (N + 1) / 2;
    return result_;
    return result_;
}

void DVINT() {
    constexpr i64 MAXCEN = 200;
    constexpr i64 MAXN3 = 600;
    constexpr i64 MAXEXP = 4400;
    constexpr i64 MAXBFN = 1350;
    constexpr i64 MAXSHL = 500;
    constexpr i64 MAXNX = (MAXBFN * (MAXBFN + 1)) / 2;
    constexpr i64 MAXNX2 = MAXNX * 2;
    constexpr i64 MXBIGG = 3 * MAXNX + 1040;
    constexpr i64 JKBIGG = MXBIGG - MAXNX2;
    constexpr i64 MXBIGK = MAXNX;
    constexpr i64 MAXBIG = 2 * MAXN3 * MAXN3 + 3 * MAXN3;
    constexpr i64 JNKBIG = MAXBIG - 17;
    double& XINT = *reinterpret_cast<double*>(cb_BIG + 0);
    double& YINT = *reinterpret_cast<double*>(cb_BIG + 8);
    double& ZINT = *reinterpret_cast<double*>(cb_BIG + 16);
    double& T = *reinterpret_cast<double*>(cb_BIG + 24);
    double& X0 = *reinterpret_cast<double*>(cb_BIG + 32);
    double& Y0 = *reinterpret_cast<double*>(cb_BIG + 40);
    double& Z0 = *reinterpret_cast<double*>(cb_BIG + 48);
    double& XI = *reinterpret_cast<double*>(cb_BIG + 56);
    double& YI = *reinterpret_cast<double*>(cb_BIG + 64);
    double& ZI = *reinterpret_cast<double*>(cb_BIG + 72);
    double& XJ = *reinterpret_cast<double*>(cb_BIG + 80);
    double& YJ = *reinterpret_cast<double*>(cb_BIG + 88);
    double& ZJ = *reinterpret_cast<double*>(cb_BIG + 96);
    i64& NI = *reinterpret_cast<i64*>(cb_BIG + 104);
    i64& NJ = *reinterpret_cast<i64*>(cb_BIG + 112);
    double& CX = *reinterpret_cast<double*>(cb_BIG + 120);
    double& CY = *reinterpret_cast<double*>(cb_BIG + 128);
    double& CZ = *reinterpret_cast<double*>(cb_BIG + 136);
    FArr<double, 1> QJNK(reinterpret_cast<double*>(cb_BIG + 144), JNKBIG);
    double& H1 = *reinterpret_cast<double*>(cb_HERMIT + 0);
    FArr<double, 1> H2(reinterpret_cast<double*>(cb_HERMIT + 8), 2);
    FArr<double, 1> H3(reinterpret_cast<double*>(cb_HERMIT + 24), 3);
    FArr<double, 1> H4(reinterpret_cast<double*>(cb_HERMIT + 48), 4);
    FArr<double, 1> H5(reinterpret_cast<double*>(cb_HERMIT + 80), 5);
    FArr<double, 1> H6(reinterpret_cast<double*>(cb_HERMIT + 120), 6);
    FArr<double, 1> H7(reinterpret_cast<double*>(cb_HERMIT + 168), 7);
    double& W1 = *reinterpret_cast<double*>(cb_WERMIT + 0);
    FArr<double, 1> W2(reinterpret_cast<double*>(cb_WERMIT + 8), 2);
    FArr<double, 1> W3(reinterpret_cast<double*>(cb_WERMIT + 24), 3);
    FArr<double, 1> W4(reinterpret_cast<double*>(cb_WERMIT + 48), 4);
    FArr<double, 1> W5(reinterpret_cast<double*>(cb_WERMIT + 80), 5);
    FArr<double, 1> W6(reinterpret_cast<double*>(cb_WERMIT + 120), 6);
    FArr<double, 1> W7(reinterpret_cast<double*>(cb_WERMIT + 168), 7);
    char* eq0_ = reinterpret_cast<char*>(&H1) - 0;
    FArr<double, 1> H(reinterpret_cast<double*>(eq0_ + 0), 21);
    char* eq1_ = reinterpret_cast<char*>(&W1) - 0;
    FArr<double, 1> W(reinterpret_cast<double*>(eq1_ + 0), 21);
    static i64 MIN__s[6];
    FArr<i64, 1> MIN_(MIN__s, 6);
    static i64 MAX__s[6];
    FArr<i64, 1> MAX_(MAX__s, 6);
    static double ZERO{};
    i64 NPTS{};
    i64 IMIN{};
    i64 IMAX{};
    i64 I_{};
    double DUM{};
    double PTX{};
    double PTY{};
    double PTZ{};
    double PX{};
    double PY{};
    double PZ{};
    double AX{};
    double AY{};
    double AZ{};
    double BX{};
    double BY{};
    double BZ{};
    static bool data_done_ = false;
    if (!data_done_) {
        data_done_ = true;
        MIN_.at0(0) = 1;
        MIN_.at0(1) = 2;
        MIN_.at0(2) = 4;
        MIN_.at0(3) = 7;
        MIN_.at0(4) = 11;
        MIN_.at0(5) = 16;
        MAX_.at0(0) = 1;
        MAX_.at0(1) = 3;
        MAX_.at0(2) = 6;
        MAX_.at0(3) = 10;
        MAX_.at0(4) = 15;
        MAX_.at0(5) = 21;
        ZERO = 0.0e0;
    }
    XINT = ZERO;
    YINT = ZERO;
    ZINT = ZERO;
    NPTS = (NI + NJ - 1) / 2 + 1;
    IMIN = MIN_(NPTS);
    IMAX = MAX_(NPTS);
    for (I_ = IMIN; I_ <= IMAX; ++I_) {
        DUM = H(I_) / T;
        PTX = DUM + X0;
        PTY = DUM + Y0;
        PTZ = DUM + Z0;
        PX = PTX - CX;
        PY = PTY - CY;
        PZ = PTZ - CZ;
        AX = PTX - XI;
        AY = PTY - YI;
        AZ = PTZ - ZI;
        BX = PTX - XJ;
        BY = PTY - YJ;
        BZ = PTZ - ZJ;
        switch (NI) {
            case 1: goto L5;
            case 2: goto L4;
            case 3: goto L3;
            case 4: goto L2;
            case 5: goto L1;
            default: break;
        }
        L1:;
        PX = PX * AX;
        PY = PY * AY;
        PZ = PZ * AZ;
        L2:;
        PX = PX * AX;
        PY = PY * AY;
        PZ = PZ * AZ;
        L3:;
        PX = PX * AX;
        PY = PY * AY;
        PZ = PZ * AZ;
        L4:;
        PX = PX * AX;
        PY = PY * AY;
        PZ = PZ * AZ;
        L5:;
        switch (NJ) {
            case 1: goto L12;
            case 2: goto L11;
            case 3: goto L10;
            case 4: goto L9;
            case 5: goto L8;
            case 6: goto L7;
            case 7: goto L6;
            default: break;
        }
        L6:;
        PX = PX * BX;
        PY = PY * BY;
        PZ = PZ * BZ;
        L7:;
        PX = PX * BX;
        PY = PY * BY;
        PZ = PZ * BZ;
        L8:;
        PX = PX * BX;
        PY = PY * BY;
        PZ = PZ * BZ;
        L9:;
        PX = PX * BX;
        PY = PY * BY;
        PZ = PZ * BZ;
        L10:;
        PX = PX * BX;
        PY = PY * BY;
        PZ = PZ * BZ;
        L11:;
        PX = PX * BX;
        PY = PY * BY;
        PZ = PZ * BZ;
        L12:;
        DUM = W(I_);
        XINT = XINT + DUM * PX;
        YINT = YINT + DUM * PY;
        ZINT = ZINT + DUM * PZ;
    }
    return;
}

void TIMIT(i64& __restrict__ INDEX) {
    double& TSTART = *reinterpret_cast<double*>(cb_TIMEX + 0);
    double& TI = *reinterpret_cast<double*>(cb_TIMEX + 8);
    double& TX = *reinterpret_cast<double*>(cb_TIMEX + 16);
    double& TIM = *reinterpret_cast<double*>(cb_TIMEX + 24);
    double& TTGO = *reinterpret_cast<double*>(cb_TIMEX + 32);
    double& TIMLIM = *reinterpret_cast<double*>(cb_TIMEX + 40);
    i64 IH{};
    i64 IM{};
    i64 IS{};
    i64 IHS{};
    i64 ISTART{};
    i64 ITIM1{};
    double TIM1{};
    static const char FMT_1000[] = "(//1X,79('-'),//10X,'LAST STEP USED ',F8.2,' SECS ',//10X,'TOTAL USED ',F8.2,' SECS ',//10X,'REMAINING ',F8.2,' SECS'//1X,79('-'))";
    switch (INDEX) {
        case 1: goto L1;
        case 2: goto L2;
        case 3: goto L1;
        default: break;
    }
    L2:;
    ISTART = XCLOCK();
    TSTART = double(float(ISTART));
    TSTART = TSTART * 0.01e00;
    TIM = 0.0e0;
    TX = 0.0e0;
    TI = 0.0e0;
    TTGO = TIMLIM;
    goto L3;
    L1:;
    ITIM1 = XCLOCK();
    TIM1 = double(float(ITIM1));
    TIM1 = TIM1 * 0.01e00;
    TIM = TIM1;
    TX = (TIM - TI);
    TI = TIM;
    TTGO = TIMLIM - TIM;
    L3:;
    if (INDEX != 1) return;
    {
        Out iow_(97, FMT_1000, nullptr);
        iow_ << TX;
        iow_ << TIM;
        iow_ << TTGO;
    }
    return;
}

void INPUT(i64& __restrict__ IRR, i64& __restrict__ IWW, i64& __restrict__ IRW) {
    constexpr i64 LIMITS = 680;
    constexpr i64 NGMAX = 200;
    constexpr i64 NCMAX = 20;
    constexpr i64 NATMAX = 200;
    i64& NFO = cb_NUMBER0.NFO;
    i64& IAT = cb_NUMBER0.IAT;
    i64& NELEC = cb_NUMBER0.NELEC;
    FArr<i64, 2> INDX(cb_BASIS.INDX, NGMAX, NCMAX);
    FArr<i64, 2> INDY(cb_BASIS.INDY, NGMAX, NCMAX);
    FArr<i64, 2> INDZ(cb_BASIS.INDZ, NGMAX, NCMAX);
    FArr<i64, 1> NTCO(cb_BASIS.NTCO, NGMAX);
    FArr<double, 1> GCX(cb_BASIS.GCX, NGMAX);
    FArr<double, 1> GCY(cb_BASIS.GCY, NGMAX);
    FArr<double, 1> GCZ(cb_BASIS.GCZ, NGMAX);
    FArr<double, 2> ALFA(cb_BASIS.ALFA, NGMAX, NCMAX);
    FArr<double, 2> CONTR(cb_BASIS.CONTR, NGMAX, NCMAX);
    FArr<double, 1> Z(reinterpret_cast<double*>(cb_MOLEC + 0), NATMAX);
    FArr<double, 1> CNX(reinterpret_cast<double*>(cb_MOLEC + 1600), NATMAX);
    FArr<double, 1> CNY(reinterpret_cast<double*>(cb_MOLEC + 3200), NATMAX);
    FArr<double, 1> CNZ(reinterpret_cast<double*>(cb_MOLEC + 4800), NATMAX);
    alignas(8) char eq0_s[80];
    char* eq0_ = eq0_s;
    FStr STRING((eq0_ + 0), 80);
    CArr<1> WORD((eq0_ + 0), 1, 80);
    static char BLNK_s[1];
    FStr BLNK(BLNK_s, 1);
    char ATOMN_s[4000];
    CArr<2> ATOMN(ATOMN_s, 1, 20, NATMAX);
    char CHAR_s[1];
    FStr CHAR(CHAR_s, 1);
    CHAR.fill();
    char SHELL_s[200];
    CArr<1> SHELL(SHELL_s, 1, 200);
    static char TITULO_s[80];
    FStr TITULO(TITULO_s, 80);
    i64 LABB_s[200];
    FArr<i64, 1> LABB(LABB_s, NGMAX);
    i64 INDI_s[3];
    FArr<i64, 1> INDI(INDI_s, 3);
    i64 INDJ_s[3];
    FArr<i64, 1> INDJ(INDJ_s, 3);
    double GCI_s[3];
    FArr<double, 1> GCI(GCI_s, 3);
    double GCJ_s[3];
    FArr<double, 1> GCJ(GCJ_s, 3);
    i64 NBAT_s[200];
    FArr<i64, 1> NBAT(NBAT_s, NATMAX);
    i64 LMNSPD_s[54];
    FArr<i64, 3> LMNSPD(LMNSPD_s, 3, 6, 3);
    i64 NSPD_s[3];
    FArr<i64, 1> NSPD(NSPD_s, 3);
    i64 NSHLAT_s[200];
    FArr<i64, 1> NSHLAT(NSHLAT_s, NATMAX);
    i64 IFSHL_s[200];
    FArr<i64, 1> IFSHL(IFSHL_s, 200);
    static i64 ICON{};
    static i64 IPRT{};
    static i64 MULT{};
    static i64 ICH{};
    i64 ISPD{};
    i64 I_{};
    i64 J{};
    i64 IAUX{};
    double CONV{};
    double CHARGE{};
    i64 NSHELL{};
    i64 KCOUNT{};
    i64 IEND{};
    i64 NBAUX{};
    i64 NSAUX{};
    i64 IW{};
    i64 JW{};
    i64 LIXO{};
    i64 KAUX{};
    i64 L{};
    i64 M{};
    i64 N{};
    double OMG{};
    double DLTOMG{};
    double AOMG{};
    i64 NOMG{};
    double ZT{};
    i64 IN{};
    i64 INF{};
    i64 II{};
    i64 IS{};
    i64 III{};
    double C{};
    i64 NG{};
    static bool data_done_ = false;
    if (!data_done_) {
        data_done_ = true;
        BLNK.assign(lit(" "));
    }
    IOCtl io_;
    NSPD(1) = 1;
    NSPD(2) = 3;
    NSPD(3) = 6;
    for (ISPD = 1; ISPD <= 3; ++ISPD) {
        for (I_ = 1; I_ <= 6; ++I_) {
            for (J = 1; J <= 3; ++J) {
                LMNSPD(ISPD, I_, J) = 0;
            }
        }
    }
    for (I_ = 1; I_ <= 3; ++I_) {
        LMNSPD(2, I_, I_) = 1;
        LMNSPD(3, I_, I_) = 2;
    }
    LMNSPD(3, 4, 1) = 1;
    LMNSPD(3, 4, 2) = 1;
    LMNSPD(3, 5, 1) = 1;
    LMNSPD(3, 5, 3) = 1;
    LMNSPD(3, 6, 2) = 1;
    LMNSPD(3, 6, 3) = 1;
    if (IRW == 2) goto L5000;
    f_rewind(IRR);
    L2:;
    io_ = IOCtl();
    {
        In ior_(IRR, lit("(A80)"), &io_);
        ior_ >> STRING;
    }
    if (io_.end) goto L3;
    IAUX = f_index(STRING, lit("TITLE"));
    if (IAUX == 0) goto L2;
    {
        In ior_(IRR, lit("(A80)"), nullptr);
        ior_ >> TITULO;
    }
    L3:;
    IPRT = 1;
    f_rewind(IRR);
    L4:;
    io_ = IOCtl();
    {
        In ior_(IRR, lit("(A80)"), &io_);
        ior_ >> STRING;
    }
    if (io_.end) goto L5;
    IAUX = f_index(STRING, lit("PRINT"));
    if (IAUX == 0) goto L4;
    sub(STRING, IAUX, IAUX + 4).assign(BLNK);
    {
        In ior_(STRING, nullptr, nullptr);
        ior_ >> IPRT;
    }
    L5:;
    f_rewind(IRR);
    ICON = 5;
    L10:;
    io_ = IOCtl();
    {
        In ior_(IRR, lit("(A80)"), &io_);
        ior_ >> STRING;
    }
    if (io_.end) goto L11;
    IAUX = f_index(STRING, lit("CONVERGENCE"));
    if (IAUX == 0) goto L10;
    sub(STRING, IAUX, IAUX + 10).assign(BLNK);
    {
        In ior_(STRING, nullptr, nullptr);
        ior_ >> ICON;
    }
    L11:;
    CONV = f_pow(1.0e0, (-ICON));
    f_rewind(IRR);
    CHARGE = 0.0e0;
    ICH = 0;
    L13:;
    io_ = IOCtl();
    {
        In ior_(IRR, lit("(A80)"), &io_);
        ior_ >> STRING;
    }
    if (io_.end) goto L14;
    IAUX = f_index(STRING, lit("CHARGE"));
    if (IAUX == 0) goto L13;
    sub(STRING, IAUX, IAUX + 5).assign(BLNK);
    {
        In ior_(STRING, nullptr, nullptr);
        ior_ >> ICH;
    }
    CHARGE = 1.0e0 * ICH;
    L14:;
    f_rewind(IRR);
    MULT = 1;
    L15:;
    io_ = IOCtl();
    {
        In ior_(IRR, lit("(A80)"), &io_);
        ior_ >> STRING;
    }
    if (io_.end) goto L16;
    if (io_.err) goto L16;
    IAUX = f_index(STRING, lit("MULTIPLICITY"));
    if (IAUX == 0) goto L15;
    sub(STRING, IAUX, IAUX + 11).assign(BLNK);
    MULT = 1;
    L16:;
    f_rewind(IRR);
    L195:;
    io_ = IOCtl();
    {
        In ior_(IRR, lit("(A80)"), &io_);
        ior_ >> STRING;
    }
    if (io_.end) goto L999;
    if (io_.err) goto L997;
    if (f_index(STRING, lit("ATOMS")) == 0) goto L195;
    NSHELL = 0;
    KCOUNT = 0;
    IAT = 0;
    IEND = 0;
    L100:;
    {
        In ior_(IRR, lit("(A80)"), nullptr);
        ior_ >> STRING;
    }
    IAUX = f_index(STRING, lit("END"));
    if (IAUX != 0) IEND = IEND + 1;
    if (IEND == 2) goto L180;
    IEND = 0;
    IAT = IAT + 1;
    NBAUX = 0;
    NSAUX = 0;
    IW = 0;
    L110:;
    IW = IW + 1;
    if ((fcmp(WORD(IW), BLNK) == 0)) goto L110;
    JW = IW;
    L120:;
    JW = JW + 1;
    if ((fcmp(WORD(JW), BLNK) != 0)) goto L120;
    JW = JW - 1;
    J = 0;
    for (I_ = IW; I_ <= JW; ++I_) {
        J = J + 1;
        ATOMN(J, IAT).assign(WORD(I_));
        WORD(I_).assign(BLNK);
    }
    {
        In ior_(STRING, nullptr, nullptr);
        ior_ >> Z(IAT);
        ior_ >> CNX(IAT);
        ior_ >> CNY(IAT);
        ior_ >> CNZ(IAT);
    }
    L140:;
    {
        In ior_(IRR, lit("(A80)"), nullptr);
        ior_ >> STRING;
    }
    IAUX = f_index(STRING, lit("GCM"));
    if (IAUX != 0) goto L160;
    IAUX = f_index(STRING, lit("END"));
    if (IAUX != 0) {
        IEND = 1;
        goto L100;
    }
    KCOUNT = KCOUNT + 1;
    NSHELL = NSHELL + 1;
    NBAUX = NBAUX + 1;
    NSAUX = NSAUX + 1;
    IFSHL(NSHELL) = KCOUNT;
    IAUX = f_index(STRING, lit("S"));
    CHAR.assign(lit("S"));
    if (IAUX == 0) {
        IAUX = f_index(STRING, lit("P"));
        CHAR.assign(lit("P"));
        if (IAUX == 0) {
            IAUX = f_index(STRING, lit("D"));
            CHAR.assign(lit("D"));
        }
    }
    sub(STRING, 1, IAUX + 1).assign(BLNK);
    {
        In ior_(STRING, nullptr, nullptr);
        ior_ >> NTCO(KCOUNT);
    }
    ISPD = 1;
    if ((fcmp(CHAR, lit("P")) == 0)) {
        ISPD = 2;
    }
    if ((fcmp(CHAR, lit("D")) == 0)) {
        ISPD = 3;
    }
    SHELL(NSHELL).assign(CHAR);
    for (J = 1; J <= NTCO(KCOUNT); ++J) {
        {
            In ior_(IRR, nullptr, nullptr);
            ior_ >> LIXO;
            ior_ >> ALFA(KCOUNT, J);
            ior_ >> CONTR(KCOUNT, J);
        }
    }
    KAUX = KCOUNT;
    NBAUX = NBAUX - 1;
    KCOUNT = KCOUNT - 1;
    for (I_ = 1; I_ <= NSPD(ISPD); ++I_) {
        KCOUNT = KCOUNT + 1;
        NBAUX = NBAUX + 1;
        NTCO(KCOUNT) = NTCO(KAUX);
        for (J = 1; J <= NTCO(KAUX); ++J) {
            ALFA(KCOUNT, J) = ALFA(KAUX, J);
            CONTR(KCOUNT, J) = CONTR(KAUX, J);
            INDX(KCOUNT, J) = LMNSPD(ISPD, I_, 1);
            INDY(KCOUNT, J) = LMNSPD(ISPD, I_, 2);
            INDZ(KCOUNT, J) = LMNSPD(ISPD, I_, 3);
        }
        GCX(KCOUNT) = CNX(IAT);
        GCY(KCOUNT) = CNY(IAT);
        GCZ(KCOUNT) = CNZ(IAT);
    }
    NBAT(IAT) = NBAUX;
    NSHLAT(IAT) = NSAUX;
    goto L140;
    L160:;
    sub(STRING, IAUX, IAUX + 2).assign(BLNK);
    {
        In ior_(STRING, nullptr, nullptr);
        ior_ >> L;
        ior_ >> M;
        ior_ >> N;
        ior_ >> OMG;
        ior_ >> DLTOMG;
        ior_ >> AOMG;
        ior_ >> NOMG;
    }
    for (I_ = 1; I_ <= NOMG; ++I_) {
        KCOUNT = KCOUNT + 1;
        NSHELL = NSHELL + 1;
        ALFA(KCOUNT, 1) = std::exp(AOMG * (OMG + (I_ - 1) * DLTOMG));
        INDX(KCOUNT, 1) = L;
        INDY(KCOUNT, 1) = M;
        INDZ(KCOUNT, 1) = N;
        GCX(KCOUNT) = CNX(IAT);
        GCY(KCOUNT) = CNY(IAT);
        GCZ(KCOUNT) = CNZ(IAT);
        NTCO(KCOUNT) = 1;
        CONTR(KCOUNT, 1) = 1.0e0;
        NBAUX = NBAUX + 1;
        NBAT(IAT) = NBAUX;
    }
    goto L140;
    L180:;
    NFO = KCOUNT;
    ZT = 0.0e0;
    for (I_ = 1; I_ <= IAT; ++I_) {
        ZT = ZT + Z(I_);
    }
    NELEC = ZT - CHARGE;
    if (IRW == 1) return;
    L5000:;
    {
        Out iow_(IWW, nullptr, nullptr);
        iow_ << lit("TITLE");
    }
    {
        Out iow_(IWW, lit("(A80)"), nullptr);
        iow_ << TITULO;
    }
    {
        Out iow_(IWW, nullptr, nullptr);
        iow_ << lit("CONVERGENCE");
        iow_ << ICON;
    }
    {
        Out iow_(IWW, nullptr, nullptr);
        iow_ << lit("PRINT");
        iow_ << IPRT;
    }
    {
        Out iow_(IWW, nullptr, nullptr);
        iow_ << lit("MULTIPLICITY");
        iow_ << MULT;
    }
    if (ICH != 0) {
        {
            Out iow_(IWW, nullptr, nullptr);
            iow_ << lit("CHARGE");
            iow_ << ICH;
        }
    }
    {
        Out iow_(IWW, nullptr, nullptr);
        iow_ << lit("ATOMS");
    }
    IN = 0;
    INF = 0;
    for (J = 1; J <= IAT; ++J) {
        {
            Out iow_(IWW, lit("(20A1,4X,4(F12.6,2X))"), nullptr);
            { i64 hi492_ = 20;
            for (I_ = 1; I_ <= hi492_; ++I_) {
                iow_ << ATOMN(I_, J);
            }
            }
            iow_ << Z(J);
            iow_ << CNX(J);
            iow_ << CNY(J);
            iow_ << CNZ(J);
        }
        for (II = 1; II <= NSHLAT(J); ++II) {
            IN = IN + 1;
            IS = IFSHL(IN);
            {
                Out iow_(IWW, lit("(14X,I2,5X,A1,5X,I2)"), nullptr);
                iow_ << II;
                iow_ << SHELL(IN);
                iow_ << NTCO(IS);
            }
            for (III = 1; III <= NTCO(IS); ++III) {
                INF = INF + 1;
                C = CONTR(IS, III);
                {
                    Out iow_(IWW, lit("(1X,I2,8X,2(F16.8,2X))"), nullptr);
                    iow_ << III;
                    iow_ << ALFA(IS, III);
                    iow_ << C;
                }
            }
        }
        {
            Out iow_(IWW, nullptr, nullptr);
            iow_ << lit("END");
        }
    }
    {
        Out iow_(IWW, nullptr, nullptr);
        iow_ << lit("END");
    }
    {
        Out iow_(IWW, nullptr, nullptr);
        iow_ << lit("RUNTYP INTEGRAL");
    }
    {
        Out iow_(IWW, nullptr, nullptr);
        iow_ << lit("START");
    }
    {
        Out iow_(IWW, nullptr, nullptr);
        iow_ << lit("FINISH");
    }
    NG = 0;
    for (I_ = 1; I_ <= KCOUNT; ++I_) {
        NG = NG + NTCO(I_);
    }
    {
        Out iow_(IWW, nullptr, nullptr);
        iow_ << lit("NUMBER OF ATOMS");
        iow_ << IAT;
    }
    {
        Out iow_(IWW, nullptr, nullptr);
        iow_ << lit("NUMBER OF GAUSSIANS");
        iow_ << NG;
    }
    {
        Out iow_(IWW, nullptr, nullptr);
        iow_ << lit("NUMBER OF FUNCTIONS");
        iow_ << KCOUNT;
    }
    {
        Out iow_(IWW, nullptr, nullptr);
        iow_ << lit("NUMBER OF SHELLS");
        iow_ << NSHELL;
    }
    return;
    L999:;
    {
        Out iow_(6, lit("(////A////)"), nullptr);
        iow_ << lit("!!!!!! NO BASIS IN INPUT (NO &INP)!!!!!!");
    }
    f_stop(999);
    {
        Out iow_(6, lit("(////A////)"), nullptr);
        iow_ << lit("!!!!!! NO TERMINATION IN BASIS INPUT (NO &END)!!!!!!");
    }
    f_stop(998);
    L997:;
    {
        Out iow_(6, lit("(////A////)"), nullptr);
        iow_ << lit("!!!!!! GENERAL ERROR IN BASIS INPUT !!!!!!");
    }
    f_stop(997);
}

void OUTINT(double* __restrict__ S_p, double* __restrict__ H_p, double* __restrict__ G_p, i64& __restrict__ M, i64& __restrict__ NGG) {
    constexpr i64 ND1 = 50;
    constexpr i64 NDG1 = ND1 * (ND1 + 1) / 2;
    constexpr i64 NDG3 = NDG1 * (NDG1 + 1) / 2;
    FArr<double, 2> S(S_p, ND1, ND1);
    FArr<double, 2> H(H_p, ND1, ND1);
    FArr<double, 1> G(G_p, NDG3);
    i64 J{};
    i64 I_{};
    i64 N{};
    static const char FMT_101[] = "(5D15.8)";
    for (J = 1; J <= M; ++J) {
        {
            Out iow_(26, FMT_101, nullptr);
            { i64 hi493_ = M;
            for (I_ = 1; I_ <= hi493_; ++I_) {
                iow_ << S(I_, J);
            }
            }
        }
    }
    for (J = 1; J <= M; ++J) {
        {
            Out iow_(26, FMT_101, nullptr);
            { i64 hi494_ = M;
            for (I_ = 1; I_ <= hi494_; ++I_) {
                iow_ << H(I_, J);
            }
            }
        }
    }
    {
        Out iow_(26, FMT_101, nullptr);
        { i64 hi495_ = NGG;
        for (N = 1; N <= hi495_; ++N) {
            iow_ << G(N);
        }
        }
    }
    f_rewind(26);
    return;
}

void RD2E00(i64& __restrict__ IO2E, double* __restrict__ G_p) {
    FArr<double, 1> G(G_p, Dim(1, 0));
    static double GG_s[10000];
    FArr<double, 1> GG(GG_s, 10000);
    static i64 INDEXIJ_s[10000];
    FArr<i64, 1> INDEXIJ(INDEXIJ_s, 10000);
    static i64 INDEXKL_s[10000];
    FArr<i64, 1> INDEXKL(INDEXKL_s, 10000);
    i64 LBUFF{};
    i64 NREC{};
    i64 I_{};
    i64 NINT{};
    i64 IREC{};
    i64 IJKL{};
    f_rewind(IO2E);
    LBUFF = 4095;
    NREC = 0;
    L32:;
    NREC = NREC + 1;
    {
        UIn ior_(IO2E, -1, nullptr);
        { i64 hi496_ = LBUFF;
        for (I_ = 1; I_ <= hi496_; ++I_) {
            ior_ >> GG(I_);
        }
        }
        { i64 hi497_ = LBUFF;
        for (I_ = 1; I_ <= hi497_; ++I_) {
            ior_ >> INDEXIJ(I_);
        }
        }
        { i64 hi498_ = LBUFF;
        for (I_ = 1; I_ <= hi498_; ++I_) {
            ior_ >> INDEXKL(I_);
        }
        }
        ior_ >> NINT;
    }
    if (NINT > LBUFF) ABORT0(lit("RD2E000001"));
    for (IREC = 1; IREC <= NINT; ++IREC) {
        IJKL = INDEXIJ(IREC) * (INDEXIJ(IREC) - 1) / 2 + INDEXKL(IREC);
        G(IJKL) = GG(IREC);
    }
    if (NINT != LBUFF) goto L201;
    goto L32;
    L201:;
    return;
}

void IJKLG0(i64& __restrict__ IAO2E, double* __restrict__ GG_p, i64* __restrict__ II_p, i64* __restrict__ JJ_p, i64* __restrict__ KK_p, i64* __restrict__ LL_p, i64& __restrict__ NINT) {
    FArr<double, 1> GG(GG_p, Dim(1, 0));
    FArr<i64, 1> II(II_p, Dim(1, 0));
    FArr<i64, 1> JJ(JJ_p, Dim(1, 0));
    FArr<i64, 1> KK(KK_p, Dim(1, 0));
    FArr<i64, 1> LL(LL_p, Dim(1, 0));
    static i64 INDIJ_s[20000];
    FArr<i64, 1> INDIJ(INDIJ_s, 20000);
    static i64 INDKL_s[20000];
    FArr<i64, 1> INDKL(INDKL_s, 20000);
    i64 LBUFF{};
    i64 I_{};
    i64 IREC{};
    LBUFF = 4095;
    {
        UIn ior_(IAO2E, -1, nullptr);
        { i64 hi499_ = LBUFF;
        for (I_ = 1; I_ <= hi499_; ++I_) {
            ior_ >> GG(I_);
        }
        }
        { i64 hi500_ = LBUFF;
        for (I_ = 1; I_ <= hi500_; ++I_) {
            ior_ >> INDIJ(I_);
        }
        }
        { i64 hi501_ = LBUFF;
        for (I_ = 1; I_ <= hi501_; ++I_) {
            ior_ >> INDKL(I_);
        }
        }
        ior_ >> NINT;
    }
    if (NINT > LBUFF) ABORT0(lit("IJKLG0001"));
    { const i64 hi502_ = NINT;
      for (IREC = 1; IREC <= hi502_; ++IREC) {
        DECODEIJ(INDIJ(IREC), II(IREC), JJ(IREC));
        DECODEIJ(INDKL(IREC), KK(IREC), LL(IREC));
    }
    }
    return;
}

void GETDON(i64& __restrict__ NREC, i64& __restrict__ NWORD) {
    FArr<double, 1> BUFF(cb_GI.BUFF, 511);
    i64 I_{};
    {
        UIn ior_(3, NREC, nullptr);
        { i64 hi503_ = 511;
        for (I_ = 1; I_ <= hi503_; ++I_) {
            ior_ >> BUFF(I_);
        }
        }
        ior_ >> NWORD;
    }
    return;
}
