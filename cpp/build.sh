#!/bin/sh
# Configure and build VB2000 (C++) into cpp/build.   Usage: ./build.sh [extra cmake options]
set -e
here=$(cd "$(dirname "$0")" && pwd)
cache="$here/build/CMakeCache.txt"
# A build dir copied from another location has a stale cache; start clean
if [ -f "$cache" ] && ! grep -qx "CMAKE_HOME_DIRECTORY:INTERNAL=$here" "$cache"; then
    echo "Stale CMake cache from another location; removing $here/build"
    rm -rf "$here/build"
fi
cmake -S "$here" -B "$here/build" -DCMAKE_BUILD_TYPE=Release "$@"
cmake --build "$here/build" -j "$(nproc 2>/dev/null || echo 4)"
echo "built $here/build/vb2000"
