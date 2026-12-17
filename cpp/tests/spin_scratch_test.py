#!/usr/bin/env python3
"""Check atomic spin densities and energies against completed Fortran jobs."""
import math
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile


CASES = {
    "extra36_h2triplt": (-0.7414073297, [1.0, 1.0]),
    "extra38_h3cas3": (-1.6197758803, [0.59598, -0.19194, 0.59596]),
}


def main():
    exe = Path(sys.argv[1]).resolve()
    root = Path(sys.argv[2]).resolve()
    name = sys.argv[3]
    energy_reference, spin_reference = CASES[name]
    with tempfile.TemporaryDirectory() as tmp:
        work = Path(tmp)
        shutil.copy(root / "TESTINP" / "extra" / (name + ".inp"), work)
        env = os.environ.copy()
        env["VB2000PATH"] = str(root)
        result = subprocess.run(
            [str(exe), name], cwd=work, env=env, text=True,
            stdout=subprocess.PIPE, stderr=subprocess.STDOUT, check=True, timeout=600,
        )
        output = result.stdout
        if ("TOTAL CPU TIME" not in output or "PROGRAM STOPPED" in output
                or "MACRO ITERATION IS NOT FULLY CONVERGED" in output):
            raise AssertionError("Calculation did not converge:\n" + output[-3000:])
        energies = re.findall(r"ENERGY AND DIFF OF MACROITER\s+\d+\s*=\s*([-+\d.Ee]+)", output)
        section = re.search(
            r"SPIN DENSITY ON ATOMS\s*-+\s*ATOM\s+DENSITY\s*(.*?)^[ \t]*-{3,}[ \t]*$",
            output, re.DOTALL | re.MULTILINE,
        )
        if not energies or not section:
            raise AssertionError("Missing energy or spin-density output")
        if not math.isclose(float(energies[-1]), energy_reference, rel_tol=0, abs_tol=2e-8):
            raise AssertionError(f"Incorrect final energy: {energies[-1]}")
        values = re.findall(r"^\s*\d+\s+([-+\d.]+)\s*$", section.group(1), re.MULTILINE)
        if len(values) != len(spin_reference) or any(
                not math.isclose(float(actual), expected, rel_tol=0, abs_tol=2e-5)
                for actual, expected in zip(values, spin_reference)):
            raise AssertionError(f"Incorrect atomic spin densities: {values}")


if __name__ == "__main__":
    main()
