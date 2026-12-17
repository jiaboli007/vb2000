"""Statement / unit emission for the Fortran -> C++ translator."""
import re
from collections import OrderedDict
from fparse import FortranError, parse_expr
from stmts import Node
from model import Unit, Var, CT, SIZE
from gen import (Gen, Block, cname, lit_int, RUNTIME_ROUTINES, RUNTIME_FUNCS, MATH1, INTR_D, INTR_I, INTR_R, INTR_ANY,
                 INTR_C, INTR_L)

KNOWN_INTR = set(MATH1) | INTR_D | INTR_I | INTR_R | INTR_ANY | INTR_C | INTR_L | {
    "ABS", "DABS", "IABS", "MAX", "MAX0", "AMAX1", "DMAX1", "MIN", "MIN0", "AMIN1", "DMIN1", "MOD", "AMOD", "DMOD",
    "SIGN", "DSIGN", "ISIGN", "DIM", "DDIM", "IDIM", "ATAN2", "DATAN2", "INT", "IFIX", "IDINT", "NINT", "IDNINT",
    "DBLE", "DFLOAT", "DREAL", "FLOAT", "REAL", "SNGL", "DPROD", "LEN", "LEN_TRIM", "INDEX", "ICHAR", "CHAR",
    "ACHAR", "TRIM", "ADJUSTL", "ADJUSTR", "REPEAT", "LGE", "LGT", "LLE", "LLT", "IAND", "IOR", "IEOR", "NOT",
    "ISHFT", "FLOOR", "CEILING", "LOC", "ISNAN", "SIZE", "HUGE", "TINY", "EPSILON", "MAX1", "MIN1",
    "COMPILER_VERSION"}


# ----------------------------------------------------------------------------- AST helpers
def iter_exprs(node):
    """Yield all expression tuples directly contained in a statement node."""
    for key, val in node.items():
        if key in ("raw", "label", "line", "src", "k"):
            continue
        yield from _iter(val)


def _iter(v):
    if isinstance(v, Node):
        yield from iter_exprs(v)
    elif isinstance(v, tuple):
        if v and isinstance(v[0], str) and v[0] in ("int", "real", "str", "log", "name", "ref", "sub", "bin",
                                                       "un", "paren", "slice", "ido", "star", "rep", "range", "val"):
            yield v
            for x in v[1:]:
                if isinstance(x, (tuple, list, Node)):
                    yield from _iter(x)
        else:
            for x in v:
                if isinstance(x, (tuple, list, Node)):
                    yield from _iter(x)
    elif isinstance(v, (list,)):
        for x in v:
            yield from _iter(x)
    elif isinstance(v, dict):
        for x in v.values():
            yield from _iter(x)


def root_name(e):
    while e[0] in ("sub", "paren"):
        e = e[1]
    if e[0] in ("name", "ref"):
        return e[1]
    return None


class Emitter(Gen):
    def __init__(self, units):
        super().__init__(units)
        self.counter = 0

    def uid(self):
        self.counter += 1
        return self.counter

    # =================================================================== implicit variables
    def discover_names(self, u):
        for objs, vals in u.data:
            for o in objs:
                for e in _iter(o):
                    if e[0] in ("name", "ref"):
                        self.note_name(u, e[1])
                if o[0] == "ido":
                    self.note_name(u, o[2])
        u.called = set()
        for n in u.body:
            self.discover_node(u, n)
        # function-result var
        if u.kind == "function":
            u.var(u.name)

    def discover_node(self, u, n):
        for e in iter_exprs(n):
            if e[0] == "ido":
                self.note_name(u, e[2])
            if e[0] == "name":
                self.note_name(u, e[1])
            elif e[0] == "ref":
                if e[1] in u.vars and u.vars[e[1]].is_array:
                    continue
                u.called.add(e[1])
                if e[1] in self.by_name or e[1] in RUNTIME_FUNCS or e[1] in RUNTIME_ROUTINES or \
                        (e[1] in KNOWN_INTR and e[1] not in u.vars):
                    continue
                if e[1] in u.vars and u.vars[e[1]].type == "C":
                    continue
                raise FortranError(f"{u.name}:{n.line}: unresolved reference {e[1]}(...)")
        if n.k == "do":
            self.note_name(u, n.var)
        if n.k == "logif":
            self.discover_node(u, n.stmt)

    def note_name(self, u, name):
        if name in u.vars or name in self.by_name or name in RUNTIME_FUNCS:
            return
        v = u.var(name)
        u.finish_type(v)

    # =================================================================== tree building
    def build(self, nodes):
        items, i, _ = self.parse_seq(nodes, 0, set(), None)
        return items

    def parse_seq(self, nodes, i, terms, do_label):
        items = Block()
        while i < len(nodes):
            n = nodes[i]
            k = n.k
            if k in terms:
                return items, i, None
            if k == "ifthen":
                chain = []
                body, i, _ = self.parse_seq(nodes, i + 1, {"elseif", "else", "endif"}, None)
                chain.append((n.cond, body))
                els = None
                endlabel = None
                while True:
                    t = nodes[i]
                    if t.k == "elseif":
                        body, i, _ = self.parse_seq(nodes, i + 1, {"elseif", "else", "endif"}, None)
                        chain.append((t.cond, body))
                    elif t.k == "else":
                        els, i, _ = self.parse_seq(nodes, i + 1, {"endif"}, None)
                    elif t.k == "endif":
                        endlabel = t.label
                        i += 1
                        break
                items.append(Node(k="if", chain=chain, els=els, label=n.label, line=n.line))
                if endlabel is not None:
                    items.append(Node(k="labelonly", label=endlabel, line=n.line))
            elif k in ("do", "dowhile", "doinf"):
                if n.endlabel is None:
                    body, i, _ = self.parse_seq(nodes, i + 1, {"enddo"}, None)
                    t = nodes[i]
                    if t.label is not None:
                        body.append(Node(k="labelonly", label=t.label, line=t.line))
                    i += 1
                    items.append(Node(k="loop", head=n, body=body, label=n.label, line=n.line))
                else:
                    body, i, closed = self.parse_seq(nodes, i + 1, set(), n.endlabel)
                    items.append(Node(k="loop", head=n, body=body, label=n.label, line=n.line))
                    if do_label is not None and closed == do_label:
                        return items, i, closed
            elif k == "selectcase":
                cases = []
                i += 1
                while nodes[i].k != "endselect":
                    c = nodes[i]
                    assert c.k == "case", c
                    body, i, _ = self.parse_seq(nodes, i + 1, {"case", "endselect"}, None)
                    cases.append((c.vals, body))
                items.append(Node(k="select", e=n.e, cases=cases, label=n.label, line=n.line))
                i += 1
            else:
                items.append(n)
                i += 1
                if do_label is not None and n.label == do_label:
                    return items, i, do_label
        return items, i, None

    # =================================================================== label analysis
    def collect_labels(self, nodes, out):
        for n in nodes:
            k = n.k
            if k == "goto":
                out.add(n.target)
            elif k == "cgoto":
                out.update(n.labels)
            elif k == "arif":
                out.update(n.l)
            elif k == "logif":
                self.collect_labels([n.stmt], out)
            elif k in ("read", "write", "open", "close", "inquire", "rewind", "backspace", "endfile"):
                for key in ("END", "ERR", "EOR"):
                    kw = n.get("kw") or {}
                    if key in kw and kw[key][0] == "int":
                        out.add(kw[key][1])
            elif k == "if":
                for _, b in n.chain:
                    self.collect_labels(b, out)
                if n.els:
                    self.collect_labels(n.els, out)
            elif k == "loop":
                self.collect_labels(n.body, out)
            elif k == "select":
                for _, b in n.cases:
                    self.collect_labels(b, out)

    def modified_names(self, nodes, out, has_call):
        for n in nodes:
            k = n.k
            if k == "assign":
                r = root_name(n.lhs)
                if r:
                    out.add(r)
            elif k == "call":
                has_call.append(True)
                for a in n.args:
                    r = root_name(a)
                    if r:
                        out.add(r)
            elif k == "read":
                for it in n.its:
                    self._mod_item(it, out)
                if n.unit and n.unit[0] != "star":
                    r = root_name(n.unit)
                    if r:
                        out.add(r)
                for key in ("IOSTAT",):
                    if key in n.kw:
                        r = root_name(n.kw[key])
                        if r:
                            out.add(r)
            elif k == "write":
                r = root_name(n.unit) if n.unit and n.unit[0] != "star" else None
                if r:
                    out.add(r)
                if "IOSTAT" in n.kw:
                    out.add(root_name(n.kw["IOSTAT"]))
            elif k in ("open", "close", "inquire"):
                for key, val in n.kw.items():
                    if key in ("IOSTAT", "EXIST", "OPENED", "NUMBER", "NAMED", "NAME", "RECL", "NEXTREC"):
                        r = root_name(val)
                        if r:
                            out.add(r)
            elif k == "loop":
                if n.head.k == "do":
                    out.add(n.head.var)
                self.modified_names(n.body, out, has_call)
            elif k == "if":
                for _, b in n.chain:
                    self.modified_names(b, out, has_call)
                if n.els:
                    self.modified_names(n.els, out, has_call)
            elif k == "select":
                for _, b in n.cases:
                    self.modified_names(b, out, has_call)
            elif k == "logif":
                self.modified_names([n.stmt], out, has_call)
            elif k in ("allocate", "deallocate"):
                if n.stat:
                    out.add(root_name(n.stat))

    def _mod_item(self, it, out):
        if it[0] == "ido":
            out.add(it[2])
            for x in it[1]:
                self._mod_item(x, out)
        else:
            r = root_name(it)
            if r:
                out.add(r)

    def invariant(self, u, e, mod, has_call):
        k = e[0]
        if k in ("int", "real", "log", "str"):
            return True
        if k == "paren":
            return self.invariant(u, e[1], mod, has_call)
        if k == "un":
            return self.invariant(u, e[2], mod, has_call)
        if k == "bin":
            return self.invariant(u, e[2], mod, has_call) and self.invariant(u, e[3], mod, has_call)
        if k == "name":
            v = u.vars.get(e[1])
            if e[1] in mod:
                return False
            if v is not None and v.kind in ("common", "dummy") and has_call:
                return False
            return True
        if k == "ref":
            v = u.vars.get(e[1])
            if v is not None and v.is_array:
                if e[1] in mod or (v.kind in ("common", "dummy") and has_call):
                    return False
                return all(self.invariant(u, a, mod, has_call) for a in e[2] if a[0] != "slice")
            if e[1] in self.by_name:
                return False
            return all(self.invariant(u, a, mod, has_call) for a in e[2])
        return False

    # =================================================================== unit emission
    def emit_unit(self, u):
        self.u = u
        self.discover_names(u)
        self.tree = self.build(u.body)
        used = set()
        self.collect_labels(self.tree, used)
        self.used_labels = used
        self.need_io = False
        self.loop_uid = 0
        out = []
        self.out = out
        self.ind = 1
        decl_lines = []
        self.emit_prologue(u, decl_lines)
        body_lines = []
        self.lines = body_lines
        self.emit_block(self.tree)
        sig = self.signature(u)
        text = [sig + " {"]
        text.extend(decl_lines)
        if self.need_io:
            text.append("    IOCtl io_;")
        text.extend(body_lines)
        if u.kind == "function":
            text.append("    return result_;")
        text.append("}")
        return "\n".join(text) + "\n"

    def emit_data_function(self, u):
        """DATA statements that initialise COMMON variables run at program start."""
        sets = [s for s in u.data if self.data_is_common(u, s)]
        if not sets:
            return ""
        self.u = u
        decl_lines = []
        self.emit_prologue(u, decl_lines, data_only=True)
        lines = []
        self.lines = lines
        for objs, vals in sets:
            self.emit_data_set(u, objs, vals)
        return f"void DATA_{u.name}() {{\n" + "\n".join(decl_lines + lines) + "\n}\n"

    def data_is_common(self, u, dset):
        for o in dset[0]:
            r = root_name(o) if o[0] != "ido" else root_name(o[1][0])
            v = u.vars.get(r)
            if v is not None and v.kind == "common":
                return True
        return False

    # ---------------------------------------------------------------- signature
    def param_decl(self, u, a):
        v = u.vars[a]
        n = cname(a)
        if v.type == "C":
            return f"char* {n}_p" if v.is_array else f"FStr {n}"
        T = CT[v.type]
        if v.is_array:
            return f"{T}* __restrict__ {n}_p"
        return f"{T}& __restrict__ {n}"

    def signature(self, u, proto=False):
        if u.kind == "program":
            return "void PROGRAM_" + u.name + "()"
        params = ", ".join(self.param_decl(u, a) for a in u.args)
        if u.kind == "function":
            if u.rtype == "C":
                raise FortranError(f"character function {u.name}")
            rt = CT[u.rtype]
        else:
            rt = "void"
        return f"{rt} {u.name}({params})"

    # ---------------------------------------------------------------- prologue
    def emit_prologue(self, u, L, data_only=False):
        ind = "    "
        # PARAMETER constants
        for n in u.specs:
            if n.k == "parameter":
                for name, e in n.its:
                    v = u.vars[name]
                    if v.type == "C":
                        val = u.const_eval(e)
                        ln = len(val) if v.clen == "*" or v.clen is None else (v.clen if isinstance(v.clen, int) else u.const_eval(v.clen))
                        L.append(f'{ind}static char {cname(name)}_s[{ln}]; FStr {cname(name)}({cname(name)}_s, {ln}); '
                                 f'{cname(name)}.assign({self.ex(u, e)});')
                    else:
                        L.append(f"{ind}constexpr {CT[v.type]} {cname(name)} = {self.ex(u, e)};")
        for name, v in u.vars.items():
            if v.kind == "param" and v.const is not None and v.type != "C":
                pass
        # typedecl-with-init parameters (F90)
        for n in u.specs:
            if n.k == "typedecl":
                for name, dims, clen, init in n.decls:
                    v = u.vars[name]
                    if v.kind == "param" and init is not None and not any(
                            nn.k == "parameter" and name in [x[0] for x in nn.its] for nn in u.specs):
                        L.append(f"{ind}constexpr {CT[v.type]} {cname(name)} = {self.ex(u, init)};")
        # COMMON views
        done = set()
        for block, names in u.commons:
            self.emit_common_views(u, L, block, names)
        eq_members = self.plan_equiv(u)
        if data_only:
            self.emit_equiv(u, L, eq_members)
            return
        # dummy array / char array views
        for a in u.args:
            v = u.vars[a]
            if v.is_array:
                L.append(f"{ind}{self.view_decl(u, v, cname(a) + '_p')}")
            elif v.type == "C":
                pass
        self.emit_equiv(u, L, eq_members)
        # locals
        for name, v in u.vars.items():
            if name in self.by_name and self.by_name[name].kind == "function" and not v.is_array and \
                    v.kind == "local" and name in u.called:
                continue
            if v.kind in ("local", "result") and name not in eq_members and not v.is_function:
                self.emit_local(u, L, v)
        for lab, text in u.formats.items():
            L.append(f"{ind}static const char FMT_{lab}[] = {self.fmt_literal(text)};")
        # DATA for non-common variables
        local_sets = [s for s in u.data if not self.data_is_common(u, s)]
        if local_sets:
            L.append(f"{ind}static bool data_done_ = false;")
            L.append(f"{ind}if (!data_done_) {{")
            L.append(f"{ind}    data_done_ = true;")
            save_lines = self.lines if hasattr(self, "lines") else None
            self.lines = []
            for objs, vals in local_sets:
                self.emit_data_set(u, objs, vals)
            L.extend("    " + x for x in self.lines)
            self.lines = save_lines
            L.append(f"{ind}}}")

    def fmt_literal(self, text):
        """FORMAT statement raw text -> C string literal of '(' ... ')'."""
        i = text.upper().index("FORMAT") + 6
        body = text[i:].strip()
        esc = body.replace("\\", "\\\\").replace('"', '\\"')
        return f'"{esc}"'

    def view_decl(self, u, v, ptr):
        n = cname(v.name)
        T = CT[v.type] if v.type != "C" else None
        dims = self.dim_args(u, v)
        if v.type == "C":
            cl = self.clen_expr(u, v)
            return f"CArr<{len(v.dims)}> {n}({ptr}, {cl}{', ' if dims else ''}{dims});"
        return f"FArr<{T}, {len(v.dims)}> {n}({ptr}{', ' if dims else ''}{dims});"

    def clen_expr(self, u, v):
        cl = v.clen
        if cl == "*" or cl is None:
            return "0"
        if isinstance(cl, int):
            return str(cl)
        return self.ex(u, cl)

    def dim_args(self, u, v):
        out = []
        for lo, hi in v.dims:
            if hi == "*" or hi == ":":
                out.append("Dim(1, 0)" if lo is None else f"Dim({self.ex(u, lo)}, 0)")
            elif lo is None:
                out.append(self.ex(u, hi))
            else:
                l = self.ex(u, lo)
                h = self.ex(u, hi)
                out.append(f"Dim({l}, ({h}) - ({l}) + 1)")
        return ", ".join(out)

    # ---------------------------------------------------------------- common views
    def emit_common_views(self, u, L, block, names):
        info = self.cb_info[block]
        ind = "    "
        off = 0
        for nm in names:
            v = u.vars[nm]
            n = cname(nm)
            if info["mode"] == "struct":
                base = f"cb_{block}.{n}" if not block == "" else f"cb_blank.{n}"
                if block == "":
                    base = f"cb_blank_.{n}"
                ptr_scalar = base
            else:
                bn = f"cb_{block or 'blank_'}"
                ptr_scalar = None
            cnt = u.count(v) if v.is_array else 1
            eb = u.elem_bytes(v)
            if info["mode"] == "struct":
                base = f"cb_{block or 'blank_'}.{n}"
                if v.type == "C":
                    if v.is_array:
                        L.append(f"{ind}{self.view_decl(u, v, base)}")
                    else:
                        L.append(f"{ind}FStr {n}({base}, {eb});")
                elif v.is_array:
                    L.append(f"{ind}{self.view_decl(u, v, base)}")
                else:
                    L.append(f"{ind}{CT[v.type]}& {n} = {base};")
            else:
                bn = f"cb_{block or 'blank_'}"
                addr = f"({bn} + {off})"
                if v.type == "C":
                    if v.is_array:
                        L.append(f"{ind}{self.view_decl(u, v, addr)}")
                    else:
                        L.append(f"{ind}FStr {n}({addr}, {eb});")
                elif v.is_array:
                    L.append(f"{ind}{self.view_decl(u, v, f'reinterpret_cast<{CT[v.type]}*>{addr}')}")
                else:
                    L.append(f"{ind}{CT[v.type]}& {n} = *reinterpret_cast<{CT[v.type]}*>{addr};")
            off += eb * cnt

    # ---------------------------------------------------------------- equivalence
    def plan_equiv(self, u):
        pos = {}
        ncomp = 0
        for grp in u.equivs:
            offs = []
            for ex_ in grp:
                name = ex_[1]
                v = u.vars.get(name) or u.var(name)
                u.finish_type(v)
                eb = u.elem_bytes(v)
                off = 0
                if ex_[0] == "ref" and v.is_array:
                    idx = [u.const_eval(a) for a in ex_[2]]
                    mult, lin = 1, 0
                    for (lo, ext), ix in zip(u.dim_sizes(v), idx):
                        lin += (ix - lo) * mult
                        mult *= ext
                    off = lin * eb
                offs.append((name, off))
            known = [(n, o) for n, o in offs if n in pos]
            if known:
                comp, p = pos[known[0][0]]
                A = p + known[0][1]
            else:
                comp, A = ncomp, 0
                ncomp += 1
            for n, o in offs:
                start = A - o
                if n in pos and pos[n][0] != comp:
                    c2, p2 = pos[n]
                    shift = start - p2
                    for k2, (c3, p3) in list(pos.items()):
                        if c3 == c2:
                            pos[k2] = (comp, p3 + shift)
                elif n not in pos:
                    pos[n] = (comp, start)
        comps = {}
        for n, (c, p) in pos.items():
            comps.setdefault(c, []).append((n, p))
        self.eq_plan = []
        for c, lst in comps.items():
            mn = min(p for _, p in lst)
            self.eq_plan.append([(n, p - mn) for n, p in lst])
        return set(pos)

    def emit_equiv(self, u, L, members):
        ind = "    "
        for gi, offs in enumerate(self.eq_plan):
            anchor = None
            for name, off in offs:
                if u.vars[name].kind == "common":
                    anchor = (name, off)
                    break
            tot = 0
            for name, off in offs:
                v = u.vars[name]
                size = u.elem_bytes(v) * (u.count(v) if v.is_array else 1)
                tot = max(tot, off + size)
            if anchor:
                a = u.vars[anchor[0]]
                n = cname(anchor[0])
                if a.type == "C":
                    addr = f"{n}.p" if not a.is_array else f"{n}.ptr()"
                elif a.is_array:
                    addr = f"reinterpret_cast<char*>({n}.ptr())"
                else:
                    addr = f"reinterpret_cast<char*>(&{n})"
                L.append(f"{ind}char* eq{gi}_ = {addr} - {anchor[1]};")
            else:
                static = "static " if u.saveall or any(u.vars[n_].saved for n_, _ in offs) or self.eq_has_data(u, offs) else ""
                L.append(f"{ind}{static}alignas(8) char eq{gi}_s[{max(tot, 8)}];")
                L.append(f"{ind}char* eq{gi}_ = eq{gi}_s;")
            for name, off in offs:
                if anchor and name == anchor[0]:
                    continue
                v = u.vars[name]
                n = cname(name)
                addr = f"(eq{gi}_ + {off})"
                if v.type == "C":
                    if v.is_array:
                        L.append(f"{ind}{self.view_decl(u, v, addr)}")
                    else:
                        L.append(f"{ind}FStr {n}({addr}, {u.elem_bytes(v)});")
                elif v.is_array:
                    L.append(f"{ind}{self.view_decl(u, v, f'reinterpret_cast<{CT[v.type]}*>{addr}')}")
                else:
                    L.append(f"{ind}{CT[v.type]}& {n} = *reinterpret_cast<{CT[v.type]}*>{addr};")

    def eq_has_data(self, u, offs):
        names = {n for n, _ in offs}
        for objs, vals in u.data:
            for o in objs:
                if root_name(o) in names:
                    return True
        return False

    # ---------------------------------------------------------------- locals
    def emit_local(self, u, L, v):
        ind = "    "
        n = cname(v.name)
        has_data = any(root_name(o if o[0] != "ido" else o[1][0]) == v.name for objs, _ in u.data for o in objs)
        static = u.saveall or v.saved or has_data
        st = "static " if static else ""
        if v.kind == "result":
            T = CT[v.type]
            L.append(f"{ind}{T} result_{{}};")
            return
        if v.type == "C":
            cl = u.elem_bytes(v) if (isinstance(v.clen, int)) else None
            if v.is_array:
                cnt = None
                try:
                    cnt = u.count(v)
                except FortranError:
                    pass
                if cnt is not None:
                    big = cl * cnt > 65536
                    s2 = "static " if (static or big) else ""
                    L.append(f"{ind}{s2}char {n}_s[{cl * cnt}];")
                    L.append(f"{ind}{self.view_decl(u, v, n + '_s')}")
                else:
                    raise FortranError(f"{u.name}: adjustable char array {v.name}")
            else:
                L.append(f"{ind}{st}char {n}_s[{cl}];")
                L.append(f"{ind}FStr {n}({n}_s, {cl});")
                if not static:
                    L.append(f"{ind}{n}.fill();")
            return
        T = CT[v.type]
        if v.is_array:
            if v.alloc:
                L.append(f"{ind}std::vector<{T}> {n}_v;")
                L.append(f"{ind}FArr<{T}, {len(v.dims)}> {n}(nullptr{', Dim(1,0)' * len(v.dims)});")
                return
            try:
                cnt = u.count(v)
                big = cnt * SIZE[v.type] > 65536
                s2 = "static " if (static or big) else ""
                L.append(f"{ind}{s2}{T} {n}_s[{cnt}];")
                L.append(f"{ind}{self.view_decl(u, v, n + '_s')}")
            except FortranError:
                total = " * ".join(f"({self.ex(u, h)} - {self.ex(u, lo) if lo is not None else '1'} + 1)"
                                   for lo, h in v.dims)
                L.append(f"{ind}std::vector<{T}> {n}_v({total});")
                L.append(f"{ind}{self.view_decl(u, v, n + '_v.data()')}")
        else:
            L.append(f"{ind}{st}{T} {n}{{}};")

    # =================================================================== DATA
    def emit_data_set(self, u, objs, vals):
        # flatten values
        flat = []
        for v in vals:
            if isinstance(v, tuple) and v[0] == "rep":
                cnt = u.const_eval(v[1])
                flat.extend([v[2]] * cnt)
            else:
                flat.append(v)
        pos = 0
        for o in objs:
            targets = self.data_targets(u, o)
            for kind, tgt, tv in targets:
                if kind == "arr":
                    name, n = tgt
                    chunk = flat[pos:pos + n]
                    pos += n
                    self.emit_data_array(u, name, chunk)
                else:
                    val = flat[pos]
                    pos += 1
                    self.emit_assign_data(u, tgt, val, tv)
        if pos != len(flat):
            self.warn(u, Node(line="?"), f"DATA: {len(flat)} values for {pos} targets")

    def data_targets(self, u, o):
        k = o[0]
        if k == "name":
            v = u.vars[o[1]]
            if v.is_array:
                return [("arr", (o[1], u.count(v)), v)]
            return [("one", ("name", o[1]), v)]
        if k == "ref":
            return [("one", o, u.vars[o[1]])]
        if k == "sub":
            return [("one", o, u.vars[root_name(o)])]
        if k == "ido":
            items, var, lo, hi, step = o[1], o[2], o[3], o[4], o[5]
            l, h = u.const_eval(lo), u.const_eval(hi)
            st = u.const_eval(step) if step else 1
            out = []
            i = l
            while (i <= h) if st > 0 else (i >= h):
                for it in items:
                    it2 = self.subst(it, var, i)
                    out.extend(self.data_targets(u, it2))
                i += st
            return out
        raise FortranError(f"DATA target {o}")

    def subst(self, e, var, val):
        if isinstance(e, tuple):
            if e[0] == "name" and e[1] == var:
                return ("int", val)
            if e and isinstance(e[0], str):
                return tuple(self.subst(x, var, val) if isinstance(x, (tuple, list)) else x for x in e)
            return tuple(self.subst(x, var, val) for x in e)
        if isinstance(e, list):
            return [self.subst(x, var, val) for x in e]
        return e

    def emit_assign_data(self, u, tgt, val, v):
        lhs = self.lvalue(u, tgt)
        if v.type == "C":
            self.lines.append(f"    {lhs}.assign({self.ex(u, val)});")
        else:
            self.lines.append(f"    {lhs} = {self.ex(u, val)};")

    def emit_data_array(self, u, name, chunk):
        v = u.vars[name]
        n = cname(name)
        consts = [self.ex(u, c) for c in chunk]
        if len(set(consts)) == 1 and len(consts) > 8:
            if v.type == "C":
                self.lines.append(f"    for (i64 k_ = 0; k_ < {len(consts)}; ++k_) {n}.at0(k_).assign({consts[0]});")
            else:
                self.lines.append(f"    for (i64 k_ = 0; k_ < {len(consts)}; ++k_) {n}.at0(k_) = {consts[0]};")
            return
        for k, c in enumerate(consts):
            if v.type == "C":
                self.lines.append(f"    {n}.at0({k}).assign({c});")
            else:
                self.lines.append(f"    {n}.at0({k}) = {c};")

    # =================================================================== statements
    def w(self, s):
        self.lines.append("    " * self.ind + s)

    def emit_block(self, items):
        for n in items:
            self.emit_item(n)

    def emit_label(self, n):
        if n.label is not None and n.label in self.used_labels:
            self.w(f"L{n.label}:;")

    def emit_item(self, n):
        k = n.k
        if k == "labelonly":
            self.emit_label(n)
            return
        self.emit_label(n)
        m = getattr(self, "st_" + k, None)
        if m is None:
            raise FortranError(f"{self.u.name}:{n.line}: no emitter for {k}")
        try:
            m(n)
        except FortranError as e:
            raise FortranError(f"{self.u.name}:{n.line}: {e}")

    def st_continue(self, n):
        pass

    def st_format(self, n):
        pass

    def st_assign(self, n):
        u = self.u
        lt = self.etype(u, n.lhs)
        lhs = self.lvalue(u, n.lhs)
        if lt == "C":
            self.w(f"{lhs}.assign({self.ex(u, n.rhs)});")
        else:
            self.w(f"{lhs} = {self.ex(u, n.rhs)};")

    def st_goto(self, n):
        self.w(f"goto L{n.target};")

    def st_cgoto(self, n):
        e = self.ex(self.u, n.e)
        self.w(f"switch ({e}) {{")
        for i, l in enumerate(n.labels, 1):
            self.w(f"    case {i}: goto L{l};")
        self.w("    default: break;")
        self.w("}")

    def st_arif(self, n):
        u = self.u
        t = f"t{self.uid()}_"
        self.w(f"{{ auto {t} = {self.ex(u, n.e)};")
        self.w(f"  if ({t} < 0) goto L{n.l[0]}; else if ({t} == 0) goto L{n.l[1]}; else goto L{n.l[2]}; }}")

    def st_call(self, n):
        u = self.u
        name = n.name
        if name in self.by_name:
            self.w(self.user_call(u, name, n.args) + ";")
            return
        if name in RUNTIME_ROUTINES:
            self.w(f"{name}({', '.join(self.ex(u, a) for a in n.args)});")
            return
        raise FortranError(f"call to unknown routine {name}")

    def st_return(self, n):
        if self.u.kind == "function":
            self.w("return result_;")
        else:
            self.w("return;")

    def st_end(self, n):
        pass

    def st_stop(self, n):
        if n.arg is None:
            self.w("f_stop();")
        else:
            self.w(f"f_stop({self.ex(self.u, n.arg)});")

    def st_cycle(self, n):
        self.w("continue;")

    def st_exit(self, n):
        self.w("break;")

    def st_logif(self, n):
        u = self.u
        c = self.ex(u, n.cond)
        sub = n.stmt
        save = self.lines
        self.lines = []
        ind = self.ind
        self.ind = 0
        self.emit_item(sub)
        inner = self.lines
        self.lines = save
        self.ind = ind
        if len(inner) == 1:
            self.w(f"if ({c}) {inner[0].strip()}")
        else:
            self.w(f"if ({c}) {{")
            for l in inner:
                self.w("    " + l)
            self.w("}")

    def st_if(self, n):
        u = self.u
        for i, (cond, body) in enumerate(n.chain):
            kw = "if" if i == 0 else "} else if"
            self.w(f"{kw} ({self.ex(u, cond)}) {{")
            self.ind += 1
            self.emit_block(body)
            self.ind -= 1
        if n.els is not None:
            self.w("} else {")
            self.ind += 1
            self.emit_block(n.els)
            self.ind -= 1
        self.w("}")

    def st_select(self, n):
        u = self.u
        t = f"sel{self.uid()}_"
        ty = self.etype(u, n.e)
        self.w("{")
        self.ind += 1
        if ty == "C":
            self.w(f"FStr {t} = {self.ex(u, n.e)};")
        else:
            self.w(f"auto {t} = {self.ex(u, n.e)};")
        first = True
        default = None
        for vals, body in n.cases:
            if vals is None:
                default = body
                continue
            conds = []
            for v in vals:
                if v[0] == "val":
                    if ty == "C":
                        conds.append(f"fcmp({t}, {self.ex(u, v[1])}) == 0")
                    else:
                        conds.append(f"{t} == {self.ex(u, v[1])}")
                else:
                    parts = []
                    if v[1] is not None:
                        parts.append(f"{t} >= {self.ex(u, v[1])}")
                    if v[2] is not None:
                        parts.append(f"{t} <= {self.ex(u, v[2])}")
                    conds.append("(" + " && ".join(parts) + ")")
            self.w(f"{'if' if first else '} else if'} ({' || '.join(conds)}) {{")
            first = False
            self.ind += 1
            self.emit_block(body)
            self.ind -= 1
        if default is not None:
            if first:
                self.w("{")
            else:
                self.w("} else {")
            self.ind += 1
            self.emit_block(default)
            self.ind -= 1
            self.w("}")
        elif not first:
            self.w("}")
        self.ind -= 1
        self.w("}")

    # ---------------------------------------------------------------- loops
    def st_loop(self, n):
        h = n.head
        u = self.u
        closers = 0
        if h.k == "doinf":
            self.w("for (;;) {")
        elif h.k == "dowhile":
            self.w(f"while ({self.ex(u, h.cond)}) {{")
        else:
            closers = self.emit_do_header(h, n.body)
        self.ind += 1
        self.emit_block(n.body)
        self.ind -= 1
        self.w("}")
        for _ in range(closers):
            self.w("}")

    def do_loop_parts(self, u, h, body):
        """Return (prefix lines, for-header) strings for a DO statement."""
        var = cname(h.var)
        ty = self.vtype(u, h.var)
        mod, hc = set(), []
        self.modified_names(body, mod, hc)
        has_call = bool(hc)
        lo = self.ex(u, h.lo)
        step = h.step
        step_lit = None
        if step is None:
            step_lit = 1
        elif step[0] == "int":
            step_lit = step[1]
        elif step[0] == "un" and step[1] == "-" and step[2][0] == "int":
            step_lit = -step[2][1]
        hi_inv = self.invariant(u, h.hi, mod, has_call)
        if ty in ("I", "L") and step_lit is not None:
            hi = self.ex(u, h.hi)
            pre = []
            if not hi_inv:
                t = f"hi{self.uid()}_"
                pre.append(f"const i64 {t} = {hi};")
                hi = t
            cmp_ = "<=" if step_lit > 0 else ">="
            inc = f"++{var}" if step_lit == 1 else (f"--{var}" if step_lit == -1 else f"{var} += {step_lit}")
            return pre, f"for ({var} = {lo}; {var} {cmp_} {hi}; {inc}) {{"
        t = self.uid()
        hi = self.ex(u, h.hi)
        st = self.ex(u, step) if step is not None else "1"
        T = CT[ty]
        pre = [f"const {T} lo{t}_ = {lo}, hi{t}_ = {hi}, st{t}_ = {st};",
               f"i64 n{t}_ = f_dotrip(lo{t}_, hi{t}_, st{t}_);"]
        return pre, f"for ({var} = lo{t}_; n{t}_ > 0; --n{t}_, {var} += st{t}_) {{"

    def emit_do_header(self, h, body):
        pre, head = self.do_loop_parts(self.u, h, body)
        if pre:
            self.w("{ " + pre[0])
            for x in pre[1:]:
                self.w("  " + x)
            self.w("  " + head)
            return 1
        self.w(head)
        return 0

    # =================================================================== I/O
    def io_unit(self, e, default):
        u = self.u
        if e is None or e[0] == "star":
            return str(default), False
        if self.etype(u, e) == "C":
            return self.ex(u, e), True
        return self.ex(u, e), False

    def io_fmt(self, f):
        u = self.u
        if f is None:
            return None
        if f[0] == "star":
            return "nullptr"
        if f[0] == "int":
            if f[1] not in u.formats:
                raise FortranError(f"format label {f[1]} not found")
            return f"FMT_{f[1]}"
        return self.ex(u, f)

    def io_ctl_pre(self, n):
        kw = n.kw
        need = any(k in kw for k in ("END", "ERR", "IOSTAT", "EOR"))
        if need:
            self.need_io = True
            self.w("io_ = IOCtl();")
        return need

    def io_ctl_post(self, n, need):
        if not need:
            return
        kw = n.kw
        if "IOSTAT" in kw:
            self.w(f"{self.lvalue(self.u, kw['IOSTAT'])} = io_.iostat;")
        for key, attr in (("END", "end"), ("ERR", "err"), ("EOR", "eor")):
            if key in kw:
                self.w(f"if (io_.{attr}) goto L{kw[key][1]};")
        if "IOSTAT" in kw and not any(k in kw for k in ("END", "ERR")):
            pass

    def ctl_arg(self, need):
        return ", &io_" if need else ""

    def st_write(self, n):
        self.emit_rw(n, "w")

    def st_read(self, n):
        self.emit_rw(n, "r")

    def emit_rw(self, n, mode):
        u = self.u
        need = self.io_ctl_pre(n)
        unit, internal = self.io_unit(n.unit, 6 if mode == "w" else 5)
        fmt = self.io_fmt(n.fmt)
        rec = self.ex(u, n.kw["REC"]) if "REC" in n.kw else None
        ctl = ", &io_" if need else ", nullptr"
        if internal:
            cls = "Out" if mode == "w" else "In"
            decl = f"{cls} io{mode}_({unit}, {fmt}{ctl});"
        elif fmt is None:
            cls = "UOut" if mode == "w" else "UIn"
            decl = f"{cls} io{mode}_({unit}, {rec if rec else -1}{ctl});"
        else:
            cls = "Out" if mode == "w" else "In"
            adv = ""
            if "ADVANCE" in n.kw:
                adv = f", {self.ex(u, n.kw['ADVANCE'])}"
                ctl = ctl + adv
            decl = f"{cls} io{mode}_({unit}, {fmt}{ctl});"
        self.w("{")
        self.ind += 1
        self.w(decl)
        self.emit_io_items(n.its, mode)
        self.ind -= 1
        self.w("}")
        self.io_ctl_post(n, need)

    def emit_io_items(self, items, mode):
        u = self.u
        op = "<<" if mode == "w" else ">>"
        for it in items:
            if it[0] == "ido":
                var, lo, hi, step = it[2], it[3], it[4], it[5]
                h = Node(k="do", var=var, lo=lo, hi=hi, step=step)
                v = cname(var)
                self.note_name(u, var)
                ty = self.vtype(u, var)
                st = None
                if step is None:
                    st = 1
                elif step[0] == "int":
                    st = step[1]
                elif step[0] == "un" and step[1] == "-" and step[2][0] == "int":
                    st = -step[2][1]
                if ty in ("I", "L") and st is not None:
                    hi_s = self.ex(u, hi)
                    t = f"hi{self.uid()}_"
                    cmp_ = "<=" if st > 0 else ">="
                    inc = f"++{v}" if st == 1 else (f"--{v}" if st == -1 else f"{v} += {st}")
                    self.w(f"{{ i64 {t} = {hi_s};")
                    self.w(f"for ({v} = {self.ex(u, lo)}; {v} {cmp_} {t}; {inc}) {{")
                    closers = 2
                else:
                    pre, head = self.do_loop_parts(u, h, [])
                    self.w("{ " + (pre[0] if pre else ""))
                    for x in pre[1:]:
                        self.w("  " + x)
                    self.w(head)
                    closers = 2
                self.ind += 1
                self.emit_io_items(it[1], mode)
                self.ind -= 1
                for _ in range(closers):
                    self.w("}")
                continue
            if it[0] == "name":
                v = u.vars.get(it[1])
                if v is not None and v.is_array:
                    n_ = cname(it[1])
                    self.w(f"for (i64 k_ = 0; k_ < {n_}.size(); ++k_) io{mode}_ {op} {n_}.at0(k_);")
                    continue
            t = self.etype(u, it)
            s = self.ex(u, it)
            if mode == "r":
                if t == "L":
                    s = f"lgr({s})"
                self.w(f"io{mode}_ >> {s};")
            else:
                if t == "L":
                    s = f"Lg({s})"
                self.w(f"io{mode}_ << {s};")

    def st_open(self, n):
        u = self.u
        need = self.io_ctl_pre(n)
        kw = n.kw
        spec = ""
        for key in ("FILE", "STATUS", "ACCESS", "FORM", "RECL", "BLANK", "ACTION", "POSITION"):
            if key in kw:
                spec += f".{key.lower()}({self.ex(u, kw[key])})"
        unit = self.ex(u, kw["UNIT"])
        self.w(f"f_open({unit}, OpenSpec(){spec}{self.ctl_arg(need)});")
        self.io_ctl_post(n, need)

    def st_close(self, n):
        u = self.u
        need = self.io_ctl_pre(n)
        st = f", {self.ex(u, n.kw['STATUS'])}" if "STATUS" in n.kw else ", FStr()"
        self.w(f"f_close({self.ex(u, n.kw['UNIT'])}{st}{self.ctl_arg(need)});")
        self.io_ctl_post(n, need)

    def st_rewind(self, n):
        self.w(f"f_rewind({self.ex(self.u, n.unit)});")

    def st_backspace(self, n):
        self.w(f"f_backspace({self.ex(self.u, n.unit)});")

    def st_endfile(self, n):
        self.w(f"f_endfile({self.ex(self.u, n.unit)});")

    def st_flush(self, n):
        self.w(f"FLUSH({self.ex(self.u, n.unit)});")

    def st_inquire(self, n):
        u = self.u
        need = self.io_ctl_pre(n)
        spec = ""
        for key, val in n.kw.items():
            if key in ("FILE",):
                spec += f".file({self.ex(u, val)})"
            elif key == "UNIT":
                spec += f".unit({self.ex(u, val)})"
            elif key in ("EXIST", "OPENED", "NUMBER", "NAMED", "RECL", "NEXTREC"):
                spec += f".{key.lower()}({self.lvalue(u, val)})"
            elif key in ("ERR", "IOSTAT"):
                pass
            else:
                raise FortranError(f"INQUIRE keyword {key}")
        self.w(f"f_inquire(InquireSpec(){spec}{self.ctl_arg(need)});")
        self.io_ctl_post(n, need)

    def st_allocate(self, n):
        u = self.u
        self.w("try {")
        self.ind += 1
        for o in n.objs:
            name = o[1]
            v = u.vars[name]
            T = CT[v.type]
            dims = []
            sizes = []
            for a in o[2]:
                if a[0] == "slice":
                    lo = self.ex(u, a[1]) if a[1] is not None else "1"
                    hi = self.ex(u, a[2])
                    dims.append(f"Dim({lo}, ({hi}) - ({lo}) + 1)")
                    sizes.append(f"(({hi}) - ({lo}) + 1)")
                else:
                    dims.append(self.ex(u, a))
                    sizes.append(f"({self.ex(u, a)})")
            nm = cname(name)
            self.w(f"{nm}_v.assign({' * '.join(sizes)}, {T}());")
            self.w(f"{nm} = FArr<{T}, {len(dims)}>({nm}_v.data(), {', '.join(dims)});")
        if n.stat:
            self.w(f"{self.lvalue(u, n.stat)} = 0;")
        self.ind -= 1
        self.w("} catch (std::bad_alloc&) {")
        if n.stat:
            self.w(f"    {self.lvalue(u, n.stat)} = 1;")
        else:
            self.w("    f_stop(lit(\"ALLOCATE failed\"));")
        self.w("}")

    def st_deallocate(self, n):
        u = self.u
        for o in n.objs:
            name = o[1]
            v = u.vars[name]
            T = CT[v.type]
            nm = cname(name)
            self.w(f"{nm}_v.clear(); {nm}_v.shrink_to_fit(); {nm} = FArr<{T}, {len(v.dims)}>(nullptr{', Dim(1,0)' * len(v.dims)});")
        if n.stat:
            self.w(f"{self.lvalue(u, n.stat)} = 0;")
