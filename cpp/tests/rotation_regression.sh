#!/bin/bash
set -eu

exe=$1
name=$2
reference=$3
here=$(cd "$(dirname "$0")/.." && pwd)
out=$(mktemp -d)
trap 'rm -rf "$out"' EXIT

JOBS=1 "$here/tools/run_regression.sh" "$exe" "$out" "$name"
grep -q 'ENERGY AND DIFF OF MACROITER' "$out/$name.out"
grep -q 'TOTAL CPU TIME' "$out/$name.out"
if grep -Eq 'PROGRAM STOPPED|NO MAP FILE IS FOUND' "$out/$name.out"; then
    echo "Calculation stopped before completion: $name" >&2
    exit 1
fi
if [ "${4:-}" = require-convergence ] && grep -q 'MACRO ITERATION IS NOT FULLY CONVERGED' "$out/$name.out"; then
    echo "Calculation did not converge: $name" >&2
    exit 1
fi
python3 "$here/tools/compare_outputs.py" "$reference" "$out" \
    --strict --tol 1e-8 --etol 1e-8 "$name"
