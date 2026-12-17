#!/usr/bin/env python3
"""Compare calculations exercising scratch storage with the Fortran results."""
import math
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile


CASES = {
    "lhf_h2": (-1.116759311855, [-1.1167593119] * 3, 0.0),
    "lhf_water": (
        -74.963028619107,
        [-74.9630286191, -74.9630271649, -74.9630270780, -74.9630270200],
        0.06658084917965,
    ),
    "lhf_penalty": (
        -74.963028619107,
        [-74.9630286191, -74.9630286191, -74.9630286191],
        0.06654592379577,
    ),
    "rotation_twice": (
        -76.024351732446,
        [-76.0659339714, -76.0669339738, -76.0671208180, -76.0671555827,
         -76.0671626061, -76.0671644413, -76.0671650167, -76.0671652171],
        None,
    ),
    "rotation_full": (
        -74.963028619107,
        [-75.0004825879, -75.0023351323, -75.0033393681,
         -75.0034019387, -75.0034026848, -75.0034027098],
        None,
    ),
    "disk_batches": (
        -76.024351732446,
        [-76.0568859177, -76.0663814373, -76.0668509683, -76.0670404461,
         -76.0671224366, -76.0671447586, -76.0671540779, -76.0671594780,
         -76.0671622595, -76.0671637235, -76.0671644657, -76.0671648529],
        None,
    ),
}


def main():
    exe = Path(sys.argv[1]).resolve()
    root = Path(sys.argv[2]).resolve()
    name = sys.argv[3]
    hf_reference, macro_reference, first_step = CASES[name]
    with tempfile.TemporaryDirectory() as tmp:
        work = Path(tmp)
        if name == "disk_batches":
            source = (root / "TESTINP" / "example01_h2ovb.inp").read_text()
            (work / (name + ".inp")).write_text(source + "\n $MEMORY\n 40000\n")
        elif name == "lhf_penalty":
            source = Path(__file__).with_name("lhf_water.inp").read_text()
            (work / (name + ".inp")).write_text(
                source + "\n $DPWEIGHT\n 0.1\n $01LENHANCE\n 1\n 4,1,2\n"
            )
        else:
            shutil.copy(Path(__file__).with_name(name + ".inp"), work)
        env = os.environ.copy()
        env["VB2000PATH"] = str(root)
        result = subprocess.run(
            [str(exe), name], cwd=work, env=env, text=True,
            stdout=subprocess.PIPE, stderr=subprocess.STDOUT, check=True, timeout=600,
        )
        output = result.stdout
        if "TOTAL CPU TIME" not in output or "PROGRAM STOPPED" in output:
            raise AssertionError("Calculation did not complete:\n" + output[-3000:])
        if name == "disk_batches" and "DISK MODE FOR 2E TRANSFORMATION" not in output:
            raise AssertionError("Calculation did not use disk-mode transformation")
        if name == "lhf_penalty" and "$LENHANCE APPLIES WITH" not in output:
            raise AssertionError("Calculation did not apply the localization penalty")
        hf = re.search(r"Final Hartree-Fock Energy\s*=\s*([-+\d.Ee]+)", output)
        energies = re.findall(r"ENERGY AND DIFF OF MACROITER\s+\d+\s*=\s*([-+\d.Ee]+)", output)
        steps = re.findall(r"GROUP\s*=\s*1\s+ITER\s*=\s*\d+\s+CMAX\s*=\s*([-+\d.Ee]+)", output)
        if not hf or len(energies) != len(macro_reference):
            raise AssertionError("Missing or incomplete calculation output")
        if not math.isclose(float(hf.group(1)), hf_reference, rel_tol=0, abs_tol=2e-8):
            raise AssertionError("Incorrect Hartree-Fock energy")
        if any(not math.isclose(float(actual), expected, rel_tol=0, abs_tol=2e-8)
               for actual, expected in zip(energies, macro_reference)):
            raise AssertionError(f"Incorrect macroiteration energies: {energies}")
        if first_step is not None:
            if not steps or not math.isclose(float(steps[0]), first_step, rel_tol=0, abs_tol=2e-6):
                raise AssertionError(f"Incorrect first LHF optimization step: {steps[:1]}")
        if name == "rotation_twice":
            charges = re.search(
                r"MULLIKEN CHARGES ON ATOMS\s*-+\s*ATOM\s+CHARGE\s*(.*?)^[ \t]*-{3,}[ \t]*$",
                output, re.DOTALL | re.MULTILINE,
            )
            orbitals = re.search(
                r"ORBITALS OF EACH ELECTRON GROUP IN AO BASIS.*?"
                r"^[ \t]*1[ \t]+1[ \t]+O[ \t]+s[ \t]+([^\n]+)",
                output, re.DOTALL | re.MULTILINE,
            )
            if not charges or not orbitals:
                raise AssertionError("Missing final atomic charges or orbital coefficients")
            charge_values = re.findall(r"^[ \t]*\d+[ \t]+([-+\d.]+)[ \t]*$", charges.group(1), re.MULTILINE)
            orbital_values = orbitals.group(1).split()
            for label, actual, expected in (
                ("charges", charge_values, [-0.30207, 0.15103, 0.15103]),
                ("orbitals", orbital_values, [-0.99268, -0.12905, 0.00001, 0.03107, -0.02644, -0.03107]),
            ):
                if len(actual) != len(expected) or any(
                        not math.isclose(float(value), ref, rel_tol=0, abs_tol=2e-5)
                        for value, ref in zip(actual, expected)):
                    raise AssertionError(f"Incorrect final {label}: {actual}")


if __name__ == "__main__":
    main()
