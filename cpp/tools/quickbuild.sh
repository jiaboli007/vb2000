#!/bin/bash
# quick parallel build of generated sources: quickbuild.sh GENDIR OUTEXE [extra g++ flags]
GEN=$(readlink -f "$1"); EXE=$(readlink -f -m "$2"); shift 2
HERE=$(cd "$(dirname "$0")" && pwd); CORE="$HERE/../src/core"
OBJ="$GEN/obj"; mkdir -p "$OBJ"
FL="-std=c++17 -O2 -g -fno-strict-aliasing -fwrapv -ffp-contract=off -w -I$GEN -I$CORE $*"
SRCS="$(cat $GEN/sources.txt | sed "s|^|$GEN/|") $CORE/f77rt.cpp $CORE/main.cpp"
echo $SRCS | tr ' ' '\n' | xargs -P ${JOBS:-16} -I{} bash -c 'f={}; o='"$OBJ"'/$(basename $f .cpp).o; if [ ! -f $o ] || [ $f -nt $o ] || [ '"$GEN"'/fdecl.hpp -nt $o ] || [ '"$CORE"'/f77rt.hpp -nt $o ]; then g++ '"$FL"' -c $f -o $o || echo FAIL $f; fi'
g++ -o $EXE $OBJ/*.o && echo built $EXE
