#!/bin/bash
# Run VB2000 test inputs with a given executable, each job in its own scratch dir.
# usage: run_regression.sh EXE OUTDIR [jobs-file | job names...]
# Env: VB2000_ROOT (default: parent of cpp/), JOBS (parallelism, default 8), SET=quick|std|all
set -u
EXE=$(readlink -f "$1"); OUT=$(readlink -m "$2"); shift 2
HERE=$(cd "$(dirname "$0")" && pwd)
ROOT=${VB2000_ROOT:-$(cd "$HERE/../.." && pwd)}
JOBS=${JOBS:-8}
mkdir -p "$OUT"

if [ $# -gt 0 ]; then
  NAMES="$*"
else
  case "${SET:-std}" in
    quick) NAMES="example01_h2ovb example02_h2ocas test12_sto3g test01_321g" ;;
    std)   NAMES=$(cd "$ROOT/TESTINP" && ls *.inp | sed 's/\.inp$//') ;;
    all)   NAMES=$(cd "$ROOT/TESTINP" && ls *.inp | sed 's/\.inp$//'; cd extra && ls *.inp | sed 's/\.inp$//') ;;
  esac
fi

run_one() {
  name=$1
  src="$ROOT/TESTINP/$name.inp"; [ -f "$src" ] || src="$ROOT/TESTINP/extra/$name.inp"
  [ -f "$src" ] || { echo "missing $name"; return 1; }
  d=$(mktemp -d "${TMPDIR:-/tmp}/vbjob.XXXXXX")
  cp "$src" "$d/"
  cp "$ROOT"/TESTINP/*.orb "$d/" 2>/dev/null
  start=$(date +%s.%N)
  ( cd "$d" && VB2000PATH="$ROOT" timeout "${TMO:-1800}" "$EXE" "$name" > "$OUT/$name.out" 2>&1 )
  rc=$?
  end=$(date +%s.%N)
  printf "%-24s rc=%d %.1fs\n" "$name" $rc "$(echo "$end - $start" | bc)"
  # keep punch/orbital products for comparison
  for ext in V84 orb plt; do [ -f "$d/$name.$ext" ] && cp "$d/$name.$ext" "$OUT/" ; done
  rm -rf "$d"
}
export -f run_one; export EXE OUT ROOT
printf "%s\n" $NAMES | xargs -P "$JOBS" -I{} bash -c 'run_one {}'
