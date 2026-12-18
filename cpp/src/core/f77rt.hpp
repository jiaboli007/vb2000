// Minimal Fortran runtime support for the translated VB2000 code.
// Provides: 1-based array views (FArr/CArr), fixed-length strings (FStr), Fortran intrinsics with
// Fortran semantics, and a Fortran-compatible record I/O layer (formatted, list-directed, unformatted
// sequential and direct access).
#pragma once
#include <algorithm>
#include <cmath>
#include <complex>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#include <string>
#include <type_traits>
#include <vector>

typedef int64_t i64;
typedef int64_t lgc;  // default LOGICAL has the width of default INTEGER (-fdefault-integer-8)

// ----------------------------------------------------------------------------- strings
struct FStr {
    char* p = nullptr;
    i64 n = 0;
    FStr() = default;
    FStr(char* p_, i64 n_) : p(p_), n(n_) {}
    FStr(const char* s) : p(const_cast<char*>(s)), n((i64)std::strlen(s)) {}
    // Fortran assignment: truncate or blank pad
    void assign(const FStr& s) const {
        if (s.n >= n) {
            if (n > 0) std::memmove(p, s.p, (size_t)n);
        } else {
            if (s.n > 0) std::memmove(p, s.p, (size_t)s.n);
            std::memset(p + s.n, ' ', (size_t)(n - s.n));
        }
    }
    void fill(char c = ' ') const { if (n > 0) std::memset(p, c, (size_t)n); }
};

struct FTmp {
    std::string s;
    FTmp() = default;
    explicit FTmp(std::string v) : s(std::move(v)) {}
    operator FStr() { return FStr(&s[0], (i64)s.size()); }
};

inline FStr lit(const char* s) { return FStr(s); }
inline FTmp cat(const FStr& a, const FStr& b) {
    std::string r;
    r.reserve((size_t)(a.n + b.n));
    r.append(a.p, (size_t)a.n);
    r.append(b.p, (size_t)b.n);
    return FTmp(std::move(r));
}
inline FStr sub(const FStr& s, i64 lo, i64 hi) { return FStr(s.p + (lo - 1), hi >= lo ? hi - lo + 1 : 0); }
inline int fcmp(const FStr& a, const FStr& b) {
    i64 m = std::min(a.n, b.n);
    int c = m > 0 ? std::memcmp(a.p, b.p, (size_t)m) : 0;
    if (c) return c < 0 ? -1 : 1;
    for (i64 i = m; i < a.n; ++i) if (a.p[i] != ' ') return (unsigned char)a.p[i] > ' ' ? 1 : -1;
    for (i64 i = m; i < b.n; ++i) if (b.p[i] != ' ') return (unsigned char)b.p[i] > ' ' ? -1 : 1;
    return 0;
}
inline i64 f_len_trim(const FStr& s) {
    i64 n = s.n;
    while (n > 0 && s.p[n - 1] == ' ') --n;
    return n;
}
inline FStr f_trim(const FStr& s) { return FStr(s.p, f_len_trim(s)); }
inline i64 f_index(const FStr& s, const FStr& t, lgc back = 0) {
    if (t.n == 0) return back ? s.n + 1 : 1;
    if (t.n > s.n) return 0;
    if (!back) {
        for (i64 i = 0; i + t.n <= s.n; ++i) if (!std::memcmp(s.p + i, t.p, (size_t)t.n)) return i + 1;
    } else {
        for (i64 i = s.n - t.n; i >= 0; --i) if (!std::memcmp(s.p + i, t.p, (size_t)t.n)) return i + 1;
    }
    return 0;
}
inline i64 f_ichar(const FStr& s) { return s.n > 0 ? (unsigned char)s.p[0] : 0; }
inline FTmp f_char(i64 c) { return FTmp(std::string(1, (char)c)); }
inline FTmp f_adjustl(const FStr& s) {
    i64 i = 0;
    while (i < s.n && s.p[i] == ' ') ++i;
    return FTmp(std::string(s.p + i, (size_t)(s.n - i)) + std::string((size_t)i, ' '));
}
inline FTmp f_adjustr(const FStr& s) {
    i64 t = f_len_trim(s);
    return FTmp(std::string((size_t)(s.n - t), ' ') + std::string(s.p, (size_t)t));
}
inline FTmp f_repeat(const FStr& s, i64 k) {
    std::string r;
    for (i64 i = 0; i < k; ++i) r.append(s.p, (size_t)s.n);
    return FTmp(std::move(r));
}
FTmp f_compiler_version();

// ----------------------------------------------------------------------------- array views
struct Dim {
    i64 lb, ext;
    Dim(i64 n) : lb(1), ext(n) {}
    Dim(i64 l, i64 e) : lb(l), ext(e) {}
};

// 1-based (or arbitrary lower bound) column-major view over caller-owned storage.
template <class T, int R>
struct FArr {
    T* base = nullptr;  // pointer such that base[linear index of (i,j,..)] addresses element (i,j,..)
    T* p0 = nullptr;    // first element
    i64 stride[R];
    i64 ext[R];
    FArr() { for (int k = 0; k < R; ++k) stride[k] = ext[k] = 0; }
    template <class... D>
    FArr(T* p, D... d) {
        static_assert(sizeof...(D) == R, "rank mismatch");
        Dim dims[R] = {Dim(d)...};
        p0 = p;
        i64 s = 1, off = 0;
        for (int k = 0; k < R; ++k) {
            stride[k] = s;
            ext[k] = dims[k].ext;
            off += dims[k].lb * s;
            s *= dims[k].ext;
        }
        base = p - off;
    }
    template <class... I>
    T& operator()(I... ix) const {
        static_assert(sizeof...(I) == R, "rank mismatch");
        i64 idx[R] = {(i64)ix...};
        i64 o = 0;
        for (int k = 0; k < R; ++k) o += idx[k] * stride[k];
        return base[o];
    }
    T* ptr() const { return p0; }
    T& at0(i64 k) const { return p0[k]; }
    i64 size() const { i64 n = 1; for (int k = 0; k < R; ++k) n *= ext[k]; return n; }
};

// Rank 1-3 views are specialised so that index arithmetic stays in registers in hot loops.
template <class T>
struct FArr<T, 1> {
    T* base = nullptr;
    T* p0 = nullptr;
    i64 n0 = 0;
    FArr() = default;
    FArr(T* p, Dim d0) : base(p ? p - d0.lb : nullptr), p0(p), n0(d0.ext) {}
    T& operator()(i64 i) const { return base[i]; }
    T* ptr() const { return p0; }
    T& at0(i64 k) const { return p0[k]; }
    i64 size() const { return n0; }
};

template <class T>
struct FArr<T, 2> {
    T* base = nullptr;
    T* p0 = nullptr;
    i64 s1 = 0, n0 = 0, n1 = 0;
    FArr() = default;
    FArr(T* p, Dim d0, Dim d1)
        : base(p ? p - d0.lb - d1.lb * d0.ext : nullptr), p0(p), s1(d0.ext), n0(d0.ext), n1(d1.ext) {}
    T& operator()(i64 i, i64 j) const { return base[i + j * s1]; }
    T* ptr() const { return p0; }
    T& at0(i64 k) const { return p0[k]; }
    i64 size() const { return n0 * n1; }
};

template <class T>
struct FArr<T, 3> {
    T* base = nullptr;
    T* p0 = nullptr;
    i64 s1 = 0, s2 = 0, n0 = 0, n1 = 0, n2 = 0;
    FArr() = default;
    FArr(T* p, Dim d0, Dim d1, Dim d2)
        : base(p ? p - d0.lb - d1.lb * d0.ext - d2.lb * d0.ext * d1.ext : nullptr), p0(p), s1(d0.ext), s2(d0.ext * d1.ext),
          n0(d0.ext), n1(d1.ext), n2(d2.ext) {}
    T& operator()(i64 i, i64 j, i64 k) const { return base[i + j * s1 + k * s2]; }
    T* ptr() const { return p0; }
    T& at0(i64 k) const { return p0[k]; }
    i64 size() const { return n0 * n1 * n2; }
};

// character array: elements are FStr views of fixed length
template <int R>
struct CArr {
    char* base = nullptr;
    char* p0 = nullptr;
    i64 len = 0;
    i64 stride[R];
    i64 ext[R];
    CArr() { for (int k = 0; k < R; ++k) stride[k] = ext[k] = 0; }
    template <class... D>
    CArr(char* p, i64 len_, D... d) : len(len_) {
        static_assert(sizeof...(D) == R, "rank mismatch");
        Dim dims[R] = {Dim(d)...};
        p0 = p;
        i64 s = 1, off = 0;
        for (int k = 0; k < R; ++k) {
            stride[k] = s;
            ext[k] = dims[k].ext;
            off += dims[k].lb * s;
            s *= dims[k].ext;
        }
        base = p - off * len;
    }
    template <class... I>
    FStr operator()(I... ix) const {
        i64 idx[R] = {(i64)ix...};
        i64 o = 0;
        for (int k = 0; k < R; ++k) o += idx[k] * stride[k];
        return FStr(base + o * len, len);
    }
    char* ptr() const { return p0; }
    FStr at0(i64 k) const { return FStr(p0 + k * len, len); }
    i64 size() const { i64 n = 1; for (int k = 0; k < R; ++k) n *= ext[k]; return n; }
};

// temporary lvalue for expressions passed to by-reference scalar dummies
template <class T>
struct LV {
    T v;
    operator T&() { return v; }
};
template <class T, class U>
inline LV<T> lv(U&& x) { return LV<T>{static_cast<T>(x)}; }

// ----------------------------------------------------------------------------- intrinsics
template <class T> inline T f_abs(T x) { return x < 0 ? -x : x; }
inline double f_abs(double x) { return std::fabs(x); }
inline float f_abs(float x) { return std::fabs(x); }
template <class A, class B> inline typename std::common_type<A, B>::type f_max2(A a, B b) {
    typedef typename std::common_type<A, B>::type T;
    return (T)a >= (T)b ? (T)a : (T)b;
}
template <class A, class B> inline typename std::common_type<A, B>::type f_min2(A a, B b) {
    typedef typename std::common_type<A, B>::type T;
    return (T)a <= (T)b ? (T)a : (T)b;
}
template <class A> inline A f_max(A a) { return a; }
template <class A, class B, class... C>
inline auto f_max(A a, B b, C... c) { return f_max(f_max2(a, b), c...); }
template <class A> inline A f_min(A a) { return a; }
template <class A, class B, class... C>
inline auto f_min(A a, B b, C... c) { return f_min(f_min2(a, b), c...); }
template <class A, class B>
inline typename std::common_type<A, B>::type f_mod(A a, B b) {
    typedef typename std::common_type<A, B>::type T;
    if constexpr (std::is_integral<T>::value) return (T)a % (T)b;
    else return std::fmod((T)a, (T)b);
}
template <class A, class B>
inline A f_sign(A a, B b) {
    A m = f_abs(a);
    bool neg;
    if constexpr (std::is_floating_point<B>::value) neg = std::signbit(b);
    else neg = b < 0;
    return neg ? -m : m;
}
template <class A, class B>
inline typename std::common_type<A, B>::type f_dim(A a, B b) {
    typedef typename std::common_type<A, B>::type T;
    return (T)a > (T)b ? (T)a - (T)b : (T)0;
}
inline i64 f_nint(double x) { return (i64)std::llround(x); }
inline i64 f_ishft(i64 x, i64 s) { return s >= 0 ? (i64)((uint64_t)x << s) : (i64)((uint64_t)x >> (-s)); }
template <class A, class B>
constexpr auto f_pow(A a, B b) {
    if constexpr (std::is_integral<B>::value) {
        if constexpr (std::is_integral<A>::value) {
            i64 base = a, e = b;
            if (e < 0) return (i64)(base == 1 ? 1 : (base == -1 ? ((e & 1) ? -1 : 1) : 0));
            i64 y = (e & 1) ? base : 1;
            uint64_t n = (uint64_t)e;
            while (n >>= 1) { base = base * base; if (n & 1) y = y * base; }
            return y;
        } else {
            A x = a;
            uint64_t n = b < 0 ? (uint64_t)(-(i64)b) : (uint64_t)b;
            A y = (n & 1) ? x : (A)1;
            while (n >>= 1) { x = x * x; if (n & 1) y = y * x; }
            return b < 0 ? (A)1 / y : y;
        }
    } else {
        typedef typename std::common_type<A, B>::type T;
        return std::pow((T)a, (T)b);
    }
}
template <class T>
inline i64 f_dotrip(T lo, T hi, T st) {
    if constexpr (std::is_integral<T>::value) {
        i64 n = (hi - lo + st) / st;
        return n > 0 ? n : 0;
    } else {
        double n = std::floor((double)(hi - lo + st) / (double)st);
        return n > 0 ? (i64)n : 0;
    }
}
inline double f_huge(double) { return 1.7976931348623157e308; }
inline double f_tiny(double) { return 2.2250738585072014e-308; }
inline double f_epsilon(double) { return 2.220446049250313e-16; }

// ----------------------------------------------------------------------------- I/O
struct IOCtl {
    i64 iostat = 0;
    bool end = false, err = false, eor = false;
};

struct Lg {  // marks a LOGICAL expression in output lists
    i64 v;
    explicit Lg(i64 x) : v(x) {}
};
struct LgRef {
    i64& v;
};
inline LgRef lgr(i64& x) { return LgRef{x}; }

// format argument: nullptr -> list directed
struct FmtArg {
    std::string s;
    bool list = false;
    FmtArg(std::nullptr_t) : list(true) {}
    FmtArg(const char* c) : s(c) {}
    FmtArg(const FStr& f) : s(f.p, (size_t)f.n) {}
    FmtArg(FTmp&& f) : s(std::move(f.s)) {}
};

class Out {
public:
    Out(i64 unit, FmtArg fmt, IOCtl* c = nullptr, FStr advance = FStr());
    Out(FStr internal, FmtArg fmt, IOCtl* c = nullptr);
    ~Out();
    Out& operator<<(i64 v);
    Out& operator<<(int v) { return *this << (i64)v; }
    Out& operator<<(double v);
    Out& operator<<(float v);
    Out& operator<<(const FStr& s);
    Out& operator<<(FTmp&& s) { return *this << FStr(s); }
    Out& operator<<(Lg v);
    Out(const Out&) = delete;

private:
    struct Impl;
    Impl* d;
};

class In {
public:
    In(i64 unit, FmtArg fmt, IOCtl* c = nullptr, FStr advance = FStr());
    In(FStr internal, FmtArg fmt, IOCtl* c = nullptr);
    ~In();
    In& operator>>(i64& v);
    In& operator>>(double& v);
    In& operator>>(float& v);
    In& operator>>(const FStr& s);
    In& operator>>(LgRef v);
    In(const In&) = delete;

private:
    struct Impl;
    Impl* d;
};

class UOut {
public:
    UOut(i64 unit, i64 rec = -1, IOCtl* c = nullptr);
    ~UOut();
    UOut& operator<<(i64 v) { put(&v, 8); return *this; }
    UOut& operator<<(int v) { i64 x = v; put(&x, 8); return *this; }
    UOut& operator<<(double v) { put(&v, 8); return *this; }
    UOut& operator<<(float v) { put(&v, 4); return *this; }
    UOut& operator<<(const FStr& s) { put(s.p, (size_t)s.n); return *this; }
    UOut& operator<<(FTmp&& s) { return *this << FStr(s); }
    UOut& operator<<(Lg v) { put(&v.v, 8); return *this; }
    UOut(const UOut&) = delete;

private:
    void put(const void* p, size_t n) {
        const char* c = static_cast<const char*>(p);
        buf_.insert(buf_.end(), c, c + n);
    }
    i64 unit_, rec_;
    IOCtl* ctl_;
    std::vector<char> buf_;
};

class UIn {
public:
    UIn(i64 unit, i64 rec = -1, IOCtl* c = nullptr);
    ~UIn();
    UIn& operator>>(i64& v) { get(&v, 8); return *this; }
    UIn& operator>>(double& v) { get(&v, 8); return *this; }
    UIn& operator>>(float& v) { get(&v, 4); return *this; }
    UIn& operator>>(const FStr& s) { get(s.p, (size_t)s.n); return *this; }
    UIn& operator>>(LgRef v) { get(&v.v, 8); return *this; }
    UIn(const UIn&) = delete;

private:
    void get(void* p, size_t n) {
        if (pos_ + n <= buf_.size()) {
            std::memcpy(p, buf_.data() + pos_, n);
            pos_ += n;
        } else {
            get_slow(p, n);
        }
    }
    void get_slow(void* p, size_t n);
    i64 unit_, rec_;
    IOCtl* ctl_;
    std::vector<char> buf_;
    size_t pos_ = 0;
    bool ok_ = true;
};

struct OpenSpec {
    std::string file_s_, status_s_, access_s_, form_s_, blank_s_, action_s_, position_s_;
    bool has_file = false, has_status = false, has_access = false, has_form = false, has_recl = false;
    i64 recl_ = 0;
    static void str(const FStr& s, std::string& out) { out.assign(s.p, (size_t)f_len_trim(s)); }
    OpenSpec& file(const FStr& s) { has_file = true; str(s, file_s_); return *this; }
    OpenSpec& status(const FStr& s) { has_status = true; str(s, status_s_); return *this; }
    OpenSpec& access(const FStr& s) { has_access = true; str(s, access_s_); return *this; }
    OpenSpec& form(const FStr& s) { has_form = true; str(s, form_s_); return *this; }
    OpenSpec& blank(const FStr& s) { str(s, blank_s_); return *this; }
    OpenSpec& action(const FStr& s) { str(s, action_s_); return *this; }
    OpenSpec& position(const FStr& s) { str(s, position_s_); return *this; }
    OpenSpec& recl(i64 n) { has_recl = true; recl_ = n; return *this; }
};
void f_open(i64 unit, const OpenSpec& spec, IOCtl* c = nullptr);
void f_open_map(i64 unit, const FStr& file, IOCtl& c);
const std::string& f_unit_name(i64 unit);
void f_close(i64 unit, const FStr& status = FStr(), IOCtl* c = nullptr);
void f_rewind(i64 unit);
void f_finish_map(i64 unit);

// Streaming equivalent of a list-directed `READ(unit,*) (ints(i), i=1,count)` (dest == nullptr
// discards the values). It never holds a whole record in memory, so it suits the MAP files, whose
// records can be many gigabytes long. Like any READ it ends by consuming the rest of the record.
void f_read_ints32(i64 unit, int32_t* dest, i64 count);
void f_backspace(i64 unit);
void f_endfile(i64 unit);

struct InquireSpec {
    bool has_file = false, has_unit = false;
    std::string file_s_;
    i64 unit_ = 0;
    lgc* exist_ = nullptr;
    lgc* opened_ = nullptr;
    i64* number_ = nullptr;
    lgc* named_ = nullptr;
    i64* recl_ = nullptr;
    i64* nextrec_ = nullptr;
    InquireSpec& file(const FStr& s) { has_file = true; OpenSpec::str(s, file_s_); return *this; }
    InquireSpec& unit(i64 u) { has_unit = true; unit_ = u; return *this; }
    InquireSpec& exist(lgc& x) { exist_ = &x; return *this; }
    InquireSpec& opened(lgc& x) { opened_ = &x; return *this; }
    InquireSpec& number(i64& x) { number_ = &x; return *this; }
    InquireSpec& named(lgc& x) { named_ = &x; return *this; }
    InquireSpec& recl(i64& x) { recl_ = &x; return *this; }
    InquireSpec& nextrec(i64& x) { nextrec_ = &x; return *this; }
};
void f_inquire(const InquireSpec& q, IOCtl* c = nullptr);

[[noreturn]] void f_stop();
[[noreturn]] void f_stop(const FStr& msg);
[[noreturn]] void f_stop(i64 code);
void f77_init(int argc, char** argv);
void f77_finish();

// library routines callable from translated code
void GETARG(i64 n, const FStr& s);
void GETENV(const FStr& name, const FStr& val);
void FLUSH(i64 unit);
void CPU_TIME(double& t);
void CPU_TIME(float& t);
