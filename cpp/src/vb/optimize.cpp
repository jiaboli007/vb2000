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

// Orbital optimisation drivers (rigid rotation, group function, CASVB)
// Translated from vb2000.f by tools/f2cpp (direct translation, Fortran names and
// semantics preserved).  Routines: DVDCON, LSFIT, SYMVBO, AVEORB, ROTRAN, ROTLAO, GENSCF, MODBAS, COLBAS, WINDEX, CASVB, SCVBSCF, RVBSCF, RESONA, PROJHF
#include "vb2000_decl.hpp"

#include "core/padded_array.hpp"

#include <algorithm>
#include <cstring>
#include <vector>

void DVDCON(i64& __restrict__ MITER, double* __restrict__ BASIS_p, double* __restrict__ WBASIS_p, double* __restrict__ DM1NON_p, double* __restrict__ DM2NON_p, i64& __restrict__ MSIZE, double& __restrict__ ENR, double& __restrict__ ETOTAL, i64& __restrict__ LASTITER) {
    constexpr i64 ND1WRK = 20000;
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
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    FArr<double, 1> CSTRUC(cb_CSTRUC.CSTRUC, 5000);
    FArr<i64, 1> ISTRUC(cb_CSTRUC.ISTRUC, 100);
    FArr<double, 1> BASIS(BASIS_p, Dim(1, 0));
    FArr<double, 1> WBASIS(WBASIS_p, Dim(1, 0));
    FArr<double, 1> DM1NON(DM1NON_p, Dim(1, 0));
    FArr<double, 1> DM2NON(DM2NON_p, Dim(1, 0));
    // Density of the other groups, accumulated for each group optimization.
    std::vector<double> density_storage(static_cast<size_t>(NBASIS * (NBASIS + 1) / 2));
    FArr<double, 1> GDMP(density_storage.data(), Dim(1, 0));
    double CNORM_s[1000];
    FArr<double, 1> CNORM(CNORM_s, 1000);
    static i64 MINDEX_s[9999];
    FArr<i64, 1> MINDEX(MINDEX_s, 9999);
    static double D1WRK_s[20000];
    FArr<double, 1> D1WRK(D1WRK_s, ND1WRK);
    i64 NBA2{};
    i64 NOBADD1{};
    i64 I_{};
    i64 IFLAG{};
    i64 K{};
    i64 NODADD1{};
    i64 NBO{};
    i64 MGRP{};
    i64 KK{};
    i64 ISYMOPER{};
    i64 NFLAG{};
    i64 NDM1{};
    i64 IOVBORB{};
    i64 NORBX{};
    i64 J{};
    i64 transform_size = 0;
    for (i64 group = 1; group <= NSUB; ++group) {
        transform_size = std::max(transform_size, MLORBIT(group) * NBASIS);
    }
    if (transform_size > NBASIS * NBASIS + MSIZE) ABORT0(lit("DVDCON02  "));
    std::vector<double> transform_work(static_cast<size_t>(transform_size));
    auto transform_density = [&](i64& norbit, double* orbitals, double* density, i64& flag) {
        MATRAN2(norbit, NBASIS, orbitals, transform_work.data(), density, GDMP.ptr(), flag);
    };
    ETOTAL = ENR;
    ISTRUC(1) = 0;
    CNORM(1) = 0.0e0;
    NBA2 = NBASIS * (NBASIS + 1) / 2;
    NOBADD1 = 1 + MLORBIT(1) * NBASIS;
    for (I_ = 1; I_ <= NBA2; ++I_) {
        GDMP(I_) = 0.0e0;
    }
    IFLAG = 1;
    { const i64 hi47_ = NSUB;
      for (K = 2; K <= hi47_; ++K) {
        NODADD1 = ND1STA - 1 + N1DADD(K);
        transform_density(MLORBIT(K), &BASIS(NOBADD1), &DM1NON(N1DADD(K)), IFLAG);
        NOBADD1 = NOBADD1 + MLORBIT(K) * NBASIS;
    }
    }
    NODADD1 = 1;
    NOBADD1 = 1;
    IFLAG = 1;
    NBO = 0;
    ISTRUC(1) = 1;
    { const i64 hi48_ = NSUB;
      for (I_ = 1; I_ <= hi48_; ++I_) {
        MGRP = I_;
        NBO = NBO + MLORBIT(I_);
        ISTRUC(I_ + 1) = ISTRUC(I_);
        if (N1DADD(I_ + 1) - N1DADD(I_) > ND1WRK) {
            {
                Out iow_(IOUTVB, nullptr, nullptr);
                iow_ << lit("NUMBER OF ORBTIALS IN GROUP ");
                iow_ << I_;
                iow_ << lit(" > 140");
            }
            ABORT0(lit("DVDCON01  "));
        }
        for (K = 1; K <= N1DADD(I_ + 1) - N1DADD(I_); ++K) {
            D1WRK(K) = DM1NON(N1DADD(I_) - 1 + K);
        }
        WINDEX(I_, MBASIS, MWIN(I_), IBASIS.ptr(), MINDEX.ptr());
        COLBAS(NBASIS, BASIS.ptr(), WBASIS.ptr(), MINDEX.ptr(), MWIN(I_));
        if (MELE(I_) > 0) {
            GENSCF(METHOD(I_), MELE(I_), MSPIN(I_), NBASIS, MLORBIT(I_), MWIN(I_), WBASIS.ptr(), GDMP.ptr(), &DM1NON(N1DADD(I_)), &DM2NON(N2DADD(I_)), MSIZE, MITER, MGRP, LPTALL, LASTITER);
        } else {
            for (KK = N1DADD(I_); KK <= N1DADD(I_ + 1) - 1; ++KK) {
                DM1NON(KK) = 0.0e0;
            }
            for (KK = N2DADD(I_); KK <= N2DADD(I_ + 1) - 1; ++KK) {
                DM2NON(KK) = 0.0e0;
            }
        }
        MGRP = I_;
        SYMVBO(MGRP, MLORBIT(I_), WBASIS.ptr(), ISYMOPER, CNORM.ptr());
        MODBAS(NBASIS, BASIS.ptr(), WBASIS.ptr(), MINDEX.ptr(), MWIN(I_));
        if (NOBIAS != 1) {
            transform_density(MLORBIT(I_), &BASIS(NOBADD1), &DM1NON(N1DADD(I_)), IFLAG);
        } else {
            transform_density(MLORBIT(I_), &BASIS(NOBADD1), &D1WRK(1), IFLAG);
        }
        NODADD1 = NODADD1 + MLORBIT(I_) * (MLORBIT(I_) + 1) / 2;
        NOBADD1 = NOBADD1 + MLORBIT(I_) * NBASIS;
        NFLAG = -IFLAG;
        if (I_ < NSUB) {
            transform_density(MLORBIT(I_ + 1), &BASIS(NOBADD1), &DM1NON(N1DADD(I_ + 1)), NFLAG);
        }
    }
    }
    NDM1 = ND2STA - ND1STA;
    GETIOUNIT(lit("IOVBORB "), IOVBORB);
    f_rewind(IOVBORB);
    {
        UOut iow_(IOVBORB, -1, nullptr);
        iow_ << NSUB;
        iow_ << NDM1;
        { i64 hi49_ = NSUB;
        for (I_ = 1; I_ <= hi49_; ++I_) {
            iow_ << MELE(I_);
        }
        }
        { i64 hi50_ = NSUB;
        for (I_ = 1; I_ <= hi50_; ++I_) {
            iow_ << MLORBIT(I_);
        }
        }
        { i64 hi51_ = NSUB;
        for (I_ = 1; I_ <= hi51_; ++I_) {
            iow_ << METHOD(I_);
        }
        }
    }
    NORBX = 0;
    for (I_ = 1; I_ <= NSUB; ++I_) {
        NORBX = NORBX + MLORBIT(I_);
    }
    if (NORBX < NBASIS) NORBX = NBASIS;
    {
        UOut iow_(IOVBORB, -1, nullptr);
        iow_ << NBASIS;
        iow_ << NATOM;
        iow_ << NORBX;
        { i64 hi52_ = NBASIS;
        for (I_ = 1; I_ <= hi52_; ++I_) {
            iow_ << BFLABE(I_);
        }
        }
    }
    {
        UOut iow_(IOVBORB, -1, nullptr);
        { i64 hi53_ = NBASIS * NORBX;
        for (I_ = 1; I_ <= hi53_; ++I_) {
            iow_ << BASIS(I_);
        }
        }
    }
    {
        UOut iow_(IOVBORB, -1, nullptr);
        { i64 hi54_ = NDM1;
        for (I_ = 1; I_ <= hi54_; ++I_) {
            iow_ << DM1NON(I_);
        }
        }
    }
    if (LHFLAG >= 1) {
        {
            UOut iow_(IOVBORB, -1, nullptr);
            { i64 hi55_ = NORBX;
            for (J = 1; J <= hi55_; ++J) {
                { i64 hi56_ = 5;
                for (I_ = 1; I_ <= hi56_; ++I_) {
                    iow_ << LMOATM(I_, J);
                }
                }
            }
            }
        }
    }
    return;
}

void LSFIT(i64& __restrict__ NBASIS, i64& __restrict__ NORB, double* __restrict__ BASIS_p, double* __restrict__ WBASIS_p, double* __restrict__ ORBLOC_p) {
    FArr<double, 2> BASIS(BASIS_p, NBASIS, Dim(1, 0));
    FArr<double, 2> WBASIS(WBASIS_p, NBASIS, Dim(1, 0));
    FArr<double, 2> ORBLOC(ORBLOC_p, NORB, NORB);
    std::vector<double> scratch(static_cast<size_t>(4 * NORB * NORB));
    FArr<double, 1> W(scratch.data(), Dim(1, 0));
    i64 MXX{};
    i64 MXV{};
    i64 MVP{};
    i64 MXT{};
    i64 I_{};
    i64 II{};
    i64 J{};
    double SUX{};
    double SUM{};
    i64 K{};
    MXX = 1;
    MXV = MXX + NORB * NORB;
    MVP = MXV + NORB * NORB;
    MXT = MVP + NORB * NORB;
    for (I_ = 1; I_ <= NORB; ++I_) {
        II = (I_ - 1) * NORB;
        for (J = 1; J <= NORB; ++J) {
            SUX = 0.0e0;
            SUM = 0.0e0;
            for (K = 1; K <= NBASIS; ++K) {
                SUM = SUM + BASIS(K, J) * BASIS(K, I_);
                SUX = SUX + BASIS(K, J) * WBASIS(K, I_);
            }
            W(MXX - 1 + II + J) = SUM;
            W(MXV - 1 + II + J) = SUX;
        }
    }
    SOLVER(NORB, &W(MXX), &W(MVP), &W(MXV), &W(MXT), NORB);
    for (I_ = 1; I_ <= NORB; ++I_) {
        for (J = 1; J <= NORB; ++J) {
            ORBLOC(I_, J) = W(MVP - 1 + I_ + (J - 1) * NORB);
        }
    }
    return;
}

void SYMVBO(i64& __restrict__ MGRP, i64& __restrict__ NORB, double* __restrict__ BASIS_p, i64& __restrict__ ISYMOPER, double* __restrict__ CNORM_p) {
    constexpr i64 MAXCEN = 200;
    constexpr i64 MAXBFN = 1350;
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
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    FArr<double, 1> BASIS(BASIS_p, Dim(1, 0));
    // Overlap, its square expansion, and two work matrices.
    std::vector<double> scratch(static_cast<size_t>(4 * NBASIS * NBASIS));
    FArr<double, 1> W(scratch.data(), Dim(1, 0));
    FArr<double, 1> CNORM(CNORM_p, Dim(1, 0));
    char FLAG_s[80];
    FStr FLAG(FLAG_s, 80);
    FLAG.fill();
    double VT_s[1000];
    FArr<double, 1> VT(VT_s, 1000);
    i64 IOPERJ_s[400];
    FArr<i64, 2> IOPERJ(IOPERJ_s, 4, 100);
    double VTP_s[1000];
    FArr<double, 1> VTP(VTP_s, 1000);
    i64 IOENGI{};
    i64 IOK{};
    i64 NOPER{};
    i64 NSYM{};
    i64 I_{};
    i64 J{};
    i64 NB2{};
    i64 MSS{};
    i64 MHH{};
    i64 MS0{};
    i64 MVV{};
    i64 MV1{};
    i64 II{};
    i64 NB{};
    i64 IB{};
    i64 JB{};
    i64 IPROJ{};
    ISYMOPER = 0;
    FLAG.assign(lit("$"));
    {
        Out iow_(sub(FLAG, 2, 3), lit("(I2.2)"), nullptr);
        iow_ << MGRP;
    }
    sub(FLAG, 4, 9).assign(lit("SYMORB"));
    GETIOUNIT(lit("IOENGI  "), IOENGI);
    LOCTOR(IOENGI, FLAG.p, lv<i64>(9), IOK, lv<i64>(0));
    if (IOK == 0) return;
    ISYMOPER = 1;
    {
        In ior_(IOENGI, nullptr, nullptr);
        ior_ >> NOPER;
    }
    if (NATOM * NOPER > 10000) ABORT0(lit("SYMORB0001"));
    {
        In ior_(IOENGI, nullptr, nullptr);
        ior_ >> NSYM;
    }
    for (I_ = 1; I_ <= NSYM; ++I_) {
        {
            In ior_(IOENGI, nullptr, nullptr);
            { i64 hi57_ = 3;
            for (J = 1; J <= hi57_; ++J) {
                ior_ >> IOPERJ(J, I_);
            }
            }
        }
    }
    NB2 = NBASIS * NBASIS;
    MSS = 1;
    MHH = MSS + NB2;
    MS0 = MSS + NB2;
    MVV = MS0 + NBASIS * NBASIS;
    MV1 = MVV + NBASIS * NBASIS;
    READ1E(&W(MSS), &W(MHH));
    for (I_ = 1; I_ <= NBASIS; ++I_) {
        II = (I_ - 1) * NBASIS;
        for (J = 1; J <= NBASIS; ++J) {
            W(MS0 - 1 + II + J) = W(MSS - 1 + IJ00(I_, J));
        }
    }
    SHMIDT2(NBASIS, NORB, BASIS.ptr(), &W(MS0), NB, &W(MVV));
    for (I_ = 1; I_ <= NSYM; ++I_) {
        IB = (IOPERJ(1, I_) - 1) * NBASIS + 1;
        JB = (IOPERJ(3, I_) - 1) * NBASIS + 1;
        CNORM(IOPERJ(3, I_)) = CNORM(IOPERJ(1, I_));
        IPROJ = 0;
        if (IPROJ == 1) {
            PROJEC(NBASIS, lv<i64>(1), NB, &W(MS0), VT.ptr(), &W(MVV), VTP.ptr(), &W(MV1));
        } else {
            for (J = 1; J <= NBASIS; ++J) {
                VTP(J) = VT(J);
            }
        }
        if (IB == JB) {
            {
                Out iow_(IOUTVB, nullptr, nullptr);
                iow_ << lit("Before AVE");
            }
            for (J = 1; J <= NBASIS; ++J) {
                {
                    Out iow_(IOUTVB, lit("(2F20.10)"), nullptr);
                    iow_ << BASIS(JB - 1 + J);
                    iow_ << VTP(J);
                }
            }
            AVEORB(NBASIS, &BASIS(JB), VTP.ptr());
            {
                Out iow_(IOUTVB, nullptr, nullptr);
                iow_ << lit("After AVE");
            }
            for (J = 1; J <= NBASIS; ++J) {
                {
                    Out iow_(IOUTVB, lit("(2F20.10)"), nullptr);
                    iow_ << BASIS(JB - 1 + J);
                    iow_ << VTP(J);
                }
            }
        } else {
            for (J = 1; J <= NBASIS; ++J) {
                BASIS(JB - 1 + J) = VTP(J);
            }
        }
    }
    return;
}

void AVEORB(i64& __restrict__ NBASIS, double* __restrict__ BASIS_p, double* __restrict__ VTP_p) {
    FArr<double, 1> BASIS(BASIS_p, Dim(1, 0));
    FArr<double, 1> VTP(VTP_p, Dim(1, 0));
    double PROD{};
    i64 I_{};
    PROD = 0.0e0;
    for (I_ = 1; I_ <= NBASIS; ++I_) {
        PROD = PROD + BASIS(I_) * VTP(I_);
    }
    if (PROD > 0.0e0) {
        for (I_ = 1; I_ <= NBASIS; ++I_) {
            BASIS(I_) = (BASIS(I_) + VTP(I_)) * 0.5e0;
        }
    } else {
        for (I_ = 1; I_ <= NBASIS; ++I_) {
            BASIS(I_) = (BASIS(I_) - VTP(I_)) * 0.5e0;
        }
    }
    return;
}

void ROTRAN(double* __restrict__ RWRK_p, i64& __restrict__ MSIZE, double& __restrict__ ETOTAL, i64& __restrict__ MITER) {
    constexpr i64 MAPSIZE = 10000;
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
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    FArr<double, 1> VMO(cb_LMODAT.VMO, MAXBF2);
    FArr<double, 1> VLMO(cb_LMODAT.VLMO, MAXBF2);
    FArr<i64, 2> LMOLAB(cb_LMODAT.LMOLAB, 2, MAXBFN);
    FArr<i64, 2> LMOATM(cb_LMODAT.LMOATM, 5, MAXBFN);
    FArr<double, 1> PGM(cb_LMODAT.PGM, MAXNAB);
    FArr<double, 1> ENGLMO(cb_LMODAT.ENGLMO, MAXBFN);
    CArr<1> BONDLAB(cb_LMODAT.BONDLAB, 8, MAXBFN);
    FArr<i64, 2> MCLMO(cb_LMODAT.MCLMO, 5, 80);
    i64& LHFLAG = cb_LMODAT.LHFLAG;
    FArr<double, 1> RWRK(RWRK_p, Dim(1, 0));
    i64 NHDADD_s[5000];
    FArr<i64, 1> NHDADD(NHDADD_s, 5000);
    i64 IDIMGRP_s[5000];
    FArr<i64, 1> IDIMGRP(IDIMGRP_s, 5000);
    i64 NHESADD_s[5000];
    FArr<i64, 1> NHESADD(NHESADD_s, 5000);
    static double RVEC_s[10000];
    FArr<double, 1> RVEC(RVEC_s, MAPSIZE);
    static double RDEV_s[10000];
    FArr<double, 1> RDEV(RDEV_s, MAPSIZE);
    static i64 IRDEX_s[30000];
    FArr<i64, 2> IRDEX(IRDEX_s, 3, MAPSIZE);
    static double DDEV_s[10000];
    FArr<double, 1> DDEV(DDEV_s, MAPSIZE);
    i64 NORBADD_s[100];
    FArr<i64, 1> NORBADD(NORBADD_s, 100);
    lgc DIAGHESS{};
    i64 NHFORB{};
    i64 I_{};
    i64 NHGRP{};
    i64 NHDIM{};
    i64 J{};
    i64 NDIMGRP{};
    i64 K{};
    i64 L{};
    i64 NOCB{};
    i64 IFIX{};
    i64 NSSS{};
    i64 NDH2{};
    i64 NWK1{};
    i64 NSTART{};
    i64 NHESS{};
    i64 NHESS2{};
    i64 NFORKS{};
    i64 NWRK{};
    i64 NWK2{};
    i64 LDNSS{};
    i64 LDNHH{};
    i64 MSIZEA{};
    i64 MSIZEB{};
    i64 MSIZEC{};
    i64 IOENGI{};
    i64 IOK{};
    i64 IR{};
    double ERCTL{};
    double RDAMP{};
    double EPT{};
    double SEIG{};
    double CMAX{};
    i64 IOVBORB{};
    i64 NDM1{};
    i64 NORBX{};
    i64 IOTEMP{};
    NORBADD(1) = 0;
    NHESADD(1) = 0;
    NHDADD(1) = 0;
    NHFORB = 0;
    for (I_ = 1; I_ <= NSUB; ++I_) {
        if (METHOD(I_) == 1) NHFORB = NHFORB + MLORBIT(I_);
        NORBADD(I_ + 1) = NORBADD(I_) + MNORBIT(I_);
    }
    NHGRP = 0;
    NHDIM = 0;
    { const i64 hi58_ = NSUB - 1;
      for (I_ = 1; I_ <= hi58_; ++I_) {
        { const i64 hi59_ = NSUB;
          for (J = I_ + 1; J <= hi59_; ++J) {
            if (NOTROT((J - 1) * (J - 2) / 2 + I_) == 0) {
                NDIMGRP = MNORBIT(I_) * MNORBIT(J);
                NHGRP = NHGRP + 1;
                NHESADD(NHGRP + 1) = NHESADD(NHGRP) + NDIMGRP * (NDIMGRP + 1) / 2;
                NHDADD(NHGRP + 1) = NHDADD(NHGRP) + NDIMGRP;
                IDIMGRP(NHGRP) = NDIMGRP;
                { const i64 hi60_ = MNORBIT(I_);
                  for (K = 1; K <= hi60_; ++K) {
                    { const i64 hi61_ = MNORBIT(J);
                      for (L = 1; L <= hi61_; ++L) {
                        NHDIM = NHDIM + 1;
                        if (NHDIM > MAPSIZE) {
                            {
                                Out iow_(IOUTVB, nullptr, nullptr);
                                iow_ << lit("HESSIAN MATRIX FOR RIGID ROTATION IS TOO LARGE");
                            }
                            ABORT0(lit("ROTRAN01  "));
                        }
                        IRDEX(1, NHDIM) = NORBADD(I_) + K;
                        IRDEX(2, NHDIM) = NORBADD(J) + L;
                        IRDEX(3, NHDIM) = NHGRP;
                    }
                    }
                }
                }
            }
        }
        }
    }
    }
    NOCB = NORBADD(NSUB + 1);
    { const i64 hi62_ = NSUB;
      for (I_ = 1; I_ <= hi62_; ++I_) {
        if (NOTROT(NSUB * (NSUB - 1) / 2 + I_) == 0) {
            NDIMGRP = MNORBIT(I_) * NVIR;
            NHGRP = NHGRP + 1;
            NHESADD(NHGRP + 1) = NHESADD(NHGRP) + NDIMGRP * (NDIMGRP + 1) / 2;
            NHDADD(NHGRP + 1) = NHDADD(NHGRP) + NDIMGRP;
            IDIMGRP(NHGRP) = NDIMGRP;
            { const i64 hi63_ = MNORBIT(I_);
              for (K = 1; K <= hi63_; ++K) {
                { const i64 hi64_ = NVIR;
                  for (L = 1; L <= hi64_; ++L) {
                    NHDIM = NHDIM + 1;
                    if (NHDIM > MAPSIZE) {
                        {
                            Out iow_(IOUTVB, nullptr, nullptr);
                            iow_ << lit("HESSIAN MATRIX FOR RIGID ROTATION IS TOO LARGE");
                        }
                        ABORT0(lit("ROTRAN02  "));
                    }
                    IRDEX(1, NHDIM) = NORBADD(I_) + K;
                    IRDEX(2, NHDIM) = NOCB + L;
                    IRDEX(3, NHDIM) = NHGRP;
                }
                }
            }
            }
        }
    }
    }
    IFIX = 1;
    NSSS = 1;
    NDH2 = NHESADD(NHGRP + 1);
    NWK1 = NSSS + NBASIS * (NBASIS + 1) / 2;
    NSTART = 1;
    NHESS = NSTART;
    NHESS2 = NHESS + NDH2;
    NFORKS = NHESS2 + NDH2;
    NWRK = NFORKS + (NSUB + 1 + NHFORB) * NBASIS * (NBASIS + 1) / 2;
    NWK2 = NFORKS;
    LDNSS = NWK2;
    LDNHH = LDNSS + NBASIS * (NBASIS + 1) / 2;
    MSIZEA = MSIZE - NBASIS * (NBASIS + 1);
    MSIZEB = MSIZE - NWRK;
    MSIZEC = MSIZE - NWK1;
    if (MSIZEA <= 0 || MSIZEB <= 0) ABORT0(lit("ROTRAN03  "));

    const i64 packed_basis = NBASIS * (NBASIS + 1) / 2;
    if (NDH2 < 0 || NWRK < 1) ABORT0(lit("ROTRAN03  "));
    std::vector<double> overlap_storage(static_cast<size_t>(packed_basis));
    std::vector<double> fock_storage(static_cast<size_t>((NSUB + 1 + NHFORB) * packed_basis));
    std::vector<double> hessian_storage;
    std::vector<double> penalty_storage;
    std::vector<double> local_overlap(static_cast<size_t>(packed_basis));
    std::vector<double> local_hamiltonian(static_cast<size_t>(packed_basis));
    if (NHDIM > 0 && MROT > 0) {
        hessian_storage.resize(static_cast<size_t>(NDH2));
        penalty_storage.resize(static_cast<size_t>(NDH2));
    }
    double* hessian = hessian_storage.data();
    double* penalty_hessian = penalty_storage.data();
    DIAGHESS = 0;
    GETIOUNIT(lit("IOENGI  "), IOENGI);
    LOCTOR(IOENGI, lit("$DIAGHESS").p, lv<i64>(9), IOK, lv<i64>(0));
    if (IOK == 1) DIAGHESS = 1;
    READ1E(overlap_storage.data(), local_hamiltonian.data());
    BASTRN(NBASIS, NSUB, MLORBIT.ptr(), MNORBIT.ptr(), &RWRK(NAOBAS), overlap_storage.data(), MSIZEC, &RWRK(LAOBAS), &RWRK(NOCBAS), NB2ADD.ptr());
    DMTRAN(NSUB, MLORBIT.ptr(), MNORBIT.ptr(), MELE.ptr(), METHOD.ptr(), &RWRK(ND1STA), &RWRK(ND2STA), &RWRK(LD1STA), &RWRK(LD2STA), &RWRK(NOCBAS), MSIZE, N1DADD.ptr(), N1DADD.ptr(), NB2ADD.ptr(), N2DADD.ptr(), N2DADD.ptr());
    if (NHDIM > 0 && MROT > 0) {
        { const i64 hi65_ = MROT;
          for (IR = 1; IR <= hi65_; ++IR) {
            HESSTE(NBASIS, NOCB, RDEV.ptr(), hessian, NDH2, RWRK.ptr(), NHFORB, fock_storage.data(), &RWRK(LAOBAS), NHDIM, NORBADD.ptr(), NHESADD.ptr(), &RWRK(LD1STA), &RWRK(LD2STA), MSIZEB, N1DADD.ptr(), N2DADD.ptr(), ENREP, ETOTAL, MITER);
            READ1E(local_overlap.data(), local_hamiltonian.data());
            for (I_ = 1; I_ <= NDH2; ++I_) {
                penalty_hessian[I_ - 1] = 0.0e0;
            }
            for (I_ = 1; I_ <= NHDIM; ++I_) {
                DDEV(I_) = 0.0e0;
            }
            DPENALTY2(&RWRK(NAOBAS), &RWRK(LAOBAS), &RWRK(NOCBAS), NB2ADD.ptr(), local_overlap.data(), NHDIM, NHDADD.ptr(), NHESADD.ptr(), IRDEX.ptr(), local_hamiltonian.data(), DDEV.ptr(), penalty_hessian, NSUB, MLORBIT.ptr(), MNORBIT.ptr(), NHGRP, MITER);
            for (I_ = 1; I_ <= NDH2; ++I_) {
                hessian[I_ - 1] += penalty_hessian[I_ - 1];
            }
            for (I_ = 1; I_ <= NHDIM; ++I_) {
                RDEV(I_) = RDEV(I_) + DDEV(I_);
            }
            std::vector<double> rotation_solver_work;
            for (I_ = 1; I_ <= NHGRP; ++I_) {
                ERCTL = 0.10e0;
                RDAMP = 0.05e0;
                EPT = 0.0e0;
                const i64 dimension = IDIMGRP(I_);
                if (dimension > 5000) ABORT0(lit("DIAGHE0001"));
                // DIAGHER needs a square matrix plus GIVEIS work; NRDATER needs a square matrix.
                rotation_solver_work.assign(static_cast<size_t>(std::max<i64>(1, dimension * dimension + 1 + 8 * dimension)), 0.0);
                DIAGHER(hessian + NHESADD(I_), IDIMGRP(I_), &RDEV(NHDADD(I_) + 1), SEIG, rotation_solver_work.data(), IFIX, DIAGHESS);
                NRDATER(IDIMGRP(I_), &RDEV(NHDADD(I_) + 1), hessian + NHESADD(I_), &RVEC(NHDADD(I_) + 1), CMAX, ERCTL, rotation_solver_work.data(), RDAMP, EPT);
            }
            ROTLAO(NSUB, NBASIS, NHDIM, IRDEX.ptr(), MLORBIT.ptr(), MNORBIT.ptr(), NB2ADD.ptr(), &RWRK(NAOBAS), RVEC.ptr(), &RWRK(LAOBAS), &RWRK(NOCBAS));
        }
        }
    } else {
        TENERGY(NBASIS, NSUB, MLORBIT.ptr(), METHOD.ptr(), &RWRK(LAOBAS), RWRK.ptr(), fock_storage.data(), MSIZEB, &RWRK(LD2STA), ENREP, ETOTAL);
        NHDIM = 0;
        DPENALTY2(&RWRK(NAOBAS), &RWRK(LAOBAS), &RWRK(NOCBAS), NB2ADD.ptr(), local_overlap.data(), NHDIM, NHDADD.ptr(), NHESADD.ptr(), IRDEX.ptr(), local_hamiltonian.data(), DDEV.ptr(), penalty_hessian, NSUB, MLORBIT.ptr(), MNORBIT.ptr(), NHGRP, MITER);
    }
    GETIOUNIT(lit("IOVBORB "), IOVBORB);
    f_rewind(IOVBORB);
    NDM1 = ND2STA - ND1STA;
    {
        UOut iow_(IOVBORB, -1, nullptr);
        iow_ << NSUB;
        iow_ << NDM1;
        { i64 hi66_ = NSUB;
        for (I_ = 1; I_ <= hi66_; ++I_) {
            iow_ << MELE(I_);
        }
        }
        { i64 hi67_ = NSUB;
        for (I_ = 1; I_ <= hi67_; ++I_) {
            iow_ << MLORBIT(I_);
        }
        }
        { i64 hi68_ = NSUB;
        for (I_ = 1; I_ <= hi68_; ++I_) {
            iow_ << METHOD(I_);
        }
        }
    }
    NORBX = 0;
    for (I_ = 1; I_ <= NSUB; ++I_) {
        NORBX = NORBX + MLORBIT(I_);
    }
    if (NORBX < NBASIS) NORBX = NBASIS;
    {
        UOut iow_(IOVBORB, -1, nullptr);
        iow_ << NBASIS;
        iow_ << NATOM;
        iow_ << NORBX;
        { i64 hi69_ = NBASIS;
        for (I_ = 1; I_ <= hi69_; ++I_) {
            iow_ << BFLABE(I_);
        }
        }
    }
    {
        UOut iow_(IOVBORB, -1, nullptr);
        { i64 hi70_ = NBASIS * NORBX;
        for (I_ = 1; I_ <= hi70_; ++I_) {
            iow_ << RWRK(NAOBAS - 1 + I_);
        }
        }
    }
    {
        UOut iow_(IOVBORB, -1, nullptr);
        { i64 hi71_ = ND2STA - 1;
        for (I_ = ND1STA; I_ <= hi71_; ++I_) {
            iow_ << RWRK(I_);
        }
        }
    }
    if (LHFLAG >= 1) {
        {
            UOut iow_(IOVBORB, -1, nullptr);
            { i64 hi72_ = NORBX;
            for (J = 1; J <= hi72_; ++J) {
                { i64 hi73_ = 5;
                for (I_ = 1; I_ <= hi73_; ++I_) {
                    iow_ << LMOATM(I_, J);
                }
                }
            }
            }
        }
    }
    GETIOUNIT(lit("IOTEMP  "), IOTEMP);
    GETIOUNIT(lit("IOENGI  "), IOENGI);
    WTGUES(NBASIS, &RWRK(NAOBAS), NBASIS, IOTEMP, IOENGI);
    return;
}

void ROTLAO(i64& __restrict__ NSUB, i64& __restrict__ NBASIS, i64& __restrict__ NHDIM, i64* __restrict__ IRDEX_p, i64* __restrict__ MLORBIT_p, i64* __restrict__ MNORBIT_p, i64* __restrict__ NB2ADD_p, double* __restrict__ BASIS_p, double* __restrict__ RVEC_p, double* __restrict__ BASLAO_p, double* __restrict__ BASNOC_p) {
    FArr<i64, 2> IRDEX(IRDEX_p, 3, Dim(1, 0));
    FArr<i64, 1> MLORBIT(MLORBIT_p, Dim(1, 0));
    FArr<i64, 1> MNORBIT(MNORBIT_p, Dim(1, 0));
    FArr<i64, 1> NB2ADD(NB2ADD_p, Dim(1, 0));
    FArr<double, 1> BASIS(BASIS_p, Dim(1, 0));
    FArr<double, 1> RVEC(RVEC_p, Dim(1, 0));
    FArr<double, 1> BASLAO(BASLAO_p, Dim(1, 0));
    FArr<double, 1> BASNOC(BASNOC_p, Dim(1, 0));
    double CMAX{};
    i64 I_{};
    double DAMP{};
    i64 IOENGI{};
    i64 IOK{};
    i64 NSTEP{};
    double FACTOR{};
    i64 K{};
    i64 IR1{};
    i64 IR2{};
    i64 IR1B{};
    i64 IR2B{};
    double STHETA{};
    double CTHETA{};
    i64 J{};
    double TEMP{};
    i64 NOBT{};
    i64 NOBTX{};
    i64 IBAS{};
    i64 IBASX{};
    i64 LVIR{};
    i64 II{};
    if (NHDIM <= 0) return;
    CMAX = 0.0e0;
    for (I_ = 1; I_ <= NHDIM; ++I_) {
        if (f_abs(RVEC(I_)) > CMAX) CMAX = f_abs(RVEC(I_));
    }
    DAMP = 1.0e0;
    GETIOUNIT(lit("IOENGI  "), IOENGI);
    LOCTOR(IOENGI, lit("$DAMPROT").p, lv<i64>(8), IOK, lv<i64>(0));
    if (IOK == 1) {
        {
            In ior_(IOENGI, nullptr, nullptr);
            ior_ >> DAMP;
        }
    }
    NSTEP = 100;
    FACTOR = DAMP / double(NSTEP);
    for (K = 1; K <= NSTEP; ++K) {
        for (I_ = 1; I_ <= NHDIM; ++I_) {
            IR1 = IRDEX(1, I_);
            IR2 = IRDEX(2, I_);
            IR1B = (IR1 - 1) * NBASIS;
            IR2B = (IR2 - 1) * NBASIS;
            STHETA = std::sin(FACTOR * RVEC(I_));
            CTHETA = std::cos(FACTOR * RVEC(I_));
            for (J = 1; J <= NBASIS; ++J) {
                TEMP = BASLAO(IR1B + J);
                BASLAO(IR1B + J) = CTHETA * BASLAO(IR1B + J) + STHETA * BASLAO(IR2B + J);
                BASLAO(IR2B + J) = CTHETA * BASLAO(IR2B + J) - STHETA * TEMP;
            }
        }
    }
    NOBT = 1;
    NOBTX = 1;
    { const i64 hi74_ = NSUB;
      for (I_ = 1; I_ <= hi74_; ++I_) {
        IBAS = (NOBT - 1) * NBASIS + 1;
        IBASX = (NOBTX - 1) * NBASIS + 1;
        MATMUL2(NBASIS, MNORBIT(I_), MLORBIT(I_), &BASLAO(IBASX), &BASNOC(NB2ADD(I_)), &BASIS(IBAS));
        NOBT = NOBT + MLORBIT(I_);
        NOBTX = NOBTX + MNORBIT(I_);
    }
    }
    LVIR = (NOBTX - 1) * NBASIS;
    for (I_ = LVIR + 1; I_ <= NBASIS * NBASIS; ++I_) {
        II = I_ + (NOBT - NOBTX) * NBASIS;
        BASIS(II) = BASLAO(I_);
    }
    return;
}

void GENSCF(i64& __restrict__ METHOD, i64& __restrict__ MELE, i64& __restrict__ MSPIN, i64& __restrict__ NBASIS, i64& __restrict__ MLORBIT, i64& __restrict__ MWIN, double* __restrict__ WBASIS_p, double* __restrict__ DMP_p, double* __restrict__ GD1_p, double* __restrict__ GD2_p, i64& __restrict__ MSIZE, i64& __restrict__ MITER, i64& __restrict__ MGRP, i64& __restrict__ LPTALL, i64& __restrict__ LASTITER) {
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    FArr<double, 1> WBASIS(WBASIS_p, Dim(1, 0));
    FArr<double, 1> DMP(DMP_p, Dim(1, 0));
    FArr<double, 1> GD1(GD1_p, Dim(1, 0));
    FArr<double, 1> GD2(GD2_p, Dim(1, 0));
    char FLAG_s[80];
    FStr FLAG(FLAG_s, 80);
    FLAG.fill();
    FLAG.assign(lit("$"));
    {
        Out iow_(sub(FLAG, 2, 3), lit("(I2.2)"), nullptr);
        iow_ << MGRP;
    }
    if (MELE == 0) return;
    if (METHOD == 1) {
        PROJHF(NBASIS, MLORBIT, MWIN, MELE, MSPIN, MSIZE, WBASIS.ptr(), DMP.ptr(), GD1.ptr(), MITER, MGRP);
    } else if (METHOD == 2) {
        RVBSCF(NBASIS, MLORBIT, MWIN, MELE, MSPIN, MSIZE, WBASIS.ptr(), DMP.ptr(), GD1.ptr(), GD2.ptr(), MITER, MGRP, FLAG, LPTALL, LASTITER);
    } else if (METHOD == 3) {
        SCVBSCF(NBASIS, MLORBIT, MWIN, MELE, MSPIN, MSIZE, WBASIS.ptr(), DMP.ptr(), GD1.ptr(), GD2.ptr(), MITER, MGRP, FLAG, LASTITER);
    } else if (METHOD == 4) {
        CASVB(NBASIS, MLORBIT, MELE, MSPIN, MSIZE, WBASIS.ptr(), DMP.ptr(), GD1.ptr(), GD2.ptr(), MITER, MGRP, FLAG, LPTALL, LASTITER);
    } else if (METHOD == 5) {
        if (MITER == 1) GOIONICITY(MELE, MSPIN, MLORBIT, FLAG);
        RVBSCF(NBASIS, MLORBIT, MWIN, MELE, MSPIN, MSIZE, WBASIS.ptr(), DMP.ptr(), GD1.ptr(), GD2.ptr(), MITER, MGRP, FLAG, LPTALL, LASTITER);
    } else if (METHOD == 6) {
        RVBSCF(NBASIS, MLORBIT, MWIN, MELE, MSPIN, MSIZE, WBASIS.ptr(), DMP.ptr(), GD1.ptr(), GD2.ptr(), MITER, MGRP, FLAG, LPTALL, LASTITER);
    } else if (METHOD >= 6) {
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit("Method > 6 is not implemented, STOP");
        }
        ABRTVB();
    }
    return;
}

void MODBAS(i64& __restrict__ NBASIS, double* __restrict__ BASIS_p, double* __restrict__ WBASIS_p, i64* __restrict__ MINDEX_p, i64& __restrict__ MWIN) {
    FArr<double, 2> BASIS(BASIS_p, NBASIS, Dim(1, 0));
    FArr<double, 2> WBASIS(WBASIS_p, NBASIS, Dim(1, 0));
    FArr<i64, 1> MINDEX(MINDEX_p, Dim(1, 0));
    i64 I_{};
    i64 J{};
    for (I_ = 1; I_ <= MWIN; ++I_) {
        for (J = 1; J <= NBASIS; ++J) {
            BASIS(J, MINDEX(I_)) = WBASIS(J, I_);
        }
    }
    return;
}

void COLBAS(i64& __restrict__ NBASIS, double* __restrict__ BASIS_p, double* __restrict__ WBASIS_p, i64* __restrict__ MINDEX_p, i64& __restrict__ MWIN) {
    FArr<double, 2> BASIS(BASIS_p, NBASIS, Dim(1, 0));
    FArr<double, 2> WBASIS(WBASIS_p, NBASIS, Dim(1, 0));
    FArr<i64, 1> MINDEX(MINDEX_p, Dim(1, 0));
    i64 I_{};
    i64 J{};
    for (I_ = 1; I_ <= MWIN; ++I_) {
        for (J = 1; J <= NBASIS; ++J) {
            WBASIS(J, I_) = BASIS(J, MINDEX(I_));
        }
    }
    return;
}

void WINDEX(i64& __restrict__ MGRP, i64& __restrict__ NBASIS, i64& __restrict__ MWIN, i64* __restrict__ IBASIS_p, i64* __restrict__ MINDEX_p) {
    FArr<i64, 1> IBASIS(IBASIS_p, Dim(1, 0));
    FArr<i64, 1> MINDEX(MINDEX_p, Dim(1, 0));
    char WFLAG_s[80];
    FStr WFLAG(WFLAG_s, 80);
    WFLAG.fill();
    i64 IOENGI{};
    i64 NOB{};
    i64 I_{};
    i64 NOBV{};
    i64 IOK{};
    i64 MWINMD{};
    i64 K{};
    i64 IND{};
    GETIOUNIT(lit("IOENGI  "), IOENGI);
    WFLAG.assign(lit("$00WINDW"));
    {
        Out iow_(sub(WFLAG, 2, 3), lit("(I2.2)"), nullptr);
        iow_ << MGRP;
    }
    NOB = 0;
    for (I_ = 1; I_ <= NBASIS; ++I_) {
        if (IBASIS(I_) == MGRP) {
            NOB = NOB + 1;
            MINDEX(NOB) = I_;
        }
    }
    NOBV = NOB;
    for (I_ = 1; I_ <= NBASIS; ++I_) {
        if (IBASIS(I_) == 0) {
            NOBV = NOBV + 1;
            MINDEX(NOBV) = I_;
        }
    }
    if (MWIN != NOBV) {
        LOCTOR(IOENGI, WFLAG.p, lv<i64>(8), IOK, lv<i64>(0));
        if (IOK == 0) {
        } else {
            {
                In ior_(IOENGI, nullptr, nullptr);
                ior_ >> MWINMD;
                { i64 hi75_ = MWINMD;
                for (K = 1; K <= hi75_; ++K) {
                    ior_ >> IND;
                    ior_ >> MINDEX(IND);
                }
                }
            }
        }
    }
    return;
}

void CASVB(i64& __restrict__ NBASIS, i64& __restrict__ MLORBIT, i64& __restrict__ MELE, i64& __restrict__ MSPIN, i64& __restrict__ MWK, double* __restrict__ WBASIS_p, double* __restrict__ DMP_p, double* __restrict__ DMLOC_p, double* __restrict__ GD2_p, i64& __restrict__ MITER, i64& __restrict__ MGRP, FStr FLAG, i64& __restrict__ LPTALL, i64& __restrict__ LASTITER) {
    FArr<double, 1> CSTR(cb_VBSTR.CSTR, 10000);
    FArr<i64, 1> NPHI(cb_VBSTR.NPHI, 100000L);
    i64& NSTR = cb_VBSTR.NSTR;
    FArr<double, 1> CSTRUC(cb_CSTRUC.CSTRUC, 5000);
    FArr<i64, 1> ISTRUC(cb_CSTRUC.ISTRUC, 100);
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    FArr<double, 1> WBASIS(WBASIS_p, Dim(1, 0));
    FArr<double, 1> DMP(DMP_p, Dim(1, 0));
    FArr<double, 1> DMLOC(DMLOC_p, Dim(1, 0));
    FArr<double, 1> GD2(GD2_p, Dim(1, 0));
    i64 LPRT{};
    double DW{};
    i64 IOENGI{};
    i64 IOK{};
    i64 I_{};
    i64 MITER2{};
    static const char FMT_1000[] = "(\" WARNING: TOO MANY VB STRUCTURES IN CASVB \")";
    LPRT = LPTALL;
    if (MITER > 1) LPRT = 0;
    DW = 0.0e0;
    sub(FLAG, 4, 11).assign(lit("LENHANCE"));
    GETIOUNIT(lit("IOENGI  "), IOENGI);
    LOCTOR(IOENGI, FLAG.p, lv<i64>(11), IOK, lv<i64>(0));
    if (IOK == 1) {
        {
            In ior_(IOENGI, nullptr, nullptr);
            ior_ >> I_;
        }
    }
    SETCASVB(MELE, MSPIN, NSTR, NPHI.ptr(), MLORBIT, MGRP, LPRT);
    if (NSTR > 10000) {
        {
            Out iow_(IOUTVB, FMT_1000, nullptr);
        }
    }
    ISTRUC(MGRP + 1) = ISTRUC(MGRP) + NSTR;
    for (I_ = 1; I_ <= NSTR; ++I_) {
        CSTR(I_) = CSTRUC(ISTRUC(MGRP) + I_);
    }
    if (MITER <= 1 || LASTITER == 1 || DW > 0.0e0) {
        LOCANVBO(MLORBIT, WBASIS.ptr());
        RESONA(MELE, MSPIN, NBASIS, MLORBIT, NSTR, CSTR.ptr(), NPHI.ptr(), WBASIS.ptr(), DMP.ptr(), DMLOC.ptr(), GD2.ptr(), MWK, FLAG, lv<i64>(0), MGRP, MITER);
    }
    MITER2 = MITER;
    if (MITER <= 1) MITER2 = -2;
    RESONA(MELE, MSPIN, NBASIS, MLORBIT, NSTR, CSTR.ptr(), NPHI.ptr(), WBASIS.ptr(), DMP.ptr(), DMLOC.ptr(), GD2.ptr(), MWK, FLAG, LASTITER, MGRP, MITER2);
    STRSYM(CSTR.ptr(), NSTR, FLAG);
    for (I_ = 1; I_ <= NSTR; ++I_) {
        CSTRUC(ISTRUC(MGRP) + I_) = CSTR(I_);
    }
    return;
}

void SCVBSCF(i64& __restrict__ NBASIS, i64& __restrict__ MLORBIT, i64& __restrict__ MWIN, i64& __restrict__ MELE, i64& __restrict__ MSPIN, i64& __restrict__ MWK, double* __restrict__ WBASIS_p, double* __restrict__ DMP_p, double* __restrict__ DMLOC_p, double* __restrict__ GD2_p, i64& __restrict__ MITER, i64& __restrict__ MGRP, FStr FLAG, i64& __restrict__ LASTITER) {
    constexpr i64 MAXNOB = 200;
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    FArr<double, 1> CSTR(cb_VBSTR.CSTR, 10000);
    FArr<i64, 1> NPHI(cb_VBSTR.NPHI, 100000L);
    i64& NSTR = cb_VBSTR.NSTR;
    double& EPS = cb_VBCTL.EPS;
    i64& MAXIT = cb_VBCTL.MAXIT;
    i64& NOPT = cb_VBCTL.NOPT;
    i64& IHESS = cb_VBCTL.IHESS;
    i64& NEWTON = cb_VBCTL.NEWTON;
    FArr<i64, 1> NOB(cb_VBCTL.NOB, MAXNOB);
    FArr<i64, 1> NVBI(cb_VBCTL.NVBI, 5000);
    FArr<double, 1> CSTRUC(cb_CSTRUC.CSTRUC, 5000);
    FArr<i64, 1> ISTRUC(cb_CSTRUC.ISTRUC, 100);
    FArr<double, 1> WBASIS(WBASIS_p, Dim(1, 0));
    FArr<double, 1> DMP(DMP_p, Dim(1, 0));
    FArr<double, 1> DMLOC(DMLOC_p, Dim(1, 0));
    FArr<double, 1> GD2(GD2_p, Dim(1, 0));
    i64 LPRT{};
    i64 I_{};
    double CTLVAL{};
    i64 INTVAL{};
    i64 LCIONLY{};
    LPRT = 1;
    if (MITER > 1) LPRT = 0;
    if (MLORBIT >= MAXNOB) {
        {
            Out iow_(IOUTVB, lit("(\" IN SCVBSCF\")"), nullptr);
        }
        SIZEABT(MLORBIT, lv<i64>(MAXNOB), lit("VBOS IN GRP "), lit("MAXNOB"), IOUTVB, lv<lgc>(1));
    }
    SETSCVB(MELE, MSPIN, NSTR, NPHI.ptr(), NOB.ptr(), EPS, MAXIT, NEWTON, NOPT, MLORBIT, MGRP, FLAG, LPRT);
    ISTRUC(MGRP + 1) = ISTRUC(MGRP) + NSTR;
    for (I_ = 1; I_ <= NSTR; ++I_) {
        CSTR(I_) = CSTRUC(ISTRUC(MGRP) + I_);
    }
    GETCTLVAL(lit("LCIONLY   "), CTLVAL, INTVAL);
    LCIONLY = INTVAL;
    if (MITER <= 1) {
        RESONA(MELE, MSPIN, NBASIS, MLORBIT, NSTR, CSTR.ptr(), NPHI.ptr(), WBASIS.ptr(), DMP.ptr(), DMLOC.ptr(), GD2.ptr(), MWK, FLAG, LASTITER, MGRP, MITER);
    }
    if (LCIONLY != 1) {
        VBSCF(MELE, MSPIN, NBASIS, MLORBIT, MWIN, WBASIS.ptr(), DMP.ptr(), DMLOC.ptr(), GD2.ptr(), MWK, MGRP, FLAG, MITER, LASTITER);
    } else {
        RESONA(MELE, MSPIN, NBASIS, MLORBIT, NSTR, CSTR.ptr(), NPHI.ptr(), WBASIS.ptr(), DMP.ptr(), DMLOC.ptr(), GD2.ptr(), MWK, FLAG, LASTITER, MGRP, MITER);
    }
    for (I_ = 1; I_ <= NSTR; ++I_) {
        CSTRUC(ISTRUC(MGRP) + I_) = CSTR(I_);
    }
    return;
}

void RVBSCF(i64& __restrict__ NBASIS, i64& __restrict__ MLORBIT, i64& __restrict__ MWIN, i64& __restrict__ MELE, i64& __restrict__ MSPIN, i64& __restrict__ MWK, double* __restrict__ WBASIS_p, double* __restrict__ DMP_p, double* __restrict__ DMLOC_p, double* __restrict__ GD2_p, i64& __restrict__ MITER, i64& __restrict__ MGRP, FStr FLAG, i64& __restrict__ LPTALL, i64& __restrict__ LASTITER) {
    constexpr i64 MAXNOB = 200;
    FArr<double, 1> CSTR(cb_VBSTR.CSTR, 10000);
    FArr<i64, 1> NPHI(cb_VBSTR.NPHI, 100000L);
    i64& NSTR = cb_VBSTR.NSTR;
    double& EPS = cb_VBCTL.EPS;
    i64& MAXIT = cb_VBCTL.MAXIT;
    i64& NOPT = cb_VBCTL.NOPT;
    i64& IHESS = cb_VBCTL.IHESS;
    i64& NEWTON = cb_VBCTL.NEWTON;
    FArr<i64, 1> NOB(cb_VBCTL.NOB, MAXNOB);
    FArr<i64, 1> NVBI(cb_VBCTL.NVBI, 5000);
    FArr<double, 1> CSTRUC(cb_CSTRUC.CSTRUC, 5000);
    FArr<i64, 1> ISTRUC(cb_CSTRUC.ISTRUC, 100);
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    FArr<double, 1> WBASIS(WBASIS_p, Dim(1, 0));
    FArr<double, 1> DMP(DMP_p, Dim(1, 0));
    FArr<double, 1> DMLOC(DMLOC_p, Dim(1, 0));
    FArr<double, 1> GD2(GD2_p, Dim(1, 0));
    i64 INO_s[20];
    FArr<i64, 1> INO(INO_s, 20);
    i64 ISN_s[20];
    FArr<i64, 1> ISN(ISN_s, 20);
    i64 NION{};
    i64 IOENGI{};
    i64 IOK{};
    i64 I_{};
    i64 IOKK{};
    double CTLVAL{};
    i64 INTVAL{};
    i64 LCIONLY{};
    static const char FMT_1000[] = "(' CALCULATE INITIAL STRUCTURE COEFFICIENTS')";
    IOCtl io_;
    if (MLORBIT >= MAXNOB) {
        {
            Out iow_(IOUTVB, lit("(\" IN RVBSCF\")"), nullptr);
        }
        SIZEABT(MLORBIT, lv<i64>(MAXNOB), lit("VBOS IN GRP "), lit("MAXNOB"), IOUTVB, lv<lgc>(1));
    }
    NION = 0;
    GETIOUNIT(lit("IOENGI  "), IOENGI);
    sub(FLAG, 4, 11).assign(lit("IONICITY"));
    LOCTOR(IOENGI, FLAG.p, lv<i64>(11), IOK, lv<i64>(0));
    if (IOK == 1) {
        io_ = IOCtl();
        {
            In ior_(IOENGI, nullptr, &io_);
            ior_ >> NION;
        }
        if (io_.end) goto L100;
        if (io_.err) goto L100;
        io_ = IOCtl();
        {
            In ior_(IOENGI, nullptr, &io_);
            { i64 hi76_ = NION;
            for (I_ = 1; I_ <= hi76_; ++I_) {
                ior_ >> INO(I_);
            }
            }
        }
        if (io_.err) goto L100;
        for (I_ = 1; I_ <= NION; ++I_) {
            ISN(I_) = MELE - 2 * INO(I_);
        }
    } else {
        sub(FLAG, 4, 12).assign(lit("SENIORITY"));
        LOCTOR(IOENGI, FLAG.p, lv<i64>(12), IOKK, lv<i64>(0));
        if (IOKK == 1) {
            io_ = IOCtl();
            {
                In ior_(IOENGI, nullptr, &io_);
                ior_ >> NION;
            }
            if (io_.end) goto L100;
            if (io_.err) goto L100;
            io_ = IOCtl();
            {
                In ior_(IOENGI, nullptr, &io_);
                { i64 hi77_ = NION;
                for (I_ = 1; I_ <= hi77_; ++I_) {
                    ior_ >> ISN(I_);
                }
                }
            }
            if (io_.err) goto L100;
            for (I_ = 1; I_ <= NION; ++I_) {
                INO(I_) = (MELE - ISN(I_)) / 2;
            }
        }
    }
    if (NION != 0) {
        SETION(MELE, NSTR, NPHI.ptr(), NOB.ptr(), EPS, MAXIT, NEWTON, NOPT, MLORBIT, MITER, MGRP, FLAG, NION, INO.ptr());
    } else {
        SETVB(MELE, NSTR, NPHI.ptr(), NOB.ptr(), EPS, MAXIT, NEWTON, NOPT, MLORBIT, MITER, MGRP, FLAG);
    }
    ISTRUC(MGRP + 1) = ISTRUC(MGRP) + NSTR;
    for (I_ = 1; I_ <= NSTR; ++I_) {
        CSTR(I_) = CSTRUC(ISTRUC(MGRP) + I_);
    }
    GETCTLVAL(lit("LCIONLY   "), CTLVAL, INTVAL);
    LCIONLY = INTVAL;
    if (MELE == 2 * MLORBIT) {
        CSTRUC(ISTRUC(MGRP) + 1) = 1.0e0;
        LHFSCF(MELE, NBASIS, MLORBIT, MWIN, WBASIS.ptr(), DMP.ptr(), DMLOC.ptr(), GD2.ptr(), MWK, MGRP, FLAG, MITER, LASTITER);
        return;
    }
    if (MITER <= 1) {
        if (LPTALL == 1 && NSTR > 1) {
            {
                Out iow_(IOUTVB, FMT_1000, nullptr);
            }
        }
        RESONA(MELE, MSPIN, NBASIS, MLORBIT, NSTR, CSTR.ptr(), NPHI.ptr(), WBASIS.ptr(), DMP.ptr(), DMLOC.ptr(), GD2.ptr(), MWK, FLAG, lv<i64>(0), MGRP, MITER);
    }
    if (LCIONLY != 1) {
        VBSCF(MELE, MSPIN, NBASIS, MLORBIT, MWIN, WBASIS.ptr(), DMP.ptr(), DMLOC.ptr(), GD2.ptr(), MWK, MGRP, FLAG, MITER, LASTITER);
    } else {
        RESONA(MELE, MSPIN, NBASIS, MLORBIT, NSTR, CSTR.ptr(), NPHI.ptr(), WBASIS.ptr(), DMP.ptr(), DMLOC.ptr(), GD2.ptr(), MWK, FLAG, LASTITER, MGRP, MITER);
    }
    for (I_ = 1; I_ <= NSTR; ++I_) {
        CSTRUC(ISTRUC(MGRP) + I_) = CSTR(I_);
    }
    return;
    L100:;
    ABORT0(lit("IONICITY02"));
}

void RESONA(i64& __restrict__ N, i64& __restrict__ NS, i64& __restrict__ MT, i64& __restrict__ NORT, i64& __restrict__ NSTR, double* __restrict__ CSTR_p, i64* __restrict__ NPHI_p, double* __restrict__ WBASIS_p, double* __restrict__ DMP_p, double* __restrict__ DM1_p, double* __restrict__ DM2_p, i64& __restrict__ MW, FStr FLAG, i64& __restrict__ LASTITER, i64& __restrict__ MGRP, i64& __restrict__ MITER) {
    FArr<double, 1> CSTR(CSTR_p, Dim(1, 0));
    FArr<i64, 1> NPHI(NPHI_p, Dim(1, 0));
    FArr<double, 1> WBASIS(WBASIS_p, Dim(1, 0));
    FArr<double, 1> DMP(DMP_p, Dim(1, 0));
    FArr<double, 1> DM1(DM1_p, Dim(1, 0));
    FArr<double, 1> DM2(DM2_p, Dim(1, 0));
    i64 IOTEMPA{};
    i64 IOTEMPB{};
    i64 LBUFF{};
    i64 MTX{};
    i64 NSTRSQ{};
    i64 MSQ{};
    i64 MXSQ{};
    i64 MMS{};
    i64 MMH{};
    i64 MM1{};
    i64 MM2{};
    i64 MM3{};
    i64 NORTSQ{};
    i64 NGSQ{};
    i64 NNS{};
    i64 NNH{};
    i64 NNG{};
    i64 NNSS{};
    i64 NVBS{};
    i64 NVBH{};
    i64 NNWK{};
    i64 NREM{};
    i64 IVBO2E{};
    i64 I_{};
    i64 IHFPO{};
    double E0{};
    double F2{};
    i64 ISPDEN{};
    double CTLVAL{};
    i64 IOENGI{};
    i64 IOK{};
    i64 NSQ{};
    i64 NADDS{};
    i64 NADDD{};
    i64 NADDAD{};
    i64 NWK{};
    GETIOUNIT(lit("IOTEMPA "), IOTEMPA);
    GETIOUNIT(lit("IOTEMPB "), IOTEMPB);
    LBUFF = 4095;
    MTX = MT;
    if (NORT > MT) MTX = NORT;
    NSTRSQ = NSTR * (NSTR + 1) / 2;
    MSQ = MT * (MT + 1) / 2;
    MXSQ = MTX * (MTX + 1) / 2;
    MMS = 1;
    MMH = MMS + MXSQ;
    MM1 = MMH + MXSQ;
    MM2 = MM1 + MTX * MTX;
    MM3 = MM2 + MTX * MTX * (MTX + 1) / 2;
    NORTSQ = NORT * (NORT + 1) / 2;
    NGSQ = NORTSQ * (NORTSQ + 1) / 2;
    NNS = 1;
    NNH = NNS + NORTSQ;
    NNG = NNH + NORTSQ;
    NNSS = NNG + NGSQ;
    NVBS = NNSS + N * NORT;
    NVBH = NVBS + NSTRSQ;
    NNWK = NVBH + NSTRSQ;
    NREM = MW - NNWK + 1;
    SETIND(MTX, MTX);
    if (MM3 + MSQ > MW || NNWK + 4 * f_pow(NSTR, 2) > MW) ABORT0(lit("RESONA01  "));
    GETIOUNIT(lit("IVBO2E  "), IVBO2E);
    {
        // One-electron transformation work: overlap, Hamiltonian, orbital matrices and the density.
        std::vector<double> transform_work(static_cast<size_t>(MM3 - 1 + MSQ));
        FArr<double, 1> W(transform_work.data(), Dim(1, 0));
        READ1E(&W(MMS), &W(MMH));
        for (I_ = 1; I_ <= MSQ; ++I_) {
            W(MM3 - 1 + I_) = DMP(I_);
        }
        f_rewind(IVBO2E);
        IHFPO = 1;
        TRAN1E(MT, NORT, &W(MMS), &W(MMH), WBASIS.ptr(), &W(MM1), &W(MM2), &W(MM3), IHFPO, IVBO2E);
    }
    TRANP2E(MT, NORT, lv<i64>(0), WBASIS.ptr(), MW, LBUFF, IOTEMPA, IOTEMPB);
    {
        vb2000::PaddedArray overlap(static_cast<size_t>(NORTSQ));
        vb2000::PaddedArray hamiltonian(static_cast<size_t>(NORTSQ));
        vb2000::PaddedArray integral_storage(static_cast<size_t>(NGSQ));
        double* integrals = integral_storage.data();
        std::vector<double> structure_overlap(static_cast<size_t>(NSTRSQ));
        std::vector<double> structure_hamiltonian(static_cast<size_t>(NSTRSQ));
        std::vector<double> overlap_scratch(static_cast<size_t>(N * NORT));
        SHREAD(overlap.data(), hamiltonian.data(), NORTSQ, IVBO2E);
        GREAD(integrals, NGSQ, LBUFF, IVBO2E);
        if ((MITER <= 1 || LASTITER == 1) && (MITER != -2)) MPRINT2(NORT, overlap.data(), lv<i64>(1), MGRP);
        VBMATR(N, NS, NORT, NSTR, NPHI.ptr(), CSTR.ptr(), overlap.data(), hamiltonian.data(), integrals, structure_overlap.data(), structure_hamiltonian.data(), DM1.ptr(), DM2.ptr(), overlap_scratch.data(), E0, NREM);
        RVB(NSTR, CSTR.ptr(), structure_overlap.data(), structure_hamiltonian.data(), NREM, F2, FLAG, LASTITER, MGRP);
    }
    ISPDEN = 0;
    GETCTLVAL(lit("SPINDEN   "), CTLVAL, ISPDEN);
    GETIOUNIT(lit("IOENGI  "), IOENGI);
    LOCTOR(IOENGI, lit("$SPDEN").p, lv<i64>(6), IOK, lv<i64>(0));
    if (IOK == 1) ISPDEN = 1;
    if (LASTITER == 1 && NS > 0 && ISPDEN == 1) {
        NSQ = NORT * (NORT + 1) / 2;
        const i64 work_size = std::max(NORT * MT, MT * (MT + 1));
        NWK = 1 + 2 * NSQ + MSQ;
        if (NWK - 1 + work_size > MW) ABORT0(lit("RESONA01  "));
        std::vector<double> spin_overlap(static_cast<size_t>(NSQ));
        std::vector<double> spin_density(static_cast<size_t>(NSQ));
        std::vector<double> atom_density(static_cast<size_t>(MSQ));
        std::vector<double> spin_work(static_cast<size_t>(work_size));
        SHREAD(spin_overlap.data(), spin_density.data(), NORTSQ, IVBO2E);
        SPDEN(N, NS, NSTR, spin_overlap.data(), NORT, NPHI.ptr(), CSTR.ptr(), spin_density.data());
        MATRAN1(NORT, MT, WBASIS.ptr(), spin_work.data(), spin_density.data(), atom_density.data());
        SPDATM(atom_density.data(), spin_work.data());
    }
    return;
}

void PROJHF(i64& __restrict__ M, i64& __restrict__ NCORE, i64& __restrict__ NCV, i64& __restrict__ MESUB, i64& __restrict__ MSSUB, i64& __restrict__ MWK, double* __restrict__ WBASIS_p, double* __restrict__ DMP_p, double* __restrict__ GD1_p, i64& __restrict__ MITER, i64& __restrict__ MGRP) {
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
    FArr<double, 1> CSTRUC(cb_CSTRUC.CSTRUC, 5000);
    FArr<i64, 1> ISTRUC(cb_CSTRUC.ISTRUC, 100);
    FArr<double, 2> WBASIS(WBASIS_p, M, Dim(1, 0));
    FArr<double, 1> DMP(DMP_p, Dim(1, 0));
    std::vector<double> scratch;
    FArr<double, 1> W;
    FArr<double, 1> GD1(GD1_p, Dim(1, 0));
    char FKFILE_s[20];
    FStr FKFILE(FKFILE_s, 20);
    FKFILE.fill();
    double E_s[5000];
    FArr<double, 1> E(E_s, 5000);
    static double PGM_s[50000];
    FArr<double, 1> PGM(PGM_s, 50000L);
    double EPS{};
    i64 NE{};
    i64 ITER{};
    i64 ITMAX{};
    double DAMP{};
    i64 MSQ{};
    i64 MMS{};
    i64 MMH{};
    i64 MMD{};
    i64 MMF{};
    i64 MMG{};
    i64 MCVS{};
    i64 MCVH{};
    i64 MCVF{};
    i64 MCVD{};
    i64 MWRK{};
    i64 MCVV{};
    i64 MCVWRK{};
    i64 MMS1{};
    i64 MMH1{};
    i64 MMD1{};
    i64 MMF1{};
    i64 MMG1{};
    i64 MCVS1{};
    i64 MCVH1{};
    i64 MCVF1{};
    i64 MCVD1{};
    i64 MWRK1{};
    i64 MCVV1{};
    i64 MCVWRK1{};
    i64 MFKOLD1{};
    i64 IOTEMP{};
    i64 IOENGI{};
    i64 IOK{};
    i64 I_{};
    i64 J{};
    i64 JJ{};
    i64 K{};
    i64 JK{};
    i64 IJ{};
    double CMAX{};
    i64 II{};
    i64 IMCVV1{};
    double ENERGY{};
    i64 NPMVIR{};
    double CSPLIT{};
    i64 LPTALLX{};
    IOCtl io_;
    ISTRUC(MGRP + 1) = ISTRUC(MGRP) + 1;
    CSTRUC(ISTRUC(MGRP) + 1) = 1.0e0;
    if (NCORE == 0 || (MITER == 1 && MGRP == 1) || LFROZN == 1) return;
    EPS = 1.0e-4;
    NE = NCORE * 2;
    ITER = 0;
    ITMAX = 30;
    DAMP = 0.0e0;
    FKFILE.assign(cat(sub(FSTR, 1, LENFIL), lit(".FKT")));
    if (NE != MESUB || MSSUB != 0) ABORT0(lit("PROJHF01  "));
    MSQ = M * (M + 1) / 2;
    MMS = 1;
    MMH = MMS + MSQ;
    MMD = MMH + MSQ;
    MMF = MMD + MSQ;
    MMG = MMF + MSQ;
    MCVS = MMG;
    MCVH = MCVS + NCV * NCV;
    MCVF = MCVH + NCV * NCV;
    MCVD = MCVF + NCV * NCV;
    MWRK = MCVD + NCV * NCV;
    MCVV = MCVD + NCV * NCV;
    MCVWRK = MCVV + NCV * NCV;
    MMS1 = 0;
    MMH1 = MMS1 + MSQ;
    MMD1 = MMH1 + MSQ;
    MMF1 = MMD1 + MSQ;
    MMG1 = MMF1 + MSQ;
    MCVS1 = MMG1;
    MCVH1 = MCVS1 + NCV * NCV;
    MCVF1 = MCVH1 + NCV * NCV;
    MCVD1 = MCVF1 + NCV * NCV;
    MWRK1 = MCVD1 + NCV * NCV;
    MCVV1 = MCVD1 + NCV * NCV;
    MCVWRK1 = MCVV1 + NCV * NCV;
    MFKOLD1 = MCVWRK1;
    if (MCVWRK > MWK || MCVWRK1 > MWK) ABORT0(lit("PROJHF02  "));
    {
        // Core matrices and eigenproblem work, damping Fock matrix, and the localization work matrix.
        const i64 transform_end = MWRK - 1 + M * NCV;
        const i64 eigen_end = MCVWRK - 1 + std::max({M * NCV, NCV * (NCV + 1) / 2 + 8 * NCV, MSQ});
        const i64 localization_end = MMH - 1 + M * M;
        scratch.assign(static_cast<size_t>(std::max({transform_end, eigen_end, localization_end}) + 1), 0.0);
        W = FArr<double, 1>(scratch.data(), Dim(1, 0));
    }
    GETIOUNIT(lit("IOTEMP  "), IOTEMP);
    GETIOUNIT(lit("IOENGI  "), IOENGI);
    LOCTOR(IOENGI, lit("$HFCOREDAMP").p, lv<i64>(11), IOK, lv<i64>(0));
    if (IOK >= 1) {
        {
            In ior_(IOENGI, nullptr, nullptr);
            ior_ >> DAMP;
        }
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit(" CORE-HARTREE-FOCK DAMPING FACTOR = ");
            iow_ << DAMP;
        }
        io_ = IOCtl();
        f_open(IOTEMP, OpenSpec().file(FKFILE).status(lit("UNKNOWN")).form(lit("UNFORMATTED")), &io_);
        if (io_.err) goto L111;
    }
    goto L100;
    L111:;
    {
        Out iow_(IOUTVB, nullptr, nullptr);
        iow_ << lit("NO FILE OPEN");
    }
    L100:;
    ITER = ITER + 1;
    READ1E(&W(MMS), &W(MMH));
    for (I_ = 1; I_ <= MSQ; ++I_) {
        W(MMD1 + I_) = DMP(I_);
    }
    for (I_ = 1; I_ <= NCORE; ++I_) {
        for (J = 1; J <= M; ++J) {
            JJ = J * (J - 1) / 2;
            for (K = 1; K <= J; ++K) {
                JK = JJ + K;
                W(MMD1 + JK) = W(MMD1 + JK) + 2.0e0 * WBASIS(J, I_) * WBASIS(K, I_);
            }
        }
    }
    FKENGI(&W(MMF), &W(MMD), M, lv<i64>(1));
    for (I_ = 1; I_ <= MSQ; ++I_) {
        W(MMF1 + I_) = W(MMF1 + I_) + W(MMH1 + I_);
    }
    if (ITER > 1 && DAMP > 0.0e0) {
        f_rewind(IOTEMP);
        {
            UIn ior_(IOTEMP, -1, nullptr);
            { i64 hi78_ = MSQ;
            for (I_ = 1; I_ <= hi78_; ++I_) {
                ior_ >> W(MFKOLD1 + I_);
            }
            }
        }
        for (I_ = 1; I_ <= MSQ; ++I_) {
            W(MMF1 + I_) = (1.0e0 - DAMP) * W(MMF1 + I_) + DAMP * W(MFKOLD1 + I_);
        }
    }
    if (DAMP > 0.0e0) {
        f_rewind(IOTEMP);
        {
            UOut iow_(IOTEMP, -1, nullptr);
            { i64 hi79_ = MSQ;
            for (I_ = 1; I_ <= hi79_; ++I_) {
                iow_ << W(MMF1 + I_);
            }
            }
        }
    }
    MATRAN(M, NCV, WBASIS.ptr(), &W(MWRK), &W(MMF), &W(MCVF));
    MATRAN(M, NCV, WBASIS.ptr(), &W(MWRK), &W(MMH), &W(MCVH));
    MATRAN(M, NCV, WBASIS.ptr(), &W(MWRK), &W(MMS), &W(MCVS));
    IJ = 0;
    for (I_ = 1; I_ <= NCV; ++I_) {
        for (J = 1; J <= NCV; ++J) {
            IJ = IJ + 1;
            W(MWRK1 + IJ) = W(MCVF1 + IJ00(I_, J));
        }
    }
    for (I_ = 1; I_ <= NCV * NCV; ++I_) {
        W(MCVF1 + I_) = W(MWRK1 + I_);
    }
    IJ = 0;
    for (I_ = 1; I_ <= NCV; ++I_) {
        for (J = 1; J <= NCV; ++J) {
            IJ = IJ + 1;
            W(MWRK1 + IJ) = W(MCVH1 + IJ00(I_, J));
        }
    }
    for (I_ = 1; I_ <= NCV * NCV; ++I_) {
        W(MCVH1 + I_) = W(MWRK1 + I_);
    }
    IJ = 0;
    for (I_ = 1; I_ <= NCV; ++I_) {
        for (J = 1; J <= NCV; ++J) {
            IJ = IJ + 1;
            W(MWRK1 + IJ) = W(MCVS1 + IJ00(I_, J));
        }
    }
    for (I_ = 1; I_ <= NCV * NCV; ++I_) {
        W(MCVS1 + I_) = W(MWRK1 + I_);
    }
    EG(NCV, &W(MCVF), &W(MCVS), E.ptr(), &W(MCVV), &W(MCVWRK));
    CMAX = 0.0e0;
    IJ = 0;
    for (I_ = 1; I_ <= NCORE; ++I_) {
        II = (I_ - 1) * NCV;
        for (J = NCORE + 1; J <= NCV; ++J) {
            IJ = II + J;
            if (f_abs(W(MCVV1 + IJ)) > CMAX) CMAX = f_abs(W(MCVV1 + IJ));
        }
    }
    for (I_ = 1; I_ <= NCV * NCV; ++I_) {
        W(MCVD1 + I_) = 0.0e0;
    }
    for (I_ = 1; I_ <= NCORE; ++I_) {
        IMCVV1 = MCVV1 + (I_ - 1) * NCV;
        for (J = 1; J <= NCV; ++J) {
            JJ = (J - 1) * NCV;
            for (K = 1; K <= NCV; ++K) {
                JK = JJ + K;
                W(MCVD1 + JK) = W(MCVD1 + JK) + 2.0e0 * W(IMCVV1 + J) * W(IMCVV1 + K);
            }
        }
    }
    ENERGY = 0.0e0;
    for (I_ = 1; I_ <= NCV * NCV; ++I_) {
        ENERGY = ENERGY + W(MCVD1 + I_) * (W(MCVH1 + I_) + W(MCVF1 + I_));
    }
    ENERGY = ENERGY * 0.5e0;
    MATMUL2(M, NCV, NCV, WBASIS.ptr(), &W(MCVV), &W(MCVWRK));
    IJ = 0;
    for (I_ = 1; I_ <= NCV; ++I_) {
        for (J = 1; J <= M; ++J) {
            IJ = IJ + 1;
            WBASIS(J, I_) = W(MCVWRK1 + IJ);
        }
    }
    if (ITER >= ITMAX && CMAX > EPS && DAMP < 0.0001e0) {
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit(" CORE-HARTREE-FOCK UNCONVERGED AFTER");
            iow_ << ITER;
            iow_ << lit("ITERATIONS");
        }
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit(" CMAX =");
            iow_ << CMAX;
        }
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit(" PLEASE TRY TO USE A DAMPING FACTOR BY ADDING TWO ");
        }
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit(" LINES IN YOUR INPUT LIKE:");
        }
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit(" $HFCOREDAMP");
        }
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit(" 0.3");
        }
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit("  ");
        }
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit(" WHERE THE DAMPING FACTOR CAN BE A VALUE 0-0.8 ");
        }
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit(" 0: NO DAMPING. 0.8 VERY STRONG DAMPING, SLOW CONV.");
        }
        goto L200;
    }
    if (CMAX > EPS) goto L100;
    L200:;
    MWRK = MMH;
    READ1E(&W(MMS), &W(MWRK));
    NPMVIR = NCORE * NATOM + 1;
    CSPLIT = 0.15e0;
    GETIOUNIT(lit("IOENGI  "), IOENGI);
    LOCTOR(IOENGI, lit("$SPLITRATIO").p, lv<i64>(11), IOK, lv<i64>(0));
    if (IOK >= 1) {
        {
            In ior_(IOENGI, nullptr, nullptr);
            ior_ >> CSPLIT;
        }
    }
    LPTALLX = 0;
    LOCAPM(M, NCORE, NATOM, NATBAS.ptr(), W.ptr(), &W(MWRK), WBASIS.ptr(), PGM.ptr(), E.ptr(), lv<i64>(0), LPTALLX, BFLABE.ptr(), CSPLIT, lv<i64>(0));
    if (NVIR > 0) {
        LOCAPM(M, NVIR, NATOM, NATBAS.ptr(), W.ptr(), &W(MWRK), &WBASIS(1, NCORE + 1), &PGM(NPMVIR), &E(NCORE + 1), lv<i64>(1), LPTALL, BFLABE.ptr(), CSPLIT, lv<i64>(0));
    }
    for (I_ = 1; I_ <= NCORE * (NCORE + 1) / 2; ++I_) {
        GD1(I_) = 0.0e0;
    }
    for (K = 1; K <= NCORE; ++K) {
        GD1(K * (K + 1) / 2) = 2.0e0;
    }
    if (DAMP > 0.0e0) f_close(IOTEMP, FStr());
    return;
}
