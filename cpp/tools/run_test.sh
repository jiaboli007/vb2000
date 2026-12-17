#!/bin/bash
# run_test.sh EXE NAME : run one TESTINP job in a scratch directory and compare with tests/reference
set -e
HERE=$(cd "$(dirname "$0")" && pwd)
EXE=$1; NAME=$2
case "$NAME" in cached_*) export VB2000_INTEGRALS=hondo-cached; NAME=${NAME#cached_};; esac
OUT=$(mktemp -d)
trap 'rm -rf "$OUT"' EXIT
"$HERE/run_regression.sh" "$EXE" "$OUT" "$NAME" > /dev/null
python3 "$HERE/compare_outputs.py" "$HERE/../tests/reference" "$OUT" "$NAME"
