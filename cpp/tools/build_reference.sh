#!/bin/bash
# Build the stand-alone Fortran reference using the installer's gfortran settings.
set -eo pipefail
HERE=$(cd "$(dirname "$0")" && pwd); ROOT=$(cd "$HERE/../.." && pwd)
B="${VB2000_REFERENCE_BUILD_DIR:-$HERE/../reference/build}"; mkdir -p "$B"; cd "$B"
B=$(pwd)
export VB2000_SRC_DIR="$ROOT/SRC" VB2000_KEEP_INCLUDES=1
printf '1\ny\ny\n' | csh -f "$ROOT/install"
mv vb2000.exe vb2000_ref.exe
echo built "$B/vb2000_ref.exe"
