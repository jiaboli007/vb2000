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

// Random numbers, clock, data storage
// Translated from vb2000.f by tools/f2cpp (direct translation, Fortran names and
// semantics preserved).  Routines: VBRAND, XCLOCK, DSTORE
#include "vb2000_decl.hpp"

double VBRAND(i64& __restrict__ I_) {
    static double RSEED{};
    double result_{};
    double TEMP{};
    i64 ITEMP{};
    if (I_ != 0) RSEED = double(I_);
    if (f_abs(RSEED) < 0.1e0) RSEED = RSEED + 0.5e0;
    TEMP = f_abs(std::sin(RSEED * 100.0e0));
    ITEMP = i64(TEMP * 1.0e7);
    RSEED = TEMP * 1.0e7 - double(ITEMP);
    result_ = RSEED;
    return result_;
    return result_;
}

double XCLOCK() {
    double TIM{};
    double result_{};
    CPU_TIME(TIM);
    result_ = TIM;
    return result_;
    return result_;
}

void DSTORE(i64& __restrict__ IDATYP, i64& __restrict__ IRWTYP, i64& __restrict__ ISIZE, i64& __restrict__ IDREC, i64* __restrict__ INTDAT_p, double* __restrict__ DBLDAT_p) {
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    FArr<i64, 1> INTDAT(INTDAT_p, Dim(1, 0));
    FArr<double, 1> DBLDAT(DBLDAT_p, Dim(1, 0));
    char FILENAME_s[80];
    FStr FILENAME(FILENAME_s, 80);
    FILENAME.fill();
    i64 IOTEMP{};
    i64 I_{};
    GETIOUNIT(lit("IOTEMP  "), IOTEMP);
    if (IDREC < 1 || IDREC > 5) ABORT0(lit("DSTORE0001"));
    if (IDREC == 2) FILENAME.assign(cat(sub(FSTR, 1, LENFIL), lit(".TEMP02")));
    if (IDREC == 3) FILENAME.assign(cat(sub(FSTR, 1, LENFIL), lit(".TEMP03")));
    if (IDREC == 4) FILENAME.assign(cat(sub(FSTR, 1, LENFIL), lit(".TEMP04")));
    if (IDREC == 5) FILENAME.assign(cat(sub(FSTR, 1, LENFIL), lit(".TEMP05")));
    if (IDREC == 6) FILENAME.assign(cat(sub(FSTR, 1, LENFIL), lit(".TEMP06")));
    if (IDREC == 7) FILENAME.assign(cat(sub(FSTR, 1, LENFIL), lit(".TEMP07")));
    if (IDREC == 8) FILENAME.assign(cat(sub(FSTR, 1, LENFIL), lit(".TEMP08")));
    if (IDREC == 9) FILENAME.assign(cat(sub(FSTR, 1, LENFIL), lit(".TEMP09")));
    f_open(IOTEMP, OpenSpec().file(FILENAME).status(lit("UNKNOWN")).access(lit("SEQUENTIAL")).form(lit("UNFORMATTED")));
    if (IRWTYP == 0 && IDATYP == 0) {
        {
            UIn ior_(IOTEMP, -1, nullptr);
            { i64 hi374_ = ISIZE;
            for (I_ = 1; I_ <= hi374_; ++I_) {
                ior_ >> DBLDAT(I_);
            }
            }
        }
    } else if (IRWTYP == 1 && IDATYP == 0) {
        {
            UOut iow_(IOTEMP, -1, nullptr);
            { i64 hi375_ = ISIZE;
            for (I_ = 1; I_ <= hi375_; ++I_) {
                iow_ << DBLDAT(I_);
            }
            }
        }
    } else if (IRWTYP == 0 && IDATYP == 1) {
        {
            UIn ior_(IOTEMP, -1, nullptr);
            { i64 hi376_ = ISIZE;
            for (I_ = 1; I_ <= hi376_; ++I_) {
                ior_ >> INTDAT(I_);
            }
            }
        }
    } else if (IRWTYP == 1 && IDATYP == 1) {
        {
            UOut iow_(IOTEMP, -1, nullptr);
            { i64 hi377_ = ISIZE;
            for (I_ = 1; I_ <= hi377_; ++I_) {
                iow_ << INTDAT(I_);
            }
            }
        }
    } else {
        {
            Out iow_(IOUTVB, nullptr, nullptr);
            iow_ << lit("UNKNOWN DATA TYPE AND READ/WRITE FLAG");
        }
        ABORT0(lit("DSTORE0002"));
    }
    f_close(IOTEMP, FStr());
    return;
}
