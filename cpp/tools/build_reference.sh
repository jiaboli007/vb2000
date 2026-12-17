#!/bin/bash
# Build the Fortran reference executable (stand-alone, dynamic memory) exactly as ./install does
# (gfortran option 1), into cpp/reference/build/vb2000_ref.exe
set -e
HERE=$(cd "$(dirname "$0")" && pwd); ROOT=$(cd "$HERE/../.." && pwd)
B="$HERE/../reference/build"; mkdir -p "$B"; cd "$B"
sed "s/^CL64/    /" "$ROOT/SRC/vb2000.src" | sed "s/^CDYN/    /" | sed "s/^C000/    /" | sed "s/^CTMAP/     /" > vb2000.f
cp "$ROOT/SRC/vb2000ints.src" vb2000ints.f; cp "$ROOT/SRC/vb2000-so.src" vb2000-so.f
cp "$ROOT/SRC/maxcen.inc" "$ROOT/SRC/maxwork.inc" .
# -mcmodel=medium: the MAP common block (MM = 3.25e9 records of INTEGER*4) is far above 2 GB.
FL="-O2 -fdefault-integer-8 -g -std=legacy -w -fno-aggressive-loop-optimizations -mcmodel=medium ${EXTRA_FFLAGS:-}"
for f in vb2000 vb2000ints vb2000-so; do gfortran $FL -c $f.f & done; wait
gcc -c -DLINUX64 -m64 -mcmodel=medium "$ROOT/SRC/vb2c.c"
gfortran -mcmodel=medium -o vb2000_ref.exe vb2000.o vb2000ints.o vb2000-so.o vb2c.o
echo built "$B/vb2000_ref.exe"
