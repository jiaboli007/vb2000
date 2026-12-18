# vb2000
VB2000 for Valence Bond Calculation Using Algebrant Algorithm

## Building on macOS and Linux

Run `./install` and select option 1. The installer detects the platform;
`FC` and `CC` can select alternative native Fortran and C compilers.
Linux x86-64 retains its existing 3,250,000,000-record static MAP array
and uses `-mcmodel=medium`. On macOS and Linux ARM64, the Fortran build
scans the MAP file and allocates storage for its records, up to
3,250,000,000. Large MAP files require substantial memory and take time
to scan and load.
Compilation diagnostics are written to `comp-gfc.log`.
The standalone Fortran and C++ builds require zlib and its development
headers (for example, `zlib1g-dev` on Debian/Ubuntu).

## Compressed MAP files

The standalone Fortran and C++ programs read gzip-compressed MAP files
directly: for example, `MAP/MAP0400t.gz` is used when `MAP/MAP0400t` is
absent. If both files exist, the plain file takes precedence. Large gzip
files save disk space but still require memory for their MAP records; the
Fortran dynamic allocator scans the file before loading it. If MAP records
are read from disk on demand, repeated decompression can be slow.
Gzip support does not apply to the GAMESS or Gaussian integrations.
After building, run `python3 cpp/tests/fortran_gzip_map_test.py ./vb2000.exe "$PWD"`
to check standalone Fortran gzip loading.

The C++ version has separate build instructions in [cpp/README.md](cpp/README.md)
and uses dynamically sized MAP storage.
