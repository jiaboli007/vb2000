"""Program-unit model: symbol tables, COMMON layouts, constant evaluation."""
import math
import re
from fparse import FortranError
from stmts import Node

SPEC_KINDS = {"implicit", "typedecl", "dimension", "common", "parameter", "save", "external", "intrinsic",
              "equiv", "data", "use"}
CT = {"I": "i64", "R": "float", "D": "double", "L": "lgc", "C": "FStr", "X": "std::complex<float>",
      "Z": "std::complex<double>"}
SIZE = {"I": 8, "R": 4, "D": 8, "L": 8, "X": 8, "Z": 16}


class Var:
    def __init__(self, name):
        self.name = name
        self.type = None          # I R D L C X Z
        self.clen = None          # for C: int | expr | '*'
        self.dims = None          # list of (lo, hi) exprs; hi may be '*' or ':'
        self.kind = "local"       # local dummy common param result
        self.common = None        # (block, index)
        self.const = None         # PARAMETER: (expr)
        self.saved = False
        self.alloc = False
        self.explicit_type = False
        self.is_function = False
        self.equiv = None

    @property
    def is_array(self):
        return self.dims is not None

    def __repr__(self):
        return f"Var({self.name},{self.type},{self.dims},{self.kind})"


class Unit:
    def __init__(self, head, nodes):
        self.head = head
        self.kind = head.k
        self.name = head.name
        self.args = list(getattr(head, "args", []))
        self.nodes = nodes
        self.specs = [n for n in nodes if n.k in SPEC_KINDS]
        self.body = [n for n in nodes if n.k not in SPEC_KINDS]
        self.vars = {}
        self.implicit = {}
        self.implicit_none = False
        self.rtype = getattr(head, "rtype", None)
        self.rsize = getattr(head, "rsize", None)
        self.formats = {}
        self.commons = []        # [(block, [varnames])]
        self.saveall = False
        self.src = head.src
        self.equivs = []
        self.data = []
        self.used_labels = set()
        self.externals = set()
        self.analyse_specs()

    # ---------------------------------------------------------------- types
    def default_type(self, name):
        c = name[0]
        if c in self.implicit:
            return self.implicit[c]
        if self.implicit_none:
            return None
        return "I" if "I" <= c <= "N" else "R"

    def analyse_specs(self):
        for n in self.specs:
            if n.k == "implicit":
                self.do_implicit(n.text)
        for ch in "ABCDEFGHOPQRSTUVWXYZ":
            self.implicit.setdefault(ch, None)
        # defaults
        self.implicit = {c: t for c, t in self.implicit.items() if t}
        for n in self.specs:
            k = n.k
            if k == "typedecl":
                for name, dims, clen, init in n.decls:
                    v = self.var(name)
                    v.type = n.type
                    v.explicit_type = True
                    if n.type == "C":
                        v.clen = clen if clen is not None else (n.size if n.size is not None else 1)
                    elif n.type in "RIL" and n.size is not None:
                        v.type = {("R", 8): "D", ("R", 4): "R", ("I", 8): "I", ("I", 4): "I", ("I", 2): "I",
                                  ("I", 1): "I", ("L", 8): "L", ("L", 4): "L", ("L", 1): "L",
                                  ("R", 16): "D"}[(n.type, n.size)]
                    if n.type == "X" and n.size == 16:
                        v.type = "Z"
                    if dims is not None:
                        v.dims = dims
                    if "ALLOCATABLE" in n.attrs or (dims and any(d[1] == ":" for d in dims)):
                        v.alloc = True
                    if "PARAMETER" in n.attrs or init is not None:
                        v.kind = "param"
                        v.const = init
                    if "SAVE" in n.attrs:
                        v.saved = True
            elif k == "dimension":
                for name, dims, clen, init in n.decls:
                    v = self.var(name)
                    v.dims = dims
            elif k == "common":
                for block, items in n.blocks:
                    names = []
                    for name, dims, clen in items:
                        v = self.var(name)
                        if dims is not None:
                            v.dims = dims
                        if clen is not None:
                            v.clen = clen
                        names.append(name)
                    self.commons.append((block, names))
            elif k == "parameter":
                for name, e in n.its:
                    v = self.var(name)
                    v.kind = "param"
                    v.const = e
            elif k == "save":
                if not n.names:
                    self.saveall = True
                for nm in n.names:
                    self.var(nm).saved = True
            elif k == "external":
                for nm in n.names:
                    self.externals.add(nm)
            elif k == "equiv":
                self.equivs.extend(n.groups)
            elif k == "data":
                self.data.extend(n.sets)
        for n in self.body:
            if n.k == "format":
                self.formats[n.label] = n.text
        # dummy args
        for a in self.args:
            v = self.var(a)
            v.kind = "dummy"
        for block, names in self.commons:
            for i, nm in enumerate(names):
                v = self.vars[nm]
                v.kind = "common"
                v.common = (block, i)
        # finalize types
        for v in self.vars.values():
            self.finish_type(v)
        if self.kind == "function":
            rv = self.var(self.name)
            if self.rtype:
                rv.type = self.rtype
                if self.rtype == "C":
                    rv.clen = self.rsize
                rv.explicit_type = True
            self.finish_type(rv)
            rv.kind = "result"
            self.rtype = rv.type

    def finish_type(self, v):
        if v.type is None:
            t = self.default_type(v.name)
            v.type = t if t else "R"
        if v.type == "C" and v.clen is None:
            v.clen = 1

    def var(self, name):
        v = self.vars.get(name)
        if v is None:
            v = Var(name)
            self.vars[name] = v
        return v

    def do_implicit(self, text):
        if text == "NONE":
            self.implicit_none = True
            return
        from stmts import parse_typespec
        from fparse import split_top
        # e.g. DOUBLEPRECISION(A-H,O-Z)  INTEGER(I-N)  REAL*8(A-H,O-Z)
        for m in re.finditer(r"(DOUBLEPRECISION|INTEGER|REAL|LOGICAL|CHARACTER|COMPLEX)(\*\d+)?\(([^()]*)\)", text):
            t = {"DOUBLEPRECISION": "D", "INTEGER": "I", "REAL": "R", "LOGICAL": "L", "CHARACTER": "C",
                 "COMPLEX": "X"}[m.group(1)]
            if m.group(1) == "REAL" and m.group(2) == "*8":
                t = "D"
            for rng in m.group(3).split(","):
                if "-" in rng:
                    a, b = rng.split("-")
                    for c in range(ord(a), ord(b) + 1):
                        self.implicit[chr(c)] = t
                else:
                    self.implicit[rng] = t

    # ---------------------------------------------------------------- constants
    def const_eval(self, e):
        k = e[0]
        if k == "int":
            return e[1]
        if k == "real":
            return float(e[1].upper().replace("D", "E"))
        if k == "str":
            return e[1]
        if k == "log":
            return e[1]
        if k == "paren":
            return self.const_eval(e[1])
        if k == "un":
            v = self.const_eval(e[2])
            return -v if e[1] == "-" else (not v)
        if k == "name":
            v = self.vars.get(e[1])
            if v is not None and v.kind == "param" and v.const is not None:
                val = self.const_eval(v.const)
                if v.type == "I" and isinstance(val, float):
                    val = int(val)
                return val
            raise FortranError(f"not constant: {e}")
        if k == "bin":
            a, b = self.const_eval(e[2]), self.const_eval(e[3])
            op = e[1]
            if op == "+": return a + b
            if op == "-": return a - b
            if op == "*": return a * b
            if op == "/":
                if isinstance(a, int) and isinstance(b, int):
                    return int(a / b)
                return a / b
            if op == "**": return a ** b
        if k == "ref":
            if e[1] in ("MAX", "MAX0", "AMAX1", "DMAX1"):
                return max(self.const_eval(a) for a in e[2])
            if e[1] in ("MIN", "MIN0", "AMIN1", "DMIN1"):
                return min(self.const_eval(a) for a in e[2])
            if e[1] == "MOD":
                a, b = [self.const_eval(x) for x in e[2]]
                return int(math.fmod(a, b))
            if e[1] in ("SQRT", "DSQRT"):
                return math.sqrt(self.const_eval(e[2][0]))
            if e[1] in ("INT", "NINT"):
                return int(self.const_eval(e[2][0]))
        raise FortranError(f"not constant: {e}")

    def dim_sizes(self, v):
        """Evaluate dims to list of (lo, extent) ints; raises if not constant."""
        out = []
        for lo, hi in v.dims:
            l = self.const_eval(lo) if lo is not None else 1
            if hi == "*" or hi == ":":
                raise FortranError("assumed size")
            h = self.const_eval(hi)
            out.append((l, h - l + 1))
        return out

    def count(self, v):
        n = 1
        for l, e in self.dim_sizes(v):
            n *= e
        return n

    def elem_bytes(self, v):
        if v.type == "C":
            cl = v.clen
            return cl if isinstance(cl, int) else self.const_eval(cl)
        return SIZE[v.type]
