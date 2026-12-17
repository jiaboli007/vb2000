#!/bin/sh
# Configure and build VB2000 (C++). Usage: ./build.sh [extra cmake options]
set -e
here=$(cd "$(dirname "$0")" && pwd)
build_dir=${VB2000_BUILD_DIR:-"$here/build"}
cache="$build_dir/CMakeCache.txt"
if [ -f "$cache" ] && ! grep -Fqx "CMAKE_HOME_DIRECTORY:INTERNAL=$here" "$cache"; then
    echo "Stale CMake cache in $build_dir; choose a different VB2000_BUILD_DIR." >&2
    exit 1
fi
cmake -S "$here" -B "$build_dir" -DCMAKE_BUILD_TYPE=Release "$@"
cmake --build "$build_dir" --parallel "$(getconf _NPROCESSORS_ONLN 2>/dev/null || echo 4)"
echo "built $build_dir/vb2000"
