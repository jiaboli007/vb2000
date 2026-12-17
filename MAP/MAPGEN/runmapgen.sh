#!/bin/bash
# Generate the MAP files for the fixed list of (N,NS,MCRANK) cases below.
# Files are written to the parent folder of this script.

DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$DIR/.." || exit 1

for CASE in 1,1,1 \
            2,0,2 \
            2,2,2 \
            3,1,3 \
            3,3,3 \
            4,0,4 \
	    4,2,4 \
	    5,1,4 \
	    5,3,4 \
	    5,5,4 \
	    6,0,4 \
	    6,2,4 \
	    7,1,4 \
	    7,3,4 \
	    8,0,4 \
	    8,2,4 \
	    9,1,4 \
	    9,3,4 \
	    10,0,4 \
	    10,2,4 \
	    11,1,4 \
	    11,3,4 \
	    12,0,4 \
	    12,2,4 \
	    13,1,4 \
	    13,3,4 \
	    14,0,4 \
	    16,0,4 \
	    18,0,4; do
    echo "=== mapgen $CASE ==="
    echo "$CASE" | "$DIR/mapgen" || exit 1
done

# Remove the scratch file left by mapgen
rm -f fort.60
