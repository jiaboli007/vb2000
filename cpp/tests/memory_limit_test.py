#!/usr/bin/env python3
"""A huge $MEMORY limit must not reserve memory: scratch is allocated per phase."""
import os
from pathlib import Path
import re
import resource
import subprocess
import sys
import tempfile


def main():
    exe = Path(sys.argv[1]).resolve()
    root = Path(sys.argv[2]).resolve()
    limit_words = 4_000_000_000  # 32 GB if it were allocated up front
    with tempfile.TemporaryDirectory() as tmp:
        work = Path(tmp)
        source = (root / "TESTINP" / "example01_h2ovb.inp").read_text()
        (work / "huge_limit.inp").write_text(source + f"\n $MEMORY\n {limit_words}\n")
        env = os.environ.copy()
        env["VB2000PATH"] = str(root)
        before = resource.getrusage(resource.RUSAGE_CHILDREN).ru_maxrss
        result = subprocess.run(
            [str(exe), "huge_limit"], cwd=work, env=env, text=True,
            stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=600,
        )
        peak_kb = resource.getrusage(resource.RUSAGE_CHILDREN).ru_maxrss
        output = result.stdout
        if result.returncode != 0 or "TOTAL CPU TIME" not in output or "PROGRAM STOPPED" in output:
            raise AssertionError("Calculation did not complete:\n" + output[-3000:])
        energies = re.findall(r"ENERGY AND DIFF OF MACROITER\s+\d+\s*=\s*([-+\d.Ee]+)", output)
        if not energies:
            raise AssertionError("No macroiteration energies")
        if peak_kb > 4_000_000:
            raise AssertionError(f"Peak memory {peak_kb} kB suggests a preallocated block (before: {before} kB)")


if __name__ == "__main__":
    main()
