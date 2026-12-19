#!/usr/bin/env python3
"""Parallel node lists give the serial energies, and the parallel results are reproducible.

Small jobs normally stay serial, so VB2000_PARALLEL_MIN_COST_MS=0 forces every node list onto the
threads. For every job: the serial energies and the parallel energies agree (the sums are added in a
different order, so only to rounding, which the optimizer may amplify in intermediate iterations), the debug output proves that node lists really ran in
parallel, and two parallel runs give exactly the same output.
usage: parallel_nodes_test.py EXE ROOT JOB [JOB ...]
"""
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile

exe = Path(sys.argv[1]).resolve()
root = Path(sys.argv[2]).resolve()
jobs = sys.argv[3:]
ENERGY = re.compile(r"ENERGY AND DIFF OF MACROITER\s+\d+\s*=\s*([-+\d.Ee]+)")


def run(job, settings):
    source = root / "TESTINP" / (job + ".inp")
    if not source.exists():
        source = root / "TESTINP" / "extra" / (job + ".inp")
    with tempfile.TemporaryDirectory(prefix="vbnodes-") as work:
        shutil.copy(source, work)
        env = os.environ.copy()
        env.update(VB2000PATH=str(root))
        env.pop("VB2000_MAP_LIMIT", None)
        env.update(settings)
        result = subprocess.run([str(exe), job], cwd=work, env=env, text=True,
                                stdout=subprocess.PIPE, stderr=subprocess.PIPE, timeout=900)
    if result.returncode or "TOTAL CPU TIME" not in result.stdout:
        raise AssertionError(f"{job} {settings} failed:\n{result.stdout[-2000:]}\n{result.stderr[-1000:]}")
    return result


def deterministic(text):
    return [line for line in text.splitlines() if not re.search(r"time|cpu|wall", line, re.I)]


def main():
    failures = []
    exercised = set()
    parallel = {"VB2000_THREADS": "4", "VB2000_PARALLEL_MIN_COST_MS": "0", "VB2000_PARALLEL_DEBUG": "1"}
    for job in jobs:
        serial = run(job, {"VB2000_THREADS": "1"})
        first = run(job, parallel)
        second = run(job, parallel)
        found = set(re.findall(r"parallel (?:nodes|rows) \(([^)]*)\)", first.stderr))
        exercised |= found
        if not found:
            failures.append(f"{job}: no node list ran in parallel")
        expected = [float(e) for e in ENERGY.findall(serial.stdout)]
        actual = [float(e) for e in ENERGY.findall(first.stdout)]
        # The optimizer amplifies the rounding differences of the summation order, so the energies of
        # the intermediate macroiterations may move by about 1e-9; the converged energy must not.
        if (not expected or len(expected) != len(actual) or abs(expected[-1] - actual[-1]) > 1e-9
                or any(abs(a - b) > 1e-7 for a, b in zip(expected, actual))):
            failures.append(f"{job}: energies differ: {expected} vs {actual}")
        if deterministic(first.stdout) != deterministic(second.stdout):
            failures.append(f"{job}: two parallel runs differ")
    required = {"VBMATR singlet", "VBMATR spin", "VBHESS singlet", "VBHESS spin", "VBHESS three-index"}
    if len(jobs) > 3 and not required <= exercised:
        failures.append(f"node loops never run in parallel: {sorted(required - exercised)}")
    if failures:
        raise AssertionError("\n".join(failures))


if __name__ == "__main__":
    main()
