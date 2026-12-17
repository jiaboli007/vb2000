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

The C++ version has separate build instructions in [cpp/README.md](cpp/README.md)
and uses dynamically sized MAP storage.
