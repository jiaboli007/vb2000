#!/usr/bin/env python3
"""Check total and group density cubes against the Fortran calculation."""
import math
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile


def main():
    exe = Path(sys.argv[1]).resolve()
    root = Path(sys.argv[2]).resolve()
    fixture = Path(__file__).with_name("density.inp")
    expected_sums = {
        "001": 2.3562374255444576,
        "002": 2.1031603154098115,
        "tot": 4.459413695310169,
    }
    with tempfile.TemporaryDirectory() as tmp:
        work = Path(tmp)
        shutil.copy(fixture, work / "density.inp")
        env = os.environ.copy()
        env["VB2000PATH"] = str(root)
        result = subprocess.run(
            [str(exe), "density"], cwd=work, env=env, text=True,
            stdout=subprocess.PIPE, stderr=subprocess.STDOUT, check=True, timeout=600,
        )
        if "TOTAL CPU TIME" not in result.stdout or "PROGRAM STOPPED" in result.stdout:
            raise RuntimeError("Calculation did not complete:\n" + result.stdout[-3000:])
        for suffix, expected in expected_sums.items():
            path = work / f"density-dens-{suffix}.cube"
            lines = path.read_text().splitlines()
            values = [float(value) for line in lines[10:] for value in line.split()]
            if len(values) != 12 ** 3 or not all(math.isfinite(value) for value in values):
                raise AssertionError(f"Invalid grid in {path.name}")
            if not math.isclose(sum(values), expected, rel_tol=1e-4, abs_tol=1e-5):
                raise AssertionError(f"Unexpected density in {path.name}: {sum(values)}")


if __name__ == "__main__":
    main()
