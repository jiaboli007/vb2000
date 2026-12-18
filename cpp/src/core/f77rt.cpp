// Fortran runtime support: record-oriented I/O compatible with gfortran behaviour for the subset used
// by VB2000 (formatted sequential, list-directed, unformatted sequential, unformatted direct access).
#include "f77rt.hpp"

#include <sys/stat.h>
#include <unistd.h>

#include <cctype>
#include <cstdint>
#include <functional>
#include <stdexcept>
#include <cerrno>
#include <ctime>
#include <memory>
#include <unordered_map>
#include <zlib.h>

// ============================================================================= units
namespace {

struct UnitState {
    FILE* f = nullptr;
    gzFile gzip = nullptr;
    std::vector<char> gzip_buffer;
    size_t gzip_pos = 0;
    size_t gzip_end = 0;
    bool open = false;
    bool formatted = true;
    bool direct = false;
    bool std_stream = false;
    bool scratch = false;
    bool wrote = false;      // last operation on a sequential file was a write
    bool at_eof = false;
    i64 recl = 0;
    i64 nextrec = 1;
    std::string name;
};

std::unordered_map<i64, UnitState>& units() {
    static std::unordered_map<i64, UnitState> u;
    return u;
}

int g_argc = 0;
char** g_argv = nullptr;

void init_std_units() {
    auto& u = units();
    if (!u.empty()) return;
    UnitState in;  in.f = stdin;  in.open = true; in.std_stream = true; in.name = "stdin";
    UnitState out; out.f = stdout; out.open = true; out.std_stream = true; out.name = "stdout";
    UnitState err; err.f = stderr; err.open = true; err.std_stream = true; err.name = "stderr";
    u[5] = in; u[6] = out; u[0] = err;
}

[[noreturn]] void rt_error(const char* msg, i64 unit = -1) {
    std::fflush(stdout);
    if (unit >= 0) std::fprintf(stderr, "At unit %lld: Fortran runtime error: %s\n", (long long)unit, msg);
    else std::fprintf(stderr, "Fortran runtime error: %s\n", msg);
    std::fflush(stderr);
    std::exit(2);
}

bool fill_gzip_buffer(UnitState& u, i64 unit) {
    if (u.gzip_pos < u.gzip_end) return true;
    int n = gzread(u.gzip, u.gzip_buffer.data(), static_cast<unsigned>(u.gzip_buffer.size()));
    if (n <= 0) {
        int err = Z_OK;
        const char* message = gzerror(u.gzip, &err);
        if (n < 0 || (err != Z_OK && err != Z_STREAM_END)) {
            rt_error(("Cannot read gzip MAP file '" + u.name + "': " + message).c_str(), unit);
        }
        return false;
    }
    u.gzip_pos = 0;
    u.gzip_end = static_cast<size_t>(n);
    return true;
}

void truncate_here(UnitState& u) {
    if (u.wrote && u.f && !u.std_stream && !u.direct) {
        std::fflush(u.f);
        long pos = std::ftell(u.f);
        if (pos >= 0 && ftruncate(fileno(u.f), pos) != 0) { /* ignore */ }
    }
    u.wrote = false;
}

UnitState& get_unit(i64 n, bool create = true) {
    init_std_units();
    auto it = units().find(n);
    if (it != units().end() && it->second.open) return it->second;
    if (!create) rt_error("unit not open", n);
    // implicit open of fort.N
    UnitState u;
    char nm[64];
    std::snprintf(nm, sizeof nm, "fort.%lld", (long long)n);
    u.name = nm;
    u.f = std::fopen(nm, "w+");
    if (!u.f) rt_error("cannot open implicit unit file", n);
    u.open = true;
    units()[n] = u;
    return units()[n];
}

void to_seq_read(UnitState& u) {
    if (u.wrote) {
        truncate_here(u);
    }
}

}  // namespace

// ============================================================================= format parsing
namespace {

struct FItem {
    char kind = 0;  // I F E D G A L X T t(TL) r(TR) / : S(string) P (scale) ( (group) B(blank) $ N(ES) n(EN)
    int rep = 1, w = -1, d = -1, e = -1;
    std::string str;
    std::vector<FItem> sub;
};

struct ParsedFmt {
    std::vector<FItem> items;
    size_t rev = 0;
    bool has_data = false;
};

bool is_data_kind(char k) {
    return k == 'I' || k == 'F' || k == 'E' || k == 'D' || k == 'G' || k == 'A' || k == 'L' || k == 'N' || k == 'n';
}

struct FmtParser {
    const std::string& s;
    size_t i = 0;
    explicit FmtParser(const std::string& str) : s(str) {}
    void ws() { while (i < s.size() && (s[i] == ' ' || s[i] == '\t')) ++i; }
    bool num(int& v) {
        ws();
        if (i >= s.size() || !std::isdigit((unsigned char)s[i])) return false;
        v = 0;
        while (i < s.size() && std::isdigit((unsigned char)s[i])) v = v * 10 + (s[i++] - '0');
        return true;
    }
    std::vector<FItem> list() {  // after '('
        std::vector<FItem> out;
        for (;;) {
            ws();
            if (i >= s.size()) return out;
            if (s[i] == ')') { ++i; return out; }
            if (s[i] == ',') { ++i; continue; }
            out.push_back(item());
        }
    }
    FItem item() {
        FItem it;
        ws();
        int n = 0;
        bool hasn = false;
        int sign = 1;
        if (s[i] == '-' || s[i] == '+') { if (s[i] == '-') sign = -1; ++i; }
        if (num(n)) hasn = true;
        n *= sign;
        ws();
        char c = std::toupper((unsigned char)s[i]);
        if (c == '(') {
            ++i;
            it.kind = '(';
            it.rep = hasn ? n : 1;
            it.sub = list();
            return it;
        }
        if (c == '\'' || c == '"') {
            ++i;
            std::string str;
            while (i < s.size()) {
                if (s[i] == c) {
                    if (i + 1 < s.size() && s[i + 1] == c) { str += c; i += 2; continue; }
                    ++i;
                    break;
                }
                str += s[i++];
            }
            it.kind = 'S';
            it.str = str;
            return it;
        }
        if (c == '/') { ++i; it.kind = '/'; it.rep = hasn ? n : 1; return it; }
        if (c == ':') { ++i; it.kind = ':'; return it; }
        if (c == '$') { ++i; it.kind = '$'; return it; }
        if ((c == 'H') && hasn) {  // Hollerith nH...
            ++i;
            it.kind = 'S';
            it.str = s.substr(i, (size_t)n);
            i += (size_t)n;
            return it;
        }
        // letters
        std::string name;
        while (i < s.size() && std::isalpha((unsigned char)s[i])) {
            name += (char)std::toupper((unsigned char)s[i]);
            ++i;
            if (name == "P" || name == "X" || name == "I" || name == "F" || name == "L" || name == "A" || name == "D" ||
                name == "E" || name == "G" || name == "T" || name == "BN" || name == "BZ" || name == "S" || name == "SP" ||
                name == "SS" || name == "TL" || name == "TR" || name == "ES" || name == "EN")
                break;
        }
        // handle e.g. "ES" (E followed by S) greedy issue
        if (name == "E" && i < s.size() && (s[i] == 'S' || s[i] == 's' || s[i] == 'N' || s[i] == 'n')) {
            name += (char)std::toupper((unsigned char)s[i]);
            ++i;
        }
        if (name == "T" && i < s.size() && (s[i] == 'L' || s[i] == 'l' || s[i] == 'R' || s[i] == 'r')) {
            name += (char)std::toupper((unsigned char)s[i]);
            ++i;
        }
        if (name == "S" && i < s.size() && (s[i] == 'P' || s[i] == 'p' || s[i] == 'S' || s[i] == 's')) {
            name += (char)std::toupper((unsigned char)s[i]);
            ++i;
        }
        if (name == "B" || name == "BN" || name == "BZ") { it.kind = 'B'; return it; }
        if (name == "S" || name == "SP" || name == "SS") { it.kind = 'B'; return it; }
        if (name == "P") { it.kind = 'P'; it.w = hasn ? n : 0; return it; }
        if (name == "X") { it.kind = 'X'; it.w = hasn ? n : 1; return it; }
        if (name == "T") { it.kind = 'T'; int v = 1; num(v); it.w = v; return it; }
        if (name == "TL") { it.kind = 't'; int v = 1; num(v); it.w = v; return it; }
        if (name == "TR") { it.kind = 'r'; int v = 1; num(v); it.w = v; return it; }
        char k = name.empty() ? '?' : name[0];
        if (name == "ES") k = 'N';
        if (name == "EN") k = 'n';
        it.kind = k;
        it.rep = hasn ? n : 1;
        if (k == 'A' || k == 'L' || k == 'I' || k == 'F' || k == 'E' || k == 'D' || k == 'G' || k == 'N' || k == 'n') {
            int v;
            if (num(v)) it.w = v;
            ws();
            if (i < s.size() && s[i] == '.') {
                ++i;
                if (num(v)) it.d = v;
            }
            ws();
            if (i < s.size() && (s[i] == 'E' || s[i] == 'e') && (k == 'E' || k == 'D' || k == 'G' || k == 'N' || k == 'n')) {
                ++i;
                if (num(v)) it.e = v;
            }
        }
        if (k == '?') throw std::runtime_error("bad format: " + s);
        return it;
    }
};

std::shared_ptr<ParsedFmt> parse_format(const std::string& text) {
    static std::unordered_map<std::string, std::shared_ptr<ParsedFmt>> cache;
    auto it = cache.find(text);
    if (it != cache.end()) return it->second;
    auto pf = std::make_shared<ParsedFmt>();
    FmtParser p(text);
    p.ws();
    if (p.i >= text.size() || text[p.i] != '(') rt_error(("bad format: " + text).c_str());
    ++p.i;
    pf->items = p.list();
    // reversion point: last top-level group, else start
    pf->rev = 0;
    for (size_t k = 0; k < pf->items.size(); ++k)
        if (pf->items[k].kind == '(') pf->rev = k;
    std::function<bool(const std::vector<FItem>&)> hasd = [&](const std::vector<FItem>& v) {
        for (auto& x : v) {
            if (is_data_kind(x.kind)) return true;
            if (x.kind == '(' && hasd(x.sub)) return true;
        }
        return false;
    };
    pf->has_data = hasd(pf->items);
    cache[text] = pf;
    return pf;
}

struct FmtRun {
    struct Frame {
        const std::vector<FItem>* items;
        size_t idx;
        int reps;
    };
    std::shared_ptr<ParsedFmt> pf;
    std::vector<Frame> stack;
    const FItem* pend = nullptr;
    int pend_left = 0;
    int scale = 0;
    void init(std::shared_ptr<ParsedFmt> p) {
        pf = std::move(p);
        stack.clear();
        stack.push_back({&pf->items, 0, 1});
    }
    // next leaf descriptor or nullptr at end of format
    const FItem* next() {
        for (;;) {
            if (pend && pend_left > 0) {
                --pend_left;
                return pend;
            }
            if (stack.empty()) return nullptr;
            Frame& fr = stack.back();
            if (fr.idx >= fr.items->size()) {
                if (--fr.reps > 0) { fr.idx = 0; continue; }
                stack.pop_back();
                if (stack.empty()) return nullptr;
                continue;
            }
            const FItem& it = (*fr.items)[fr.idx++];
            if (it.kind == '(') {
                if (it.rep > 0) stack.push_back({&it.sub, 0, it.rep});
                continue;
            }
            if (it.rep > 1 && (is_data_kind(it.kind) || it.kind == '/')) {
                pend = &it;
                pend_left = it.rep - 1;
            }
            return &it;
        }
    }
    void revert() {
        stack.clear();
        stack.push_back({&pf->items, pf->rev, 1});
        pend = nullptr;
        pend_left = 0;
    }
};

// ----------------------------------------------------------------------------- number formatting
std::string stars(int w) { return std::string((size_t)std::max(w, 1), '*'); }

std::string fmt_int(i64 v, int w, int m) {
    std::string s = std::to_string(v);
    bool neg = v < 0;
    std::string digits = neg ? s.substr(1) : s;
    if (m >= 0 && (int)digits.size() < m) digits = std::string((size_t)m - digits.size(), '0') + digits;
    if (m == 0 && v == 0) digits = "";
    s = (neg ? "-" : "") + digits;
    if (w == 0) return s;
    if ((int)s.size() > w) return stars(w);
    return std::string((size_t)w - s.size(), ' ') + s;
}

std::string fit(std::string s, int w) {
    if (w == 0) return s;
    if ((int)s.size() > w) {
        if (s.size() >= 2 && s[0] == '0' && s[1] == '.') s.erase(0, 1);
        else if (s.size() >= 3 && s[0] == '-' && s[1] == '0' && s[2] == '.') s.erase(1, 1);
    }
    if ((int)s.size() > w) return stars(w);
    return std::string((size_t)w - s.size(), ' ') + s;
}

std::string fmt_F(double v, int w, int d, int scale) {
    if (std::isnan(v)) return fit("NaN", w);
    if (std::isinf(v)) return fit(v < 0 ? "-Infinity" : "Infinity", w);
    if (scale) v *= std::pow(10.0, scale);
    char buf[512];
    std::snprintf(buf, sizeof buf, "%.*f", d < 0 ? 0 : d, v);
    return fit(buf, w);
}

// mantissa digits and exponent of |v| rounded to nd significant digits
void sci_digits(double v, int nd, std::string& digits, int& e10) {
    char buf[128];
    std::snprintf(buf, sizeof buf, "%.*e", nd - 1, std::fabs(v));
    std::string t = buf;
    size_t epos = t.find('e');
    std::string mant = t.substr(0, epos);
    e10 = std::atoi(t.c_str() + epos + 1);
    digits.clear();
    for (char c : mant) if (std::isdigit((unsigned char)c)) digits += c;
}

std::string exp_str(char letter, int ex, int ew) {
    char buf[32];
    if (ew > 0) {
        char sign = ex < 0 ? '-' : '+';
        std::snprintf(buf, sizeof buf, "%c%c%0*d", letter, sign, ew, std::abs(ex));
        return buf;
    }
    if (std::abs(ex) <= 99) {
        std::snprintf(buf, sizeof buf, "%c%c%02d", letter, ex < 0 ? '-' : '+', std::abs(ex));
        return buf;
    }
    std::snprintf(buf, sizeof buf, "%c%03d", ex < 0 ? '-' : '+', std::abs(ex));
    return buf;
}

std::string fmt_E(double v, int w, int d, int ew, char letter, int scale, bool es = false) {
    if (std::isnan(v)) return fit("NaN", w);
    if (std::isinf(v)) return fit(v < 0 ? "-Infinity" : "Infinity", w);
    std::string digits;
    int e10 = 0;
    int nd = es ? d + 1 : std::max(d, 1);
    if (scale > 1 && !es) nd = std::max(d - scale + 1, 1) + (scale - 1);
    if (v == 0.0) {
        digits = std::string((size_t)nd, '0');
        e10 = 0;
    } else {
        sci_digits(v, nd, digits, e10);
    }
    std::string mant;
    int ex;
    int k = es ? 1 : scale;
    if (k <= 0) {
        mant = "0." + digits;
        ex = (v == 0.0) ? 0 : e10 + 1;
    } else {
        mant = digits.substr(0, (size_t)k) + "." + digits.substr((size_t)k);
        ex = (v == 0.0) ? 0 : e10 + 1 - k;
    }
    std::string s = (std::signbit(v) && v != 0.0 ? "-" : (std::signbit(v) ? "-" : "")) + mant + exp_str(letter, ex, ew);
    if (v == 0.0 && std::signbit(v)) s = "-" + mant + exp_str(letter, ex, ew);
    else if (v == 0.0) s = mant + exp_str(letter, ex, ew);
    return fit(s, w);
}

std::string fmt_G(double v, int w, int d, int ew, char letter, int scale) {
    if (std::isnan(v) || std::isinf(v)) return fmt_F(v, w, d, 0);
    double a = std::fabs(v);
    int ee = ew > 0 ? ew + 2 : 4;
    if (a == 0.0) {
        std::string s = fmt_F(v, w - ee, d - 1, 0);
        return s + std::string((size_t)ee, ' ');
    }
    // number of digits d, exponent after rounding to d digits
    std::string digits;
    int e10;
    sci_digits(v, std::max(d, 1), digits, e10);
    int ex = e10 + 1;  // 0.ddd x 10^ex
    if (ex >= 0 && ex <= d) {
        int dd = d - ex;
        std::string s = fmt_F(v, w - ee, dd, 0);
        return s + std::string((size_t)ee, ' ');
    }
    return fmt_E(v, w, d, ew, letter, scale);
}

}  // namespace

// ============================================================================= Out
struct Out::Impl {
    i64 unit = 0;
    UnitState* us = nullptr;
    FStr internal;
    bool is_internal = false;
    IOCtl* ctl = nullptr;
    bool list = false;
    FmtRun run;
    std::string line;
    size_t pos = 0;
    bool noadv = false;
    int scale = 0;
    bool prev_char = false;
    bool first = true;
    bool done = false;

    void put_char(char c) {
        if (pos > line.size()) line.resize(pos, ' ');
        if (pos < line.size()) line[pos] = c;
        else line.push_back(c);
        ++pos;
    }
    void put_str(const std::string& s) {
        for (char c : s) put_char(c);
    }
    void end_record() {
        if (is_internal) {
            // internal files: single record; extra ignored
            return;
        }
        line.push_back('\n');
        std::fwrite(line.data(), 1, line.size(), us->f);
        line.clear();
        pos = 0;
    }
    void apply_control(const FItem& it) {
        switch (it.kind) {
            case 'S': put_str(it.str); break;
            case 'X': pos += (size_t)it.w; break;
            case 'T': pos = (size_t)std::max(it.w - 1, 0); break;
            case 't': pos = pos > (size_t)it.w ? pos - (size_t)it.w : 0; break;
            case 'r': pos += (size_t)it.w; break;
            case '/': end_record(); break;
            case 'P': scale = it.w; break;
            case '$': noadv = true; break;
            default: break;
        }
    }
    const FItem* next_data() {
        int guard = 0;
        for (;;) {
            const FItem* it = run.next();
            if (!it) {
                if (!run.pf->has_data) rt_error("Insufficient data descriptors in format");
                if (++guard > 4) rt_error("format reversion loop");
                end_record();
                run.revert();
                continue;
            }
            if (is_data_kind(it->kind)) return it;
            apply_control(*it);
        }
    }
    void finish() {
        if (done) return;
        done = true;
        if (!list) {
            for (;;) {
                const FItem* it = run.next();
                if (!it || is_data_kind(it->kind) || it->kind == ':') break;
                apply_control(*it);
            }
        }
        if (is_internal) {
            FStr(const_cast<char*>(line.data()), (i64)line.size());
            internal.assign(FStr(const_cast<char*>(line.data()), (i64)line.size()));
            return;
        }
        if (noadv) return;
        end_record();
    }
    void check_unit() {
        if (us->wrote == false) {
            // switching from read to write on a seekable stream
            if (!us->std_stream) std::fseek(us->f, 0, SEEK_CUR);
        }
        us->wrote = true;
    }
};

Out::Out(i64 unit, FmtArg fmt, IOCtl* c, FStr advance) : d(new Impl) {
    d->unit = unit;
    d->ctl = c;
    d->us = &get_unit(unit);
    if (d->us->direct || !d->us->formatted) rt_error("formatted write to unformatted unit", unit);
    d->check_unit();
    d->list = fmt.list;
    if (!fmt.list) d->run.init(parse_format(fmt.s));
    if (advance.n > 0 && (advance.p[0] == 'N' || advance.p[0] == 'n')) d->noadv = true;
    if (unit == 6) {}
}
Out::Out(FStr internal, FmtArg fmt, IOCtl* c) : d(new Impl) {
    d->is_internal = true;
    d->internal = internal;
    d->ctl = c;
    d->list = fmt.list;
    if (!fmt.list) d->run.init(parse_format(fmt.s));
}
Out::~Out() {
    d->finish();
    delete d;
}

namespace {
std::string list_real(double v, bool single) {
    // gfortran list-directed real formatting
    int nsig = single ? 9 : 17;
    int Fw = single ? 12 : 20, Ew = single ? 16 : 25, trail = single ? 4 : 5;
    std::string s;
    if (std::isnan(v)) return std::string((size_t)Ew - 2, ' ') + "NaN";
    if (std::isinf(v)) return std::string(v < 0 ? "-Infinity" : "Infinity");
    if (v == 0.0) {
        char buf[64];
        std::snprintf(buf, sizeof buf, "%s%.*f", std::signbit(v) ? "-" : "", nsig - 1, 0.0);
        s = buf;
        return std::string((size_t)(Fw - s.size()), ' ') + s + std::string((size_t)trail, ' ');
    }
    std::string digits;
    int e10;
    sci_digits(v, nsig, digits, e10);
    int emax = single ? 8 : 16;
    if (e10 >= -1 && e10 <= emax) {
        int n = e10 + 1;
        int dd = nsig - (n > 0 ? n : 0);
        char buf[512];
        std::snprintf(buf, sizeof buf, "%.*f", dd, v);
        s = buf;
        if (dd == 0) s += ".";
        return std::string((size_t)std::max<int>(Fw - (int)s.size(), 0), ' ') + s + std::string((size_t)trail, ' ');
    }
    std::string mant = digits.substr(0, 1) + "." + digits.substr(1);
    char eb[32];
    std::snprintf(eb, sizeof eb, single ? "E%c%02d" : "E%c%03d", e10 < 0 ? '-' : '+', std::abs(e10));
    s = std::string(std::signbit(v) ? "-" : "") + mant + eb;
    return std::string((size_t)std::max<int>(Ew - (int)s.size(), 0), ' ') + s;
}
}  // namespace

Out& Out::operator<<(i64 v) {
    if (d->list) {
        std::string s = std::to_string(v);
        d->put_char(' ');
        d->put_str(std::string((size_t)std::max<int>(20 - (int)s.size(), 0), ' ') + s);
        d->prev_char = false;
        return *this;
    }
    const FItem* it = d->next_data();
    switch (it->kind) {
        case 'I': d->put_str(fmt_int(v, it->w, it->d)); break;
        case 'L': d->put_str(fit(v ? "T" : "F", it->w)); break;
        case 'A': {
            char b[8];
            std::memcpy(b, &v, 8);
            int w = it->w < 0 ? 8 : it->w;
            std::string s(b, 8);
            if (w < 8) s = s.substr(0, (size_t)w);
            else s = std::string((size_t)w - 8, ' ') + s;
            d->put_str(s);
            break;
        }
        case 'F': case 'E': case 'D': case 'G': case 'N': case 'n':
            // integer supplied to a real edit descriptor: gfortran raises an error; convert for robustness
            return *this << (double)v;
        default: break;
    }
    return *this;
}

Out& Out::operator<<(double v) {
    if (d->list) {
        d->put_char(' ');
        d->put_str(list_real(v, false));
        d->prev_char = false;
        return *this;
    }
    const FItem* it = d->next_data();
    int sc = d->run.scale ? d->run.scale : d->scale;
    switch (it->kind) {
        case 'F': d->put_str(fmt_F(v, it->w, it->d, sc)); break;
        case 'E': d->put_str(fmt_E(v, it->w, it->d, it->e, 'E', sc)); break;
        case 'D': d->put_str(fmt_E(v, it->w, it->d, it->e, 'D', sc)); break;
        case 'N': d->put_str(fmt_E(v, it->w, it->d, it->e, 'E', 1, true)); break;
        case 'G': d->put_str(fmt_G(v, it->w, it->d, it->e, 'E', sc)); break;
        case 'I': d->put_str(fmt_int((i64)v, it->w, it->d)); break;
        case 'A': {
            char b[8];
            std::memcpy(b, &v, 8);
            int w = it->w < 0 ? 8 : it->w;
            std::string s(b, 8);
            if (w < 8) s = s.substr(0, (size_t)w);
            else s = std::string((size_t)w - 8, ' ') + s;
            d->put_str(s);
            break;
        }
        default: d->put_str(fmt_F(v, it->w, it->d < 0 ? 6 : it->d, 0)); break;
    }
    return *this;
}

Out& Out::operator<<(float v) {
    if (d->list) {
        d->put_char(' ');
        d->put_str(list_real(v, true));
        d->prev_char = false;
        return *this;
    }
    return *this << (double)v;
}

Out& Out::operator<<(const FStr& s) {
    if (d->list) {
        if (!d->prev_char) d->put_char(' ');
        d->put_str(std::string(s.p, (size_t)s.n));
        d->prev_char = true;
        return *this;
    }
    const FItem* it = d->next_data();
    if (it->kind == 'A') {
        int w = it->w < 0 ? (int)s.n : it->w;
        if (w <= s.n) d->put_str(std::string(s.p, (size_t)w));
        else d->put_str(std::string((size_t)(w - s.n), ' ') + std::string(s.p, (size_t)s.n));
    } else if (it->kind == 'I' || it->kind == 'L') {
        d->put_str(std::string(s.p, (size_t)s.n));
    } else {
        d->put_str(std::string(s.p, (size_t)s.n));
    }
    return *this;
}

Out& Out::operator<<(Lg v) {
    if (d->list) {
        d->put_char(' ');
        d->put_char(v.v ? 'T' : 'F');
        d->prev_char = false;
        return *this;
    }
    return *this << v.v;
}

// ============================================================================= In
struct In::Impl {
    i64 unit = 0;
    UnitState* us = nullptr;
    FStr internal;
    bool is_internal = false;
    IOCtl* ctl = nullptr;
    bool list = false;
    FmtRun run;
    std::string rec;
    size_t pos = 0;
    bool failed = false;
    bool noadv = false;
    bool rec_valid = false;
    bool done = false;
    int blank_zero = 0;

    bool read_record() {
        rec.clear();
        pos = 0;
        if (is_internal) {
            if (rec_valid) return false;
            rec.assign(internal.p, (size_t)internal.n);
            rec_valid = true;
            return true;
        }
        int c;
        bool any = false;
        while ((c = us->gzip
                        ? (fill_gzip_buffer(*us, unit)
                               ? static_cast<unsigned char>(us->gzip_buffer[us->gzip_pos++]) : EOF)
                        : std::fgetc(us->f)) != EOF) {
            any = true;
            if (c == '\n') break;
            rec.push_back((char)c);
        }
        if (!any) return false;
        if (!rec.empty() && rec.back() == '\r') rec.pop_back();
        rec_valid = true;
        return true;
    }
    void fail_end() {
        failed = true;
        if (ctl) {
            ctl->end = true;
            ctl->iostat = -1;
        } else {
            rt_error("End of file", unit);
        }
    }
    void fail_err(const char* m) {
        failed = true;
        if (ctl) {
            ctl->err = true;
            ctl->iostat = 5010;
        } else {
            rt_error(m, unit);
        }
    }
    const FItem* next_data() {
        int guard = 0;
        for (;;) {
            const FItem* it = run.next();
            if (!it) {
                if (!run.pf->has_data) rt_error("Insufficient data descriptors in format");
                if (++guard > 4) rt_error("format reversion loop");
                if (!read_record()) { fail_end(); return nullptr; }
                run.revert();
                continue;
            }
            if (is_data_kind(it->kind)) return it;
            switch (it->kind) {
                case 'X': pos += (size_t)it->w; break;
                case 'T': pos = (size_t)std::max(it->w - 1, 0); break;
                case 't': pos = pos > (size_t)it->w ? pos - (size_t)it->w : 0; break;
                case 'r': pos += (size_t)it->w; break;
                case '/': if (!read_record()) { fail_end(); return nullptr; } break;
                default: break;
            }
        }
    }
    std::string field(int w) {
        std::string f;
        if (pos < rec.size()) f = rec.substr(pos, w < 0 ? std::string::npos : (size_t)w);
        pos += w < 0 ? f.size() : (size_t)w;
        return f;
    }
    // list-directed tokenizer: returns false at end of input
    bool list_token(std::string& tok, bool& quoted, bool& null) {
        quoted = false;
        null = false;
        for (;;) {
            while (pos < rec.size() && (rec[pos] == ' ' || rec[pos] == '\t')) ++pos;
            if (pos >= rec.size()) {
                if (!read_record()) return false;
                continue;
            }
            break;
        }
        char c = rec[pos];
        if (c == ',') { ++pos; null = true; tok.clear(); return true; }
        if (c == '/') { pos = rec.size(); null = true; tok.clear(); return true; }
        tok.clear();
        if (c == '\'' || c == '"') {
            quoted = true;
            ++pos;
            while (pos < rec.size()) {
                if (rec[pos] == c) {
                    if (pos + 1 < rec.size() && rec[pos + 1] == c) { tok += c; pos += 2; continue; }
                    ++pos;
                    break;
                }
                tok += rec[pos++];
            }
        } else {
            while (pos < rec.size() && rec[pos] != ' ' && rec[pos] != ',' && rec[pos] != '\t' && rec[pos] != '/') tok += rec[pos++];
        }
        while (pos < rec.size() && (rec[pos] == ' ' || rec[pos] == '\t')) ++pos;
        if (pos < rec.size() && rec[pos] == ',') ++pos;
        return true;
    }
    // repeat counts: r*c
    int rep_left = 0;
    std::string rep_tok;
    bool rep_null = false;
    bool rep_quoted = false;
    bool get_item(std::string& tok, bool& quoted, bool& null) {
        if (rep_left > 0) {
            --rep_left;
            tok = rep_tok; quoted = rep_quoted; null = rep_null;
            return true;
        }
        if (!list_token(tok, quoted, null)) return false;
        if (!quoted && !null) {
            size_t st = tok.find('*');
            if (st != std::string::npos && st > 0 && std::all_of(tok.begin(), tok.begin() + st, ::isdigit)) {
                int r = std::atoi(tok.c_str());
                rep_tok = tok.substr(st + 1);
                rep_null = rep_tok.empty();
                rep_quoted = false;
                rep_left = r - 1;
                tok = rep_tok;
                null = rep_null;
                return true;
            }
        }
        return true;
    }
    void finish() {
        done = true;
    }
};

In::In(i64 unit, FmtArg fmt, IOCtl* c, FStr advance) : d(new Impl) {
    d->unit = unit;
    d->ctl = c;
    d->us = &get_unit(unit);
    if (d->us->direct || !d->us->formatted) rt_error("formatted read from unformatted unit", unit);
    to_seq_read(*d->us);
    d->list = fmt.list;
    if (!fmt.list) d->run.init(parse_format(fmt.s));
    if (advance.n > 0 && (advance.p[0] == 'N' || advance.p[0] == 'n')) d->noadv = true;
    if (!d->read_record()) d->fail_end();
}
In::In(FStr internal, FmtArg fmt, IOCtl* c) : d(new Impl) {
    d->is_internal = true;
    d->internal = internal;
    d->ctl = c;
    d->list = fmt.list;
    if (!fmt.list) d->run.init(parse_format(fmt.s));
    d->read_record();
}
In::~In() {
    delete d;
}

namespace {
bool parse_real_field(std::string s, double& out) {
    // Fortran numeric input: blanks ignored, D/E exponents, exponent without letter ("1.5+3")
    std::string t;
    for (char c : s) if (c != ' ' && c != '\t') t += (char)std::toupper((unsigned char)c);
    if (t.empty()) { out = 0.0; return true; }
    for (char& c : t) if (c == 'D') c = 'E';
    // exponent without letter
    size_t k = t.find_first_of("+-", 1);
    if (k != std::string::npos && t.find('E') == std::string::npos) t.insert(k, "E");
    char* end = nullptr;
    out = std::strtod(t.c_str(), &end);
    return end && *end == 0;
}
}  // namespace

In& In::operator>>(double& v) {
    if (d->failed) return *this;
    if (d->list) {
        std::string tok; bool q, nul;
        if (!d->get_item(tok, q, nul)) { d->fail_end(); return *this; }
        if (nul || tok.empty()) return *this;
        double x;
        if (!parse_real_field(tok, x)) { d->fail_err("Bad real number in item list"); return *this; }
        v = x;
        return *this;
    }
    const FItem* it = d->next_data();
    if (!it) return *this;
    std::string f = d->field(it->w);
    switch (it->kind) {
        case 'F': case 'E': case 'D': case 'G': case 'N': case 'n': {
            double x;
            if (f.find_first_not_of(' ') == std::string::npos) { v = 0.0; break; }
            if (!parse_real_field(f, x)) { d->fail_err("Bad real number in item list"); break; }
            if (f.find('.') == std::string::npos && it->d > 0 && f.find_first_of("EeDd") == std::string::npos) {
                // implied decimal point
                std::string t;
                for (char c : f) if (c != ' ') t += c;
                size_t e = t.find_first_of("+-", 1);
                if (e == std::string::npos) x /= std::pow(10.0, it->d);
            }
            v = x;
            break;
        }
        case 'I': {
            long long x = std::strtoll(f.c_str(), nullptr, 10);
            v = (double)x;
            break;
        }
        default: break;
    }
    return *this;
}

In& In::operator>>(float& v) {
    double x = v;
    *this >> x;
    v = (float)x;
    return *this;
}

In& In::operator>>(i64& v) {
    if (d->failed) return *this;
    if (d->list) {
        std::string tok; bool q, nul;
        if (!d->get_item(tok, q, nul)) { d->fail_end(); return *this; }
        if (nul || tok.empty()) return *this;
        char* end = nullptr;
        long long x = std::strtoll(tok.c_str(), &end, 10);
        if (end && *end) { d->fail_err("Bad integer for item in list input"); return *this; }
        v = x;
        return *this;
    }
    const FItem* it = d->next_data();
    if (!it) return *this;
    std::string f = d->field(it->w);
    if (it->kind == 'I') {
        std::string t;
        for (char c : f) if (c != ' ' && c != '\t') t += c;
        if (t.empty()) { v = 0; return *this; }
        char* end = nullptr;
        long long x = std::strtoll(t.c_str(), &end, 10);
        if (end && *end) { d->fail_err("Bad integer for item in list input"); return *this; }
        v = x;
    } else if (it->kind == 'L') {
        size_t k = f.find_first_not_of(' ');
        char c = k == std::string::npos ? 'F' : (char)std::toupper((unsigned char)(f[k] == '.' && k + 1 < f.size() ? f[k + 1] : f[k]));
        v = c == 'T';
    } else if (it->kind == 'A') {
        char b[8] = {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '};
        std::memcpy(b, f.data(), std::min<size_t>(8, f.size()));
        std::memcpy(&v, b, 8);
    } else {
        double x = 0;
        parse_real_field(f, x);
        v = (i64)x;
    }
    return *this;
}

In& In::operator>>(LgRef lv_) {
    if (d->failed) return *this;
    if (d->list) {
        std::string tok; bool q, nul;
        if (!d->get_item(tok, q, nul)) { d->fail_end(); return *this; }
        if (nul || tok.empty()) return *this;
        size_t k = tok[0] == '.' && tok.size() > 1 ? 1 : 0;
        lv_.v = std::toupper((unsigned char)tok[k]) == 'T';
        return *this;
    }
    return *this >> lv_.v;
}

In& In::operator>>(const FStr& s) {
    if (d->failed) return *this;
    if (d->list) {
        std::string tok; bool q, nul;
        if (!d->get_item(tok, q, nul)) { d->fail_end(); return *this; }
        if (nul) return *this;
        s.assign(FStr(const_cast<char*>(tok.data()), (i64)tok.size()));
        return *this;
    }
    const FItem* it = d->next_data();
    if (!it) return *this;
    if (it->kind == 'A') {
        int w = it->w < 0 ? (int)s.n : it->w;
        std::string f = d->field(w);
        // a record shorter than the field is not blank-extended before taking the rightmost characters
        if ((i64)f.size() > s.n) f = f.substr((size_t)((i64)f.size() - s.n));
        s.assign(FStr(const_cast<char*>(f.data()), (i64)f.size()));
    } else {
        std::string f = d->field(it->w);
        s.assign(FStr(const_cast<char*>(f.data()), (i64)f.size()));
    }
    return *this;
}

// ============================================================================= unformatted
UOut::UOut(i64 unit, i64 rec, IOCtl* c) : unit_(unit), rec_(rec), ctl_(c) {
    UnitState& u = get_unit(unit);
    if (u.formatted && !u.direct) {
        // gfortran: unformatted I/O on a formatted unit is an error
        rt_error("unformatted write to formatted unit", unit);
    }
}
UOut::~UOut() {
    UnitState& u = get_unit(unit_);
    if (u.direct) {
        i64 r = rec_ < 0 ? u.nextrec : rec_;
        if ((i64)buf_.size() > u.recl) rt_error("Record too long for direct access", unit_);
        buf_.resize((size_t)u.recl, 0);
        std::fseek(u.f, (long)((r - 1) * u.recl), SEEK_SET);
        std::fwrite(buf_.data(), 1, buf_.size(), u.f);
        u.nextrec = r + 1;
        return;
    }
    if (!u.wrote) std::fseek(u.f, 0, SEEK_CUR);
    u.wrote = true;
    uint32_t len = (uint32_t)buf_.size();
    std::fwrite(&len, 4, 1, u.f);
    if (len) std::fwrite(buf_.data(), 1, len, u.f);
    std::fwrite(&len, 4, 1, u.f);
}

UIn::UIn(i64 unit, i64 rec, IOCtl* c) : unit_(unit), rec_(rec), ctl_(c) {
    UnitState& u = get_unit(unit);
    if (u.formatted && !u.direct) rt_error("unformatted read from formatted unit", unit);
    if (u.direct) {
        i64 r = rec_ < 0 ? u.nextrec : rec_;
        buf_.resize((size_t)u.recl);
        std::fseek(u.f, (long)((r - 1) * u.recl), SEEK_SET);
        size_t got = std::fread(buf_.data(), 1, buf_.size(), u.f);
        u.nextrec = r + 1;
        if (got != buf_.size()) {
            ok_ = false;
            if (c) { c->end = true; c->iostat = -1; } else rt_error("End of file in direct access read", unit);
        }
        return;
    }
    to_seq_read(u);
    uint32_t len;
    if (std::fread(&len, 4, 1, u.f) != 1) {
        ok_ = false;
        if (c) { c->end = true; c->iostat = -1; } else rt_error("End of file", unit);
        return;
    }
    buf_.resize(len);
    if (len && std::fread(buf_.data(), 1, len, u.f) != len) {
        ok_ = false;
        if (c) { c->end = true; c->iostat = -1; } else rt_error("Unexpected end of record", unit);
        return;
    }
    uint32_t len2;
    if (std::fread(&len2, 4, 1, u.f) != 1 || len2 != len) {
        ok_ = false;
        if (c) { c->err = true; c->iostat = 5000; } else rt_error("Corrupt unformatted record", unit);
    }
}
void UIn::get_slow(void* p, size_t n) {
    if (!ok_) return;
    if (pos_ + n > buf_.size()) {
        ok_ = false;
        if (ctl_) { ctl_->eor = true; ctl_->err = true; ctl_->iostat = -2; }
        else rt_error("End of record", unit_);
        return;
    }
    std::memcpy(p, buf_.data() + pos_, n);
    pos_ += n;
}
UIn::~UIn() {}

// ============================================================================= file operations
namespace {
bool file_exists(const std::string& n) {
    struct stat st;
    return ::stat(n.c_str(), &st) == 0;
}
void close_unit(i64 n, const std::string& status) {
    auto it = units().find(n);
    if (it == units().end() || !it->second.open) return;
    UnitState& u = it->second;
    if (u.std_stream) { if (u.f) std::fflush(u.f); return; }
    truncate_here(u);
    if (u.f) std::fclose(u.f);
    if (u.gzip && gzclose(u.gzip) != Z_OK) rt_error("Cannot close gzip MAP file", n);
    if (u.scratch || status == "DELETE") std::remove(u.name.c_str());
    units().erase(it);
}
std::string upper(std::string s) {
    for (auto& c : s) c = (char)std::toupper((unsigned char)c);
    return s;
}
}  // namespace

void f_open(i64 unit, const OpenSpec& spec, IOCtl* c) {
    init_std_units();
    if (units().count(unit) && units()[unit].open && !units()[unit].std_stream) close_unit(unit, "KEEP");
    UnitState u;
    std::string status = spec.has_status ? upper(spec.status_s_) : "UNKNOWN";
    std::string access = spec.has_access ? upper(spec.access_s_) : "SEQUENTIAL";
    std::string form = spec.has_form ? upper(spec.form_s_) : (access == "DIRECT" ? "UNFORMATTED" : "FORMATTED");
    u.formatted = form == "FORMATTED";
    u.direct = access == "DIRECT";
    u.recl = spec.has_recl ? spec.recl_ : 0;
    std::string name;
    if (spec.has_file) name = spec.file_s_;
    else {
        char nm[64];
        std::snprintf(nm, sizeof nm, "fort.%lld", (long long)unit);
        name = nm;
        if (status == "SCRATCH") { std::snprintf(nm, sizeof nm, "/tmp/f77scratch.%d.%lld", (int)getpid(), (long long)unit); name = nm; u.scratch = true; }
    }
    u.name = name;
    const char* mode;
    bool ex = file_exists(name);
    if (status == "OLD") {
        if (!ex) {
            if (c) { c->err = true; c->iostat = 2; return; }
            rt_error(("Cannot open file '" + name + "': No such file or directory").c_str(), unit);
        }
        mode = "r+";
    } else if (status == "NEW") {
        mode = "w+";
    } else if (status == "REPLACE" || status == "SCRATCH") {
        mode = "w+";
    } else {  // UNKNOWN
        mode = ex ? "r+" : "w+";
    }
    u.f = std::fopen(name.c_str(), mode);
    if (!u.f && ex && std::strcmp(mode, "r+") == 0) {
        u.f = std::fopen(name.c_str(), "r");  // read-only file
    }
    if (!u.f) {
        if (c) { c->err = true; c->iostat = errno ? errno : 1; return; }
        rt_error(("Cannot open file '" + name + "'").c_str(), unit);
    }
    if (!u.direct) std::setvbuf(u.f, nullptr, _IOFBF, 1 << 20);
    u.open = true;
    u.nextrec = 1;
    units()[unit] = u;
}

void f_open_map(i64 unit, const FStr& file, IOCtl& c) {
    c = IOCtl();
    f_open(unit, OpenSpec().file(file).status(lit("OLD")).form(lit("FORMATTED")), &c);
    if (!c.err) return;

    std::string name(file.p, static_cast<size_t>(f_len_trim(file)));
    struct stat st;
    if (::stat(name.c_str(), &st) == 0 || errno != ENOENT) {
        rt_error(("Cannot open MAP file '" + name + "'").c_str(), unit);
    }
    name += ".gz";
    FILE* probe = std::fopen(name.c_str(), "rb");
    if (!probe) {
        if (errno == ENOENT) return;
        rt_error(("Cannot open gzip MAP file '" + name + "'").c_str(), unit);
    }
    unsigned char magic[2];
    size_t n = std::fread(magic, 1, sizeof magic, probe);
    bool read_error = std::ferror(probe);
    std::fclose(probe);
    if (read_error || n != sizeof magic || magic[0] != 0x1f || magic[1] != 0x8b) {
        rt_error(("Invalid gzip MAP file '" + name + "'").c_str(), unit);
    }
    if (name.size() > static_cast<size_t>(file.n)) rt_error("MAP file path is too long", unit);
    gzFile gz = gzopen(name.c_str(), "rb");
    if (!gz) rt_error(("Cannot open gzip MAP file '" + name + "'").c_str(), unit);
    if (gzbuffer(gz, 1 << 16) != 0) {
        gzclose(gz);
        rt_error("Cannot allocate gzip MAP buffer", unit);
    }
    UnitState u;
    u.gzip = gz;
    u.gzip_buffer.resize(1 << 16);
    u.open = true;
    u.name = name;
    units()[unit] = std::move(u);
    file.assign(FStr(name.c_str()));
    c = IOCtl();
}

void f_close(i64 unit, const FStr& status, IOCtl*) {
    std::string st = status.n ? upper(std::string(status.p, (size_t)f_len_trim(status))) : "";
    close_unit(unit, st);
}

const std::string& f_unit_name(i64 unit) {
    return get_unit(unit, false).name;
}

void f_read_ints32(i64 unit, int32_t* dest, i64 count) {
    UnitState& u = get_unit(unit);
    if (u.direct || !u.formatted) rt_error("formatted read from unformatted unit", unit);
    to_seq_read(u);
    FILE* f = u.f;
    constexpr size_t kBuf = size_t(8) << 20;
    std::vector<char> buf(u.gzip ? 0 : kBuf);
    i64 got = 0;
    bool in_token = false, negative = false, sign_seen = false, finished = false;
    long long value = 0;
    int digits = 0;
    auto emit = [&]() {
        if (negative) value = -value;
        if (value < INT32_MIN || value > INT32_MAX) rt_error("Integer overflow while reading MAP record", unit);
        if (dest) dest[got] = static_cast<int32_t>(value);
        ++got;
        in_token = negative = sign_seen = false;
        value = 0;
        digits = 0;
    };
    while (!finished) {
        const char* data = buf.data();
        size_t n;
        if (u.gzip) {
            n = fill_gzip_buffer(u, unit) ? u.gzip_end - u.gzip_pos : 0;
            data = u.gzip_buffer.data() + u.gzip_pos;
        } else {
            n = std::fread(buf.data(), 1, kBuf, f);
        }
        if (n == 0) {
            // end of file ends the last token and the record
            if (in_token && got < count) emit();
            if (got < count) rt_error("End of file", unit);
            break;
        }
        size_t consumed = n;
        for (size_t i = 0; i < n; ++i) {
            const char ch = data[i];
            if (got < count) {
                if (ch >= '0' && ch <= '9') {
                    if (++digits > 18) rt_error("Bad integer for item in list input", unit);
                    value = value * 10 + (ch - '0');
                    in_token = true;
                } else if ((ch == '-' || ch == '+') && !in_token && !sign_seen) {
                    negative = ch == '-';
                    sign_seen = true;
                } else if (ch == ' ' || ch == '\n' || ch == '\t' || ch == '\r' || ch == ',') {
                    if (in_token) {
                        emit();
                    } else if (sign_seen) {
                        rt_error("Bad integer for item in list input", unit);
                    }
                    if (got == count && ch == '\n') {
                        consumed = i + 1;
                        finished = true;
                        break;
                    }
                } else {
                    rt_error("Bad integer for item in list input", unit);
                }
            } else if (ch == '\n') {
                consumed = i + 1;
                finished = true;
                break;
            }
        }
        // give back what belongs to the following record
        if (u.gzip) {
            u.gzip_pos += consumed;
        } else if (finished && consumed < n) {
            if (fseeko(f, -static_cast<off_t>(n - consumed), SEEK_CUR) != 0) rt_error("Cannot reposition after MAP read", unit);
        }
    }
}

void f_rewind(i64 unit) {
    UnitState& u = get_unit(unit);
    if (u.std_stream) return;
    if (u.gzip) {
        if (gzrewind(u.gzip) != 0) rt_error("Cannot rewind gzip MAP file", unit);
        u.gzip_pos = u.gzip_end = 0;
        u.nextrec = 1;
        return;
    }
    truncate_here(u);
    std::fseek(u.f, 0, SEEK_SET);
    u.nextrec = 1;
}

void f_finish_map(i64 unit) {
    UnitState& u = get_unit(unit);
    if (!u.gzip) return;
    while (fill_gzip_buffer(u, unit)) u.gzip_pos = u.gzip_end;
}

void f_backspace(i64 unit) {
    UnitState& u = get_unit(unit);
    if (u.std_stream) return;
    if (u.gzip) rt_error("Cannot backspace gzip MAP file", unit);
    truncate_here(u);
    long pos = std::ftell(u.f);
    if (pos <= 0) return;
    if (u.formatted) {
        // move to the start of the previous line
        long p = pos - 1;  // skip the newline that ends the previous record
        while (p > 0) {
            std::fseek(u.f, p - 1, SEEK_SET);
            int ch = std::fgetc(u.f);
            if (ch == '\n') break;
            --p;
        }
        std::fseek(u.f, p, SEEK_SET);
    } else {
        std::fseek(u.f, pos - 4, SEEK_SET);
        uint32_t len;
        if (std::fread(&len, 4, 1, u.f) != 1) return;
        std::fseek(u.f, pos - 8 - (long)len, SEEK_SET);
    }
}

void f_endfile(i64 unit) {
    UnitState& u = get_unit(unit);
    if (u.std_stream) return;
    if (u.gzip) rt_error("Cannot write gzip MAP file", unit);
    u.wrote = true;
    truncate_here(u);
}

void f_inquire(const InquireSpec& q, IOCtl*) {
    init_std_units();
    std::string name;
    bool opened = false;
    i64 unitn = -1;
    if (q.has_file) {
        name = q.file_s_;
        for (auto& kv : units())
            if (kv.second.open && kv.second.name == name) { opened = true; unitn = kv.first; }
    } else if (q.has_unit) {
        auto it = units().find(q.unit_);
        if (it != units().end() && it->second.open) { opened = true; name = it->second.name; unitn = q.unit_; }
    }
    if (q.exist_) *q.exist_ = q.has_file ? (file_exists(name) || opened) : (opened ? 1 : 0);
    if (q.opened_) *q.opened_ = opened;
    if (q.number_) *q.number_ = opened ? unitn : -1;
    if (q.named_) *q.named_ = q.has_file || opened;
    if (q.recl_) *q.recl_ = opened ? units()[unitn].recl : 0;
    if (q.nextrec_) *q.nextrec_ = opened ? units()[unitn].nextrec : 0;
}

// ============================================================================= misc
void f_stop() {
    f77_finish();
    std::exit(0);
}
void f_stop(const FStr& msg) {
    f77_finish();
    std::fprintf(stderr, "STOP %.*s\n", (int)f_len_trim(msg), msg.p);
    std::exit(0);
}
void f_stop(i64 code) {
    f77_finish();
    std::fprintf(stderr, "STOP %lld\n", (long long)code);
    std::exit((int)(code & 0xff));
}

void f77_init(int argc, char** argv) {
    g_argc = argc;
    g_argv = argv;
    init_std_units();
}

void f77_finish() {
    std::fflush(stdout);
    std::fflush(stderr);
    for (auto& kv : units()) {
        if (kv.second.f && !kv.second.std_stream) {
            truncate_here(kv.second);
            std::fflush(kv.second.f);
        }
    }
}

FTmp f_compiler_version() {
    return FTmp(std::string("GCC version ") + __VERSION__);
}

void GETARG(i64 n, const FStr& s) {
    if (n >= 0 && n < g_argc) {
        FStr v(g_argv[n]);
        s.assign(v);
    } else {
        s.fill();
    }
}
void GETENV(const FStr& name, const FStr& val) {
    std::string n(name.p, (size_t)f_len_trim(name));
    const char* e = std::getenv(n.c_str());
    if (e) val.assign(FStr(e));
    else val.fill();
}
void FLUSH(i64 unit) {
    auto it = units().find(unit);
    if (it != units().end() && it->second.f) std::fflush(it->second.f);
}
void CPU_TIME(double& t) { t = (double)std::clock() / CLOCKS_PER_SEC; }
void CPU_TIME(float& t) { t = (float)((double)std::clock() / CLOCKS_PER_SEC); }
