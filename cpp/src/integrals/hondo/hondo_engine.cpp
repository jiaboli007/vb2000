// Copyright (C) 2018 Jiabo Li, Brian Duke, and Roy McWeeny
// GPL-3.0-or-later, see COPYING.
//
// IntegralEngine implementation on top of the HONDO-derived integral package in this directory.
// The package communicates through sequential files (the ".V81" one-electron file and the ".V82"
// two-electron file); this class keeps that detail away from the VB code.
#include <string>

#include "integrals/integral_engine.hpp"
#include "vb2000_decl.hpp"

namespace vb2000 {

namespace {

class HondoEngine : public IntegralEngine {
public:
    const char* name() const override { return "hondo"; }

    MolecularIntegralInfo compute(const std::string& source_file) override {
        i64 iao2e = unit("IAO2E   ");
        openTwoElectronFile(iao2e);
        f_rewind(iao2e);
        char buf[64];
        FStr src(buf, 64);
        src.fill();
        src.assign(FStr(source_file.c_str()));
        MolecularIntegralInfo info;
        i64 nbasis = 0, natom = 0, nele = 0, restart = 0;
        double enuc = 0.0;
        CALCINT(src, enuc, nbasis, natom, nele, restart);
        info.nbasis = nbasis;
        info.natom = natom;
        info.nelectrons = nele;
        info.nuclear_repulsion = enuc;
        return info;
    }

    void read1e(double* S, double* H) override {
        i64 iao1e = unit("IAO1E   ");
        RHND1E(iao1e, S, H);
    }

    void read2e(double* G) override {
        i64 iao2e = unit("IAO2E   ");
        RD2E00(iao2e, G);
    }

    void rewind2e() override { f_rewind(unit("IAO2E   ")); }

    int64_t next2eBlock(double* value, int64_t* i, int64_t* j, int64_t* k, int64_t* l) override {
        i64 iao2e = unit("IAO2E   ");
        i64 nint = 0;
        IJKLG0(iao2e, value, i, j, k, l, nint);
        return nint;
    }

    void finish() override {
        if (opened_) f_close(unit("IAO2E   "), FStr());
        opened_ = false;
    }

private:
    bool opened_ = false;

    static i64 unit(const char* name) {
        i64 u = 0;
        GETIOUNIT(FStr(name), u);
        return u;
    }

    void openTwoElectronFile(i64 iao2e) {
        if (opened_) return;
        i64 lenfil = cb_FILNAM.LENFIL;
        std::string stem(cb_FILNAM.FSTR, (size_t)lenfil);
        std::string file = stem + "." + std::string(cb_FILNAM.FUNIT + 3, 3);
        f_open(iao2e, OpenSpec().file(FStr(file.c_str())).status(lit("UNKNOWN")).access(lit("SEQUENTIAL")).form(lit("UNFORMATTED")));
        opened_ = true;
    }
};

}  // namespace

std::unique_ptr<IntegralEngine> createHondoEngine() { return std::make_unique<HondoEngine>(); }

}  // namespace vb2000
