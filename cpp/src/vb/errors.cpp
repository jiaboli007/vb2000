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

// Abort and size checks
// Translated from vb2000.f by tools/f2cpp (direct translation, Fortran names and
// semantics preserved).  Routines: ABORT0, ABRTVB, SIZEABT
#include "vb2000_decl.hpp"

void ABORT0(FStr MESSAGE) {
    i64& IOUTVB = cb_FILNAM.IOUTVB;
    FStr FSTR(cb_FILNAM.FSTR, 64);
    FStr RWFFILE(cb_FILNAM.RWFFILE, 64);
    FStr INTFILE(cb_FILNAM.INTFILE, 64);
    FStr LOCFILE(cb_FILNAM.LOCFILE, 64);
    i64& LENFIL = cb_FILNAM.LENFIL;
    CArr<1> FUNIT(cb_FILNAM.FUNIT, 3, 10);
    {
        Out iow_(IOUTVB, nullptr, nullptr);
        iow_ << lit("PROGRAM STOPPED AT ");
        iow_ << sub(MESSAGE, 1, 10);
    }
    {
        Out iow_(IOUTVB, nullptr, nullptr);
        iow_ << lit("PLEASE CHECK YOUR INPUT OR CONTACT THE AUTHORS AT");
    }
    {
        Out iow_(IOUTVB, nullptr, nullptr);
        iow_ << lit("BITZER@IQ.UFRJ.BR WITH THIS ERROR MESSAGE AND");
    }
    {
        Out iow_(IOUTVB, nullptr, nullptr);
        iow_ << lit("INPUT/OUTPUT FILES");
    }
    FLUSH(IOUTVB);
    f_stop();
}

void ABRTVB() {
    i64 IW{};
    FLUSH(IW);
    f_stop();
}

void SIZEABT(i64& __restrict__ N, i64& __restrict__ M, FStr CH1, FStr CH2, i64& __restrict__ IOUTVB, lgc& __restrict__ ABORT) {
    static const char FMT_1[] = "(\" VARIABLE EXCEEDS PARAMETER \",A6)";
    static const char FMT_2[] = "(1X,A12,\" =\",I6,\" IS GREATER THAN OR EQUAL TO \",A6,\" =\",I6)";
    static const char FMT_3[] = "(\" IN vb2000.src, CHANGE \",A6,\" BY A GLOBAL EDIT OF \")";
    static const char FMT_4[] = "(\" ALSO CHANGE \",A6,\" IN maxcen.inc FOR vb2000ints.src\")";
    {
        Out iow_(IOUTVB, FMT_1, nullptr);
        iow_ << CH2;
    }
    {
        Out iow_(IOUTVB, FMT_2, nullptr);
        iow_ << CH1;
        iow_ << N;
        iow_ << CH2;
        iow_ << M;
    }
    if ((fcmp(CH2, lit("MAXNAB")) == 0)) {
        {
            Out iow_(IOUTVB, lit("(\" SEE MANUAL ON HOW TO CHANGE THIS.\")"), nullptr);
        }
    } else {
        {
            Out iow_(IOUTVB, FMT_3, nullptr);
            iow_ << CH2;
        }
        {
            Out iow_(IOUTVB, lit("(1X,\"/\",A6,\"=\",I0,\"/\")"), nullptr);
            iow_ << CH2;
            iow_ << M;
        }
        if ((fcmp(CH2, lit("MAXBLL")) != 0)) {
        }
    }
    if ((fcmp(CH2, lit("MAXPRM")) == 0)) goto L5;
    {
        Out iow_(IOUTVB, FMT_4, nullptr);
        iow_ << CH2;
    }
    L5:;
    if (ABORT) {
        ABRTVB();
    }
    return;
}
