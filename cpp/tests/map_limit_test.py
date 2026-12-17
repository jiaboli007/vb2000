#!/usr/bin/env python3
"""A MAP file larger than the in-core limit stays on disk and gives the same energies.

example07 (10 electrons) is run with VB2000_MAP_LIMIT below the number of MAP records (47880) but
above the largest single type (22500), which forces the disk path of MAPADD.
"""
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile


def energies(text):
    return [float(x) for x in re.findall(r"ENERGY AND DIFF OF MACROITER\s+\d+\s*=\s*([-+\d.Ee]+)", text)]


def main():
    exe = Path(sys.argv[1]).resolve()
    root = Path(sys.argv[2]).resolve()
    reference = Path(__file__).with_name("reference") / "example07_c2h210.out"
    with tempfile.TemporaryDirectory() as tmp:
        work = Path(tmp)
        shutil.copy(root / "TESTINP" / "example07_c2h210.inp", work)
        env = os.environ.copy()
        env["VB2000PATH"] = str(root)
        env["VB2000_MAP_LIMIT"] = "30000"
        result = subprocess.run(
            [str(exe), "example07_c2h210"], cwd=work, env=env, text=True,
            stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=600,
        )
        output = result.stdout
        if result.returncode != 0 or "TOTAL CPU TIME" not in output or "PROGRAM STOPPED" in output:
            raise AssertionError("Calculation did not complete:\n" + output[-3000:])
        if "MAP_IN_CORE FAILED" not in output:
            raise AssertionError("The MAP file was not kept on disk")
        actual = energies(output)
        expected = energies(reference.read_text(errors="replace"))
        if not expected or len(actual) != len(expected) or any(abs(a - b) > 1e-9 for a, b in zip(actual, expected)):
            raise AssertionError(f"Disk-mode energies differ: {actual} vs {expected}")


if __name__ == "__main__":
    main()
