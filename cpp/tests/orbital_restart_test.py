#!/usr/bin/env python3
"""Check orbital restart against a completed Fortran calculation."""
import math
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile


def main():
    exe = Path(sys.argv[1]).resolve()
    root = Path(sys.argv[2]).resolve()
    env = os.environ.copy()
    env["VB2000PATH"] = str(root)
    with tempfile.TemporaryDirectory() as tmp:
        work = Path(tmp)
        for name in ("extra01_ch4vb8", "extra09_ch4vb8sc"):
            shutil.copy(root / "TESTINP/extra" / (name + ".inp"), work)
            result = subprocess.run(
                [str(exe), name], cwd=work, env=env, text=True,
                stdout=subprocess.PIPE, stderr=subprocess.STDOUT, check=True, timeout=600,
            )
            if "TOTAL CPU TIME" not in result.stdout or "PROGRAM STOPPED" in result.stdout:
                raise AssertionError(f"{name} did not complete:\n{result.stdout[-3000:]}")
            if name == "extra01_ch4vb8":
                shutil.copy(work / (name + ".V84"), work / "ch4vb8.V84")
        energies = re.findall(r"ENERGY AND DIFF OF MACROITER\s+\d+\s*=\s*([-+\d.Ee]+)", result.stdout)
        if not energies or not math.isclose(float(energies[-1]), -40.2521059024, rel_tol=0, abs_tol=2e-8):
            raise AssertionError(f"Incorrect restarted calculation energy: {energies[-1:]}")


if __name__ == "__main__":
    main()
