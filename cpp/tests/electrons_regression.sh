#!/bin/bash
# Run one of the 16-22 electron jobs (tests/electrons/NAME.inp) and compare it with the output of the
# Fortran program (tests/reference_electrons/NAME.out).
# usage: electrons_regression.sh EXE NAME REFERENCE_DIR      (env: VB2000_ROOT, default: parent of cpp/)
set -eu

exe=$(readlink -f "$1")
name=$2
reference=$3
here=$(cd "$(dirname "$0")/.." && pwd)
root=${VB2000_ROOT:-$(cd "$here/.." && pwd)}
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT

cp "$here/tests/electrons/$name.inp" "$work/"
(cd "$work" && VB2000PATH="$root" "$exe" "$name" > "$name.out" 2>&1)

out="$work/$name.out"
grep -q 'ENERGY AND DIFF OF MACROITER' "$out"
grep -q 'TOTAL CPU TIME' "$out"
if grep -Eq 'PROGRAM STOPPED|NO MAP FILE IS FOUND|Fortran runtime error|MAP_IN_CORE FAILED' "$out"; then
    echo "Calculation stopped before completion or fell back to disk MAP: $name" >&2
    tail -n 5 "$out" >&2
    exit 1
fi
mkdir "$work/candidate"
cp "$out" "$work/candidate/"
python3 "$here/tools/compare_outputs.py" "$reference" "$work/candidate" \
    --strict --tol 1e-8 --etol 1e-8 "$name"
