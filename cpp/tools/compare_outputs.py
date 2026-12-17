#!/usr/bin/env python3
"""Compare two directories of VB2000 outputs (reference vs candidate).

Pass criteria per job:
  * key energies (last 'ENERGY AND DIFF OF MACROITER', HF energies, 'FINAL' lines)
    agree within --etol (default 1e-6 Eh; the programme's own convergence threshold)
  * optional --strict: every numeric token on aligned lines agrees within --tol
Lines with timing/date/compiler/host/path info are ignored.
"""
import argparse, difflib, os, re, sys

IGNORE = re.compile(r"time|date|cpu|elapsed|compiler|wall|directory is|file is|lib is|"
                    r"floating-point exceptions are signalling|"
                    r"Syosset|NY 11791|SciNet|San Diego|memory|\.V8\d|/tmp|dynamic", re.I)
NUM = re.compile(r"[-+]?(?:\d+\.\d*|\.\d+|\d+)(?:[EeDd][-+]?\d+)?")
KEY = re.compile(r"ENERGY AND DIFF OF MACROITER|Hartree-Fock Energy|FINAL|TOTAL ENERGY|"
                 r"ENERGY OF|VB ENERGY|E\(VB\)|Final .*energy", re.I)


def lines(path):
    with open(path, errors="replace") as f:
        return [l.rstrip("\n") for l in f if not IGNORE.search(l)]


def nums(line):
    out = []
    for t in NUM.findall(line):
        try:
            out.append(float(t.replace("D", "E").replace("d", "e")))
        except ValueError:
            pass
    return out


def key_values(ls):
    d = {}
    for l in ls:
        if KEY.search(l):
            n = nums(l)
            if n:
                d[re.sub(r"\d+", "#", KEY.search(l).group(0)).upper()] = n  # last one wins
    return d


def compare(ref, cand, tol, etol, strict):
    a, b = lines(ref), lines(cand)
    problems = []
    ka, kb = key_values(a), key_values(b)
    if not ka:
        # job without energies (e.g. input error): the ending must match
        if [re.sub(NUM, "#", l) for l in a[-6:]] != [re.sub(NUM, "#", l) for l in b[-6:]]:
            problems.append("reference has no energies and tails differ")
    for k, va in ka.items():
        vb = kb.get(k)
        if vb is None:
            problems.append(f"missing key line: {k}")
            continue
        for x, y in zip(va, vb):
            if abs(x - y) > etol:
                problems.append(f"{k}: {x} vs {y}")
                break
    maxdiff, bad = 0.0, 0
    if strict:
        sm = difflib.SequenceMatcher(None, [re.sub(NUM, "#", l) for l in a],
                                     [re.sub(NUM, "#", l) for l in b], autojunk=False)
        for tag, i1, i2, j1, j2 in sm.get_opcodes():
            if tag == "equal":
                for la, lb in zip(a[i1:i2], b[j1:j2]):
                    for x, y in zip(nums(la), nums(lb)):
                        maxdiff = max(maxdiff, abs(x - y))
                        if abs(x - y) > tol:
                            bad += 1
            else:
                bad += max(i2 - i1, j2 - j1)
        if bad:
            problems.append(f"strict: {bad} differing lines, max numeric diff {maxdiff:.3g}")
    return problems


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("ref"); ap.add_argument("cand")
    ap.add_argument("--tol", type=float, default=1e-5)
    ap.add_argument("--etol", type=float, default=1e-6)
    ap.add_argument("--strict", action="store_true")
    ap.add_argument("jobs", nargs="*")
    a = ap.parse_intermixed_args()
    jobs = a.jobs or sorted(f[:-4] for f in os.listdir(a.ref) if f.endswith(".out"))
    nfail = 0
    for j in jobs:
        r, c = os.path.join(a.ref, j + ".out"), os.path.join(a.cand, j + ".out")
        if not os.path.exists(c):
            print(f"FAIL {j}: no candidate output"); nfail += 1; continue
        p = compare(r, c, a.tol, a.etol, a.strict)
        if p:
            nfail += 1; print(f"FAIL {j}: " + "; ".join(p))
        else:
            print(f"ok   {j}")
    print(f"{len(jobs) - nfail}/{len(jobs)} passed")
    sys.exit(1 if nfail else 0)


if __name__ == "__main__":
    main()
