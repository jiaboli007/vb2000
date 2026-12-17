"""Fixed-form Fortran 77 (+ a little F90) reader and expression parser used by the VB2000
Fortran -> C++ translator.  Only the subset VB2000 needs is supported.

Expressions are tuples:
  ('int', int) ('real', text, kind) ('str', s) ('log', bool)
  ('name', N) ('ref', N, [args])     -- array element, function call, or substring base
  ('sub', base, lo, hi)              -- substring  base(lo:hi) (lo/hi may be None)
  ('bin', op, l, r) ('un', op, e) ('paren', e)
  ('slice', lo, hi, step)            -- only as subscript
  ('ido', [items], var, lo, hi, step) -- implied-do in I/O lists / DATA lists
"""
import re
import os


class FortranError(Exception):
    pass


class Stmt:
    __slots__ = ("label", "text", "raw", "line", "src")

    def __init__(self, label, text, raw, line, src):
        self.label, self.text, self.raw, self.line, self.src = label, text, raw, line, src

    def __repr__(self):
        return f"<{self.src}:{self.line} {self.label} {self.text[:50]}>"


# --------------------------------------------------------------------------- reader
def read_fixed(path, include_dirs=()):
    """Return a list of Stmt (comments dropped, continuations joined, INCLUDEs expanded)."""
    with open(path, errors="replace") as f:
        lines = f.read().split("\n")
    out = []
    cur = None
    src = os.path.basename(path)

    def flush():
        nonlocal cur
        if cur is not None:
            label, raw, ln = cur
            text = squeeze(raw)
            m = re.match(r"INCLUDE'([^']*)'$", text)
            if m:
                inc = None
                for d in (os.path.dirname(path),) + tuple(include_dirs):
                    p = os.path.join(d, m.group(1))
                    if os.path.exists(p):
                        inc = p
                        break
                if inc is None:
                    raise FortranError(f"{src}:{ln}: include {m.group(1)} not found")
                out.extend(read_fixed(inc, include_dirs))
            else:
                out.append(Stmt(label, text, raw, ln, src))
            cur = None

    for i, line in enumerate(lines, 1):
        if not line.strip():
            continue
        c0 = line[0]
        if c0 in "Cc*!":
            continue
        line = line.expandtabs(8)[:72]
        head = line[:5]
        body = line[6:] if len(line) > 6 else ""
        cont = len(line) > 5 and line[5] not in " 0"
        if cont:
            if cur is None:
                raise FortranError(f"{src}:{i}: continuation without statement")
            cur = (cur[0], cur[1] + strip_inline_comment(body), cur[2])
            continue
        flush()
        if head.strip() == "":
            label = None
        else:
            lab = head.strip()
            label = int(lab) if lab.isdigit() else None
            if label is None:
                raise FortranError(f"{src}:{i}: bad label field {head!r}")
        body = strip_inline_comment(body)
        if not body.strip():
            if label is not None:
                cur = (label, "CONTINUE", i)
            continue
        cur = (label, body, i)
    flush()
    return out


def strip_inline_comment(s):
    q = None
    for i, ch in enumerate(s):
        if q:
            if ch == q:
                q = None
        elif ch in "'\"":
            q = ch
        elif ch == "!":
            return s[:i]
    return s


def squeeze(raw):
    """Remove blanks and upper-case everything except string literals."""
    out = []
    q = None
    for ch in raw:
        if q:
            out.append(ch)
            if ch == q:
                q = None
        elif ch in "'\"":
            q = ch
            out.append(ch)
        elif ch in " \t":
            continue
        else:
            out.append(ch.upper())
    return "".join(out)


# --------------------------------------------------------------------------- tokenizer
TOK = re.compile(
    r"""(?P<real>(?:\d+\.\d*|\.\d+)(?:[EDed][+-]?\d+)?|\d+[EDed][+-]?\d+)
       |(?P<int>\d+)
       |(?P<dotop>\.(?:EQV|NEQV|EQ|NE|LT|LE|GT|GE|AND|OR|NOT|TRUE|FALSE)\.)
       |(?P<name>[A-Za-z_][A-Za-z_0-9]*)
       |(?P<str>'(?:[^']|'')*'|"(?:[^"]|"")*")
       |(?P<op>\*\*|//|==|/=|<=|>=|[-+*/(),=:<>%])
    """, re.X)

_INTDOT = re.compile(r"\d+\.(?=(?:EQV|NEQV|EQ|NE|LT|LE|GT|GE|AND|OR|NOT)\.)")


def tokenize(s):
    toks = []
    i = 0
    n = len(s)
    while i < n:
        m = _INTDOT.match(s, i)
        if m:
            toks.append(("int", int(m.group(0)[:-1])))
            i += len(m.group(0)) - 1
            continue
        m = TOK.match(s, i)
        if not m:
            raise FortranError(f"cannot tokenize {s[i:i+30]!r} in {s!r}")
        k = m.lastgroup
        v = m.group(k)
        if k == "int":
            v = int(v)
        elif k == "str":
            q = v[0]
            v = v[1:-1].replace(q + q, q)
        toks.append((k, v))
        i = m.end()
    return toks


# --------------------------------------------------------------------------- expression parser
class ExprParser:
    def __init__(self, toks):
        self.t = toks
        self.i = 0

    def peek(self, o=0):
        return self.t[self.i + o] if self.i + o < len(self.t) else (None, None)

    def eat(self, kind=None, val=None):
        k, v = self.peek()
        if k is None or (kind and k != kind) or (val is not None and v != val):
            raise FortranError(f"expected {kind} {val} got {k} {v} in {self.t}")
        self.i += 1
        return v

    def at_op(self, v):
        k, x = self.peek()
        return k == "op" and x == v

    def at_dot(self, v):
        k, x = self.peek()
        return k == "dotop" and x == v

    def done(self):
        return self.i >= len(self.t)

    def expr(self):
        return self.p_eqv()

    def p_eqv(self):
        l = self.p_or()
        while self.peek()[0] == "dotop" and self.peek()[1] in (".EQV.", ".NEQV."):
            op = self.eat()
            l = ("bin", op, l, self.p_or())
        return l

    def p_or(self):
        l = self.p_and()
        while self.at_dot(".OR."):
            self.eat()
            l = ("bin", ".OR.", l, self.p_and())
        return l

    def p_and(self):
        l = self.p_not()
        while self.at_dot(".AND."):
            self.eat()
            l = ("bin", ".AND.", l, self.p_not())
        return l

    def p_not(self):
        if self.at_dot(".NOT."):
            self.eat()
            return ("un", ".NOT.", self.p_not())
        return self.p_rel()

    REL = {".EQ.": "==", ".NE.": "!=", ".LT.": "<", ".LE.": "<=", ".GT.": ">", ".GE.": ">=",
           "==": "==", "/=": "!=", "<": "<", "<=": "<=", ">": ">", ">=": ">="}

    def p_rel(self):
        l = self.p_cat()
        k, v = self.peek()
        if (k == "dotop" or k == "op") and v in self.REL:
            self.eat()
            r = self.p_cat()
            return ("bin", self.REL[v], l, r)
        return l

    def p_cat(self):
        l = self.p_add()
        while self.at_op("//"):
            self.eat()
            l = ("bin", "//", l, self.p_add())
        return l

    def p_add(self):
        if self.at_op("-"):
            self.eat()
            l = ("un", "-", self.p_mul())
        elif self.at_op("+"):
            self.eat()
            l = self.p_mul()
        else:
            l = self.p_mul()
        while self.at_op("+") or self.at_op("-"):
            op = self.eat()
            l = ("bin", op, l, self.p_mul())
        return l

    def p_mul(self):
        l = self.p_pow()
        while self.at_op("*") or self.at_op("/"):
            op = self.eat()
            l = ("bin", op, l, self.p_pow())
        return l

    def p_pow(self):
        base = self.p_primary()
        if self.at_op("**"):
            self.eat()
            if self.at_op("-"):
                self.eat()
                e = ("un", "-", self.p_pow())
            elif self.at_op("+"):
                self.eat()
                e = self.p_pow()
            else:
                e = self.p_pow()
            return ("bin", "**", base, e)
        return base

    def p_primary(self):
        k, v = self.peek()
        if k == "int":
            self.eat()
            return ("int", v)
        if k == "real":
            self.eat()
            return ("real", v, "D" if re.search(r"[Dd]", v) else "R")
        if k == "str":
            self.eat()
            return ("str", v)
        if k == "dotop" and v in (".TRUE.", ".FALSE."):
            self.eat()
            return ("log", v == ".TRUE.")
        if k == "op" and v == "(":
            self.eat()
            e = self.expr()
            self.eat("op", ")")
            return ("paren", e)
        if k == "name":
            self.eat()
            node = ("name", v.upper())
            if self.at_op("("):
                node = self.subscripts(node)
            return node
        raise FortranError(f"unexpected token {k} {v} in {self.t}")

    def subscripts(self, node):
        self.eat("op", "(")
        args = []
        if self.at_op(")"):
            self.eat()
        else:
            while True:
                args.append(self.subscript())
                if self.at_op(","):
                    self.eat()
                    continue
                self.eat("op", ")")
                break
        n = ("ref", node[1], args)
        if self.at_op("("):
            self.eat()
            lo = hi = None
            if not self.at_op(":"):
                lo = self.expr()
            self.eat("op", ":")
            if not self.at_op(")"):
                hi = self.expr()
            self.eat("op", ")")
            return ("sub", n, lo, hi)
        return n

    def subscript(self):
        lo = None
        if not self.at_op(":"):
            lo = self.expr()
            if not self.at_op(":"):
                return lo
        self.eat("op", ":")
        hi = None
        if not (self.at_op(")") or self.at_op(",") or self.at_op(":")):
            hi = self.expr()
        step = None
        if self.at_op(":"):
            self.eat()
            step = self.expr()
        return ("slice", lo, hi, step)


def parse_expr(text):
    p = ExprParser(tokenize(text))
    e = p.expr()
    if not p.done():
        raise FortranError(f"trailing tokens in expression {text!r}: {p.t[p.i:]}")
    return e


def split_top(s, sep=","):
    """Split on top-level separators (outside parens and strings)."""
    parts, depth, q, cur = [], 0, None, []
    for ch in s:
        if q:
            cur.append(ch)
            if ch == q:
                q = None
            continue
        if ch in "'\"":
            q = ch
        elif ch == "(":
            depth += 1
        elif ch == ")":
            depth -= 1
        elif ch == sep and depth == 0:
            parts.append("".join(cur))
            cur = []
            continue
        cur.append(ch)
    parts.append("".join(cur))
    return parts


def match_paren(s, i):
    """s[i] == '('; return index of matching ')'."""
    depth, q = 0, None
    for j in range(i, len(s)):
        ch = s[j]
        if q:
            if ch == q:
                q = None
        elif ch in "'\"":
            q = ch
        elif ch == "(":
            depth += 1
        elif ch == ")":
            depth -= 1
            if depth == 0:
                return j
    raise FortranError("unbalanced parens in " + s)


def strip_parens(s):
    out, d, q = [], 0, None
    for ch in s:
        if q:
            if ch == q:
                q = None
        elif ch in "'\"":
            q = ch
        elif ch == "(":
            d += 1
        elif ch == ")":
            d -= 1
        elif d == 0:
            out.append(ch)
    return "".join(out)


def parse_io_list(text):
    """Parse an I/O item list (output/input/DATA objects) allowing implied-do's."""
    if not text:
        return []
    return [parse_io_item(part) for part in split_top(text)]


def parse_io_item(part):
    if part.startswith("(") and match_paren(part, 0) == len(part) - 1:
        sp = split_top(part[1:-1])
        for k, piece in enumerate(sp):
            if re.match(r"^[A-Z][A-Z0-9_]*=", piece):
                var, lo = piece.split("=", 1)
                bounds = [parse_expr(x) for x in [lo] + sp[k + 1:]]
                items = [parse_io_item(x) for x in sp[:k]]
                step = bounds[2] if len(bounds) > 2 else None
                return ("ido", items, var, bounds[0], bounds[1], step)
    return parse_expr(part)
