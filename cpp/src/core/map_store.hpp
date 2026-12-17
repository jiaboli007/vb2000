// Copyright (C) 2018 Jiabo Li, Brian Duke, and Roy McWeeny
// GPL-3.0-or-later, see COPYING.
//
// Storage for the algebrant MAP records (MAP(3, record), INTEGER*4 in the Fortran program).
//
// The Fortran code declares MAP as a static COMMON array of MM records (MM = 3.25e9 for systems up to
// 22 electrons, 39 GB). Here the records live in one block that grows with each MAP type that is loaded
// and is exactly as large as the records that were read. The block is grown with realloc, which
// remaps (does not copy) large blocks, so a 20+ GB MAP file is never held twice.
//
// A pointer obtained from data() is invalidated by reserve(): rebind array views after LOADMAP.
#pragma once

#include <cstdint>
#include <cstdlib>

namespace vb2000 {

// Upper limit on in-core MAP records (the Fortran PARAMETER MM); not an allocation.
inline constexpr int64_t kMapRecordLimit = 3250000000LL;

// The limit in force: kMapRecordLimit, or VB2000_MAP_LIMIT (records) if set. A smaller limit keeps
// large MAP files on disk (slower, but bounded memory) and lets the disk path be tested.
inline int64_t mapRecordLimit() {
    static const int64_t limit = [] {
        const char* text = std::getenv("VB2000_MAP_LIMIT");
        const long long value = text ? std::atoll(text) : 0;
        return value > 0 ? static_cast<int64_t>(value) : kMapRecordLimit;
    }();
    return limit;
}

class MapStore {
public:
    MapStore() = default;
    ~MapStore() { std::free(data_); }
    MapStore(const MapStore&) = delete;
    MapStore& operator=(const MapStore&) = delete;

    // Make room for at least `records` records. Returns false if the memory is not available.
    bool reserve(int64_t records) {
        if (records <= capacity_) return true;
        void* p = std::realloc(data_, static_cast<size_t>(records) * 3 * sizeof(int32_t));
        if (!p) return false;
        data_ = static_cast<int32_t*>(p);
        capacity_ = records;
        return true;
    }

    int32_t* data() const { return data_; }
    int64_t capacity() const { return capacity_; }

private:
    int32_t* data_ = nullptr;
    int64_t capacity_ = 0;
};

inline MapStore& mapStore() {
    static MapStore store;
    return store;
}

}  // namespace vb2000
