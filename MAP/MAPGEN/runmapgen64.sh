#!/bin/bash
# Generate the MAP files for the fixed list of (N,NS,MCRANK) cases below.
# Files are written to the parent folder of this script.

DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$DIR/.." || exit 1

for CASE in 20,0,4 22,0,4; do
    echo "=== mapgen64 $CASE ==="
    echo "$CASE" | "$DIR/mapgen64" || exit 1
done

# Remove the scratch file left by mapgen
rm -f fort.60
