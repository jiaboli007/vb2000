// Copyright (C) 2018 Jiabo Li, Brian Duke, and Roy McWeeny
// GPL-3.0-or-later, see COPYING.
//
// CachedEngine: decorator that keeps the integrals of any IntegralEngine in memory.  It is selected with
// VB2000_INTEGRALS=hondo-cached.  Besides saving file traffic it is the reference example of an engine that
// supplies the integrals purely through the IntegralEngine interface (no files shared with the VB code),
// which is what a replacement based on an external integral library has to provide.
#include <algorithm>
#include <vector>

#include "integrals/integral_engine.hpp"

namespace vb2000 {

namespace {

struct Block {
    std::vector<double> value;
    std::vector<int64_t> i, j, k, l;
};

class CachedEngine : public IntegralEngine {
public:
    explicit CachedEngine(std::unique_ptr<IntegralEngine> inner) : inner_(std::move(inner)) {}

    const char* name() const override { return "hondo-cached"; }

    MolecularIntegralInfo compute(const std::string& source_file) override {
        info_ = inner_->compute(source_file);
        const int64_t n = info_.nbasis;
        s_.assign((size_t)(n * (n + 1) / 2), 0.0);
        h_.assign((size_t)(n * (n + 1) / 2), 0.0);
        inner_->read1e(s_.data(), h_.data());
        blocks_.clear();
        const int64_t cap = inner_->maxBlockSize();
        std::vector<double> v((size_t)cap);
        std::vector<int64_t> i((size_t)cap), j((size_t)cap), k((size_t)cap), l((size_t)cap);
        inner_->rewind2e();
        for (;;) {
            int64_t m = inner_->next2eBlock(v.data(), i.data(), j.data(), k.data(), l.data());
            if (m <= 0) break;
            Block b;
            b.value.assign(v.begin(), v.begin() + m);
            b.i.assign(i.begin(), i.begin() + m);
            b.j.assign(j.begin(), j.begin() + m);
            b.k.assign(k.begin(), k.begin() + m);
            b.l.assign(l.begin(), l.begin() + m);
            blocks_.push_back(std::move(b));
        }
        next_ = 0;
        return info_;
    }

    void read1e(double* S, double* H) override {
        std::copy(s_.begin(), s_.end(), S);
        std::copy(h_.begin(), h_.end(), H);
    }

    void read2e(double* G) override {
        for (const Block& b : blocks_) {
            for (size_t m = 0; m < b.value.size(); ++m) {
                int64_t ij = pair(b.i[m], b.j[m]);
                int64_t kl = pair(b.k[m], b.l[m]);
                if (ij < kl) std::swap(ij, kl);
                G[ij * (ij - 1) / 2 + kl - 1] = b.value[m];
            }
        }
    }

    void rewind2e() override { next_ = 0; }

    int64_t next2eBlock(double* value, int64_t* i, int64_t* j, int64_t* k, int64_t* l) override {
        if (next_ >= blocks_.size()) return 0;
        const Block& b = blocks_[next_++];
        std::copy(b.value.begin(), b.value.end(), value);
        std::copy(b.i.begin(), b.i.end(), i);
        std::copy(b.j.begin(), b.j.end(), j);
        std::copy(b.k.begin(), b.k.end(), k);
        std::copy(b.l.begin(), b.l.end(), l);
        return (int64_t)b.value.size();
    }

    int64_t maxBlockSize() const override { return inner_->maxBlockSize(); }
    void finish() override { inner_->finish(); }

private:
    static int64_t pair(int64_t a, int64_t b) { return a >= b ? a * (a - 1) / 2 + b : b * (b - 1) / 2 + a; }

    std::unique_ptr<IntegralEngine> inner_;
    MolecularIntegralInfo info_;
    std::vector<double> s_, h_;
    std::vector<Block> blocks_;
    size_t next_ = 0;
};

}  // namespace

std::unique_ptr<IntegralEngine> createCachedEngine(std::unique_ptr<IntegralEngine> inner) {
    return std::make_unique<CachedEngine>(std::move(inner));
}

}  // namespace vb2000
