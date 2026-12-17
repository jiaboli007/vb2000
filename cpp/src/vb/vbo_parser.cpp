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

// VB orbital (VBO) parsing, generation and directions
// Translated from vb2000.f by tools/f2cpp (direct translation, Fortran names and
// semantics preserved).  Routines: VBOPARSER, SIGNRD, COEFRD, SRCHVBOFLAG, VBOCRD, RNUMRD, LPIVBO, TRNV2V, SCANVBO, VBOLIB, VBOCODE, VBOGEN, AVBOGEN, FINDBPT, ATOMDIS, LMOATMLIST, INIMOLTOPOL, SIGMADIR, PIBDIR, LPDIR, FINDLPDIR, LOCXYZ, ATOMPIDIR, XPROD, DOTPROD, VECNORM, VECINV, VECAD, LOOKPIVBO, LOOKSIGMA, LOOKPI, LOOKLP, LOCTOR, LOCTOR2
#include "vb2000_decl.hpp"

void VBOPARSER(FStr VBOFLAG, i64& __restrict__ LSTRING, i64& __restrict__ NTERMS, i64* __restrict__ NVBOCODE_p, double* __restrict__ CTERMS_p, i64& __restrict__ IDXVBO, i64& __restrict__ IERR) {
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    FArr<i64, 2> NVBOCODE(NVBOCODE_p, 5, Dim(1, 0));
    FArr<double, 1> CTERMS(CTERMS_p, Dim(1, 0));
    i64 ICURSOR{};
    double TSIGN{};
    i64 ISTEM{};
    double RNUM{};
    i64 INTCODE{};
    double COEFF{};
    i64 IBDIDX{};
    i64 IBTYPE{};
    i64 IBORDE{};
    i64 NATOM1{};
    i64 NATOM2{};
    ICURSOR = 1;
    TSIGN = 0.0e0;
    NTERMS = 0;
    ISTEM = 1;
    L100:;
    SIGNRD(VBOFLAG.p, LSTRING, ICURSOR, TSIGN, IERR);
    COEFRD(VBOFLAG.p, RNUM, ICURSOR, LSTRING, INTCODE, IERR);
    if (IERR == 1 && NTERMS > 0) goto L200;
    if (IERR == 1) {
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit("ERROR POSITION = ");
            iow_ << ICURSOR;
            iow_ << lit(" IN THE VBO CODE:");
        }
        {
            Out iow_(IOUTVB, lit("(A80)"), nullptr);
            iow_ << VBOFLAG;
        }
        ABORT0(lit("VBOPARSER1"));
    } else {
        if (INTCODE < 0) RNUM = 1.0e0;
    }
    COEFF = TSIGN * RNUM;
    VBOCRD(VBOFLAG.p, ICURSOR, LSTRING, &NVBOCODE(1, NTERMS + 1), IERR);
    if (IERR == 0) {
        if (NVBOCODE(3, NTERMS + 1) < 4 || NVBOCODE(3, NTERMS + 1) == 8) {
            NTERMS = NTERMS + 1;
            if (ISTEM == 1) {
                IDXVBO = IDXVBO + 1;
                ISTEM = 0;
            }
            NVBOCODE(5, NTERMS) = IDXVBO;
            CTERMS(NTERMS) = COEFF;
        } else if (NVBOCODE(3, NTERMS + 1) == 4) {
            NTERMS = NTERMS + 1;
            IDXVBO = IDXVBO + 1;
            IBDIDX = NVBOCODE(4, NTERMS);
            if (IBDIDX == 1) {
                IBTYPE = 1;
                IBORDE = 1;
            } else if (IBDIDX == 2) {
                IBTYPE = 2;
                IBORDE = 1;
            } else if (IBDIDX == 3) {
                IBTYPE = 2;
                IBORDE = 2;
            }
            NATOM1 = NVBOCODE(1, NTERMS);
            NATOM2 = NVBOCODE(2, NTERMS);
            NVBOCODE(3, NTERMS) = IBTYPE;
            NVBOCODE(4, NTERMS) = IBORDE;
            NVBOCODE(5, NTERMS) = IDXVBO;
            CTERMS(NTERMS) = COEFF;
            NTERMS = NTERMS + 1;
            IDXVBO = IDXVBO + 1;
            NVBOCODE(1, NTERMS) = NATOM2;
            NVBOCODE(2, NTERMS) = NATOM1;
            NVBOCODE(3, NTERMS) = IBTYPE;
            NVBOCODE(4, NTERMS) = IBORDE;
            NVBOCODE(5, NTERMS) = IDXVBO;
            CTERMS(NTERMS) = COEFF;
        } else if (NVBOCODE(3, NTERMS + 1) == 5) {
            NTERMS = NTERMS + 1;
            IDXVBO = IDXVBO + 1;
            NATOM1 = NVBOCODE(1, NTERMS);
            NATOM2 = NVBOCODE(2, NTERMS);
            NVBOCODE(3, NTERMS) = 1;
            NVBOCODE(4, NTERMS) = 1;
            NVBOCODE(5, NTERMS) = IDXVBO;
            CTERMS(NTERMS) = COEFF;
            NTERMS = NTERMS + 1;
            IDXVBO = IDXVBO + 1;
            NVBOCODE(1, NTERMS) = NATOM2;
            NVBOCODE(2, NTERMS) = NATOM1;
            NVBOCODE(3, NTERMS) = 1;
            NVBOCODE(4, NTERMS) = 1;
            NVBOCODE(5, NTERMS) = IDXVBO;
            CTERMS(NTERMS) = COEFF;
            NTERMS = NTERMS + 1;
            IDXVBO = IDXVBO + 1;
            NVBOCODE(1, NTERMS) = NATOM1;
            NVBOCODE(2, NTERMS) = NATOM2;
            NVBOCODE(3, NTERMS) = 2;
            NVBOCODE(4, NTERMS) = 1;
            NVBOCODE(5, NTERMS) = IDXVBO;
            CTERMS(NTERMS) = COEFF;
            NTERMS = NTERMS + 1;
            IDXVBO = IDXVBO + 1;
            NVBOCODE(1, NTERMS) = NATOM2;
            NVBOCODE(2, NTERMS) = NATOM1;
            NVBOCODE(3, NTERMS) = 2;
            NVBOCODE(4, NTERMS) = 1;
            NVBOCODE(5, NTERMS) = IDXVBO;
            CTERMS(NTERMS) = COEFF;
        } else if (NVBOCODE(3, NTERMS + 1) == 6) {
            NTERMS = NTERMS + 1;
            IDXVBO = IDXVBO + 1;
            NATOM1 = NVBOCODE(1, NTERMS);
            NATOM2 = NVBOCODE(2, NTERMS);
            NVBOCODE(3, NTERMS) = 1;
            NVBOCODE(4, NTERMS) = 1;
            NVBOCODE(5, NTERMS) = IDXVBO;
            CTERMS(NTERMS) = COEFF;
            NTERMS = NTERMS + 1;
            IDXVBO = IDXVBO + 1;
            NVBOCODE(1, NTERMS) = NATOM2;
            NVBOCODE(2, NTERMS) = NATOM1;
            NVBOCODE(3, NTERMS) = 2;
            NVBOCODE(3, NTERMS) = 1;
            NVBOCODE(4, NTERMS) = 1;
            NVBOCODE(5, NTERMS) = IDXVBO;
            CTERMS(NTERMS) = COEFF;
            NTERMS = NTERMS + 1;
            IDXVBO = IDXVBO + 1;
            NVBOCODE(1, NTERMS) = NATOM1;
            NVBOCODE(2, NTERMS) = NATOM2;
            NVBOCODE(3, NTERMS) = 2;
            NVBOCODE(4, NTERMS) = 1;
            NVBOCODE(5, NTERMS) = IDXVBO;
            CTERMS(NTERMS) = COEFF;
            NTERMS = NTERMS + 1;
            IDXVBO = IDXVBO + 1;
            NVBOCODE(1, NTERMS) = NATOM2;
            NVBOCODE(2, NTERMS) = NATOM1;
            NVBOCODE(3, NTERMS) = 2;
            NVBOCODE(4, NTERMS) = 1;
            NVBOCODE(5, NTERMS) = IDXVBO;
            CTERMS(NTERMS) = COEFF;
            NTERMS = NTERMS + 1;
            IDXVBO = IDXVBO + 1;
            NVBOCODE(1, NTERMS) = NATOM1;
            NVBOCODE(2, NTERMS) = NATOM2;
            NVBOCODE(3, NTERMS) = 2;
            NVBOCODE(4, NTERMS) = 2;
            NVBOCODE(5, NTERMS) = IDXVBO;
            CTERMS(NTERMS) = COEFF;
            NTERMS = NTERMS + 1;
            IDXVBO = IDXVBO + 1;
            NVBOCODE(1, NTERMS) = NATOM2;
            NVBOCODE(2, NTERMS) = NATOM1;
            NVBOCODE(3, NTERMS) = 2;
            NVBOCODE(4, NTERMS) = 2;
            NVBOCODE(5, NTERMS) = IDXVBO;
            CTERMS(NTERMS) = COEFF;
        }
        if (NVBOCODE(3, NTERMS + 1) == 7) {
            NTERMS = NTERMS + 1;
            if (ISTEM == 1) {
                IDXVBO = IDXVBO + 1;
                ISTEM = 0;
            }
            NVBOCODE(5, NTERMS) = IDXVBO;
            CTERMS(NTERMS) = COEFF;
        } else if (NVBOCODE(3, NTERMS + 1) == 10) {
            NTERMS = NTERMS + 1;
            if (ISTEM == 1) {
                IDXVBO = IDXVBO + 1;
                ISTEM = 0;
            }
            NVBOCODE(5, NTERMS) = IDXVBO;
            CTERMS(NTERMS) = COEFF;
        } else if (NVBOCODE(3, NTERMS + 1) == 11) {
            NTERMS = NTERMS + 1;
            if (ISTEM == 1) {
                IDXVBO = IDXVBO + 1;
                ISTEM = 0;
            }
            NVBOCODE(5, NTERMS) = IDXVBO;
            CTERMS(NTERMS) = COEFF;
        }
    } else {
        goto L200;
    }
    if (ICURSOR < LSTRING && IERR == 0) goto L100;
    L200:;
    if (NTERMS > 0) IERR = 0;
    return;
}

void SIGNRD(char* VBOSTRING_p, i64& __restrict__ LENBUF, i64& __restrict__ ICURSOR, double& __restrict__ TSIGN, i64& __restrict__ IERR) {
    CArr<1> VBOSTRING(VBOSTRING_p, 1, Dim(1, 0));
    i64 ISTARTP{};
    i64 I_{};
    TSIGN = 1.0e0;
    ISTARTP = ICURSOR;
    for (I_ = ISTARTP; I_ <= LENBUF; ++I_) {
        if ((fcmp(VBOSTRING(I_), lit("+")) == 0)) {
            ICURSOR = I_ + 1;
            IERR = 0;
            return;
        }
        if ((fcmp(VBOSTRING(I_), lit("-")) == 0)) {
            ICURSOR = I_ + 1;
            IERR = 0;
            TSIGN = -1.0e0;
            return;
        }
        if ((fcmp(VBOSTRING(I_), lit("(")) == 0) || (fcmp(VBOSTRING(I_), lit("[")) == 0) || (fcmp(VBOSTRING(I_), lit("{")) == 0) || ISNUMBER(VBOSTRING(I_)) > 0) {
            ICURSOR = I_;
            IERR = 0;
            return;
        }
        if ((fcmp(VBOSTRING(I_), lit(" ")) != 0)) {
            ICURSOR = I_;
            IERR = 1;
            return;
        }
    }
    return;
}

void COEFRD(char* STRING_p, double& __restrict__ COEF, i64& __restrict__ ICURSOR, i64& __restrict__ LENBUF, i64& __restrict__ INTCODE, i64& __restrict__ IERR) {
    CArr<1> STRING(STRING_p, 1, Dim(1, 0));
    lgc ISATOM{};
    i64 ICUR{};
    double RNUMBER{};
    ISATOM = 0;
    ICUR = ICURSOR;
    RNUMRD(STRING.ptr(), RNUMBER, ICUR, LENBUF, INTCODE, IERR);
    if (IERR == 1) return;
    COEF = RNUMBER;
    if (INTCODE == -1 || INTCODE == 0) {
        ICURSOR = ICUR;
        return;
    }
    SRCHVBOFLAG(STRING.ptr(), ICUR, LENBUF, ISATOM);
    if (INTCODE == 1 && (!ISATOM)) {
        ICURSOR = ICUR;
        return;
    } else {
        INTCODE = -1;
        IERR = 0;
    }
    return;
}

void SRCHVBOFLAG(char* STRING_p, i64& __restrict__ ICUR, i64& __restrict__ LENBUF, lgc& __restrict__ ISATOM) {
    CArr<1> STRING(STRING_p, 1, Dim(1, 0));
    i64 I_{};
    ISATOM = 0;
    if ((fcmp(STRING(ICUR), lit(":")) == 0) || (fcmp(STRING(ICUR), lit("^")) == 0)) {
        ISATOM = 1;
        return;
    }
    for (I_ = ICUR; I_ <= LENBUF; ++I_) {
        if ((fcmp(STRING(I_), lit(" ")) == 0)) {
        } else if ((fcmp(STRING(I_), lit("-")) == 0) || (fcmp(STRING(I_), lit("=")) == 0) || (fcmp(STRING(I_), lit("#")) == 0)) {
            ISATOM = 1;
            return;
        } else {
            return;
        }
    }
    return;
}

void VBOCRD(char* STRING_p, i64& __restrict__ ICUR, i64& __restrict__ LENBUF, i64* __restrict__ NVBOCODE_p, i64& __restrict__ IERR) {
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    CArr<1> STRING(STRING_p, 1, Dim(1, 0));
    FArr<i64, 1> NVBOCODE(NVBOCODE_p, 5);
    char TEMP_s[8];
    FStr TEMP(TEMP_s, 8);
    TEMP.fill();
    lgc LEFTP{};
    lgc LEFTB{};
    i64 ICURSOR{};
    i64 I_{};
    double RNUMBER{};
    i64 INTCODE{};
    i64 ITEMP{};
    double X{};
    double Y{};
    double Z{};
    i64 ICURX{};
    i64 J{};
    LEFTP = 0;
    LEFTB = 0;
    IERR = 0;
    ICURSOR = ICUR;
    NVBOCODE(3) = 1;
    NVBOCODE(4) = 1;
    for (I_ = ICUR; I_ <= LENBUF - 1; ++I_) {
        if ((fcmp(STRING(I_), lit("M")) == 0) && (fcmp(STRING(I_ + 1), lit("C")) == 0)) {
            NVBOCODE(3) = 7;
            ICURSOR = I_ + 3;
            goto L11;
        }
        if ((fcmp(STRING(I_), lit("L")) == 0) && (fcmp(STRING(I_ + 1), lit("M")) == 0)) {
            NVBOCODE(3) = 7;
            ICURSOR = I_ + 4;
            goto L11;
        }
        if ((fcmp(STRING(I_), lit("A")) == 0) && (fcmp(STRING(I_ + 1), lit("O")) == 0)) {
            NVBOCODE(3) = 10;
            ICURSOR = I_ + 3;
            goto L11;
        }
        if ((fcmp(STRING(I_), lit("M")) == 0) && (fcmp(STRING(I_ + 1), lit("O")) == 0)) {
            NVBOCODE(3) = 11;
            ICURSOR = I_ + 3;
            goto L11;
        }
    }
    L11:;
    if (NVBOCODE(3) == 1) goto L111;
    ICUR = ICURSOR;
    RNUMRD(STRING.ptr(), RNUMBER, ICUR, LENBUF, INTCODE, IERR);
    if (IERR == 1) return;
    if (INTCODE != 1) {
        IERR = 1;
        return;
    }
    NVBOCODE(4) = i64(RNUMBER + 1.0e-5);
    return;
    L111:;
    for (I_ = ICUR; I_ <= LENBUF; ++I_) {
        ITEMP = ISNUMBER(STRING(I_));
        if ((fcmp(STRING(I_), lit(" ")) == 0)) {
        } else if ((fcmp(STRING(I_), lit("(")) == 0)) {
            LEFTP = 1;
            ICURSOR = I_ + 1;
            goto L110;
        } else if ((fcmp(STRING(I_), lit("[")) == 0)) {
            LEFTB = 1;
            ICURSOR = I_ + 1;
            goto L110;
        } else if (ITEMP >= 0) {
            ICURSOR = I_;
            goto L110;
        } else {
            IERR = 1;
            return;
        }
    }
    L110:;
    ICUR = ICURSOR;
    RNUMRD(STRING.ptr(), RNUMBER, ICUR, LENBUF, INTCODE, IERR);
    if (IERR == 1) return;
    if (INTCODE != 1) {
        IERR = 1;
        return;
    }
    NVBOCODE(1) = i64(RNUMBER + 1.0e-5);
    for (I_ = ICUR; I_ <= LENBUF; ++I_) {
        if ((fcmp(STRING(I_), lit(":")) == 0)) {
            NVBOCODE(2) = 0;
            NVBOCODE(3) = 3;
            ICURSOR = I_ + 1;
            goto L210;
        } else if ((fcmp(STRING(I_), lit("^")) == 0)) {
            NVBOCODE(2) = 0;
            NVBOCODE(3) = 2;
            ICURSOR = I_ + 1;
            goto L210;
        } else if ((fcmp(STRING(I_), lit("-")) == 0) && (fcmp(STRING(I_ + 1), lit(">")) == 0) && (fcmp(STRING(I_ + 2), lit("(")) == 0)) {
            NVBOCODE(3) = 9;
            ICURSOR = I_ + 3;
            goto L210;
        } else if ((fcmp(STRING(I_), lit("-")) == 0) && (fcmp(STRING(I_ + 1), lit(">")) == 0)) {
            NVBOCODE(3) = 1;
            ICURSOR = I_ + 2;
            goto L210;
        } else if ((fcmp(STRING(I_), lit("-")) == 0)) {
            NVBOCODE(3) = 4;
            ICURSOR = I_ + 1;
            goto L210;
        } else if ((fcmp(STRING(I_), lit("=")) == 0)) {
            NVBOCODE(3) = 5;
            ICURSOR = I_ + 1;
            goto L210;
        } else if ((fcmp(STRING(I_), lit("#")) == 0)) {
            NVBOCODE(3) = 6;
            ICURSOR = I_ + 1;
            goto L210;
        } else if ((fcmp(STRING(I_), lit(" ")) == 0)) {
        } else {
            IERR = 1;
            return;
        }
    }
    L210:;
    ICUR = ICURSOR;
    if (NVBOCODE(3) == 9) {
        RNUMRD(STRING.ptr(), X, ICUR, LENBUF, INTCODE, IERR);
        ICUR = ICUR + 1;
        RNUMRD(STRING.ptr(), Y, ICUR, LENBUF, INTCODE, IERR);
        ICUR = ICUR + 1;
        RNUMRD(STRING.ptr(), Z, ICUR, LENBUF, INTCODE, IERR);
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit("XYZ = ");
            iow_ << X;
            iow_ << Y;
            iow_ << Z;
        }
        return;
    }
    if (NVBOCODE(3) == 1 || NVBOCODE(3) >= 4) {
        RNUMRD(STRING.ptr(), RNUMBER, ICUR, LENBUF, INTCODE, IERR);
        if (IERR == 1) return;
        if (INTCODE != 1) {
            IERR = 1;
            return;
        }
        NVBOCODE(2) = i64(RNUMBER + 1.0e-5);
        if (RNUMBER < 0.0e0) NVBOCODE(2) = i64(RNUMBER - 1.0e-5);
        ICURSOR = ICUR;
    }
    if (NVBOCODE(3) == 1) goto L305;
    { const i64 hi158_ = LENBUF;
      for (I_ = ICUR; I_ <= hi158_; ++I_) {
        ICURSOR = I_;
        if ((fcmp(STRING(I_), lit(" ")) == 0)) {
        } else if ((fcmp(STRING(I_), lit("(")) == 0)) {
            ICURSOR = I_ + 1;
            RNUMRD(STRING.ptr(), RNUMBER, ICURSOR, LENBUF, INTCODE, IERR);
            if (IERR == 1) return;
            if (INTCODE != 1) {
                IERR = 1;
                return;
            }
            NVBOCODE(4) = i64(RNUMBER + 1.0e-5);
            ICURX = ICURSOR;
            for (J = ICURX; J <= LENBUF; ++J) {
                if ((fcmp(STRING(J), lit(" ")) == 0)) {
                } else if ((fcmp(STRING(J), lit(")")) == 0)) {
                    ICURSOR = J + 1;
                    goto L310;
                } else {
                    IERR = 1;
                    return;
                }
            }
        } else {
            ICURSOR = I_;
            goto L310;
        }
    }
    }
    L305:;
    for (I_ = ICUR; I_ <= LENBUF - 3; ++I_) {
        ICURSOR = I_;
        sub(TEMP, 1, 1).assign(STRING(I_));
        sub(TEMP, 2, 2).assign(STRING(I_ + 1));
        sub(TEMP, 3, 3).assign(STRING(I_ + 2));
        sub(TEMP, 4, 4).assign(STRING(I_ + 3));
        if ((fcmp(STRING(I_), lit(" ")) != 0)) {
            if ((fcmp(sub(TEMP, 1, 4), lit("(PI)")) == 0)) {
                NVBOCODE(3) = 8;
                ICURSOR = I_ + 4;
            }
            goto L310;
        }
    }
    L310:;
    ICUR = ICURSOR;
    if (LEFTP) {
        for (J = ICURSOR; J <= LENBUF; ++J) {
            if ((fcmp(STRING(J), lit(" ")) == 0)) {
            } else if ((fcmp(STRING(J), lit(")")) == 0)) {
                ICUR = J + 1;
                goto L410;
            } else {
                IERR = 1;
                return;
            }
        }
    } else if (LEFTB) {
        for (J = ICURSOR; J <= LENBUF; ++J) {
            if ((fcmp(STRING(J), lit(" ")) == 0)) {
            } else if ((fcmp(STRING(J), lit("]")) == 0)) {
                ICUR = J + 1;
                goto L410;
            } else {
                IERR = 1;
                return;
            }
        }
    }
    L410:;
    return;
}

void RNUMRD(char* STRING_p, double& __restrict__ RNUMBER, i64& __restrict__ ICURSOR, i64& __restrict__ LENBUF, i64& __restrict__ INTCODE, i64& __restrict__ IERR) {
    CArr<1> STRING(STRING_p, 1, Dim(1, 0));
    double DFACTOR{};
    i64 NSTARTED{};
    i64 NDECSTED{};
    i64 INTDIG{};
    i64 IDEDIG{};
    double SIGN{};
    i64 ISTART{};
    i64 I_{};
    i64 ITEMP{};
    DFACTOR = 1.0e0;
    RNUMBER = 0.0e0;
    NSTARTED = 0;
    NDECSTED = 0;
    INTCODE = -1;
    INTDIG = 0;
    IDEDIG = 0;
    IERR = 0;
    SIGN = 1.0e0;
    ISTART = ICURSOR;
    for (I_ = ISTART; I_ <= LENBUF; ++I_) {
        ITEMP = ISNUMBER(STRING(I_));
        if (NSTARTED == 0) {
            if ((fcmp(STRING(I_), lit("-")) == 0)) {
                SIGN = -1.0e0;
            } else if ((fcmp(STRING(I_), lit(" ")) == 0)) {
            } else if (ITEMP >= 0) {
                NSTARTED = 1;
                RNUMBER = double(ITEMP);
                INTCODE = 1;
                INTDIG = INTDIG + 1;
            } else if ((fcmp(STRING(I_), lit(".")) == 0)) {
                NDECSTED = 1;
                INTCODE = 0;
                NSTARTED = 1;
            } else {
                RNUMBER = SIGN * RNUMBER;
                ICURSOR = I_;
                return;
            }
        } else if (NDECSTED == 0) {
            if ((fcmp(STRING(I_), lit(" ")) == 0)) {
                ICURSOR = I_;
                return;
            } else if (ITEMP >= 0) {
                RNUMBER = RNUMBER * 1.0e1 + double(ITEMP);
                INTDIG = INTDIG + 1;
            } else if ((fcmp(STRING(I_), lit(".")) == 0)) {
                NDECSTED = 1;
                NSTARTED = 1;
                INTCODE = 0;
            } else {
                RNUMBER = SIGN * RNUMBER;
                ICURSOR = I_;
                return;
            }
        } else {
            if (ITEMP >= 0) {
                DFACTOR = DFACTOR * 0.1e0;
                RNUMBER = RNUMBER + DFACTOR * double(ITEMP);
                IDEDIG = IDEDIG + 1;
            } else if ((fcmp(STRING(I_), lit(".")) == 0)) {
                INTCODE = -1;
                ICURSOR = I_;
                IERR = 1;
                return;
            } else if (IDEDIG == 0 && INTDIG == 0) {
                ICURSOR = I_;
                INTCODE = -1;
                IERR = 1;
                return;
            } else {
                RNUMBER = SIGN * RNUMBER;
                ICURSOR = I_;
                return;
            }
        }
    }
    RNUMBER = SIGN * RNUMBER;
    ICURSOR = LENBUF;
    return;
}

void LPIVBO(double* __restrict__ V_p, i64* __restrict__ NB1ADD_p, i64& __restrict__ IOLVBO, i64* __restrict__ NBONDALIST_p, i64& __restrict__ NSUB, char* VBOLAB_p) {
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
    FArr<double, 2> V(V_p, NBASIS, Dim(1, 0));
    FArr<i64, 1> NB1ADD(NB1ADD_p, Dim(1, 0));
    FArr<i64, 2> NBONDALIST(NBONDALIST_p, 10, Dim(1, 0));
    CArr<1> VBOLAB(VBOLAB_p, 8, Dim(1, 0));
    char FLAG_s[80];
    FStr FLAG(FLAG_s, 80);
    FLAG.fill();
    char FRGAOLB_s[1200];
    CArr<1> FRGAOLB(FRGAOLB_s, 12, 100);
    char ATEMP_s[12];
    FStr ATEMP(ATEMP_s, 12);
    ATEMP.fill();
    char BTEMP_s[12];
    FStr BTEMP(BTEMP_s, 12);
    BTEMP.fill();
    i64 NPIA_s[100];
    FArr<i64, 1> NPIA(NPIA_s, 100);
    i64 NAOST_s[1000];
    FArr<i64, 1> NAOST(NAOST_s, 1000);
    double FRGORB_s[100];
    FArr<double, 1> FRGORB(FRGORB_s, 100);
    double FRGXYZ_s[60];
    FArr<double, 2> FRGXYZ(FRGXYZ_s, 3, 20);
    double PLANXYZ_s[60];
    FArr<double, 2> PLANXYZ(PLANXYZ_s, 3, 20);
    double A_s[3];
    FArr<double, 1> A(A_s, 3);
    double B_s[3];
    FArr<double, 1> B(B_s, 3);
    double RMAT_s[9];
    FArr<double, 2> RMAT(RMAT_s, 3, 3);
    double WT_s[100];
    FArr<double, 1> WT(WT_s, 100);
    double ATMPIDIR_s[60];
    FArr<double, 2> ATMPIDIR(ATMPIDIR_s, 3, 20);
    double GRPIDIR_s[3];
    FArr<double, 1> GRPIDIR(GRPIDIR_s, 3);
    double VBOLDIR_s[3];
    FArr<double, 1> VBOLDIR(VBOLDIR_s, 3);
    lgc GPIDIR{};
    lgc APIDIR_s[20];
    FArr<lgc, 1> APIDIR(APIDIR_s, 20);
    i64 IOENGI{};
    i64 I_{};
    i64 MGRP{};
    i64 IOK{};
    i64 K{};
    i64 NPIORB{};
    i64 J{};
    i64 NBONDS{};
    i64 NAT1{};
    i64 NAT2{};
    i64 NBTYPE{};
    i64 NBINDX{};
    i64 NVBJ{};
    i64 JA{};
    double TDIS{};
    i64 KA{};
    double DISJK{};
    double PROD{};
    i64 NATNUMPI{};
    i64 NAOSTJ{};
    i64 NAFRAG{};
    i64 NAOFRG{};
    i64 L{};
    IOCtl io_;
    if (IOLVBO == 0) return;
    GETIOUNIT(lit("IOENGI  "), IOENGI);
    for (I_ = 1; I_ <= 99; ++I_) {
        WT(I_) = 1.0e0;
    }
    NAOST(1) = 1;
    for (I_ = 1; I_ <= NATOM; ++I_) {
        NAOST(I_ + 1) = NAOST(I_) + NATBAS(I_);
    }
    { const i64 hi159_ = NSUB;
      for (I_ = 1; I_ <= hi159_; ++I_) {
        MGRP = I_;
        FLAG.assign(lit("$"));
        {
            Out iow_(sub(FLAG, 2, 3), lit("(I2.2)"), nullptr);
            iow_ << MGRP;
        }
        sub(FLAG, 4, 8).assign(lit("PIDIR"));
        GPIDIR = 0;
        LOCTOR(IOENGI, FLAG.p, lv<i64>(8), IOK, lv<i64>(0));
        if (IOK == 1) {
            io_ = IOCtl();
            {
                In ior_(IOENGI, nullptr, &io_);
                { i64 hi160_ = 3;
                for (K = 1; K <= hi160_; ++K) {
                    ior_ >> GRPIDIR(K);
                }
                }
            }
            if (io_.end) goto L101;
            if (io_.err) goto L101;
            GPIDIR = 1;
            goto L102;
            L101:;
            ABORT0(lit("PIDIRERR  "));
            L102:;
        }
        sub(FLAG, 4, 8).assign(lit("PIVBO"));
        LOCTOR(IOENGI, FLAG.p, lv<i64>(8), IOK, lv<i64>(0));
        if (IOK != 1) {
            goto L200;
        }
        {
            In ior_(IOENGI, nullptr, nullptr);
            ior_ >> NPIORB;
        }
        {
            In ior_(IOENGI, nullptr, nullptr);
            { i64 hi161_ = NPIORB;
            for (J = 1; J <= hi161_; ++J) {
                ior_ >> NPIA(J);
            }
            }
        }
        for (J = 1; J <= NPIORB; ++J) {
            APIDIR(J) = 0;
            NBONDS = NBONDALIST(1, NPIA(J));
            NAT1 = NPIA(J);
            NAT2 = 0;
            NBTYPE = 2;
            NBINDX = 1;
            CVBOLAB(NAT1, NAT2, NBTYPE, NBINDX, ATEMP);
            NVBJ = NB1ADD(MGRP) + J - 1;
            VBOLAB(NVBJ).assign(sub(ATEMP, 1, 8));
            ATOMPIDIR(NPIA(J), NBONDS, &NBONDALIST(2, NPIA(J)), XYZ.ptr(), APIDIR(J), &ATMPIDIR(1, J));
        }
        for (J = 1; J <= NPIORB; ++J) {
            JA = NPIA(J);
            if (!APIDIR(J)) {
                TDIS = 1.0e+04;
                for (K = 1; K <= NPIORB; ++K) {
                    KA = NPIA(K);
                    DISJK = ATOMDIS(&XYZ(1, JA), &XYZ(1, KA));
                    if (APIDIR(K) && DISJK < TDIS) {
                        ATMPIDIR(1, J) = ATMPIDIR(1, K);
                        ATMPIDIR(2, J) = ATMPIDIR(2, K);
                        ATMPIDIR(3, J) = ATMPIDIR(3, K);
                        APIDIR(J) = 1;
                    }
                }
            }
            if (GPIDIR) {
                ATMPIDIR(1, J) = GRPIDIR(1);
                ATMPIDIR(2, J) = GRPIDIR(2);
                ATMPIDIR(3, J) = GRPIDIR(3);
                APIDIR(J) = 1;
            }
            if (!APIDIR(J)) {
                {
                    Out iow_(IOUTVB, nullptr, nullptr);
                    iow_ << lit("PI-Direction needs to be specified explicitly ");
                }
                {
                    Out iow_(IOUTVB, nullptr, nullptr);
                    iow_ << lit("for this group");
                }
                {
                    Out iow_(IOUTVB, nullptr, nullptr);
                    iow_ << lit("Please see Manual for Input of Pi Orbital Direction");
                }
                ABORT0(lit("APIDIRERR "));
            }
        }
        for (J = 2; J <= NPIORB; ++J) {
            DOTPROD(&ATMPIDIR(1, J - 1), &ATMPIDIR(1, J), PROD);
            if (PROD < 0.0e0) VECINV(&ATMPIDIR(1, J));
        }
        for (J = 1; J <= NPIORB; ++J) {
            NATNUMPI = NATNUM(NPIA(J));
            NAOSTJ = NAOST(NPIA(J));
            NVBJ = NB1ADD(MGRP) + J - 1;
            NBONDS = NBONDALIST(1, NPIA(J));
            LOOKPIVBO(NATNUMPI, NBONDS, FRGXYZ.ptr(), FRGORB.ptr(), FRGAOLB.ptr(), NAFRAG, NAOFRG, IOLVBO, VBOLDIR.ptr());
            PLANXYZ(1, 1) = 0.0e0;
            PLANXYZ(2, 1) = 0.0e0;
            PLANXYZ(3, 1) = 0.0e0;
            PLANXYZ(1, 2) = ATMPIDIR(1, J);
            PLANXYZ(2, 2) = ATMPIDIR(2, J);
            PLANXYZ(3, 2) = ATMPIDIR(3, J);
            A(1) = ATMPIDIR(1, J);
            A(2) = ATMPIDIR(2, J);
            A(3) = ATMPIDIR(3, J);
            B(1) = VBOLDIR(1);
            B(2) = VBOLDIR(2);
            B(3) = VBOLDIR(3);
            PLANXYZ(1, 3) = A(2) * B(3) - A(3) * B(2);
            PLANXYZ(2, 3) = A(3) * B(1) - A(1) * B(3);
            PLANXYZ(3, 3) = A(1) * B(2) - A(2) * B(1);
            for (K = 1; K <= NBASIS; ++K) {
                V(K, NVBJ) = 0.0e0;
            }
            for (K = 1; K <= NAOFRG; ++K) {
                V(NAOSTJ + K - 1, NVBJ) = FRGORB(K);
                ATEMP.assign(FRGAOLB(K));
                BTEMP.assign(BFLABE(NAOSTJ + K - 1));
                if ((fcmp(sub(ATEMP, 11, 12), sub(BTEMP, 11, 12)) != 0)) {
                    {
                        Out iow_(IOUTVB, nullptr, nullptr);
                        iow_ << lit("A,B =");
                        iow_ << ATEMP;
                        iow_ << BTEMP;
                    }
                    ABORT0(lit("LPIVBO01  "));
                }
            }
            FRGXYZ(1, 1) = 0.0e0;
            FRGXYZ(2, 1) = 0.0e0;
            FRGXYZ(3, 1) = 0.0e0;
            FRGXYZ(1, 2) = VBOLDIR(1);
            FRGXYZ(2, 2) = VBOLDIR(2);
            FRGXYZ(3, 2) = VBOLDIR(3);
            FRGXYZ(1, 3) = PLANXYZ(1, 3);
            FRGXYZ(2, 3) = PLANXYZ(2, 3);
            FRGXYZ(3, 3) = PLANXYZ(3, 3);
            NAFRAG = 3;
            for (L = 1; L <= NAFRAG; ++L) {
            }
            FITROT(PLANXYZ.ptr(), FRGXYZ.ptr(), NAFRAG, WT.ptr(), RMAT.ptr());
            ORBTRN(NAOFRG, lv<i64>(1), BFLABE(NAOSTJ).p, &V(NAOSTJ, NVBJ), RMAT.ptr(), &V(NAOSTJ, NVBJ));
        }
        L200:;
    }
    }
    {
        Out iow_(IOUTVB, nullptr, nullptr);
    }
    return;
}

void TRNV2V(double* __restrict__ VA_p, double* __restrict__ VB_p, double* __restrict__ TRAN_p, i64& __restrict__ IERR) {
    FArr<double, 1> VA(VA_p, 3);
    FArr<double, 1> VB(VB_p, 3);
    FArr<double, 2> TRAN(TRAN_p, 3, 3);
    double VC_s[3];
    FArr<double, 1> VC(VC_s, 3);
    double POINTA_s[9];
    FArr<double, 2> POINTA(POINTA_s, 3, 3);
    double POINTB_s[9];
    FArr<double, 2> POINTB(POINTB_s, 3, 3);
    double WT_s[3];
    FArr<double, 1> WT(WT_s, 3);
    i64 I_{};
    i64 J{};
    i64 NOZERO{};
    double VAB{};
    i64 NPOINTS{};
    IERR = 0;
    for (I_ = 1; I_ <= 3; ++I_) {
        WT(I_) = 1.0e0;
        for (J = 1; J <= 3; ++J) {
            TRAN(I_, J) = 0.0e0;
        }
        TRAN(I_, I_) = 1.0e0;
    }
    VECNORM(VA.ptr(), NOZERO);
    if (NOZERO == 0) {
        IERR = 1;
        return;
    }
    VECNORM(VB.ptr(), NOZERO);
    if (NOZERO == 0) {
        IERR = 1;
        return;
    }
    XPROD(VA.ptr(), VB.ptr(), VC.ptr());
    VECNORM(VC.ptr(), NOZERO);
    if (NOZERO == 0) {
        DOTPROD(VA.ptr(), VB.ptr(), VAB);
        if (VAB < 0.0e0) {
            for (I_ = 1; I_ <= 3; ++I_) {
                TRAN(I_, I_) = -1.0e0;
            }
        }
        return;
    }
    for (I_ = 1; I_ <= 3; ++I_) {
        POINTA(I_, 1) = 0.0e0;
        POINTB(I_, 1) = 0.0e0;
        POINTA(I_, 2) = VC(I_);
        POINTB(I_, 2) = VC(I_);
        POINTA(I_, 3) = VA(I_);
        POINTB(I_, 3) = VB(I_);
    }
    NPOINTS = 3;
    FITROT(POINTB.ptr(), POINTA.ptr(), NPOINTS, WT.ptr(), TRAN.ptr());
    MATMUL2(lv<i64>(3), lv<i64>(3), lv<i64>(1), TRAN.ptr(), VA.ptr(), VC.ptr());
    return;
}

void SCANVBO(i64& __restrict__ NSUB, i64* __restrict__ MLORBIT_p) {
    constexpr i64 MAXTEM = 200;
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    FArr<i64, 1> MLORBIT(MLORBIT_p, Dim(1, 0));
    char FLAG_s[80];
    FStr FLAG(FLAG_s, 80);
    FLAG.fill();
    i64 NCODE_s[1000];
    FArr<i64, 2> NCODE(NCODE_s, 5, MAXTEM);
    double COEF_s[200];
    FArr<double, 1> COEF(COEF_s, MAXTEM);
    i64 IOENGI{};
    i64 I_{};
    i64 MGRP{};
    i64 IOK{};
    i64 NVBO{};
    i64 NTTMS{};
    GETIOUNIT(lit("IOENGI  "), IOENGI);
    { const i64 hi162_ = NSUB;
      for (I_ = 1; I_ <= hi162_; ++I_) {
        MGRP = I_;
        FLAG.assign(lit("$"));
        {
            Out iow_(sub(FLAG, 2, 3), lit("(I2.2)"), nullptr);
            iow_ << MGRP;
        }
        sub(FLAG, 4, 8).assign(lit("VBORB"));
        LOCTOR(IOENGI, FLAG.p, lv<i64>(8), IOK, lv<i64>(0));
        if (IOK != 1) {
            goto L200;
        }
        VBOCODE(IOENGI, NVBO, NCODE.ptr(), COEF.ptr(), NTTMS, lv<i64>(MAXTEM));
        if (MLORBIT(I_) <= NVBO) {
            MLORBIT(I_) = NVBO;
        } else {
            {
                Out iow_(IOUTVB, nullptr, nullptr);
                iow_ << lit("MLORBIT,NVBO = ");
                iow_ << MLORBIT(I_);
                iow_ << NVBO;
            }
            {
                Out iow_(IOUTVB, nullptr, nullptr);
                iow_ << lit("VBO ENTRES FOR GROUP ");
                iow_ << I_;
                iow_ << lit(" IS NOT ENOUGH");
            }
            ABORT0(lit("SCANEVBO01"));
        }
        L200:;
    }
    }
    return;
}

void VBOLIB(double* __restrict__ V_p, i64* __restrict__ NB1ADD_p, i64& __restrict__ IOLVBO, i64& __restrict__ NSUB, char* VBOLAB_p) {
    constexpr i64 MAXTEM = 200;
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
    FArr<double, 2> V(V_p, NBASIS, Dim(1, 0));
    FArr<i64, 1> NB1ADD(NB1ADD_p, Dim(1, 0));
    CArr<1> VBOLAB(VBOLAB_p, 8, Dim(1, 0));
    char FLAG_s[80];
    FStr FLAG(FLAG_s, 80);
    FLAG.fill();
    i64 NAOST_s[1000];
    FArr<i64, 1> NAOST(NAOST_s, 1000);
    i64 NCODE_s[1000];
    FArr<i64, 2> NCODE(NCODE_s, 5, MAXTEM);
    double COEF_s[200];
    FArr<double, 1> COEF(COEF_s, MAXTEM);
    i64 IOENGI{};
    i64 I_{};
    i64 MGRP{};
    i64 IOK{};
    i64 NVBO{};
    i64 NTTMS{};
    i64 NVBOST{};
    i64 K{};
    GETIOUNIT(lit("IOENGI  "), IOENGI);
    NAOST(1) = 1;
    for (I_ = 1; I_ <= NATOM; ++I_) {
        NAOST(I_ + 1) = NAOST(I_) + NATBAS(I_);
    }
    { const i64 hi163_ = NSUB;
      for (I_ = 1; I_ <= hi163_; ++I_) {
        MGRP = I_;
        FLAG.assign(lit("$"));
        {
            Out iow_(sub(FLAG, 2, 3), lit("(I2.2)"), nullptr);
            iow_ << MGRP;
        }
        sub(FLAG, 4, 8).assign(lit("VBORB"));
        LOCTOR(IOENGI, FLAG.p, lv<i64>(8), IOK, lv<i64>(0));
        if (IOK != 1) {
            goto L200;
        }
        VBOCODE(IOENGI, NVBO, NCODE.ptr(), COEF.ptr(), NTTMS, lv<i64>(MAXTEM));
        NVBOST = NB1ADD(I_);
        VBOGEN(NVBO, NCODE.ptr(), COEF.ptr(), NTTMS, NBASIS, &V(1, NVBOST), VBOLAB(NVBOST).p, IOLVBO, NATBAS.ptr(), BFLABE.ptr());
        L200:;
    }
    }
    for (I_ = 1; I_ <= 7; ++I_) {
        for (K = 1; K <= NBASIS; ++K) {
        }
    }
    return;
}

void VBOCODE(i64& __restrict__ IOENGI, i64& __restrict__ NVBO, i64* __restrict__ NVBOCODE_p, double* __restrict__ COEF_p, i64& __restrict__ NTTMS, i64& __restrict__ MAXTEM) {
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    FArr<i64, 2> NVBOCODE(NVBOCODE_p, 5, MAXTEM);
    FArr<double, 1> COEF(COEF_p, MAXTEM);
    char VBOSTRING_s[80];
    FStr VBOSTRING(VBOSTRING_s, 80);
    VBOSTRING.fill();
    char BLANK_s[80];
    FStr BLANK(BLANK_s, 80);
    BLANK.fill();
    i64 IDXVBO{};
    i64 LSTRING{};
    i64 NTERMS{};
    i64 IERR{};
    static const char FMT_1000[] = "(A80)";
    IOCtl io_;
    sub(BLANK, 1, 40).assign(lit("                                        "));
    sub(BLANK, 41, 80).assign(lit("                                        "));
    IDXVBO = 0;
    NTTMS = 0;
    L100:;
    io_ = IOCtl();
    {
        In ior_(IOENGI, FMT_1000, &io_);
        ior_ >> VBOSTRING;
    }
    if (io_.end) goto L200;
    if (io_.err) goto L200;
    if ((fcmp(VBOSTRING, BLANK) == 0)) goto L200;
    if (NTTMS >= MAXTEM) ABORT0(lit("VBOCODE0001"));
    LSTRING = 80;
    VBOPARSER(VBOSTRING, LSTRING, NTERMS, &NVBOCODE(1, NTTMS + 1), &COEF(NTTMS + 1), IDXVBO, IERR);
    if (IERR == 1) {
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit("SYNTAX ERROR IN THIS VBORB SPECIFICATION");
        }
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << VBOSTRING;
        }
        ABORT0(lit("VBOCODE01 "));
    }
    NTTMS = NTTMS + NTERMS;
    goto L100;
    L200:;
    NVBO = IDXVBO;
    return;
}

void VBOGEN(i64& __restrict__ NVBO, i64* __restrict__ NCODE_p, double* __restrict__ COEF_p, i64& __restrict__ NTTMS, i64& __restrict__ NBASIS, double* __restrict__ V_p, char* VBOLAB_p, i64& __restrict__ IOLVBO, i64* __restrict__ NATBAS_p, char* BFLABE_p) {
    constexpr i64 MAXCEN = 200;
    constexpr i64 MAXBFN = 1350;
    constexpr i64 MAXNAB = MAXCEN * MAXBFN / 2;
    constexpr i64 MAXBF2 = MAXBFN * MAXBFN;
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
    FArr<double, 2> XYZMOL(cb_MTOPOL.XYZMOL, 3, 1000);
    i64& NATOMS = cb_MTOPOL.NATOMS;
    FArr<i64, 1> NATNNU(cb_MTOPOL.NATNNU, 1001);
    FArr<i64, 2> NBONDALIST(cb_MTOPOL.NBONDALIST, 10, 1000);
    FArr<i64, 2> NBONDTYPE(cb_MTOPOL.NBONDTYPE, 10, 1000);
    FArr<i64, 2> NCODE(NCODE_p, 5, Dim(1, 0));
    FArr<double, 1> COEF(COEF_p, Dim(1, 0));
    FArr<double, 2> V(V_p, NBASIS, Dim(1, 0));
    CArr<1> VBOLAB(VBOLAB_p, 8, Dim(1, 0));
    FArr<i64, 1> NATBAS(NATBAS_p, Dim(1, 0));
    CArr<1> BFLABE(BFLABE_p, 12, Dim(1, 0));
    char AOLABEL_s[12000];
    CArr<1> AOLABEL(AOLABEL_s, 12, 1000);
    char ATEMP_s[12];
    FStr ATEMP(ATEMP_s, 12);
    ATEMP.fill();
    char BTEMP_s[12];
    FStr BTEMP(BTEMP_s, 12);
    BTEMP.fill();
    double VTMP_s[1000];
    FArr<double, 1> VTMP(VTMP_s, 1000);
    double VBODIR_s[3];
    FArr<double, 1> VBODIR(VBODIR_s, 3);
    double SIGMAVBO_s[1000];
    FArr<double, 1> SIGMAVBO(SIGMAVBO_s, 1000);
    i64 NAOST_s[1000];
    FArr<i64, 1> NAOST(NAOST_s, 1000);
    double RMAT_s[9];
    FArr<double, 2> RMAT(RMAT_s, 3, 3);
    double VBOLDIR_s[3];
    FArr<double, 1> VBOLDIR(VBOLDIR_s, 3);
    double PIVBDIR_s[3];
    FArr<double, 1> PIVBDIR(PIVBDIR_s, 3);
    double PLVBDIR_s[3];
    FArr<double, 1> PLVBDIR(PLVBDIR_s, 3);
    i64 I_{};
    i64 J{};
    i64 NVBOLD{};
    i64 NATOM1{};
    i64 NATOM2{};
    i64 NBTYPE{};
    i64 NBINDX{};
    i64 NVBODX{};
    i64 NATNUM{};
    i64 NBONDS{};
    i64 NAOSTI{};
    i64 NAOFRG{};
    i64 IERR{};
    i64 K{};
    i64 IDXPI{};
    i64 NATBPT{};
    i64 LPDEX{};
    i64 LPTYPE{};
    i64 MMX{};
    static const char FMT_101[] = "('DO NOT KNOW HOW TO GENERATE VBO FOR THIS TYPE')";
    static const char FMT_102[] = "('NBTYPE = ',I4)";
    for (I_ = 1; I_ <= NVBO; ++I_) {
        for (J = 1; J <= NBASIS; ++J) {
            V(J, I_) = 0.0e0;
        }
    }
    NAOST(1) = 1;
    for (I_ = 1; I_ <= NATOMS; ++I_) {
        NAOST(I_ + 1) = NAOST(I_) + NATBAS(I_);
    }
    NVBOLD = 0;
    { const i64 hi164_ = NTTMS;
      for (I_ = 1; I_ <= hi164_; ++I_) {
        NATOM1 = NCODE(1, I_);
        NATOM2 = NCODE(2, I_);
        NBTYPE = NCODE(3, I_);
        NBINDX = NCODE(4, I_);
        NVBODX = NCODE(5, I_);
        if (IOLVBO == 0 && (NBTYPE != 7 && NBTYPE != 10)) ABORT0(lit("VBOGEN0001"));
        CVBOLAB(NATOM1, NATOM2, NBTYPE, NBINDX, ATEMP);
        if (NVBODX != NVBOLD) {
            NVBOLD = NVBODX;
            VBOLAB(NVBODX).assign(sub(ATEMP, 1, 8));
        } else {
            VBOLAB(NVBODX).assign(lit("MC-ORBIT"));
        }
        if (NBTYPE == 1) {
            if (NATOM1 == 0 || NATOM2 == 0) ABORT0(lit("VBOGEN01  "));
            SIGMADIR(NATOM1, NATOM2, VBODIR.ptr());
            NATNUM = NATNNU(NATOM1);
            NBONDS = NBONDALIST(1, NATOM1);
            NAOSTI = NAOST(NATOM1);
            LOOKSIGMA(NATNUM, NBONDS, VBOLDIR.ptr(), SIGMAVBO.ptr(), AOLABEL.ptr(), NAOFRG, IOLVBO, IERR);
            TRNV2V(VBOLDIR.ptr(), VBODIR.ptr(), RMAT.ptr(), IERR);
            if (IERR == 1) ABORT0(lit("VBOGEN03  "));
            for (K = 1; K <= NBASIS; ++K) {
                VTMP(K) = 0.0e0;
            }
            for (K = 1; K <= NAOFRG; ++K) {
                VTMP(NAOSTI + K - 1) = SIGMAVBO(K);
                ATEMP.assign(AOLABEL(K));
                BTEMP.assign(BFLABE(NAOSTI + K - 1));
                if ((fcmp(sub(ATEMP, 11, 12), sub(BTEMP, 11, 12)) != 0)) ABORT0(lit("VBOGEN04A "));
            }
            ORBTRN(NAOFRG, lv<i64>(1), BFLABE(NAOSTI).p, &VTMP(NAOSTI), RMAT.ptr(), &VTMP(NAOSTI));
            for (K = 1; K <= NBASIS; ++K) {
                V(K, NVBODX) = V(K, NVBODX) + COEF(I_) * VTMP(K);
            }
        } else if (NBTYPE == 2) {
            if (NATOM1 <= 0) ABORT0(lit("VBOGEN04B "));
            IDXPI = NBINDX;
            NATNUM = NATNNU(NATOM1);
            NBONDS = NBONDALIST(1, NATOM1);
            NAOSTI = NAOST(NATOM1);
            FINDBPT(NBONDS, &NBONDALIST(2, NATOM1), NATNNU.ptr(), NATBPT);
            PIBDIR(NATOM1, NATBPT, IDXPI, PIVBDIR.ptr(), IERR);
            if (IERR == 1) ABORT0(lit("GENPIVBO01"));
            LOOKPI(NATNUM, NBONDS, VBOLDIR.ptr(), SIGMAVBO.ptr(), AOLABEL.ptr(), NAOFRG, IOLVBO);
            TRNV2V(VBOLDIR.ptr(), PIVBDIR.ptr(), RMAT.ptr(), IERR);
            if (IERR == 1) ABORT0(lit("VBOGEN03  "));
            for (K = 1; K <= NBASIS; ++K) {
                VTMP(K) = 0.0e0;
            }
            for (K = 1; K <= NAOFRG; ++K) {
                VTMP(NAOSTI + K - 1) = SIGMAVBO(K);
                ATEMP.assign(AOLABEL(K));
                BTEMP.assign(BFLABE(NAOSTI + K - 1));
                if ((fcmp(sub(ATEMP, 11, 12), sub(BTEMP, 11, 12)) != 0)) ABORT0(lit("VBOGEN04C "));
            }
            ORBTRN(NAOFRG, lv<i64>(1), BFLABE(NAOSTI).p, &VTMP(NAOSTI), RMAT.ptr(), &VTMP(NAOSTI));
            for (K = 1; K <= NBASIS; ++K) {
                V(K, NVBODX) = V(K, NVBODX) + COEF(I_) * VTMP(K);
            }
        } else if (NBTYPE == 3) {
            LPDEX = NBINDX;
            NATNUM = NATNNU(NATOM1);
            NBONDS = NBONDALIST(1, NATOM1);
            NAOSTI = NAOST(NATOM1);
            LPDIR(NATOM1, LPDEX, PLVBDIR.ptr(), LPTYPE, IERR);
            if (IERR == 1) ABORT0(lit("NOLPDIR   "));
            LOOKLP(NATNUM, VBOLDIR.ptr(), SIGMAVBO.ptr(), AOLABEL.ptr(), NAOFRG, LPTYPE, IOLVBO);
            TRNV2V(VBOLDIR.ptr(), PLVBDIR.ptr(), RMAT.ptr(), IERR);
            if (IERR == 1) ABORT0(lit("VBOGEN05  "));
            for (K = 1; K <= NBASIS; ++K) {
                VTMP(K) = 0.0e0;
            }
            for (K = 1; K <= NAOFRG; ++K) {
                VTMP(NAOSTI + K - 1) = SIGMAVBO(K);
                ATEMP.assign(AOLABEL(K));
                BTEMP.assign(BFLABE(NAOSTI + K - 1));
                if ((fcmp(sub(ATEMP, 11, 12), sub(BTEMP, 11, 12)) != 0)) ABORT0(lit("VBOGEN06  "));
            }
            ORBTRN(NAOFRG, lv<i64>(1), BFLABE(NAOSTI).p, &VTMP(NAOSTI), RMAT.ptr(), &VTMP(NAOSTI));
            for (K = 1; K <= NBASIS; ++K) {
                V(K, NVBODX) = V(K, NVBODX) + COEF(I_) * VTMP(K);
            }
        } else if (NBTYPE == 4) {
            {
                Out iow_(IOUTVB, nullptr, nullptr);
                iow_ << lit("LMO AS A DOUBLE ELECTRON VBO");
            }
        } else if (NBTYPE == 7) {
            MMX = (NBINDX - 1) * NBASIS;
            for (K = 1; K <= NBASIS; ++K) {
                V(K, NVBODX) = V(K, NVBODX) + COEF(I_) * VLMO(K + MMX);
            }
            VBOLAB(NVBODX).assign(lit("LMO TYPE"));
        } else if (NBTYPE == 11) {
            MMX = (NBINDX - 1) * NBASIS;
            for (K = 1; K <= NBASIS; ++K) {
                V(K, NVBODX) = V(K, NVBODX) + COEF(I_) * VMO(K + MMX);
            }
            VBOLAB(NVBODX).assign(lit("MO TYPE"));
        } else if (NBTYPE == 10) {
            V(NBINDX, NVBODX) = V(NBINDX, NVBODX) + COEF(I_);
            VBOLAB(NVBODX).assign(lit("AO TYPE"));
        } else if (NBTYPE == 8) {
            if (NATOM1 <= 0 || NATOM2 <= 0) ABORT0(lit("VBOGEN03  "));
            IDXPI = NBINDX;
            NATNUM = NATNNU(NATOM1);
            NBONDS = NBONDALIST(1, NATOM1);
            NAOSTI = NAOST(NATOM1);
            SIGMADIR(NATOM1, NATOM2, PIVBDIR.ptr());
            LOOKPI(NATNUM, NBONDS, VBOLDIR.ptr(), SIGMAVBO.ptr(), AOLABEL.ptr(), NAOFRG, IOLVBO);
            TRNV2V(VBOLDIR.ptr(), PIVBDIR.ptr(), RMAT.ptr(), IERR);
            if (IERR == 1) ABORT0(lit("VBOGEN05  "));
            for (K = 1; K <= NBASIS; ++K) {
                VTMP(K) = 0.0e0;
            }
            for (K = 1; K <= NAOFRG; ++K) {
                VTMP(NAOSTI + K - 1) = SIGMAVBO(K);
                ATEMP.assign(AOLABEL(K));
                BTEMP.assign(BFLABE(NAOSTI + K - 1));
                if ((fcmp(sub(ATEMP, 11, 12), sub(BTEMP, 11, 12)) != 0)) ABORT0(lit("VBOGEN06  "));
            }
            ORBTRN(NAOFRG, lv<i64>(1), BFLABE(NAOSTI).p, &VTMP(NAOSTI), RMAT.ptr(), &VTMP(NAOSTI));
            for (K = 1; K <= NBASIS; ++K) {
                V(K, NVBODX) = V(K, NVBODX) + COEF(I_) * VTMP(K);
            }
        } else {
            {
                Out iow_(IOUTVB, FMT_101, nullptr);
            }
            {
                Out iow_(IOUTVB, FMT_102, nullptr);
                iow_ << NBTYPE;
            }
        }
    }
    }
    return;
}

void AVBOGEN(i64& __restrict__ NATOM1, i64& __restrict__ NATOM2, i64& __restrict__ NBTYPE, double* __restrict__ V_p, double* __restrict__ VBODIR_p, i64& __restrict__ IOLVBO, i64& __restrict__ IERR) {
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
    FArr<double, 2> XYZMOL(cb_MTOPOL.XYZMOL, 3, 1000);
    i64& NATOMS = cb_MTOPOL.NATOMS;
    FArr<i64, 1> NATNNU(cb_MTOPOL.NATNNU, 1001);
    FArr<i64, 2> NBONDALIST(cb_MTOPOL.NBONDALIST, 10, 1000);
    FArr<i64, 2> NBONDTYPE(cb_MTOPOL.NBONDTYPE, 10, 1000);
    FArr<double, 1> V(V_p, NBASIS);
    FArr<double, 1> VBODIR(VBODIR_p, 3);
    char AOLABEL_s[12000];
    CArr<1> AOLABEL(AOLABEL_s, 12, 1000);
    char ATEMP_s[12];
    FStr ATEMP(ATEMP_s, 12);
    ATEMP.fill();
    char BTEMP_s[12];
    FStr BTEMP(BTEMP_s, 12);
    BTEMP.fill();
    double SIGMAVBO_s[1000];
    FArr<double, 1> SIGMAVBO(SIGMAVBO_s, 1000);
    i64 NAOST_s[1000];
    FArr<i64, 1> NAOST(NAOST_s, 1000);
    double RMAT_s[9];
    FArr<double, 2> RMAT(RMAT_s, 3, 3);
    double VBOLDIR_s[3];
    FArr<double, 1> VBOLDIR(VBOLDIR_s, 3);
    i64 J{};
    i64 I_{};
    i64 NATNUC{};
    i64 NBONDS{};
    i64 NAOSTI{};
    i64 NAOFRG{};
    i64 K{};
    i64 IDXPI{};
    if (IOLVBO == 0) return;
    IERR = 0;
    for (J = 1; J <= NBASIS; ++J) {
        V(J) = 0.0e0;
    }
    NAOST(1) = 1;
    for (I_ = 1; I_ <= NATOMS; ++I_) {
        NAOST(I_ + 1) = NAOST(I_) + NATBAS(I_);
    }
    if (NBTYPE == 1) {
        if (NATOM1 <= 0 || NATOM2 <= 0) ABORT0(lit("VBOGEN01  "));
        SIGMADIR(NATOM1, NATOM2, VBODIR.ptr());
        NATNUC = NATNNU(NATOM1);
        NBONDS = NBONDALIST(1, NATOM1);
        NAOSTI = NAOST(NATOM1);
        LOOKSIGMA(NATNUC, NBONDS, VBOLDIR.ptr(), SIGMAVBO.ptr(), AOLABEL.ptr(), NAOFRG, IOLVBO, IERR);
        TRNV2V(VBOLDIR.ptr(), VBODIR.ptr(), RMAT.ptr(), IERR);
        if (IERR == 1) ABORT0(lit("VBOGEN03  "));
        for (K = 1; K <= NAOFRG; ++K) {
            V(NAOSTI + K - 1) = SIGMAVBO(K);
            ATEMP.assign(AOLABEL(K));
            BTEMP.assign(BFLABE(NAOSTI + K - 1));
            if ((fcmp(sub(ATEMP, 11, 12), sub(BTEMP, 11, 12)) != 0)) ABORT0(lit("VBOGEN02X "));
        }
        ORBTRN(NAOFRG, lv<i64>(1), BFLABE(NAOSTI).p, &V(NAOSTI), RMAT.ptr(), &V(NAOSTI));
    } else if (NBTYPE == 2 || NBTYPE == 3) {
        if (NATOM1 <= 0) ABORT0(lit("VBOGEN04D "));
        IDXPI = NBTYPE - 1;
        NATNUC = NATNNU(NATOM1);
        NBONDS = NBONDALIST(1, NATOM1);
        NAOSTI = NAOST(NATOM1);
        PIBDIR(NATOM1, NATOM2, IDXPI, VBODIR.ptr(), IERR);
        if (IERR == 1) ABORT0(lit("GENPIVBO01"));
        LOOKPI(NATNUC, NBONDS, VBOLDIR.ptr(), SIGMAVBO.ptr(), AOLABEL.ptr(), NAOFRG, IOLVBO);
        TRNV2V(VBOLDIR.ptr(), VBODIR.ptr(), RMAT.ptr(), IERR);
        if (IERR == 1) ABORT0(lit("VBOGEN03  "));
        for (K = 1; K <= NAOFRG; ++K) {
            V(NAOSTI + K - 1) = SIGMAVBO(K);
            ATEMP.assign(AOLABEL(K));
            BTEMP.assign(BFLABE(NAOSTI + K - 1));
            if ((fcmp(sub(ATEMP, 11, 12), sub(BTEMP, 11, 12)) != 0)) ABORT0(lit("VBOGEN04E "));
        }
        ORBTRN(NAOFRG, lv<i64>(1), BFLABE(NAOSTI).p, &V(NAOSTI), RMAT.ptr(), &V(NAOSTI));
    } else if (NBTYPE >= 3) {
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit("YOU COME HERE MAYBE DUE TO ERROR!");
        }
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit("NBTYPE = ");
            iow_ << NBTYPE;
        }
    }
    return;
}

void FINDBPT(i64& __restrict__ NBONDS, i64* __restrict__ NBONDALIST_p, i64* __restrict__ NATNNU_p, i64& __restrict__ NATBPT) {
    FArr<i64, 1> NBONDALIST(NBONDALIST_p, Dim(1, 0));
    FArr<i64, 1> NATNNU(NATNNU_p, Dim(1, 0));
    i64 NATNU{};
    i64 I_{};
    NATBPT = 0;
    if (NBONDS <= 0) return;
    NATBPT = NBONDALIST(1);
    NATNU = NATNNU(NATBPT);
    for (I_ = 1; I_ <= NBONDS; ++I_) {
        if (NATNNU(NBONDALIST(I_)) > NATNU) {
            NATBPT = NBONDALIST(I_);
            NATNU = NATNNU(NATBPT);
        }
    }
    return;
}

double ATOMDIS(double* __restrict__ A_p, double* __restrict__ B_p) {
    FArr<double, 1> A(A_p, 3);
    FArr<double, 1> B(B_p, 3);
    double result_{};
    result_ = std::sqrt(f_pow((A(1) - B(1)), 2) + f_pow((A(2) - B(2)), 2) + f_pow((A(3) - B(3)), 2));
    return result_;
    return result_;
}

void LMOATMLIST(i64& __restrict__ LOPTION, i64& __restrict__ NORB, i64* __restrict__ LMOATM_p, i64* __restrict__ LMOALIST_p, i64* __restrict__ LATMS_p) {
    FArr<double, 2> XYZMOL(cb_MTOPOL.XYZMOL, 3, 1000);
    i64& NATOMS = cb_MTOPOL.NATOMS;
    FArr<i64, 1> NATNNU(cb_MTOPOL.NATNNU, 1001);
    FArr<i64, 2> NBONDALIST(cb_MTOPOL.NBONDALIST, 10, 1000);
    FArr<i64, 2> NBONDTYPE(cb_MTOPOL.NBONDTYPE, 10, 1000);
    FArr<i64, 2> LMOATM(LMOATM_p, 5, Dim(1, 0));
    FArr<i64, 1> LMOALIST(LMOALIST_p, Dim(1, 0));
    FArr<i64, 1> LATMS(LATMS_p, Dim(1, 0));
    i64 NEIB_s[100];
    FArr<i64, 1> NEIB(NEIB_s, 100);
    i64 NA{};
    i64 I_{};
    i64 NB{};
    i64 J{};
    i64 NC{};
    i64 K{};
    i64 NEWX{};
    i64 KATOM{};
    i64 L{};
    NA = 1;
    for (I_ = 1; I_ <= NORB; ++I_) {
        LATMS(I_) = NA;
        NB = 0;
        for (J = 1; J <= LMOATM(5, I_); ++J) {
            NB = NB + 1;
            NEIB(NB) = LMOATM(J, I_);
            NA = NA + 1;
        }
        NC = NB;
        if (LOPTION == 2) {
            for (J = 1; J <= NB; ++J) {
                { const i64 hi165_ = NBONDALIST(1, NEIB(J));
                  for (K = 1; K <= hi165_; ++K) {
                    NEWX = 1;
                    KATOM = NBONDALIST(K + 1, NEIB(J));
                    for (L = 1; L <= NC; ++L) {
                        if (NEIB(L) == KATOM) NEWX = 0;
                    }
                    if (NEWX == 1) {
                        NC = NC + 1;
                        NEIB(NC) = KATOM;
                    }
                }
                }
            }
        }
        for (K = 1; K <= NC; ++K) {
            LMOALIST(NA + K - 1) = NEIB(K);
        }
        NA = NA + NC;
        LATMS(I_ + 1) = NA;
    }
    return;
}

void INIMOLTOPOL() {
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
    FArr<double, 2> XYZMOL(cb_MTOPOL.XYZMOL, 3, 1000);
    i64& NATOMS = cb_MTOPOL.NATOMS;
    FArr<i64, 1> NATNNU(cb_MTOPOL.NATNNU, 1001);
    FArr<i64, 2> NBONDALIST(cb_MTOPOL.NBONDALIST, 10, 1000);
    FArr<i64, 2> NBONDTYPE(cb_MTOPOL.NBONDTYPE, 10, 1000);
    i64 I_{};
    i64 J{};
    NATOMS = NATOM;
    for (I_ = 1; I_ <= NATOMS; ++I_) {
        NATNNU(I_) = NATNUM(I_);
        for (J = 1; J <= 3; ++J) {
            XYZMOL(J, I_) = XYZ(J, I_);
        }
    }
    FINDNB(NATOMS, NATNNU.ptr(), XYZMOL.ptr(), NBONDALIST.ptr(), NBONDTYPE.ptr());
    for (I_ = 1; I_ <= NATOMS; ++I_) {
        for (J = 1; J <= NBONDALIST(1, I_); ++J) {
        }
    }
    return;
}

void SIGMADIR(i64& __restrict__ NATCNT, i64& __restrict__ NATBPT, double* __restrict__ VBDIR_p) {
    FArr<double, 2> XYZMOL(cb_MTOPOL.XYZMOL, 3, 1000);
    i64& NATOMS = cb_MTOPOL.NATOMS;
    FArr<i64, 1> NATNNU(cb_MTOPOL.NATNNU, 1001);
    FArr<i64, 2> NBONDALIST(cb_MTOPOL.NBONDALIST, 10, 1000);
    FArr<i64, 2> NBONDTYPE(cb_MTOPOL.NBONDTYPE, 10, 1000);
    FArr<double, 1> VBDIR(VBDIR_p, 3);
    i64 IFLAG{};
    VBDIR(1) = XYZMOL(1, NATBPT) - XYZMOL(1, NATCNT);
    VBDIR(2) = XYZMOL(2, NATBPT) - XYZMOL(2, NATCNT);
    VBDIR(3) = XYZMOL(3, NATBPT) - XYZMOL(3, NATCNT);
    VECNORM(VBDIR.ptr(), IFLAG);
    return;
}

void PIBDIR(i64& __restrict__ NATCNT, i64& __restrict__ NATBPT, i64& __restrict__ IDXPI, double* __restrict__ PIVBDIR_p, i64& __restrict__ IERR) {
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    FArr<double, 2> XYZMOL(cb_MTOPOL.XYZMOL, 3, 1000);
    i64& NATOMS = cb_MTOPOL.NATOMS;
    FArr<i64, 1> NATNNU(cb_MTOPOL.NATNNU, 1001);
    FArr<i64, 2> NBONDALIST(cb_MTOPOL.NBONDALIST, 10, 1000);
    FArr<i64, 2> NBONDTYPE(cb_MTOPOL.NBONDTYPE, 10, 1000);
    FArr<double, 1> PIVBDIR(PIVBDIR_p, 3);
    double SGMDIR_s[3];
    FArr<double, 1> SGMDIR(SGMDIR_s, 3);
    double TMPDIR_s[3];
    FArr<double, 1> TMPDIR(TMPDIR_s, 3);
    i64 NBLIST_s[10];
    FArr<i64, 1> NBLIST(NBLIST_s, 10);
    static double XAXIS_s[3];
    FArr<double, 1> XAXIS(XAXIS_s, 3);
    static double YAXIS_s[3];
    FArr<double, 1> YAXIS(YAXIS_s, 3);
    static double ZAXIS_s[3];
    FArr<double, 1> ZAXIS(ZAXIS_s, 3);
    double PIXDIR_s[3];
    FArr<double, 1> PIXDIR(PIXDIR_s, 3);
    double PIYDIR_s[3];
    FArr<double, 1> PIYDIR(PIYDIR_s, 3);
    lgc APIDIR{};
    i64 NBONDS{};
    i64 NNB{};
    i64 I_{};
    i64 IAT{};
    double XBDIR{};
    double YBDIR{};
    double ZBDIR{};
    double AXBDIR{};
    double AYBDIR{};
    double AZBDIR{};
    i64 IFLAG{};
    double YPIYDIR{};
    double ZPIYDIR{};
    double XPIYDIR{};
    static bool data_done_ = false;
    if (!data_done_) {
        data_done_ = true;
        XAXIS.at0(0) = 1.0e0;
        XAXIS.at0(1) = 0.0e0;
        XAXIS.at0(2) = 0.0e0;
        YAXIS.at0(0) = 0.0e0;
        YAXIS.at0(1) = 1.0e0;
        YAXIS.at0(2) = 0.0e0;
        ZAXIS.at0(0) = 0.0e0;
        ZAXIS.at0(1) = 0.0e0;
        ZAXIS.at0(2) = 1.0e0;
    }
    APIDIR = 0;
    if (NATCNT == 0 || NATBPT == 0) ABORT0(lit("PIBDIR00  "));
    NBONDS = NBONDALIST(1, NATCNT);
    ATOMPIDIR(NATCNT, NBONDS, &NBONDALIST(2, NATCNT), XYZMOL.ptr(), APIDIR, PIVBDIR.ptr());
    if (IDXPI == 1 && APIDIR) {
        IERR = 0;
        return;
    }
    NBONDS = NBONDALIST(1, NATBPT);
    ATOMPIDIR(NATBPT, NBONDS, &NBONDALIST(2, NATBPT), XYZMOL.ptr(), APIDIR, PIVBDIR.ptr());
    if (IDXPI == 1 && APIDIR) {
        IERR = 0;
        return;
    }
    if (IDXPI > 1 && APIDIR) {
        IERR = 1;
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit("IT SEEMS ONLY ONE PI ORBITAL ON THIS ATOM !!!");
        }
        ABORT0(lit("PIBDIR01  "));
        return;
    }
    NNB = 0;
    for (I_ = 1; I_ <= NBONDALIST(1, NATCNT); ++I_) {
        if (NBONDALIST(I_ + 1, NATCNT) != NATBPT) {
            NNB = NNB + 1;
            NBLIST(NNB) = NBONDALIST(I_ + 1, NATCNT);
        }
    }
    for (I_ = 1; I_ <= NBONDALIST(1, NATBPT); ++I_) {
        if (NBONDALIST(I_ + 1, NATBPT) != NATCNT) {
            NNB = NNB + 1;
            NBLIST(NNB) = NBONDALIST(I_ + 1, NATBPT);
        }
    }
    for (I_ = 1; I_ <= NNB; ++I_) {
        IAT = NBLIST(I_);
        NBONDS = NBONDALIST(1, IAT);
        ATOMPIDIR(IAT, NBONDS, &NBONDALIST(2, IAT), XYZMOL.ptr(), APIDIR, PIVBDIR.ptr());
        if (APIDIR) goto L100;
    }
    L100:;
    if (APIDIR) {
        if (IDXPI == 1) return;
        if (NATBPT <= 0) ABORT0(lit("PIBDIR02  "));
        SIGMADIR(NATCNT, NATBPT, SGMDIR.ptr());
        XPROD(SGMDIR.ptr(), PIVBDIR.ptr(), TMPDIR.ptr());
        if (IDXPI == 2) {
            PIVBDIR(1) = TMPDIR(1);
            PIVBDIR(2) = TMPDIR(2);
            PIVBDIR(3) = TMPDIR(3);
            return;
        } else {
            ABORT0(lit("PIBDIR03  "));
        }
    } else {
        SIGMADIR(NATCNT, NATBPT, SGMDIR.ptr());
        DOTPROD(XAXIS.ptr(), SGMDIR.ptr(), XBDIR);
        DOTPROD(YAXIS.ptr(), SGMDIR.ptr(), YBDIR);
        DOTPROD(ZAXIS.ptr(), SGMDIR.ptr(), ZBDIR);
        AXBDIR = f_abs(XBDIR);
        AYBDIR = f_abs(YBDIR);
        AZBDIR = f_abs(ZBDIR);
        if (AZBDIR >= AXBDIR && AZBDIR >= AYBDIR) {
            for (I_ = 1; I_ <= 3; ++I_) {
                PIXDIR(I_) = XAXIS(I_) - XBDIR * SGMDIR(I_);
            }
            XPROD(SGMDIR.ptr(), PIXDIR.ptr(), PIYDIR.ptr());
            VECNORM(PIXDIR.ptr(), IFLAG);
            VECNORM(PIYDIR.ptr(), IFLAG);
            DOTPROD(YAXIS.ptr(), PIYDIR.ptr(), YPIYDIR);
            if (YPIYDIR < 0.0e0) VECINV(PIYDIR.ptr());
        } else if (AXBDIR >= AYBDIR && AXBDIR > AZBDIR) {
            for (I_ = 1; I_ <= 3; ++I_) {
                PIXDIR(I_) = YAXIS(I_) - YBDIR * SGMDIR(I_);
            }
            XPROD(SGMDIR.ptr(), PIXDIR.ptr(), PIYDIR.ptr());
            VECNORM(PIXDIR.ptr(), IFLAG);
            VECNORM(PIYDIR.ptr(), IFLAG);
            DOTPROD(ZAXIS.ptr(), PIYDIR.ptr(), ZPIYDIR);
            if (ZPIYDIR < 0.0e0) VECINV(PIYDIR.ptr());
        } else {
            for (I_ = 1; I_ <= 3; ++I_) {
                PIXDIR(I_) = ZAXIS(I_) - ZBDIR * SGMDIR(I_);
            }
            XPROD(SGMDIR.ptr(), PIXDIR.ptr(), PIYDIR.ptr());
            VECNORM(PIXDIR.ptr(), IFLAG);
            VECNORM(PIYDIR.ptr(), IFLAG);
            DOTPROD(XAXIS.ptr(), PIYDIR.ptr(), XPIYDIR);
            if (XPIYDIR < 0.0e0) VECINV(PIYDIR.ptr());
        }
    }
    if (IDXPI == 1) {
        for (I_ = 1; I_ <= 3; ++I_) {
            PIVBDIR(I_) = PIXDIR(I_);
        }
    } else if (IDXPI == 2) {
        for (I_ = 1; I_ <= 3; ++I_) {
            PIVBDIR(I_) = PIYDIR(I_);
        }
    } else {
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit("UNKNOWN PI DIR, STOP");
        }
        ABORT0(lit("PIBDIR04  "));
    }
    return;
}

void LPDIR(i64& __restrict__ NATCNT, i64& __restrict__ LPDEX, double* __restrict__ PLVBDIR_p, i64& __restrict__ LPTYP, i64& __restrict__ IERR) {
    FArr<double, 1> PLVBDIR(PLVBDIR_p, 3);
    double TMPDIR_s[15];
    FArr<double, 2> TMPDIR(TMPDIR_s, 3, 5);
    i64 LPTYPE_s[10];
    FArr<i64, 1> LPTYPE(LPTYPE_s, 10);
    i64 NLP{};
    i64 I_{};
    FINDLPDIR(NATCNT, NLP, LPTYPE.ptr(), TMPDIR.ptr(), IERR);
    LPTYP = LPTYPE(LPDEX);
    if (IERR == 1) ABORT0(lit("LPDIR01   "));
    if (NLP < LPDEX) ABORT0(lit("LPDIR02   "));
    for (I_ = 1; I_ <= 3; ++I_) {
        PLVBDIR(I_) = TMPDIR(I_, LPDEX);
    }
    return;
}

void FINDLPDIR(i64& __restrict__ NATCNT, i64& __restrict__ NLP, i64* __restrict__ LPTYPE_p, double* __restrict__ PLVBDIR_p, i64& __restrict__ IERR) {
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    FArr<double, 2> XYZMOL(cb_MTOPOL.XYZMOL, 3, 1000);
    i64& NATOMS = cb_MTOPOL.NATOMS;
    FArr<i64, 1> NATNNU(cb_MTOPOL.NATNNU, 1001);
    FArr<i64, 2> NBONDALIST(cb_MTOPOL.NBONDALIST, 10, 1000);
    FArr<i64, 2> NBONDTYPE(cb_MTOPOL.NBONDTYPE, 10, 1000);
    FArr<i64, 1> LPTYPE(LPTYPE_p, 10);
    FArr<double, 2> PLVBDIR(PLVBDIR_p, 3, Dim(1, 0));
    lgc APIDIR{};
    double TMPDIR_s[3];
    FArr<double, 1> TMPDIR(TMPDIR_s, 3);
    double V1_s[3];
    FArr<double, 1> V1(V1_s, 3);
    double V2_s[3];
    FArr<double, 1> V2(V2_s, 3);
    double PL1DIR_s[3];
    FArr<double, 1> PL1DIR(PL1DIR_s, 3);
    double PL2DIR_s[3];
    FArr<double, 1> PL2DIR(PL2DIR_s, 3);
    double PL3DIR_s[3];
    FArr<double, 1> PL3DIR(PL3DIR_s, 3);
    i64 I_{};
    i64 NBONDS{};
    i64 NATBPT{};
    i64 J{};
    i64 IFLAG{};
    i64 NA1{};
    i64 NA2{};
    i64 NA3{};
    i64 NA0{};
    i64 NAT{};
    static const char FMT_999[] = "(' ** THERE MAYBE AN ERROR IN THE INPUT !!! - NBONDS =',I5)";
    APIDIR = 0;
    for (I_ = 1; I_ <= 3; ++I_) {
        PL1DIR(I_) = 0.0e0;
        PL2DIR(I_) = 0.0e0;
        PL3DIR(I_) = 0.0e0;
    }
    IERR = 1;
    NBONDS = NBONDALIST(1, NATCNT);
    if (NBONDS <= 0 || NBONDS > 3) {
        {
            Out iow_(IOUTVB, FMT_999, nullptr);
            iow_ << NBONDS;
        }
        return;
    }
    if (NBONDS <= 2) {
        for (I_ = 1; I_ <= NBONDS; ++I_) {
            NATBPT = NBONDALIST(I_ + 1, NATCNT);
            for (J = 1; J <= 3; ++J) {
                TMPDIR(J) = XYZMOL(J, NATCNT) - XYZMOL(J, NATBPT);
            }
            VECNORM(TMPDIR.ptr(), IFLAG);
            for (J = 1; J <= 3; ++J) {
                PL1DIR(J) = PL1DIR(J) + TMPDIR(J);
            }
        }
        VECNORM(PL1DIR.ptr(), IFLAG);
        if (IFLAG == 0 && NBONDS == 2) {
            NA1 = NATCNT;
            NA2 = NBONDALIST(2, NATCNT);
            NA3 = 0;
            LOCXYZ(NA1, NA2, NA3, XYZMOL.ptr(), PL1DIR.ptr(), PL2DIR.ptr(), PL3DIR.ptr());
            for (I_ = 1; I_ <= 3; ++I_) {
                PLVBDIR(I_, 1) = PL2DIR(I_);
                PLVBDIR(I_, 2) = PL3DIR(I_);
            }
            NLP = 2;
            IERR = 0;
            LPTYPE(1) = 2;
            LPTYPE(2) = 2;
            return;
        }
        if (IFLAG == 0) ABORT0(lit("FNDLPDIR01"));
    } else {
        APIDIR = 0;
        ATOMPIDIR(NATCNT, NBONDS, &NBONDALIST(2, NATCNT), XYZMOL.ptr(), APIDIR, PL1DIR.ptr());
        if (!APIDIR) ABORT0(lit("FNDLPDIR02"));
    }
    NLP = 1;
    LPTYPE(1) = 1;
    IERR = 0;
    for (I_ = 1; I_ <= 3; ++I_) {
        PLVBDIR(I_, 1) = PL1DIR(I_);
    }
    if (NBONDS >= 3) return;
    if (NBONDS == 2) {
        NA0 = NATCNT;
        NA1 = NBONDALIST(2, NATCNT);
        NA2 = NBONDALIST(3, NATCNT);
        for (I_ = 1; I_ <= 3; ++I_) {
            V1(I_) = XYZMOL(I_, NA1) - XYZMOL(I_, NA0);
            V2(I_) = XYZMOL(I_, NA2) - XYZMOL(I_, NA0);
        }
        XPROD(V1.ptr(), V2.ptr(), PL2DIR.ptr());
        VECNORM(PL2DIR.ptr(), IFLAG);
        NLP = 2;
        IERR = 0;
        for (I_ = 1; I_ <= 3; ++I_) {
            PLVBDIR(I_, 2) = PL2DIR(I_);
        }
        LPTYPE(1) = 1;
        LPTYPE(2) = 2;
        return;
    } else {
        if (NBONDS != 1) ABORT0(lit("FNDLPDIR03"));
        NAT = NBONDALIST(2, NATCNT);
        APIDIR = 0;
        NBONDS = NBONDALIST(1, NAT);
        ATOMPIDIR(NAT, NBONDS, &NBONDALIST(2, NAT), XYZMOL.ptr(), APIDIR, PL3DIR.ptr());
        if (APIDIR) {
            XPROD(PL3DIR.ptr(), PL1DIR.ptr(), PL2DIR.ptr());
            VECNORM(PL2DIR.ptr(), IFLAG);
            if (IFLAG == 0) ABORT0(lit("FNDLPDIR04"));
            for (I_ = 1; I_ <= 3; ++I_) {
                PLVBDIR(I_, 2) = PL2DIR(I_);
                PLVBDIR(I_, 3) = PL3DIR(I_);
            }
            NLP = 3;
            IERR = 0;
            LPTYPE(1) = 1;
            LPTYPE(2) = 2;
            LPTYPE(3) = 2;
            return;
        } else {
            NA3 = 0;
            NA2 = 0;
            NA1 = NATCNT;
            if (NBONDS > 0) NA2 = NBONDALIST(2, NATCNT);
            if (NA2 > 0 && NBONDALIST(1, NA2) > 0) {
                NA3 = NBONDALIST(2, NA2);
            }
            LOCXYZ(NA1, NA2, NA3, XYZMOL.ptr(), PL1DIR.ptr(), PL2DIR.ptr(), PL3DIR.ptr());
            for (I_ = 1; I_ <= 3; ++I_) {
                PLVBDIR(I_, 2) = PL2DIR(I_);
                PLVBDIR(I_, 3) = PL3DIR(I_);
            }
            NLP = 3;
            IERR = 0;
            LPTYPE(1) = 1;
            LPTYPE(2) = 2;
            LPTYPE(3) = 2;
        }
    }
    return;
}

void LOCXYZ(i64& __restrict__ NA1, i64& __restrict__ NA2, i64& __restrict__ NA3, double* __restrict__ XYZ_p, double* __restrict__ AX_p, double* __restrict__ AY_p, double* __restrict__ AZ_p) {
    FArr<double, 2> XYZ(XYZ_p, 3, Dim(1, 0));
    FArr<double, 1> AX(AX_p, 3);
    FArr<double, 1> AY(AY_p, 3);
    FArr<double, 1> AZ(AZ_p, 3);
    static double XAXIS_s[3];
    FArr<double, 1> XAXIS(XAXIS_s, 3);
    static double YAXIS_s[3];
    FArr<double, 1> YAXIS(YAXIS_s, 3);
    static double ZAXIS_s[3];
    FArr<double, 1> ZAXIS(ZAXIS_s, 3);
    i64 IFLAG{};
    double XBDIR{};
    double YBDIR{};
    double ZBDIR{};
    double AXBDIR{};
    double AYBDIR{};
    double AZBDIR{};
    i64 I_{};
    static bool data_done_ = false;
    if (!data_done_) {
        data_done_ = true;
        XAXIS.at0(0) = 1.0e0;
        XAXIS.at0(1) = 0.0e0;
        XAXIS.at0(2) = 0.0e0;
        YAXIS.at0(0) = 0.0e0;
        YAXIS.at0(1) = 1.0e0;
        YAXIS.at0(2) = 0.0e0;
        ZAXIS.at0(0) = 0.0e0;
        ZAXIS.at0(1) = 0.0e0;
        ZAXIS.at0(2) = 1.0e0;
    }
    if (NA1 == 0 || NA2 == 0) ABORT0(lit("LOCXYZ01  "));
    AX(1) = XYZ(1, NA2) - XYZ(1, NA1);
    AX(2) = XYZ(2, NA2) - XYZ(2, NA1);
    AX(3) = XYZ(3, NA2) - XYZ(3, NA1);
    VECNORM(AX.ptr(), IFLAG);
    if (IFLAG == 0) ABORT0(lit("LOCXYZ02  "));
    if (NA3 != 0) {
        AY(1) = XYZ(1, NA3) - XYZ(1, NA2);
        AY(2) = XYZ(2, NA3) - XYZ(2, NA2);
        AY(3) = XYZ(3, NA3) - XYZ(3, NA2);
        XPROD(AX.ptr(), AY.ptr(), AZ.ptr());
        VECNORM(AZ.ptr(), IFLAG);
        if (IFLAG == 0) goto L100;
        XPROD(AZ.ptr(), AX.ptr(), AY.ptr());
        return;
    }
    L100:;
    DOTPROD(XAXIS.ptr(), AX.ptr(), XBDIR);
    DOTPROD(YAXIS.ptr(), AX.ptr(), YBDIR);
    DOTPROD(ZAXIS.ptr(), AX.ptr(), ZBDIR);
    AXBDIR = f_abs(XBDIR);
    AYBDIR = f_abs(YBDIR);
    AZBDIR = f_abs(ZBDIR);
    if (AXBDIR >= AYBDIR && AXBDIR > AZBDIR) {
        for (I_ = 1; I_ <= 3; ++I_) {
            AY(I_) = YAXIS(I_) - YBDIR * AX(I_);
        }
        VECNORM(AY.ptr(), IFLAG);
        XPROD(AX.ptr(), AY.ptr(), AZ.ptr());
    } else if (AYBDIR >= AXBDIR && AYBDIR >= AZBDIR) {
        for (I_ = 1; I_ <= 3; ++I_) {
            AY(I_) = ZAXIS(I_) - ZBDIR * AX(I_);
        }
        VECNORM(AY.ptr(), IFLAG);
        XPROD(AX.ptr(), AY.ptr(), AZ.ptr());
    } else {
        for (I_ = 1; I_ <= 3; ++I_) {
            AY(I_) = XAXIS(I_) - XBDIR * AX(I_);
        }
        VECNORM(AY.ptr(), IFLAG);
        XPROD(AX.ptr(), AY.ptr(), AZ.ptr());
    }
    return;
}

void ATOMPIDIR(i64& __restrict__ NATCNT, i64& __restrict__ NBONDS, i64* __restrict__ NBALIST_p, double* __restrict__ XYZ_p, lgc& __restrict__ APIDIR, double* __restrict__ ATMPIDIR_p) {
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    FArr<i64, 1> NBALIST(NBALIST_p, Dim(1, 0));
    FArr<double, 2> XYZ(XYZ_p, 3, Dim(1, 0));
    FArr<double, 1> ATMPIDIR(ATMPIDIR_p, 3);
    double A_s[3];
    FArr<double, 1> A(A_s, 3);
    double B_s[3];
    FArr<double, 1> B(B_s, 3);
    double C_s[3];
    FArr<double, 1> C(C_s, 3);
    double D_s[3];
    FArr<double, 1> D(D_s, 3);
    double TMPDIR_s[3];
    FArr<double, 1> TMPDIR(TMPDIR_s, 3);
    static double XAXIS_s[3];
    FArr<double, 1> XAXIS(XAXIS_s, 3);
    static double YAXIS_s[3];
    FArr<double, 1> YAXIS(YAXIS_s, 3);
    static double ZAXIS_s[3];
    FArr<double, 1> ZAXIS(ZAXIS_s, 3);
    i64 IA{};
    i64 IB{};
    i64 IC{};
    double RVEC{};
    i64 IFLAG{};
    i64 ID{};
    double PROD{};
    double AAPI{};
    double BAPI{};
    double CAPI{};
    i64 IE{};
    double A2{};
    double B2{};
    double C2{};
    double D2{};
    double AB{};
    double AB135{};
    double AC{};
    double AC135{};
    double AD{};
    double AD135{};
    double BC{};
    double BC135{};
    double BD{};
    double BD135{};
    double CD{};
    double CD135{};
    double DAPI{};
    double XBDIR{};
    double YBDIR{};
    double ZBDIR{};
    double AXBDIR{};
    double AYBDIR{};
    double AZBDIR{};
    static bool data_done_ = false;
    if (!data_done_) {
        data_done_ = true;
        XAXIS.at0(0) = 1.0e0;
        XAXIS.at0(1) = 0.0e0;
        XAXIS.at0(2) = 0.0e0;
        YAXIS.at0(0) = 0.0e0;
        YAXIS.at0(1) = 1.0e0;
        YAXIS.at0(2) = 0.0e0;
        ZAXIS.at0(0) = 0.0e0;
        ZAXIS.at0(1) = 0.0e0;
        ZAXIS.at0(2) = 1.0e0;
    }
    if (NBONDS <= 1) {
        APIDIR = 0;
        return;
    }
    IA = NATCNT;
    if (NBONDS == 2) {
        IB = NBALIST(1);
        IC = NBALIST(2);
        A(1) = XYZ(1, IB) - XYZ(1, IA);
        A(2) = XYZ(2, IB) - XYZ(2, IA);
        A(3) = XYZ(3, IB) - XYZ(3, IA);
        B(1) = XYZ(1, IC) - XYZ(1, IA);
        B(2) = XYZ(2, IC) - XYZ(2, IA);
        B(3) = XYZ(3, IC) - XYZ(3, IA);
        XPROD(A.ptr(), B.ptr(), ATMPIDIR.ptr());
        RVEC = std::sqrt(f_pow(ATMPIDIR(1), 2) + f_pow(ATMPIDIR(2), 2) + f_pow(ATMPIDIR(3), 2));
        if (RVEC < 0.1e0) return;
        VECNORM(ATMPIDIR.ptr(), IFLAG);
        if (IFLAG == 1) APIDIR = 1;
        goto L200;
    } else if (NBONDS == 3) {
        IB = NBALIST(1);
        IC = NBALIST(2);
        ID = NBALIST(3);
        A(1) = XYZ(1, IB) - XYZ(1, IA);
        A(2) = XYZ(2, IB) - XYZ(2, IA);
        A(3) = XYZ(3, IB) - XYZ(3, IA);
        B(1) = XYZ(1, IC) - XYZ(1, IA);
        B(2) = XYZ(2, IC) - XYZ(2, IA);
        B(3) = XYZ(3, IC) - XYZ(3, IA);
        C(1) = XYZ(1, ID) - XYZ(1, IA);
        C(2) = XYZ(2, ID) - XYZ(2, IA);
        C(3) = XYZ(3, ID) - XYZ(3, IA);
        XPROD(A.ptr(), B.ptr(), ATMPIDIR.ptr());
        XPROD(B.ptr(), C.ptr(), TMPDIR.ptr());
        DOTPROD(ATMPIDIR.ptr(), TMPDIR.ptr(), PROD);
        if (PROD < 0.0e0) VECINV(TMPDIR.ptr());
        VECAD(ATMPIDIR.ptr(), TMPDIR.ptr(), ATMPIDIR.ptr(), lv<i64>(3));
        XPROD(A.ptr(), C.ptr(), TMPDIR.ptr());
        DOTPROD(ATMPIDIR.ptr(), TMPDIR.ptr(), PROD);
        if (PROD < 0.0e0) VECINV(TMPDIR.ptr());
        VECAD(ATMPIDIR.ptr(), TMPDIR.ptr(), ATMPIDIR.ptr(), lv<i64>(3));
        VECNORM(ATMPIDIR.ptr(), IFLAG);
        if (IFLAG == 0) {
            {
                Out iow_(IOUTVB, nullptr, nullptr);
                iow_ << lit("ERROR IN VECNORM");
            }
        }
        DOTPROD(ATMPIDIR.ptr(), A.ptr(), AAPI);
        DOTPROD(ATMPIDIR.ptr(), B.ptr(), BAPI);
        DOTPROD(ATMPIDIR.ptr(), C.ptr(), CAPI);
        if (AAPI + BAPI + CAPI > 0.0e0) VECINV(ATMPIDIR.ptr());
        APIDIR = 1;
        goto L200;
    } else if (NBONDS == 4) {
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit("WARNING: THIS IS A RARE CASE, PLEASE MAKE SURE");
        }
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit("         YOUR INPUT IS CORRECT.");
        }
        IB = NBALIST(1);
        IC = NBALIST(2);
        ID = NBALIST(3);
        IE = NBALIST(4);
        A(1) = XYZ(1, IB) - XYZ(1, IA);
        A(2) = XYZ(2, IB) - XYZ(2, IA);
        A(3) = XYZ(3, IB) - XYZ(3, IA);
        B(1) = XYZ(1, IC) - XYZ(1, IA);
        B(2) = XYZ(2, IC) - XYZ(2, IA);
        B(3) = XYZ(3, IC) - XYZ(3, IA);
        C(1) = XYZ(1, ID) - XYZ(1, IA);
        C(2) = XYZ(2, ID) - XYZ(2, IA);
        C(3) = XYZ(3, ID) - XYZ(3, IA);
        D(1) = XYZ(1, IE) - XYZ(1, IA);
        D(2) = XYZ(2, IE) - XYZ(2, IA);
        D(3) = XYZ(3, IE) - XYZ(3, IA);
        DOTPROD(A.ptr(), A.ptr(), A2);
        DOTPROD(B.ptr(), B.ptr(), B2);
        DOTPROD(C.ptr(), C.ptr(), C2);
        DOTPROD(D.ptr(), D.ptr(), D2);
        ATMPIDIR(1) = 0.0e0;
        ATMPIDIR(2) = 0.0e0;
        ATMPIDIR(3) = 0.0e0;
        DOTPROD(A.ptr(), B.ptr(), AB);
        AB135 = -(0.707e0 * std::sqrt(A2 * B2));
        if (AB > AB135) {
            XPROD(A.ptr(), B.ptr(), TMPDIR.ptr());
            DOTPROD(ATMPIDIR.ptr(), TMPDIR.ptr(), PROD);
            if (PROD < 0.0e0) VECINV(TMPDIR.ptr());
            VECAD(ATMPIDIR.ptr(), TMPDIR.ptr(), ATMPIDIR.ptr(), lv<i64>(3));
        }
        DOTPROD(A.ptr(), C.ptr(), AC);
        AC135 = -(0.707e0 * std::sqrt(A2 * C2));
        if (AC > AC135) {
            XPROD(A.ptr(), C.ptr(), TMPDIR.ptr());
            DOTPROD(ATMPIDIR.ptr(), TMPDIR.ptr(), PROD);
            if (PROD < 0.0e0) VECINV(TMPDIR.ptr());
            VECAD(ATMPIDIR.ptr(), TMPDIR.ptr(), ATMPIDIR.ptr(), lv<i64>(3));
        }
        DOTPROD(A.ptr(), D.ptr(), AD);
        AD135 = -(0.707e0 * std::sqrt(A2 * D2));
        if (AD > AD135) {
            XPROD(A.ptr(), D.ptr(), TMPDIR.ptr());
            DOTPROD(ATMPIDIR.ptr(), TMPDIR.ptr(), PROD);
            if (PROD < 0.0e0) VECINV(TMPDIR.ptr());
            VECAD(ATMPIDIR.ptr(), TMPDIR.ptr(), ATMPIDIR.ptr(), lv<i64>(3));
        }
        DOTPROD(B.ptr(), C.ptr(), BC);
        BC135 = -(0.707e0 * std::sqrt(B2 * C2));
        if (BC > BC135) {
            XPROD(B.ptr(), C.ptr(), TMPDIR.ptr());
            DOTPROD(ATMPIDIR.ptr(), TMPDIR.ptr(), PROD);
            if (PROD < 0.0e0) VECINV(TMPDIR.ptr());
            VECAD(ATMPIDIR.ptr(), TMPDIR.ptr(), ATMPIDIR.ptr(), lv<i64>(3));
        }
        DOTPROD(B.ptr(), D.ptr(), BD);
        BD135 = -(0.707e0 * std::sqrt(B2 * D2));
        if (BD > BD135) {
            XPROD(B.ptr(), D.ptr(), TMPDIR.ptr());
            DOTPROD(ATMPIDIR.ptr(), TMPDIR.ptr(), PROD);
            if (PROD < 0.0e0) VECINV(TMPDIR.ptr());
            VECAD(ATMPIDIR.ptr(), TMPDIR.ptr(), ATMPIDIR.ptr(), lv<i64>(3));
        }
        DOTPROD(C.ptr(), D.ptr(), CD);
        CD135 = -(0.707e0 * std::sqrt(C2 * D2));
        if (CD > CD135) {
            XPROD(C.ptr(), D.ptr(), TMPDIR.ptr());
            DOTPROD(ATMPIDIR.ptr(), TMPDIR.ptr(), PROD);
            if (PROD < 0.0e0) VECINV(TMPDIR.ptr());
            VECAD(ATMPIDIR.ptr(), TMPDIR.ptr(), ATMPIDIR.ptr(), lv<i64>(3));
        }
        DOTPROD(ATMPIDIR.ptr(), A.ptr(), AAPI);
        DOTPROD(ATMPIDIR.ptr(), B.ptr(), BAPI);
        DOTPROD(ATMPIDIR.ptr(), C.ptr(), CAPI);
        DOTPROD(ATMPIDIR.ptr(), D.ptr(), DAPI);
        if (AAPI + BAPI + CAPI + DAPI > 0.0e0) VECINV(ATMPIDIR.ptr());
        goto L200;
    } else {
        APIDIR = 0;
        return;
    }
    L200:;
    DOTPROD(XAXIS.ptr(), ATMPIDIR.ptr(), XBDIR);
    DOTPROD(YAXIS.ptr(), ATMPIDIR.ptr(), YBDIR);
    DOTPROD(ZAXIS.ptr(), ATMPIDIR.ptr(), ZBDIR);
    AXBDIR = f_abs(XBDIR);
    AYBDIR = f_abs(YBDIR);
    AZBDIR = f_abs(ZBDIR);
    if (AXBDIR > AYBDIR && AXBDIR > AZBDIR) {
        if (XBDIR < 0.0e0) VECINV(ATMPIDIR.ptr());
        return;
    } else if (AYBDIR > AZBDIR) {
        if (YBDIR < 0.0e0) VECINV(ATMPIDIR.ptr());
        return;
    } else if (ZBDIR < 0.0e0) {
        VECINV(ATMPIDIR.ptr());
        return;
    }
    return;
}

void XPROD(double* __restrict__ A_p, double* __restrict__ B_p, double* __restrict__ C_p) {
    FArr<double, 1> A(A_p, 3);
    FArr<double, 1> B(B_p, 3);
    FArr<double, 1> C(C_p, 3);
    C(1) = A(2) * B(3) - A(3) * B(2);
    C(2) = A(3) * B(1) - A(1) * B(3);
    C(3) = A(1) * B(2) - A(2) * B(1);
    return;
}

void DOTPROD(double* __restrict__ A_p, double* __restrict__ B_p, double& __restrict__ C) {
    FArr<double, 1> A(A_p, 3);
    FArr<double, 1> B(B_p, 3);
    C = A(1) * B(1) + A(2) * B(2) + A(3) * B(3);
    return;
}

void VECNORM(double* __restrict__ A_p, i64& __restrict__ IFLAG) {
    FArr<double, 1> A(A_p, 3);
    double C{};
    IFLAG = 0;
    C = A(1) * A(1) + A(2) * A(2) + A(3) * A(3);
    if (C > 1.0e-7) {
        C = std::sqrt(C);
        A(1) = A(1) / C;
        A(2) = A(2) / C;
        A(3) = A(3) / C;
        IFLAG = 1;
    }
    return;
}

void VECINV(double* __restrict__ A_p) {
    FArr<double, 1> A(A_p, 3);
    A(1) = -A(1);
    A(2) = -A(2);
    A(3) = -A(3);
    return;
}

void VECAD(double* __restrict__ A_p, double* __restrict__ B_p, double* __restrict__ C_p, i64& __restrict__ N) {
    FArr<double, 1> A(A_p, Dim(1, 0));
    FArr<double, 1> B(B_p, Dim(1, 0));
    FArr<double, 1> C(C_p, Dim(1, 0));
    i64 I_{};
    for (I_ = 1; I_ <= N; ++I_) {
        C(I_) = A(I_) + B(I_);
    }
    return;
}

void LOOKPIVBO(i64& __restrict__ NATNUMPI, i64& __restrict__ NBONDS, double* __restrict__ FRGXYZ_p, double* __restrict__ FRGORB_p, char* FRGAOLB_p, i64& __restrict__ NAFRAG, i64& __restrict__ NAOFRG, i64& __restrict__ IOLVBO, double* __restrict__ VBOLDIR_p) {
    FArr<double, 2> FRGXYZ(FRGXYZ_p, 3, Dim(1, 0));
    FArr<double, 1> FRGORB(FRGORB_p, Dim(1, 0));
    CArr<1> FRGAOLB(FRGAOLB_p, 12, Dim(1, 0));
    FArr<double, 1> VBOLDIR(VBOLDIR_p, 3);
    char LOBNAME_s[80];
    FStr LOBNAME(LOBNAME_s, 80);
    LOBNAME.fill();
    i64 NATFRAG_s[30];
    FArr<i64, 1> NATFRAG(NATFRAG_s, 30);
    i64 LSTR{};
    i64 IOK{};
    i64 I_{};
    i64 J{};
    i64 INDEXO{};
    static const char FMT_1000[] = "(I4,A12,F10.5)";
    LOBNAME.assign(lit("@#$%"));
    if (NATNUMPI == 1) LOBNAME.assign(lit("$PI-H-IN-HH"));
    if (NATNUMPI == 1) LSTR = 11;
    if (NATNUMPI == 3) LOBNAME.assign(lit("$PI-LI-IN-LIH"));
    if (NATNUMPI == 3) LSTR = 13;
    if (NATNUMPI == 4) LOBNAME.assign(lit("$PI-BE-IN-H2BE"));
    if (NATNUMPI == 4) LSTR = 14;
    if (NATNUMPI == 5) LOBNAME.assign(lit("$PI-B-IN-BH3"));
    if (NATNUMPI == 5) LSTR = 12;
    if (NATNUMPI == 6) LOBNAME.assign(lit("$PI-C-IN-C2H4"));
    if (NATNUMPI == 6) LSTR = 13;
    if (NATNUMPI == 7) LOBNAME.assign(lit("$PI-N-IN-CH2NH"));
    if (NATNUMPI == 7) LSTR = 14;
    if (NATNUMPI == 8) LOBNAME.assign(lit("$PI-O-IN-CH2O"));
    if (NATNUMPI == 8) LSTR = 13;
    if (NATNUMPI == 9) LOBNAME.assign(lit("$PI-F-IN-HF"));
    if (NATNUMPI == 9) LSTR = 11;
    if (NATNUMPI == 11) LOBNAME.assign(lit("$PI-NA-IN-NAH"));
    if (NATNUMPI == 11) LSTR = 13;
    if (NATNUMPI == 12) LOBNAME.assign(lit("$PI-MG-IN-MGH2"));
    if (NATNUMPI == 12) LSTR = 14;
    if (NATNUMPI == 13) LOBNAME.assign(lit("$PI-AL-IN-ALH3"));
    if (NATNUMPI == 13) LSTR = 14;
    if (NATNUMPI == 14) LOBNAME.assign(lit("$PI-SI-IN-SIH3"));
    if (NATNUMPI == 14) LSTR = 14;
    if (NATNUMPI == 15) LOBNAME.assign(lit("$PI-P-IN-PH3"));
    if (NATNUMPI == 15) LSTR = 12;
    if (NATNUMPI == 16) LOBNAME.assign(lit("$PI-S-IN-CH2S"));
    if (NATNUMPI == 16) LSTR = 13;
    if (NATNUMPI == 17) LOBNAME.assign(lit("$PI-CL-IN-HCL"));
    if (NATNUMPI == 17) LSTR = 13;
    if (NATNUMPI == 35) LOBNAME.assign(lit("$PI-BR-IN-HBR"));
    if (NATNUMPI == 35) LSTR = 13;
    if (NATNUMPI == 53) LOBNAME.assign(lit("$PI-I-IN-HI"));
    if (NATNUMPI == 53) LSTR = 11;
    if (NATNUMPI == 7 && NBONDS == 3) LOBNAME.assign(lit("$PI-N-IN-PYRROLE"));
    if (NATNUMPI == 7 && NBONDS == 3) LSTR = 16;
    if (NATNUMPI == 8 && NBONDS == 2) LOBNAME.assign(lit("$PI-O-IN-FURAN"));
    if (NATNUMPI == 8 && NBONDS == 2) LSTR = 14;
    if (NATNUMPI == 16 && NBONDS == 2) LOBNAME.assign(lit("$PI-S-IN-THIOPHENE"));
    if (NATNUMPI == 16 && NBONDS == 2) LSTR = 18;
    LOCTOR(IOLVBO, LOBNAME.p, LSTR, IOK, lv<i64>(0));
    if (IOK != 1) {
        if (NATNUMPI > 2 && NATNUMPI <= 10) {
            LOBNAME.assign(lit("$PI-C-IN-C2H4"));
            LSTR = 13;
        } else if (NATNUMPI > 10 && NATNUMPI <= 18) {
            LOBNAME.assign(lit("$PI-S-IN-CH2S"));
            LSTR = 13;
        }
        LOCTOR(IOLVBO, LOBNAME.p, LSTR, IOK, lv<i64>(0));
        if (IOK != 1) ABORT0(lit("LOOKPIVB03"));
    }
    {
        In ior_(IOLVBO, nullptr, nullptr);
        ior_ >> NAFRAG;
    }
    for (I_ = 1; I_ <= NAFRAG; ++I_) {
        {
            In ior_(IOLVBO, nullptr, nullptr);
            ior_ >> NATFRAG(I_);
            { i64 hi166_ = 3;
            for (J = 1; J <= hi166_; ++J) {
                ior_ >> FRGXYZ(J, I_);
            }
            }
        }
    }
    {
        In ior_(IOLVBO, nullptr, nullptr);
    }
    {
        In ior_(IOLVBO, nullptr, nullptr);
    }
    {
        In ior_(IOLVBO, nullptr, nullptr);
    }
    {
        In ior_(IOLVBO, nullptr, nullptr);
        ior_ >> NAOFRG;
    }
    for (I_ = 1; I_ <= NAOFRG; ++I_) {
        {
            In ior_(IOLVBO, FMT_1000, nullptr);
            ior_ >> INDEXO;
            ior_ >> FRGAOLB(I_);
            ior_ >> FRGORB(I_);
        }
    }
    {
        In ior_(IOLVBO, nullptr, nullptr);
    }
    {
        In ior_(IOLVBO, nullptr, nullptr);
        { i64 hi167_ = 3;
        for (I_ = 1; I_ <= hi167_; ++I_) {
            ior_ >> VBOLDIR(I_);
        }
        }
    }
    if (IOLVBO > 1000000L) {
        {
            Out iow_(6, nullptr, nullptr);
            iow_ << INDEXO;
            iow_ << NATFRAG(1);
        }
    }
    return;
}

void LOOKSIGMA(i64& __restrict__ NATNUM, i64& __restrict__ NBONDS, double* __restrict__ VBOLDIR_p, double* __restrict__ FRGORB_p, char* FRGAOLB_p, i64& __restrict__ NAOFRG, i64& __restrict__ IOLVBO, i64& __restrict__ IERR) {
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    FArr<double, 1> VBOLDIR(VBOLDIR_p, 3);
    FArr<double, 1> FRGORB(FRGORB_p, Dim(1, 0));
    CArr<1> FRGAOLB(FRGAOLB_p, 12, Dim(1, 0));
    char LOBNAME_s[80];
    FStr LOBNAME(LOBNAME_s, 80);
    LOBNAME.fill();
    double FRGXYZ_s[300];
    FArr<double, 2> FRGXYZ(FRGXYZ_s, 3, 100);
    i64 NATFRAG_s[100];
    FArr<i64, 1> NATFRAG(NATFRAG_s, 100);
    i64 NATBAS_s[100];
    FArr<i64, 1> NATBAS(NATBAS_s, 100);
    i64 NATLEV_s[100];
    FArr<i64, 1> NATLEV(NATLEV_s, 100);
    i64 NATLIST_s[100];
    FArr<i64, 1> NATLIST(NATLIST_s, 100);
    i64 LSTR{};
    i64 IOK{};
    i64 NAFRAG{};
    i64 I_{};
    i64 J{};
    i64 NATORB{};
    i64 NAOTOTAL{};
    i64 K{};
    i64 INDEXO{};
    static const char FMT_1000[] = "(I4,A12,F10.5)";
    LOBNAME.assign(lit("@#$%"));
    if (NATNUM == 1) LOBNAME.assign(lit("$SIGMA-H-"));
    if (NATNUM == 3) LOBNAME.assign(lit("$SIGMA-LI"));
    if (NATNUM == 4) LOBNAME.assign(lit("$SIGMA-BE"));
    if (NATNUM == 5) LOBNAME.assign(lit("$SIGMA-B-"));
    if (NATNUM == 7) LOBNAME.assign(lit("$SIGMA-N-"));
    if (NATNUM == 8) LOBNAME.assign(lit("$SIGMA-O-"));
    if (NATNUM == 9) LOBNAME.assign(lit("$SIGMA-F-"));
    if (NATNUM == 11) LOBNAME.assign(lit("$SIGMA-NA"));
    if (NATNUM == 12) LOBNAME.assign(lit("$SIGMA-MG"));
    if (NATNUM == 13) LOBNAME.assign(lit("$SIGMA-AL"));
    if (NATNUM == 14) LOBNAME.assign(lit("$SIGMA-SI"));
    if (NATNUM == 15) LOBNAME.assign(lit("$SIGMA-P-"));
    if (NATNUM == 16) LOBNAME.assign(lit("$SIGMA-S-"));
    if (NATNUM == 17) LOBNAME.assign(lit("$SIGMA-CL"));
    if (NATNUM == 35) LOBNAME.assign(lit("$SIGMA-BR"));
    if (NATNUM == 53) LOBNAME.assign(lit("$SIGMA-I-"));
    if (NATNUM == 1) LSTR = 9;
    if (NATNUM == 3) LSTR = 9;
    if (NATNUM == 4) LSTR = 9;
    if (NATNUM == 5) LSTR = 9;
    if (NATNUM == 7) LSTR = 9;
    if (NATNUM == 8) LSTR = 9;
    if (NATNUM == 9) LSTR = 9;
    if (NATNUM == 11) LSTR = 9;
    if (NATNUM == 12) LSTR = 9;
    if (NATNUM == 13) LSTR = 9;
    if (NATNUM == 14) LSTR = 9;
    if (NATNUM == 15) LSTR = 9;
    if (NATNUM == 16) LSTR = 9;
    if (NATNUM == 17) LSTR = 9;
    if (NATNUM == 35) LSTR = 9;
    if (NATNUM == 53) LSTR = 9;
    if (NATNUM == 6 && NBONDS >= 4) {
        LOBNAME.assign(lit("$SIGMA-C-SP3"));
        LSTR = 12;
    }
    if (NATNUM == 6 && NBONDS == 3) {
        LOBNAME.assign(lit("$SIGMA-C-SP2"));
        LSTR = 12;
    }
    if (NATNUM == 6 && NBONDS <= 2) {
        LOBNAME.assign(lit("$SIGMA-C-SP1"));
        LSTR = 12;
    }
    if ((fcmp(LOBNAME, lit("@#$%")) == 0)) {
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit("UNKNOWN VBO TYPE, STOP!");
        }
        ABORT0(lit("LOOKSIGMA0"));
    }
    LOCTOR(IOLVBO, LOBNAME.p, LSTR, IOK, lv<i64>(0));
    if (IOK != 1) {
        if (NATNUM > 2 && NATNUM <= 10) {
            LOBNAME.assign(lit("$SIGMA-C-"));
            LSTR = 8;
        } else if (NATNUM > 10 && NATNUM <= 18) {
            LOBNAME.assign(lit("$SIGMA-S-"));
            LSTR = 8;
        }
        LOCTOR(IOLVBO, LOBNAME.p, LSTR, IOK, lv<i64>(0));
        if (IOK != 1) {
            {
                Out iow_(IOUTVB, nullptr, nullptr);
                iow_ << lit("ERR:LOOKSGM03");
            }
            IERR = 1;
            return;
        }
    }
    {
        In ior_(IOLVBO, nullptr, nullptr);
        ior_ >> NAFRAG;
    }
    for (I_ = 1; I_ <= NAFRAG; ++I_) {
        {
            In ior_(IOLVBO, nullptr, nullptr);
            ior_ >> NATFRAG(I_);
            { i64 hi168_ = 3;
            for (J = 1; J <= hi168_; ++J) {
                ior_ >> FRGXYZ(J, I_);
            }
            }
            ior_ >> NATLEV(I_);
        }
    }
    {
        In ior_(IOLVBO, nullptr, nullptr);
    }
    {
        In ior_(IOLVBO, nullptr, nullptr);
        ior_ >> NATORB;
    }
    {
        In ior_(IOLVBO, nullptr, nullptr);
        { i64 hi169_ = NATORB;
        for (I_ = 1; I_ <= hi169_; ++I_) {
            ior_ >> NATLIST(I_);
        }
        }
    }
    {
        In ior_(IOLVBO, nullptr, nullptr);
        { i64 hi170_ = NATORB;
        for (I_ = 1; I_ <= hi170_; ++I_) {
            ior_ >> NATBAS(I_);
        }
        }
    }
    NAOTOTAL = 0;
    for (K = 1; K <= NATORB; ++K) {
        for (I_ = NAOTOTAL + 1; I_ <= NAOTOTAL + NATBAS(K); ++I_) {
            {
                In ior_(IOLVBO, FMT_1000, nullptr);
                ior_ >> INDEXO;
                ior_ >> FRGAOLB(I_);
                ior_ >> FRGORB(I_);
            }
        }
        NAOTOTAL = NAOTOTAL + NATBAS(K);
    }
    NAOFRG = NATBAS(1);
    {
        In ior_(IOLVBO, nullptr, nullptr);
    }
    {
        In ior_(IOLVBO, nullptr, nullptr);
        { i64 hi171_ = 3;
        for (I_ = 1; I_ <= hi171_; ++I_) {
            ior_ >> VBOLDIR(I_);
        }
        }
    }
    if (IOLVBO > 1000000L) {
        {
            Out iow_(6, nullptr, nullptr);
            iow_ << INDEXO;
            iow_ << NATFRAG(1);
            iow_ << NATLEV(1);
        }
    }
    if (IOLVBO > 1000000L) {
        {
            Out iow_(6, nullptr, nullptr);
            iow_ << FRGXYZ(1, 1);
            iow_ << NATLIST(1);
        }
    }
    return;
}

void LOOKPI(i64& __restrict__ NATNUM, i64& __restrict__ NBONDS, double* __restrict__ VBOLDIR_p, double* __restrict__ FRGORB_p, char* FRGAOLB_p, i64& __restrict__ NAOFRG, i64& __restrict__ IOLVBO) {
    FArr<double, 1> VBOLDIR(VBOLDIR_p, 3);
    FArr<double, 1> FRGORB(FRGORB_p, Dim(1, 0));
    CArr<1> FRGAOLB(FRGAOLB_p, 12, Dim(1, 0));
    char LOBNAME_s[80];
    FStr LOBNAME(LOBNAME_s, 80);
    LOBNAME.fill();
    double FRGXYZ_s[300];
    FArr<double, 2> FRGXYZ(FRGXYZ_s, 3, 100);
    i64 NATFRAG_s[100];
    FArr<i64, 1> NATFRAG(NATFRAG_s, 100);
    i64 NATBAS_s[100];
    FArr<i64, 1> NATBAS(NATBAS_s, 100);
    i64 NATLEV_s[100];
    FArr<i64, 1> NATLEV(NATLEV_s, 100);
    i64 NATLIST_s[100];
    FArr<i64, 1> NATLIST(NATLIST_s, 100);
    i64 LSTR{};
    i64 IOK{};
    i64 NAFRAG{};
    i64 I_{};
    i64 J{};
    i64 NATORB{};
    i64 NAOTOTAL{};
    i64 K{};
    i64 INDEXO{};
    static const char FMT_1000[] = "(I4,A12,F10.5)";
    LOBNAME.assign(lit("@#$%"));
    if (NATNUM == 1) LOBNAME.assign(lit("$PI-H-IN-HH"));
    if (NATNUM == 1) LSTR = 11;
    if (NATNUM == 3) LOBNAME.assign(lit("$PI-LI-IN-LIH"));
    if (NATNUM == 3) LSTR = 13;
    if (NATNUM == 4) LOBNAME.assign(lit("$PI-BE-IN-H2BE"));
    if (NATNUM == 4) LSTR = 14;
    if (NATNUM == 5) LOBNAME.assign(lit("$PI-B-IN-BH3"));
    if (NATNUM == 5) LSTR = 12;
    if (NATNUM == 6) LOBNAME.assign(lit("$PI-C-IN-C2H4"));
    if (NATNUM == 6) LSTR = 13;
    if (NATNUM == 7) LOBNAME.assign(lit("$PI-N-IN-CH2NH"));
    if (NATNUM == 7) LSTR = 14;
    if (NATNUM == 8) LOBNAME.assign(lit("$PI-O-IN-CH2O"));
    if (NATNUM == 8) LSTR = 13;
    if (NATNUM == 9) LOBNAME.assign(lit("$PI-F-IN-HF"));
    if (NATNUM == 9) LSTR = 11;
    if (NATNUM == 11) LOBNAME.assign(lit("$PI-NA-IN-NAH"));
    if (NATNUM == 11) LSTR = 13;
    if (NATNUM == 12) LOBNAME.assign(lit("$PI-MG-IN-MGH2"));
    if (NATNUM == 12) LSTR = 14;
    if (NATNUM == 13) LOBNAME.assign(lit("$PI-AL-IN-ALH3"));
    if (NATNUM == 13) LSTR = 14;
    if (NATNUM == 14) LOBNAME.assign(lit("$PI-SI-IN-SIH3"));
    if (NATNUM == 14) LSTR = 14;
    if (NATNUM == 15) LOBNAME.assign(lit("$PI-P-IN-PH3"));
    if (NATNUM == 15) LSTR = 12;
    if (NATNUM == 16) LOBNAME.assign(lit("$PI-S-IN-CH2S"));
    if (NATNUM == 16) LSTR = 13;
    if (NATNUM == 17) LOBNAME.assign(lit("$PI-CL-IN-HCL"));
    if (NATNUM == 17) LSTR = 13;
    if (NATNUM == 35) LOBNAME.assign(lit("$PI-BR-IN-HBR"));
    if (NATNUM == 35) LSTR = 13;
    if (NATNUM == 53) LOBNAME.assign(lit("$PI-I-IN-HI"));
    if (NATNUM == 53) LSTR = 11;
    if (NATNUM == 7 && NBONDS == 3) LOBNAME.assign(lit("$PI-N-IN-PYRROLE"));
    if (NATNUM == 7 && NBONDS == 3) LSTR = 16;
    if (NATNUM == 8 && NBONDS == 2) LOBNAME.assign(lit("$PI-O-IN-FURAN"));
    if (NATNUM == 8 && NBONDS == 2) LSTR = 14;
    if (NATNUM == 16 && NBONDS == 2) LOBNAME.assign(lit("$PI-S-IN-THIOPHENE"));
    if (NATNUM == 16 && NBONDS == 2) LSTR = 18;
    LOCTOR(IOLVBO, LOBNAME.p, LSTR, IOK, lv<i64>(1));
    if (IOK != 1) {
        if (NATNUM > 2 && NATNUM <= 10) {
            LOBNAME.assign(lit("$PI-C-IN-C2H4"));
            LSTR = 13;
        } else if (NATNUM > 10 && NATNUM <= 18) {
            LOBNAME.assign(lit("$PI-S-IN-CH2S"));
            LSTR = 13;
        }
        LOCTOR(IOLVBO, LOBNAME.p, LSTR, IOK, lv<i64>(1));
        if (IOK != 1) ABORT0(lit("LOOKPI03  "));
    }
    if (IOK != 1) ABORT0(lit("LOOKPI04  "));
    {
        In ior_(IOLVBO, nullptr, nullptr);
        ior_ >> NAFRAG;
    }
    for (I_ = 1; I_ <= NAFRAG; ++I_) {
        {
            In ior_(IOLVBO, nullptr, nullptr);
            ior_ >> NATFRAG(I_);
            { i64 hi172_ = 3;
            for (J = 1; J <= hi172_; ++J) {
                ior_ >> FRGXYZ(J, I_);
            }
            }
            ior_ >> NATLEV(I_);
        }
    }
    {
        In ior_(IOLVBO, nullptr, nullptr);
    }
    {
        In ior_(IOLVBO, nullptr, nullptr);
        ior_ >> NATORB;
    }
    {
        In ior_(IOLVBO, nullptr, nullptr);
        { i64 hi173_ = NATORB;
        for (I_ = 1; I_ <= hi173_; ++I_) {
            ior_ >> NATLIST(I_);
        }
        }
    }
    {
        In ior_(IOLVBO, nullptr, nullptr);
        { i64 hi174_ = NATORB;
        for (I_ = 1; I_ <= hi174_; ++I_) {
            ior_ >> NATBAS(I_);
        }
        }
    }
    NAOTOTAL = 0;
    for (K = 1; K <= NATORB; ++K) {
        for (I_ = NAOTOTAL + 1; I_ <= NAOTOTAL + NATBAS(K); ++I_) {
            {
                In ior_(IOLVBO, FMT_1000, nullptr);
                ior_ >> INDEXO;
                ior_ >> FRGAOLB(I_);
                ior_ >> FRGORB(I_);
            }
        }
        NAOTOTAL = NAOTOTAL + NATBAS(K);
    }
    NAOFRG = NATBAS(1);
    {
        In ior_(IOLVBO, nullptr, nullptr);
    }
    {
        In ior_(IOLVBO, nullptr, nullptr);
        { i64 hi175_ = 3;
        for (I_ = 1; I_ <= hi175_; ++I_) {
            ior_ >> VBOLDIR(I_);
        }
        }
    }
    if (IOLVBO > 1000000L) {
        {
            Out iow_(6, nullptr, nullptr);
            iow_ << INDEXO;
            iow_ << NATFRAG(1);
            iow_ << NATLEV(1);
        }
    }
    if (IOLVBO > 1000000L) {
        {
            Out iow_(6, nullptr, nullptr);
            iow_ << FRGXYZ(1, 1);
            iow_ << NATLIST(1);
        }
    }
    return;
}

void LOOKLP(i64& __restrict__ NATNUM, double* __restrict__ VBOLDIR_p, double* __restrict__ FRGORB_p, char* FRGAOLB_p, i64& __restrict__ NAOFRG, i64& __restrict__ LPDEX, i64& __restrict__ IOLVBO) {
    FArr<double, 1> VBOLDIR(VBOLDIR_p, 3);
    FArr<double, 1> FRGORB(FRGORB_p, Dim(1, 0));
    CArr<1> FRGAOLB(FRGAOLB_p, 12, Dim(1, 0));
    char LOBNAME_s[80];
    FStr LOBNAME(LOBNAME_s, 80);
    LOBNAME.fill();
    double FRGXYZ_s[300];
    FArr<double, 2> FRGXYZ(FRGXYZ_s, 3, 100);
    i64 NATFRAG_s[100];
    FArr<i64, 1> NATFRAG(NATFRAG_s, 100);
    i64 NATBAS_s[100];
    FArr<i64, 1> NATBAS(NATBAS_s, 100);
    i64 NATLEV_s[100];
    FArr<i64, 1> NATLEV(NATLEV_s, 100);
    i64 NATLIST_s[100];
    FArr<i64, 1> NATLIST(NATLIST_s, 100);
    i64 LSTR{};
    i64 IOK{};
    i64 NAFRAG{};
    i64 I_{};
    i64 J{};
    i64 NATORB{};
    i64 NAOTOTAL{};
    i64 K{};
    i64 INDEXO{};
    static const char FMT_1000[] = "(I4,A12,F10.5)";
    LOBNAME.assign(lit("@#$%"));
    LSTR = 4;
    if (NATNUM == 7 && LPDEX == 1) LOBNAME.assign(lit("$LP1-N-"));
    if (NATNUM == 7) LSTR = 7;
    if (NATNUM == 8 && LPDEX == 1) LOBNAME.assign(lit("$LP1-O-"));
    if (NATNUM == 8 && LPDEX == 2) LOBNAME.assign(lit("$LP2-O-"));
    if (NATNUM == 8) LSTR = 7;
    if (NATNUM == 9 && LPDEX == 1) LOBNAME.assign(lit("$LP1-F-"));
    if (NATNUM == 9 && LPDEX > 1) LOBNAME.assign(lit("$LP2-F-"));
    if (NATNUM == 9) LSTR = 7;
    if (NATNUM == 15 && LPDEX == 1) LOBNAME.assign(lit("$LP1-P-"));
    if (NATNUM == 15) LSTR = 7;
    if (NATNUM == 16 && LPDEX == 1) LOBNAME.assign(lit("$LP1-S-"));
    if (NATNUM == 16 && LPDEX > 1) LOBNAME.assign(lit("$LP2-S-"));
    if (NATNUM == 16) LSTR = 7;
    if (NATNUM == 17 && LPDEX == 1) LOBNAME.assign(lit("$LP1-CL"));
    if (NATNUM == 17 && LPDEX > 1) LOBNAME.assign(lit("$LP2-CL"));
    if (NATNUM == 17) LSTR = 7;
    if (NATNUM == 35 && LPDEX == 1) LOBNAME.assign(lit("$LP1-BR"));
    if (NATNUM == 35 && LPDEX > 1) LOBNAME.assign(lit("$LP2-BR"));
    if (NATNUM == 35) LSTR = 7;
    if (NATNUM == 53 && LPDEX == 1) LOBNAME.assign(lit("$LP1-I-"));
    if (NATNUM == 53 && LPDEX > 1) LOBNAME.assign(lit("$LP2-I-"));
    if (NATNUM == 53) LSTR = 7;
    LOCTOR(IOLVBO, LOBNAME.p, LSTR, IOK, lv<i64>(1));
    if (IOK != 1) {
        if (NATNUM > 2 && NATNUM <= 10) {
            LOBNAME.assign(lit("$LP1-N-"));
            LSTR = 7;
        } else if (NATNUM > 10 && NATNUM <= 18) {
            LOBNAME.assign(lit("$LP1-P-"));
            LSTR = 7;
        }
        LOCTOR(IOLVBO, LOBNAME.p, LSTR, IOK, lv<i64>(1));
        if (IOK != 1) ABORT0(lit("LOOKLP03  "));
    }
    if (IOK != 1) ABORT0(lit("LOOKLP04  "));
    {
        In ior_(IOLVBO, nullptr, nullptr);
        ior_ >> NAFRAG;
    }
    for (I_ = 1; I_ <= NAFRAG; ++I_) {
        {
            In ior_(IOLVBO, nullptr, nullptr);
            ior_ >> NATFRAG(I_);
            { i64 hi176_ = 3;
            for (J = 1; J <= hi176_; ++J) {
                ior_ >> FRGXYZ(J, I_);
            }
            }
            ior_ >> NATLEV(I_);
        }
    }
    {
        In ior_(IOLVBO, nullptr, nullptr);
    }
    {
        In ior_(IOLVBO, nullptr, nullptr);
        ior_ >> NATORB;
    }
    {
        In ior_(IOLVBO, nullptr, nullptr);
        { i64 hi177_ = NATORB;
        for (I_ = 1; I_ <= hi177_; ++I_) {
            ior_ >> NATLIST(I_);
        }
        }
    }
    {
        In ior_(IOLVBO, nullptr, nullptr);
        { i64 hi178_ = NATORB;
        for (I_ = 1; I_ <= hi178_; ++I_) {
            ior_ >> NATBAS(I_);
        }
        }
    }
    NAOTOTAL = 0;
    for (K = 1; K <= NATORB; ++K) {
        for (I_ = NAOTOTAL + 1; I_ <= NAOTOTAL + NATBAS(K); ++I_) {
            {
                In ior_(IOLVBO, FMT_1000, nullptr);
                ior_ >> INDEXO;
                ior_ >> FRGAOLB(I_);
                ior_ >> FRGORB(I_);
            }
        }
        NAOTOTAL = NAOTOTAL + NATBAS(K);
    }
    NAOFRG = NATBAS(1);
    {
        In ior_(IOLVBO, nullptr, nullptr);
    }
    {
        In ior_(IOLVBO, nullptr, nullptr);
        { i64 hi179_ = 3;
        for (I_ = 1; I_ <= hi179_; ++I_) {
            ior_ >> VBOLDIR(I_);
        }
        }
    }
    if (IOLVBO > 1000000L) {
        {
            Out iow_(6, nullptr, nullptr);
            iow_ << INDEXO;
            iow_ << NATFRAG(1);
            iow_ << NATLEV(1);
        }
    }
    if (IOLVBO > 1000000L) {
        {
            Out iow_(6, nullptr, nullptr);
            iow_ << FRGXYZ(1, 1);
            iow_ << NATLIST(1);
        }
    }
    return;
}

void LOCTOR(i64& __restrict__ IUNIT, char* STRING_p, i64& __restrict__ LEN, i64& __restrict__ IOK, i64& __restrict__ IWARN) {
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    CArr<1> STRING(STRING_p, 1, Dim(1, 0));
    char A_s[80];
    FStr A(A_s, 80);
    A.fill();
    char TEMP_s[80];
    FStr TEMP(TEMP_s, 80);
    TEMP.fill();
    i64 I_{};
    static const char FMT_1000[] = "(/' End of file. String ',A10, ' was not found')";
    IOCtl io_;
    TEMP.assign(lit("          "));
    f_rewind(IUNIT);
    IOK = 0;
    for (I_ = 1; I_ <= LEN; ++I_) {
        sub(TEMP, I_, I_).assign(STRING(I_));
    }
    L200:;
    io_ = IOCtl();
    {
        In ior_(IUNIT, lit("(A80)"), &io_);
        ior_ >> A;
    }
    if (io_.end) goto L500;
    if (io_.err) goto L500;
    for (I_ = 1; I_ <= 80 - LEN; ++I_) {
        if ((fcmp(sub(A, I_, I_ + LEN - 1), sub(TEMP, 1, LEN)) == 0)) goto L220;
    }
    goto L200;
    L220:;
    IOK = 1;
    return;
    L500:;
    if (IWARN > 0) {
        {
            Out iow_(IOUTVB, FMT_1000, nullptr);
            iow_ << TEMP;
        }
    }
    IOK = 0;
    return;
}

void LOCTOR2(i64& __restrict__ IUNIT, char* STRING_p, i64& __restrict__ LEN, i64& __restrict__ IOK, i64& __restrict__ IWARN, FStr A) {
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    CArr<1> STRING(STRING_p, 1, Dim(1, 0));
    char TEMP_s[80];
    FStr TEMP(TEMP_s, 80);
    TEMP.fill();
    i64 I_{};
    static const char FMT_1000[] = "(/' End of file. String ',A10, ' was not found')";
    IOCtl io_;
    TEMP.assign(lit("          "));
    f_rewind(IUNIT);
    IOK = 0;
    for (I_ = 1; I_ <= LEN; ++I_) {
        sub(TEMP, I_, I_).assign(STRING(I_));
    }
    L200:;
    io_ = IOCtl();
    {
        In ior_(IUNIT, lit("(A80)"), &io_);
        ior_ >> A;
    }
    if (io_.end) goto L500;
    for (I_ = 1; I_ <= 80 - LEN; ++I_) {
        if ((fcmp(sub(A, I_, I_ + LEN - 1), sub(TEMP, 1, LEN)) == 0)) goto L220;
    }
    goto L200;
    L220:;
    IOK = 1;
    return;
    L500:;
    if (IWARN > 0) {
        {
            Out iow_(IOUTVB, FMT_1000, nullptr);
            iow_ << TEMP;
        }
    }
    IOK = 0;
    return;
}
