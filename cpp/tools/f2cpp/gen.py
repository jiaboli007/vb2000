"""C++ code generator for the VB2000 Fortran translator."""
import re
from collections import OrderedDict
from fparse import FortranError
from stmts import Node
from model import Unit, Var, CT, SIZE

RESERVED = {"EOF", "NULL", "TRUE", "FALSE", "DOMAIN", "SING", "OVERFLOW", "UNDERFLOW", "TLOSS", "PLOSS",
            "INFINITY", "NAN", "BUFSIZ", "BIG", "SMALL", "MAX", "MIN", "NDEBUG", "CHAR_BIT", "FP_NAN",
            "FP_ZERO", "FP_NORMAL", "FP_INFINITE", "FP_SUBNORMAL", "ERANGE", "EDOM", "RAND_MAX", "I",
            "DEBUG", "ALIGN", "LINE", "FILE", "BIGG", "SEEK_SET", "SEEK_END", "L_tmpnam", "P_tmpdir",
            "BUFFER", "NSIG", "SIG", "STDIN", "STDOUT", "STDERR", "EXIT", "LOG", "UNIX", "LINUX"}

PREC = {"||": 1, "&&": 2, "==": 3, "!=": 3, "<": 4, "<=": 4, ">": 4, ">=": 4, "+": 5, "-": 5, "*": 6, "/": 6}

MATH1 = {"SQRT": "std::sqrt", "DSQRT": "std::sqrt", "EXP": "std::exp", "DEXP": "std::exp",
         "LOG": "std::log", "DLOG": "std::log", "ALOG": "std::log", "LOG10": "std::log10",
         "DLOG10": "std::log10", "ALOG10": "std::log10", "SIN": "std::sin", "DSIN": "std::sin",
         "COS": "std::cos", "DCOS": "std::cos", "TAN": "std::tan", "DTAN": "std::tan", "ASIN": "std::asin",
         "DASIN": "std::asin", "ACOS": "std::acos", "DACOS": "std::acos", "ATAN": "std::atan",
         "DATAN": "std::atan", "SINH": "std::sinh", "DSINH": "std::sinh", "COSH": "std::cosh",
         "DCOSH": "std::cosh", "TANH": "std::tanh", "DTANH": "std::tanh", "DINT": "std::trunc",
         "AINT": "std::trunc", "ANINT": "std::round", "DNINT": "std::round", "ERF": "std::erf",
         "DERF": "std::erf", "ERFC": "std::erfc", "DERFC": "std::erfc", "GAMMA": "std::tgamma",
         "DGAMMA": "std::tgamma"}
INTR_D = {"DSQRT", "DEXP", "DLOG", "DLOG10", "DSIN", "DCOS", "DTAN", "DASIN", "DACOS", "DATAN", "DSINH",
          "DCOSH", "DTANH", "DINT", "DNINT", "DERF", "DERFC", "DGAMMA", "DATAN2", "DABS", "DMAX1", "DMIN1",
          "DSIGN", "DMOD", "DBLE", "DFLOAT", "DPROD", "DREAL", "DIM", "DDIM"}
INTR_I = {"IABS", "MAX0", "MIN0", "ISIGN", "INT", "IDINT", "IFIX", "NINT", "IDNINT", "LEN", "LEN_TRIM",
          "INDEX", "ICHAR", "IAND", "IOR", "IEOR", "NOT", "ISHFT", "IDIM", "LOC", "SCAN", "VERIFY", "MOD_I",
          "FLOOR", "CEILING", "IBITS", "IBSET", "IBCLR", "BTEST", "ISHFTC", "SIZE"}
INTR_R = {"FLOAT", "REAL", "SNGL", "AMAX1", "AMIN1", "AMOD", "ALOG", "ALOG10", "AINT", "ANINT", "SIGN_R"}
INTR_ANY = {"ABS", "MAX", "MIN", "MOD", "SIGN", "SQRT", "EXP", "LOG", "LOG10", "SIN", "COS", "TAN", "ASIN",
            "ACOS", "ATAN", "ATAN2", "SINH", "COSH", "TANH", "ERF", "ERFC", "GAMMA", "DIM", "MAX1", "MIN1"}
INTR_C = {"CHAR", "TRIM", "ADJUSTL", "ADJUSTR", "COMPILER_VERSION", "REPEAT", "ACHAR"}
INTR_L = {"LGE", "LGT", "LLE", "LLT", "ASSOCIATED", "PRESENT", "ISNAN"}

# routines supplied by the runtime library with generic (as-is) argument passing
RUNTIME_ROUTINES = {"GETARG": None, "GETENV": None, "FLUSH": None, "CPU_TIME": None, "MEMREL": None,
                    "SYSTEM_CLOCK": None, "DATE_AND_TIME": None, "EXIT": None, "ETIME": None,
                    "GET_COMMAND_ARGUMENT": None, "ABORT": None, "SECOND": None, "TIME": None,
                    "RANDOM_NUMBER": None, "RANDOM_SEED": None, "SYSTEM": None}
RUNTIME_FUNCS = {"MEMGET": "I", "IARGC": "I", "ETIME": "R", "SECNDS": "R"}


def cname(n):
    return n + "_" if n in RESERVED else n


def lit_int(v):
    return str(v) if abs(v) < 30000 else f"{v}L"


class Block(list):
    pass


class Gen:
    def __init__(self, units):
        self.units = units
        self.by_name = {}
        for u in units:
            if u.kind in ("subroutine", "function", "program"):
                self.by_name[u.name] = u
        self.warnings = []
        self.cb_info = {}
        self.analyse_commons()

    def warn(self, unit, node, msg):
        self.warnings.append(f"{unit.name}:{getattr(node, 'line', '?')}: {msg}")

    # =================================================================== commons
    def analyse_commons(self):
        """Compute layouts of all COMMON blocks; decide struct vs raw-offset mode."""
        decls = OrderedDict()
        for u in self.units:
            for block, names in u.commons:
                members = []
                for nm in names:
                    v = u.vars[nm]
                    try:
                        cnt = u.count(v) if v.is_array else 1
                    except FortranError:
                        cnt = 1
                    try:
                        eb = u.elem_bytes(v)
                    except FortranError:
                        eb = 8
                    members.append((nm, v.type, eb, cnt))
                decls.setdefault(block, []).append((u, members))
        for block, lst in decls.items():
            canon = max(lst, key=lambda x: sum(m[2] * m[3] for m in x[1]))[1]
            ok = True
            for u, mem in lst:
                for i, m in enumerate(mem):
                    c = canon[i] if i < len(canon) else None
                    if c is None or c[0] != m[0] or c[1] != m[1] or c[2] != m[2]:
                        ok = False
                    elif c[3] != m[3] and i != len(mem) - 1:
                        ok = False
                    elif c[3] < m[3]:
                        ok = False
            size = max(sum(m[2] * m[3] for m in mem) for _, mem in lst)
            # natural-alignment check for struct mode
            off_f, off_c = 0, 0
            if ok:
                for nm, t, eb, cnt in canon:
                    al = 1 if t == "C" else min(eb, 8)
                    off_c = (off_c + al - 1) // al * al
                    if off_c != off_f:
                        ok = False
                    off_f += eb * cnt
                    off_c += eb * cnt
            self.cb_info[block] = dict(mode="struct" if ok else "raw", canon=canon, size=size)

    # =================================================================== typing
    def vtype(self, u, name):
        v = u.vars.get(name)
        if v:
            return v.type
        return u.default_type(name) or "R"

    def is_array(self, u, name):
        v = u.vars.get(name)
        return bool(v and v.is_array)

    def func_type(self, u, name):
        if name in RUNTIME_FUNCS:
            return RUNTIME_FUNCS[name]
        f = self.by_name.get(name)
        if f is not None and f.kind == "function":
            return f.rtype
        v = u.vars.get(name)
        if v:
            return v.type
        return u.default_type(name) or "R"

    def intrinsic_type(self, u, name, args):
        if name in INTR_C:
            return "C"
        if name in INTR_L:
            return "L"
        if name in INTR_I:
            return "I"
        if name in INTR_D:
            if name in ("DINT", "DNINT"):
                return "D"
            return "D"
        if name in INTR_R:
            return "R"
        if name in INTR_ANY:
            ts = [self.etype(u, a) for a in args]
            if name in ("MAX1", "MIN1"):
                return "I"
            if "D" in ts:
                return "D"
            if "R" in ts:
                return "R"
            return "I" if all(t == "I" for t in ts) else ts[0]
        return None

    def etype(self, u, e):
        k = e[0]
        if k == "int":
            return "I"
        if k == "real":
            return e[2]
        if k == "str":
            return "C"
        if k == "log":
            return "L"
        if k == "paren":
            return self.etype(u, e[1])
        if k == "name":
            return self.vtype(u, e[1])
        if k == "sub":
            return "C"
        if k == "un":
            return "L" if e[1] == ".NOT." else self.etype(u, e[2])
        if k == "bin":
            op = e[1]
            if op in ("==", "!=", "<", "<=", ">", ">=", ".AND.", ".OR.", ".EQV.", ".NEQV."):
                return "L"
            if op == "//":
                return "C"
            a, b = self.etype(u, e[2]), self.etype(u, e[3])
            if op == "**":
                return a if a != "I" else ("I" if b == "I" else b)
            order = "ILRDXZ"
            if a == "L":
                a = "I"
            if b == "L":
                b = "I"
            return a if order.index(a) >= order.index(b) else b
        if k == "ref":
            n = e[1]
            v = u.vars.get(n)
            if v is not None and (v.is_array or v.type == "C" and any(a[0] == "slice" for a in e[2])):
                if v.type == "C" and e[2] and e[2][0][0] == "slice" and not v.is_array:
                    return "C"
                return v.type
            t = self.intrinsic_type(u, n, e[2]) if n not in self.by_name and (v is None or not v.is_array) else None
            if t:
                return t
            return self.func_type(u, n)
        raise FortranError(f"etype {e}")

    # =================================================================== expressions
    def ex(self, u, e, parent_prec=0):
        s, p = self.ex2(u, e)
        if p < parent_prec:
            return f"({s})"
        return s

    def var_ref(self, u, name):
        return cname(name) if name != u.name or u.kind != "function" else "result_"

    def ex2(self, u, e):
        k = e[0]
        if k == "int":
            return lit_int(e[1]), 9
        if k == "real":
            txt = e[1].upper()
            dbl = "D" in txt or e[2] == "D"
            txt = txt.replace("D", "E")
            if "E" in txt:
                mant, ex_ = txt.split("E")
                if mant.endswith("."):
                    mant += "0"
                if mant.startswith("."):
                    mant = "0" + mant
                txt = mant + "e" + ex_
            else:
                if txt.endswith("."):
                    txt += "0"
                if txt.startswith("."):
                    txt = "0" + txt
            if not dbl:
                txt += "f"
            return txt, 9
        if k == "str":
            return self.cstr(e[1]), 9
        if k == "log":
            return ("1" if e[1] else "0"), 9
        if k == "paren":
            s, p = self.ex2(u, e[1])
            if self.etype(u, e[1]) == "C":
                return s, p
            return f"({s})", 9
        if k == "name":
            n = e[1]
            v = u.vars.get(n)
            if v is not None and v.kind == "param" and v.const is not None and not v.is_array:
                return cname(n), 9
            if v is not None and v.is_array:
                return f"{cname(n)}.at0(0)", 9
            if v is None and n not in u.vars:
                # implicit scalar or function without args
                if n in self.by_name or n in RUNTIME_FUNCS:
                    return f"{n}()", 9
            return self.var_ref(u, n), 9
        if k == "un":
            if e[1] == ".NOT.":
                return f"!{self.ex(u, e[2], 7)}", 7
            return f"-{self.ex(u, e[2], 7)}", 7
        if k == "bin":
            return self.binop(u, e)
        if k == "sub":
            return self.substr(u, e), 9
        if k == "ref":
            return self.ref(u, e), 9
        raise FortranError(f"ex {e}")

    def cstr(self, s):
        esc = s.replace("\\", "\\\\").replace('"', '\\"')
        return f'lit("{esc}")'

    def binop(self, u, e):
        op = e[1]
        a, b = e[2], e[3]
        if op == "//":
            return f"cat({self.ex(u, a)}, {self.ex(u, b)})", 9
        ta, tb = self.etype(u, a), self.etype(u, b)
        if op in ("==", "!=", "<", "<=", ">", ">=") and (ta == "C" or tb == "C"):
            return f"(fcmp({self.ex(u, a)}, {self.ex(u, b)}) {op} 0)", 9
        if op == "**":
            return f"f_pow({self.ex(u, a)}, {self.ex(u, b)})", 9
        if op == ".AND.":
            return f"{self.ex(u, a, 2)} && {self.ex(u, b, 3)}", 2
        if op == ".OR.":
            return f"{self.ex(u, a, 1)} || {self.ex(u, b, 2)}", 1
        if op == ".EQV.":
            return f"(!({self.ex(u, a)}) == !({self.ex(u, b)}))", 9
        if op == ".NEQV.":
            return f"(!({self.ex(u, a)}) != !({self.ex(u, b)}))", 9
        p = PREC[op]
        l = self.ex(u, a, p)
        r = self.ex(u, b, p + 1)
        if op in ("==", "!=", "<", "<=", ">", ">="):
            # operands that are logical (bool from comparison) compare fine
            pass
        return f"{l} {op} {r}", p

    def substr(self, u, e):
        base, lo, hi = e[1], e[2], e[3]
        b = self.ex(u, base)
        l = self.ex(u, lo) if lo is not None else "1"
        h = self.ex(u, hi) if hi is not None else f"{b}.n"
        return f"sub({b}, {l}, {h})"

    def ref(self, u, e):
        n, args = e[1], e[2]
        v = u.vars.get(n)
        if v is not None and v.kind == "param" and not v.is_array:
            raise FortranError(f"call of parameter {n}")
        if v is not None and v.is_array:
            idx = ", ".join(self.ex(u, a) for a in args)
            return f"{cname(n)}({idx})"
        if n in self.by_name and self.by_name[n].kind == "function":
            return self.user_call(u, n, args)
        if v is not None and v.type == "C" and not v.is_array and args and args[0][0] == "slice":
            sl = args[0]
            b = cname(n)
            l = self.ex(u, sl[1]) if sl[1] is not None else "1"
            h = self.ex(u, sl[2]) if sl[2] is not None else f"{b}.n"
            return f"sub({b}, {l}, {h})"
        if n in self.by_name:
            return self.user_call(u, n, args)
        if n in RUNTIME_FUNCS or n in RUNTIME_ROUTINES:
            return f"{n}({', '.join(self.ex(u, a) for a in args)})"
        return self.intrinsic(u, n, args)

    # ---------------------------------------------------------------- intrinsics
    def intrinsic(self, u, n, args):
        E = lambda a: self.ex(u, a)
        A = [E(a) for a in args]
        if n in MATH1:
            f = MATH1[n]
            if n in INTR_D or True:
                return f"{f}({A[0]})"
        if n in ("ABS", "DABS", "IABS", "CABS"):
            return f"f_abs({A[0]})"
        if n in ("MAX", "MAX0", "AMAX1", "DMAX1"):
            return f"f_max({', '.join(A)})"
        if n in ("MIN", "MIN0", "AMIN1", "DMIN1"):
            return f"f_min({', '.join(A)})"
        if n in ("MAX1",):
            return f"i64(f_max({', '.join(A)}))"
        if n in ("MIN1",):
            return f"i64(f_min({', '.join(A)}))"
        if n in ("MOD", "AMOD", "DMOD"):
            return f"f_mod({A[0]}, {A[1]})"
        if n in ("SIGN", "DSIGN", "ISIGN"):
            return f"f_sign({A[0]}, {A[1]})"
        if n in ("DIM", "DDIM", "IDIM"):
            return f"f_dim({A[0]}, {A[1]})"
        if n in ("ATAN2", "DATAN2"):
            return f"std::atan2({A[0]}, {A[1]})"
        if n in ("INT", "IFIX", "IDINT"):
            return f"i64({A[0]})"
        if n in ("NINT", "IDNINT"):
            return f"f_nint({A[0]})"
        if n in ("DBLE", "DFLOAT", "DREAL"):
            return f"double({A[0]})"
        if n in ("FLOAT", "REAL", "SNGL"):
            return f"float({A[0]})"
        if n == "DPROD":
            return f"(double({A[0]}) * double({A[1]}))"
        if n == "LEN":
            return f"{A[0]}.n"
        if n == "LEN_TRIM":
            return f"f_len_trim({A[0]})"
        if n == "INDEX":
            return f"f_index({', '.join(A)})"
        if n == "ICHAR":
            return f"f_ichar({A[0]})"
        if n in ("CHAR", "ACHAR"):
            return f"f_char({A[0]})"
        if n == "TRIM":
            return f"f_trim({A[0]})"
        if n == "ADJUSTL":
            return f"f_adjustl({A[0]})"
        if n == "ADJUSTR":
            return f"f_adjustr({A[0]})"
        if n == "REPEAT":
            return f"f_repeat({A[0]}, {A[1]})"
        if n in ("LGE", "LGT", "LLE", "LLT"):
            op = {"LGE": ">=", "LGT": ">", "LLE": "<=", "LLT": "<"}[n]
            return f"(fcmp({A[0]}, {A[1]}) {op} 0)"
        if n in ("IAND",):
            return f"({A[0]} & {A[1]})"
        if n in ("IOR",):
            return f"({A[0]} | {A[1]})"
        if n in ("IEOR",):
            return f"({A[0]} ^ {A[1]})"
        if n == "NOT":
            return f"(~{A[0]})"
        if n == "ISHFT":
            return f"f_ishft({A[0]}, {A[1]})"
        if n == "FLOOR":
            return f"i64(std::floor({A[0]}))"
        if n == "CEILING":
            return f"i64(std::ceil({A[0]}))"
        if n == "LOC":
            a = args[0]
            if a[0] == "name":
                v = u.vars.get(a[1])
                if v is not None and v.is_array:
                    return f"i64({cname(a[1])}.ptr())"
                return f"i64(&{A[0]})"
            return f"i64(&{A[0]})"
        if n == "COMPILER_VERSION":
            return "f_compiler_version()"
        if n == "ISNAN":
            return f"std::isnan({A[0]})"
        if n == "SIZE":
            return f"{A[0]}.size()"
        if n in ("HUGE",):
            return f"f_huge({A[0]})"
        if n in ("TINY",):
            return f"f_tiny({A[0]})"
        if n in ("EPSILON",):
            return f"f_epsilon({A[0]})"
        raise FortranError(f"unknown function {n}")

    # ---------------------------------------------------------------- user calls
    def formals(self, name):
        """List of dicts describing dummy args of a user unit."""
        f = self.by_name[name]
        out = []
        for a in f.args:
            v = f.vars[a]
            out.append(dict(name=a, type=v.type, array=v.is_array, clen=v.clen))
        return out

    def user_call(self, u, name, args):
        formals = self.formals(name)
        if len(formals) != len(args):
            raise FortranError(f"{u.name}: call {name}: {len(args)} args, expects {len(formals)}")
        out = [self.actual(u, a, f, name) for a, f in zip(args, formals)]
        return f"{name}({', '.join(out)})"

    def actual(self, u, a, f, callee):
        ft = f["type"]
        k = a[0]
        if ft == "C":
            if f["array"]:
                return self.actual_chararray(u, a)
            if self.etype(u, a) != "C":
                raise FortranError(f"{u.name}: passing non-character to character dummy of {callee}: {a}")
            return self.ex(u, a)
        T = CT[ft]
        if f["array"]:
            return self.actual_array(u, a, T, ft)
        # scalar dummy: by reference
        at = self.etype(u, a) if k != "paren" else None
        if k == "name":
            v = u.vars.get(a[1])
            if v is not None and v.is_array:
                s = f"{cname(a[1])}.at0(0)"
                return s if CT.get(v.type) == T else f"lv<{T}>({s})"
            if v is not None and v.kind == "param":
                return f"lv<{T}>({cname(a[1])})"
            s = self.var_ref(u, a[1])
            if self.vtype(u, a[1]) != ft:
                self.warn(u, Node(line="?"), f"call {callee}: scalar {a[1]} type {self.vtype(u,a[1])} passed to {ft}")
                return f"lv<{T}>({s})"
            return s
        if k == "ref":
            v = u.vars.get(a[1])
            if v is not None and v.is_array and not (a[2] and a[2][0][0] == "slice"):
                s = self.ex(u, a)
                if v.type != ft:
                    return f"lv<{T}>({s})"
                return s
        return f"lv<{T}>({self.ex(u, a)})"

    def actual_array(self, u, a, T, ft):
        k = a[0]
        if k == "name":
            v = u.vars.get(a[1])
            if v is not None and v.is_array:
                s = f"{cname(a[1])}.ptr()"
                return s if v.type == ft else f"reinterpret_cast<{T}*>({s})"
            s = self.var_ref(u, a[1])
            if v is not None and v.type == "C":
                return f"reinterpret_cast<{T}*>({s}.p)"
            if self.vtype(u, a[1]) != ft:
                return f"reinterpret_cast<{T}*>(&{s})"
            return f"&{s}"
        if k == "ref":
            v = u.vars.get(a[1])
            if v is not None and v.is_array:
                s = f"&{self.ex(u, a)}"
                return s if v.type == ft else f"reinterpret_cast<{T}*>({s})"
        return f"&static_cast<{T}&>(lv<{T}>({self.ex(u, a)}))"

    def actual_chararray(self, u, a):
        k = a[0]
        if k == "name":
            v = u.vars.get(a[1])
            if v is not None and v.is_array:
                return f"{cname(a[1])}.ptr()"
            return f"{cname(a[1])}.p"
        if k == "ref":
            v = u.vars.get(a[1])
            if v is not None and v.is_array:
                return f"{self.ex(u, a)}.p"
        return f"{self.ex(u, a)}.p"

    # =================================================================== lvalues
    def lvalue(self, u, e):
        """C++ lvalue for a variable reference."""
        k = e[0]
        if k == "name":
            return self.var_ref(u, e[1])
        if k == "ref":
            return self.ref(u, e)
        if k == "sub":
            return self.substr(u, e)
        raise FortranError(f"lvalue {e}")
