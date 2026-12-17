// Copyright (C) 2018 Jiabo Li, Brian Duke, and Roy McWeeny
// GPL-3.0-or-later, see COPYING.
//
// Array with one guard word before its first element. The algebrant routines index their
// integral and overlap inputs with 1-based indices and occasionally read element 0 (the value
// is always multiplied by zero). The original program found a neighbouring word there; a zero
// guard keeps that read inside the allocation and well defined.
#pragma once

#include <cstddef>
#include <vector>

namespace vb2000 {

class PaddedArray {
public:
    PaddedArray() : storage_(1, 0.0) {}
    explicit PaddedArray(size_t n) : storage_(n + 1, 0.0) {}

    void resize(size_t n) { storage_.assign(n + 1, 0.0); }
    size_t size() const { return storage_.size() - 1; }
    double* data() { return storage_.data() + 1; }
    double& operator[](size_t i) { return storage_[i + 1]; }

private:
    std::vector<double> storage_;
};

}  // namespace vb2000
