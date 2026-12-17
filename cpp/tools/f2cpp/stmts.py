"""Statement classification for the Fortran -> C++ translator.

Each statement becomes a node: a dict with key 'k' (kind) plus fields, and 'label', 'line', 'src'.
"""
import re
from fparse import (Stmt, FortranError, parse_expr, split_top, match_paren, strip_parens,
                    parse_io_list, tokenize)

TYPES = {"INTEGER": "I", "REAL": "R", "DOUBLEPRECISION": "D", "LOGICAL": "L", "CHARACTER": "C",
         "COMPLEX": "X", "DOUBLECOMPLEX": "Z"}
TYPE_RE = r"(DOUBLEPRECISION|DOUBLECOMPLEX|INTEGER|REAL|LOGICAL|CHARACTER|COMPLEX)"


def toplevel_eq(s):
    """Index of an '=' at paren depth 0 that is an assignment/DO '=' (not ==, <=, >=, /=), or -1."""
    depth, q = 0, None
    for i, ch in enumerate(s):
        if q:
            if ch == q:
                q = None
            continue
        if ch in "'\"":
            q = ch
        elif ch == "(":
            depth += 1
        elif ch == ")":
            depth -= 1
        elif ch == "=" and depth == 0:
            prev = s[i - 1] if i else ""
            nxt = s[i + 1] if i + 1 < len(s) else ""
            if prev in "<>/=!" or nxt == "=":
                continue
            return i
    return -1


def parse_dims(text):
    """'N,*,0:M' -> list of (lo, hi) with hi possibly '*' and lo None when absent."""
    dims = []
    for part in split_top(text):
        if part == "*":
            dims.append((None, "*"))
        elif part == ":":
            dims.append((None, ":"))
        elif ":" in strip_parens(part):
            lo, hi = split_top(part, ":")
            dims.append((parse_expr(lo), "*" if hi == "*" else (parse_expr(hi) if hi else ":")))
        else:
            dims.append((None, parse_expr(part)))
    return dims


def parse_decl_list(text):
    """'A,B(10),C(N,M)*8' -> [(name, dims|None, charlen|None)]"""
    out = []
    for part in split_top(text):
        if not part:
            continue
        m = re.match(r"^([A-Z][A-Z0-9_]*)", part)
        if not m:
            raise FortranError(f"bad declarator {part!r}")
        name, rest = m.group(1), part[m.end():]
        dims = None
        clen = None
        init = None
        if rest.startswith("("):
            j = match_paren(rest, 0)
            dims = parse_dims(rest[1:j])
            rest = rest[j + 1:]
        if rest.startswith("*"):
            if rest[1:].startswith("("):
                j = match_paren(rest, 1)
                clen = rest[2:j]
                clen = "*" if clen == "*" else parse_expr(clen)
                rest = rest[j + 1:]
            else:
                m2 = re.match(r"\*(\d+)", rest)
                clen = int(m2.group(1))
                rest = rest[m2.end():]
        if rest.startswith("="):
            init = parse_expr(rest[1:])
            rest = ""
        if rest:
            raise FortranError(f"bad declarator tail {part!r}")
        out.append((name, dims, clen, init))
    return out


def parse_typespec(s):
    """Parse leading type spec of a squeezed declaration; return (type, kind/len, rest)."""
    m = re.match(TYPE_RE, s)
    if not m:
        return None
    t = TYPES[m.group(1)]
    rest = s[m.end():]
    size = None
    if rest.startswith("*"):
        if rest[1:].startswith("("):
            j = match_paren(rest, 1)
            inner = rest[2:j]
            size = "*" if inner == "*" else parse_expr(inner)
            rest = rest[j + 1:]
        else:
            m2 = re.match(r"\*(\d+)", rest)
            size = int(m2.group(1))
            rest = rest[m2.end():]
    elif rest.startswith("(") and t != "C":
        # REAL(8) style kind
        j = match_paren(rest, 0)
        size = int(re.sub(r"KIND=", "", rest[1:j]))
        rest = rest[j + 1:]
    elif rest.startswith("(") and t == "C":
        j = match_paren(rest, 0)
        inner = re.sub(r"^LEN=", "", rest[1:j])
        size = "*" if inner == "*" else parse_expr(inner)
        rest = rest[j + 1:]
    return t, size, rest


class Node(dict):
    def __getattr__(self, k):
        try:
            return self[k]
        except KeyError:
            raise AttributeError(k)


def parse_ctl(inner):
    """Split an I/O control list into positional list and keyword dict (values as expressions)."""
    pos, kw = [], {}
    for part in split_top(inner):
        m = re.match(r"^([A-Z]+)=(.*)$", part)
        if m and m.group(1) in ("UNIT", "FMT", "END", "ERR", "IOSTAT", "REC", "ADVANCE", "EOR", "NML", "SIZE",
                                "FILE", "STATUS", "ACCESS", "FORM", "RECL", "EXIST", "OPENED", "NUMBER",
                                "NAMED", "NAME", "BLANK", "POSITION", "ACTION", "NEXTREC", "FORMATTED",
                                "UNFORMATTED", "SEQUENTIAL", "DIRECT", "IOMSG", "DELIM", "PAD"):
            kw[m.group(1)] = io_value(m.group(2))
        else:
            pos.append(io_value(part))
    return pos, kw


def io_value(part):
    if part == "*":
        return ("star",)
    return parse_expr(part)


def classify(st: Stmt):
    s = st.text
    n = Node(label=st.label, line=st.line, src=st.src, raw=st.raw)
    n.update(_classify(s, st, n))
    return n


def _classify(s, st, n):
    # ------------------------------------------------------------ IF family / ELSE
    if s.startswith("IF(") or s.startswith("ELSEIF("):
        off = 2 if s.startswith("IF(") else 6
        j = match_paren(s, off)
        cond = s[off + 1:j]
        rest = s[j + 1:]
        if s.startswith("ELSEIF("):
            assert rest == "THEN", s
            return dict(k="elseif", cond=parse_expr(cond))
        if rest == "THEN":
            return dict(k="ifthen", cond=parse_expr(cond))
        m = re.match(r"^(\d+),(\d+),(\d+)$", rest)
        if m:
            return dict(k="arif", e=parse_expr(cond), l=[int(x) for x in m.groups()])
        sub = Node(label=None, line=st.line, src=st.src, raw=st.raw)
        sub.update(_classify(rest, st, sub))
        return dict(k="logif", cond=parse_expr(cond), stmt=sub)
    if s == "ELSE":
        return dict(k="else")
    if s in ("ENDIF", "ENDIF"):
        return dict(k="endif")
    if s in ("ENDDO",):
        return dict(k="enddo")
    if s == "END":
        return dict(k="end")
    if s in ("ENDSUBROUTINE", "ENDFUNCTION", "ENDPROGRAM"):
        return dict(k="end")
    # ------------------------------------------------------------ DO
    m = re.match(r"^DO(\d+)?([A-Z][A-Z0-9_]*)=(.*)$", s)
    if m and toplevel_eq(s) >= 0 and "," in strip_parens(m.group(3)):
        parts = split_top(m.group(3))
        ex = [parse_expr(p) for p in parts]
        return dict(k="do", endlabel=int(m.group(1)) if m.group(1) else None, var=m.group(2),
                    lo=ex[0], hi=ex[1], step=ex[2] if len(ex) > 2 else None)
    m = re.match(r"^DO(\d+)?WHILE\((.*)\)$", s)
    if m:
        return dict(k="dowhile", endlabel=int(m.group(1)) if m.group(1) else None, cond=parse_expr(m.group(2)))
    if s == "DO":
        return dict(k="doinf", endlabel=None)
    if s.startswith("USE"):
        return dict(k="use", text=s[3:])
    # ------------------------------------------------------------ assignment
    eq = toplevel_eq(s)
    if eq >= 0 and "::" in s and parse_typespec(s):
        eq = -1
    if eq >= 0:
        lhs, rhs = s[:eq], s[eq + 1:]
        return dict(k="assign", lhs=parse_expr(lhs), rhs=parse_expr(rhs))
    # ------------------------------------------------------------ declarations
    if s.startswith("IMPLICIT"):
        return dict(k="implicit", text=s[8:])
    mfun = re.match(r"^(?:" + TYPE_RE + r"(\*\d+)?)?FUNCTION([A-Z][A-Z0-9_]*)(?:\((.*)\))?$", s)
    if mfun and not re.match(r"^CHARACTER\*\(", s):
        rt = TYPES[mfun.group(1)] if mfun.group(1) else None
        size = int(mfun.group(2)[1:]) if mfun.group(2) else None
        args = [a for a in (mfun.group(4) or "").split(",") if a]
        return dict(k="function", name=mfun.group(3), args=args, rtype=rt, rsize=size)
    mfun = re.match(r"^CHARACTER\*(\d+|\(.*?\))FUNCTION([A-Z][A-Z0-9_]*)(?:\((.*)\))?$", s)
    if mfun:
        ln = mfun.group(1)
        ln = int(ln) if ln.isdigit() else parse_expr(ln[1:-1]) if ln != "(*)" else "*"
        return dict(k="function", name=mfun.group(2), args=[a for a in (mfun.group(3) or "").split(",") if a],
                    rtype="C", rsize=ln)
    m = re.match(r"^SUBROUTINE([A-Z][A-Z0-9_]*)(?:\((.*)\))?$", s)
    if m:
        return dict(k="subroutine", name=m.group(1), args=[a for a in (m.group(2) or "").split(",") if a])
    m = re.match(r"^PROGRAM([A-Z][A-Z0-9_]*)$", s)
    if m:
        return dict(k="program", name=m.group(1))
    if s.startswith("BLOCKDATA"):
        return dict(k="blockdata", name=s[9:])
    ts = parse_typespec(s)
    if ts:
        t, size, rest = ts
        attrs = []
        if rest.startswith(","):
            # F90 attribute list:  INTEGER,ALLOCATABLE::A(:)
            head, _, rest = rest.partition("::")
            attrs = split_top(head)[1:]
        elif rest.startswith("::"):
            rest = rest[2:]
        decls = parse_decl_list(rest)
        for a in list(attrs):
            if a.startswith("DIMENSION("):
                dd = parse_dims(a[10:-1])
                decls = [(nm, dm if dm is not None else dd, cl, ini) for nm, dm, cl, ini in decls]
                attrs.remove(a)
        return dict(k="typedecl", type=t, size=size, decls=decls, attrs=attrs)
    if s.startswith("DIMENSION"):
        return dict(k="dimension", decls=parse_decl_list(s[9:]))
    if s.startswith("COMMON"):
        return dict(k="common", blocks=parse_common(s[6:]))
    if s.startswith("PARAMETER("):
        j = match_paren(s, 9)
        items = []
        for part in split_top(s[10:j]):
            name, val = part.split("=", 1)
            items.append((name, parse_expr(val)))
        return dict(k="parameter", its=items)
    if s.startswith("SAVE"):
        names = [x.strip("/") for x in s[4:].split(",") if x]
        return dict(k="save", names=names)
    if s.startswith("EXTERNAL"):
        return dict(k="external", names=[x for x in s[8:].split(",") if x])
    if s.startswith("INTRINSIC"):
        return dict(k="intrinsic", names=[x for x in s[9:].split(",") if x])
    if s.startswith("EQUIVALENCE"):
        groups = []
        for g in split_top(s[11:]):
            assert g[0] == "(" and g[-1] == ")", s
            groups.append([parse_expr(x) for x in split_top(g[1:-1])])
        return dict(k="equiv", groups=groups)
    if s.startswith("DATA") and not s.startswith("DATA="):
        return dict(k="data", sets=parse_data(s[4:]))
    if s.startswith("ALLOCATE("):
        j = match_paren(s, 8)
        rest = s[9:j]
        stat = None
        parts = split_top(rest)
        objs = []
        for p in parts:
            if p.startswith("STAT="):
                stat = parse_expr(p[5:])
            else:
                objs.append(parse_expr(p))
        return dict(k="allocate", objs=objs, stat=stat)
    if s.startswith("DEALLOCATE("):
        j = match_paren(s, 10)
        parts = split_top(s[11:j])
        objs, stat = [], None
        for p in parts:
            if p.startswith("STAT="):
                stat = parse_expr(p[5:])
            else:
                objs.append(parse_expr(p))
        return dict(k="deallocate", objs=objs, stat=stat)
    # ------------------------------------------------------------ executable
    if s.startswith("GOTO("):
        j = match_paren(s, 4)
        labels = [int(x) for x in s[5:j].split(",")]
        e = s[j + 1:]
        if e.startswith(","):
            e = e[1:]
        return dict(k="cgoto", labels=labels, e=parse_expr(e))
    m = re.match(r"^GOTO(\d+)$", s)
    if m:
        return dict(k="goto", target=int(m.group(1)))
    if s.startswith("CALL"):
        m = re.match(r"^CALL([A-Z][A-Z0-9_]*)(?:\((.*)\))?$", s)
        args = []
        if m.group(2) is not None and m.group(2) != "":
            args = [parse_expr(a) for a in split_top(m.group(2))]
        return dict(k="call", name=m.group(1), args=args)
    if s == "RETURN":
        return dict(k="return")
    if s == "CONTINUE":
        return dict(k="continue")
    if s.startswith("STOP"):
        arg = s[4:]
        return dict(k="stop", arg=parse_expr(arg) if arg else None)
    if s == "CYCLE":
        return dict(k="cycle")
    if s == "EXIT":
        return dict(k="exit")
    if s.startswith("SELECTCASE("):
        j = match_paren(s, 10)
        return dict(k="selectcase", e=parse_expr(s[11:j]))
    if s.startswith("CASE("):
        j = match_paren(s, 4)
        vals = []
        for p in split_top(s[5:j]):
            if ":" in strip_parens(p):
                lo, hi = split_top(p, ":")
                vals.append(("range", parse_expr(lo) if lo else None, parse_expr(hi) if hi else None))
            else:
                vals.append(("val", parse_expr(p)))
        return dict(k="case", vals=vals)
    if s == "CASEDEFAULT":
        return dict(k="case", vals=None)
    if s == "ENDSELECT":
        return dict(k="endselect")
    if s.startswith("FORMAT("):
        return dict(k="format", text=st.raw)
    if s.startswith("WRITE(") or s.startswith("READ(") or s.startswith("PRINT") or \
            (s.startswith("READ") and not s.startswith("READ(")):
        return parse_rw(s)
    if s.startswith("OPEN(") or s.startswith("CLOSE(") or s.startswith("INQUIRE("):
        kw = s[:s.index("(")]
        j = match_paren(s, len(kw))
        pos, kwd = parse_ctl(s[len(kw) + 1:j])
        if pos:
            kwd.setdefault("UNIT", pos[0])
            if len(pos) > 1:
                kwd.setdefault("FILE", pos[1])
        extra = s[j + 1:]
        items = parse_io_list(extra) if extra else []
        return dict(k=kw.lower(), kw=kwd, its=items)
    for kw in ("REWIND", "BACKSPACE", "ENDFILE", "FLUSH"):
        if s.startswith(kw):
            rest = s[len(kw):]
            if rest.startswith("("):
                j = match_paren(rest, 0)
                pos, kwd = parse_ctl(rest[1:j])
                unit = kwd.get("UNIT", pos[0] if pos else None)
                return dict(k=kw.lower(), unit=unit, kw=kwd)
            return dict(k=kw.lower(), unit=parse_expr(rest), kw={})
    raise FortranError(f"{st.src}:{st.line}: unrecognised statement: {s[:80]}")


def parse_common(text):
    """'/X/A,B(3)/Y/C' or '//A,B' or 'A,B' -> [(blockname, [(name, dims)])]"""
    blocks = []
    cur_name, cur_items = "", None
    i = 0
    segs = []
    # split by /name/ markers at depth 0
    parts = re.split(r"(/[A-Z0-9_]*/)", text)
    name = ""
    for p in parts:
        if not p:
            continue
        if p.startswith("/") and p.endswith("/") and len(p) >= 2 and re.match(r"^/[A-Z0-9_]*/$", p):
            name = p[1:-1]
            continue
        items = []
        for d in parse_decl_list(p.rstrip(",")):
            items.append((d[0], d[1], d[2]))
        blocks.append((name, items))
    return blocks


def parse_data(text):
    """'A,B/1,2/,C(2)/3*0.0D0/' -> [(objects, values)] ; values are ('rep', count, expr)|expr"""
    sets = []
    i = 0
    n = len(text)
    while i < n:
        # objects until '/' at depth 0
        depth, j = 0, i
        while j < n:
            ch = text[j]
            if ch == "(":
                depth += 1
            elif ch == ")":
                depth -= 1
            elif ch == "/" and depth == 0:
                break
            j += 1
        objs_text = text[i:j].rstrip(",")
        # values until next '/' outside quotes
        k = j + 1
        q = None
        while k < n:
            ch = text[k]
            if q:
                if ch == q:
                    q = None
            elif ch in "'\"":
                q = ch
            elif ch == "/":
                break
            k += 1
        vals_text = text[j + 1:k]
        objs = parse_io_list(objs_text)
        vals = []
        for v in split_top(vals_text):
            m = re.match(r"^(\d+|[A-Z][A-Z0-9_]*)\*(.+)$", v)
            if m:
                vals.append(("rep", parse_expr(m.group(1)), parse_expr(m.group(2))))
            else:
                vals.append(parse_expr(v))
        sets.append((objs, vals))
        i = k + 1
        if i < n and text[i] == ",":
            i += 1
    return sets


def parse_rw(s):
    kw = "WRITE" if s.startswith("WRITE") else "READ" if s.startswith("READ") else "PRINT"
    rest = s[len(kw):]
    if kw == "PRINT":
        parts = split_top(rest)
        fmt = io_value(parts[0])
        items = parse_io_list(",".join(parts[1:]))
        return dict(k="write", unit=("star",), fmt=fmt, kw={}, its=items)
    if rest.startswith("("):
        j = match_paren(rest, 0)
        pos, kwd = parse_ctl(rest[1:j])
        items = parse_io_list(rest[j + 1:])
        unit = kwd.pop("UNIT", pos[0] if pos else None)
        fmt = kwd.pop("FMT", pos[1] if len(pos) > 1 else None)
        if "REC" in kwd and fmt is None:
            pass
        return dict(k=kw.lower(), unit=unit, fmt=fmt, kw=kwd, its=items)
    # READ fmt, items  /  READ *, items
    parts = split_top(rest)
    fmt = io_value(parts[0])
    items = parse_io_list(",".join(parts[1:]))
    return dict(k="read", unit=("star",), fmt=fmt, kw={}, its=items)
