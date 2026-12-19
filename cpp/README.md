# VB2000 in C++

This directory contains the C++17 version of VB2000 (stand-alone build).  It is a *direct translation* of the
Fortran program in `../SRC` (`vb2000.src`, `vb2000-so.src`, `vb2000ints.src`, `vb2c.c`): same algorithms, same
routine names, same input and output files.  Everything that the Fortran code finds in `../BASET`, `../MAP`,
`../VBOLIB`, `../TESTINP` is used unchanged.  The GAMESS(US), Gaussian and SMILES variants of the Fortran code
(`CGMS`, `CGAU`, `CSMI` tagged lines) are third-party couplings and were **not** ported.

## Build, run, test

```sh
./build.sh                          # cmake + make  ->  build/vb2000     (C++17, CMake >= 3.16, zlib)
VB2000PATH=$PWD/.. build/vb2000 JOB      # reads JOB.inp in the current directory, like vb2000.exe
scripts/runvb JOB > JOB.out 2>&1         # scratch directory handling like the old csh runvb
cd build && ctest -j8 -LE long           # quick regression tests (about 10 s)
cd build && ctest -j8                    # everything, including the long jobs (a few minutes)
cmake -DVB2000_HUGE_TESTS=ON .. && ctest -L huge   # also the 20 and 22 electron jobs (hours, see below)
```

The same build script works on macOS and Linux. To use a separate build
directory, run `VB2000_BUILD_DIR="$PWD/build-local" ./build.sh`. If the
default build directory contains a stale CMake cache, the script stops
without deleting it; select a new directory instead.
The strict electron regression compares individual orbital coefficients; on Apple Silicon
their signs can differ from the Linux reference even when the calculated energies agree.

Tests run the jobs of `../TESTINP` and compare energies with `tests/reference/*.out` (outputs of the original
Fortran program built with gfortran; `tests/reference_extra` for `TESTINP/extra`).  `tools/compare_outputs.py`
checks that the converged energies agree within 1e-6 Eh and tolerates differences in timings, paths and the
compiler banner; use `--strict` to compare numeric output on aligned, non-ignored lines. Both `MAP1200t` jobs have
completed Fortran references and dedicated convergence tests. Some other stored references stop early because their
restart or basis files are unavailable, so matching those outputs alone does not establish a completed calculation.

The C++ build requires zlib and its development headers (for example, `zlib1g-dev` on Debian/Ubuntu).
On macOS, the system zlib can be used.

## Compressed MAP files

The C++ program reads MAP files directly from gzip files without extracting them. For example, a compressed
`MAP/MAP0400t.gz` is used when `MAP/MAP0400t` is absent. If both exist, the uncompressed file takes precedence.
Gzip errors are reported as failures. Disk-mode calculations can reread a compressed MAP file, but may be
considerably slower because it must be decompressed again. The standalone Fortran executable also supports
gzip MAP files; see the [main README](../README.md).

## Parallel algebrant calculations

The VB matrix and the VB gradient/Hessian (`VBMATR`, `VBHESS`) evaluate a list of *nodes* for every
structure: each node is either a Laplace expansion that builds the algebrants of one rank from the level
below, or a terminal node that contracts a level into the density matrices. A node reads the level written
by the latest earlier node of the rank it needs, so the list is a tree traversed depth first.

The program cuts the list into about eight tasks per thread, chosen where little of the tree has to be
recomputed (about 1 % at 18 electrons), and deals them out to the threads by estimated cost. Every thread
has private level workspace and private accumulators, which are added up after the last list; the MAP, the
overlaps and the integrals are shared and read-only. Lists that are estimated to take less than 100 ms, and
MAP files that are read from disk, are calculated by the calling thread alone exactly as before.

| Variable | Meaning (default) |
|---|---|
| `VB2000_THREADS` | threads; 1 = serial (the performance cores on macOS, else the hardware threads) |
| `VB2000_NODE_TASKS_PER_THREAD` | tasks per thread a list is cut into (8) |
| `VB2000_PARALLEL_MIN_COST_MS` | lists estimated below this serial time stay serial (100); 0 forces threads |
| `VB2000_PARALLEL_MEMORY_MB` | memory the extra threads may use (what is left of 80 % of the physical memory) |
| `VB2000_PARALLEL_DEBUG` | set it to print every parallel list with its load balance on stderr |

Memory: each extra thread needs its own copy of the level workspace, 2 MB at 14 electrons, 45 MB at 18 and
about 300 MB at 20, plus the density accumulators. The number of threads is reduced if that does not fit.

Results: the sums are added in a different order than in the serial code, so energies agree to rounding
(about 1e-12), and the signs or mixing of degenerate orbitals can differ. For a given number of threads the
output is identical from run to run. `VB2000_THREADS=1` reproduces the serial program exactly.

The three-index block of the Hessian assembly in `VBHESS` (`IDERANK=2`) is the other large serial cost. It
only adds into the Hessian, so its rows are dealt to the threads by estimated cost; each extra thread adds
into a private copy of the Hessian and the copies are added up afterwards.

On an Apple M1 Max, `tests/electrons/testh18.inp` (without `PRINTALL`) takes 114 s serially:

| threads | 1 | 2 | 4 | 6 | 8 | 10 |
|---|---|---|---|---|---|---|
| seconds | 114 | 62 | 36 | 27 | 25 | 25 |

The machine has 8 performance cores; the converged energies are identical to all printed digits.
What remains serial is mostly the setup of the node lists and the rest of the program.

CMake options: `-DVB2000_UNITY=OFF` (default ON) builds file by file instead of in unity batches; the unity
build lets the compiler inline the many tiny Fortran-style helper routines across files, as the single-file
Fortran build did, and is about 15 % faster.  Run time is within about 5-10 % of the gfortran build.

## Layout

```
CMakeLists.txt, build.sh   build and ctest definitions
src/core/                  f77rt.*      Fortran run-time support: 1-based array views, fixed-length strings,
                                         record I/O compatible with gfortran (formatted, list-directed, unformatted
                                         sequential and direct access), intrinsics
                           padded_array.hpp  guard-padded arrays for the algebrant inputs (vb2c.c is gone, see Memory)
                           main.cpp     entry point
src/vb/                    the valence bond program (translated vb2000.src), split by topic
src/scf/                   Hartree-Fock, BLAS subset, eigenvalue solvers, basis/Molden input (vb2000-so.src)
src/integrals/             integral_engine.*   interface to any AO integral package   <-- replacement point
                           cached_engine.cpp   second implementation (integrals served from memory)
                           hondo/              the built-in HONDO-derived package (translated vb2000ints.src)
src/vb2000_decl.hpp        prototypes of all routines and the COMMON block layouts
src/commons.cpp, data_init.cpp   COMMON block storage and DATA statement initialisation
doc/routine_index.txt      which file holds which Fortran routine
scripts/runvb              POSIX replacement of the csh run script
tools/                     regression harness, Fortran reference build, and the translator (see below)
```

## Replacing the integral package

The VB code reaches the integral package only through `vb2000::IntegralEngine`
(`src/integrals/integral_engine.hpp`): molecule set-up (`compute`), overlap and core Hamiltonian (`read1e`), and the
two-electron integrals either as one array (`read2e`) or as a stream of blocks (`rewind2e`/`next2eBlock`).  The
conventions (packed triangles, index order, 1-based indices) are documented in the header.  The molecule is described
to the engine by the VB2000 `.source` file written by the input processor.

To plug in another C/C++ library (libint, libcint, ...): implement `IntegralEngine`, add it to
`createIntegralEngine()` in `integral_engine.cpp`, and select it with `VB2000_INTEGRALS=<name>`.  Nothing else
in `src/vb` or `src/scf` has to change.  `VB2000_INTEGRALS=hondo-cached` already runs the whole program on integrals
that are held in memory and handed over through the interface only (`ctest` runs a few jobs this way) -
`cached_engine.cpp` is the template to copy.  Basis set data for orbital visualisation is still read from the
`.source` file by the VB code (`BASISA`), independent of the engine.

## Systems of up to 22 electrons

The MAP files `MAP1600t` ... `MAP2200t` (16-22 electrons) are used exactly as in the Fortran program (`MM = 3.25e9`
records, default `$MEMORY` 6e9 words). Inputs and the Fortran reference outputs are in `tests/electrons` and
`tests/reference_electrons` (`testh16` ... `testh22`: linear H-atom chains, VB(N)/STO-3G, one structure):

| electrons | MAP file | MAP records | peak memory | time, C++ (Fortran) |
|-----------|----------|-------------|-------------|---------------------|
| 16 | `MAP1600t` (113 MB) | 10.1 M | 0.19 GB | 68 s (66 s) |
| 18 | `MAP1800t` (0.7 GB) | 57 M | 0.8 GB | 2 min 34 s (2 min 33 s) |
| 20 | `MAP2000t` (5.1 GB) | 398 M | 5.3 GB | 13 min 28 s (14 min 37 s) |
| 22 | `MAP2200t` (44 GB) | 3.23 G | see `tests/reference_electrons` notes below | |

The MAP records are `INTEGER*4` as in the Fortran source, held in one block (`vb2000::mapStore()`) that is read
with a streaming parser (`f_read_ints32`; one MAP type is a single text line of up to many GB, so a record is never
buffered as a whole) and is exactly as large as the records that were loaded: 12 bytes per record, 38.8 GB for 22
electrons, nothing for smaller systems. If the records do not fit under the limit (or in memory) the MAP file
stays on disk and each type is re-read when needed (the legacy disk mode, very slow). `VB2000_MAP_LIMIT=<records>`
lowers the limit, which bounds memory on smaller machines and is how `map_disk_mode` tests the disk path.

Differences from the Fortran program for these sizes: the banner prints `Memory = 3250000000 ... up to 22
electrons` (the Fortran `I9` field overflows to `*********` and `MAXMAP` is left undefined); and the disk mode steps
over MAP types by counting values instead of lines, so it also works for the older MAP files that wrap each type
over many lines (the Fortran `READ(IOMAP,*)` skip only works for one line per type).

## Memory

The Fortran program allocated one large block with `malloc` (`$MEMORY` words), aliased it with the Fortran work array
through address arithmetic (`LOC`, `LOFFS`) and handed out pieces by offset chains (`NSS`, `NHH = NSS + N*N`, ...).
That block no longer exists (see [WORKSPACE_MIGRATION.md](WORKSPACE_MIGRATION.md) for the item-by-item record):

* every phase allocates the scratch it needs in its own `std::vector`, sized from the same offset chains as before, and
  releases it on return; nothing is reserved up front and nothing is copied back into a shared block;
* `$MEMORY` (default 6e9 words, enough for 22 electrons) is now a **limit**, not an allocation. The original size checks and the
  disk/in-core decision of the two-electron transformation, the algebrant scratch cap (`VBMATR`/`VBHESS`) and the
  "INSUFFICIENT MEMORY" aborts still use it, so jobs behave as before while peak memory follows the actual need
  (`tests/memory_limit_test.py` runs a job with a 32 GB limit). The "WORDS OF DYNAMIC MEMORY USED" report is the
  program's own estimate, unchanged;
* the orbital and density state that lives for the whole job (AO and window orbitals, non-orthogonal and localized
  densities, `NAOBAS` ... `LGDMP - 1`) is one owned array, `state` in `ALGEBRANT`, sized by `INPUTVB` from the group
  dimensions. It keeps the original offsets (`cb_ROTADD`), so the routines that index it are unchanged;
* `PaddedArray` (`src/core/padded_array.hpp`) holds the overlap/integral inputs of the algebrant routines with one
  guard word in front, because they occasionally read element 0 (always multiplied by zero).

## How the code was produced

`tools/f2cpp` (Python) is a small Fortran 77 to C++ translator written for this project.  It was run once on the
Fortran sources, preprocessed exactly as the `install` script does (`tools/build_reference.sh`), and the generated
code was then edited by hand and is now the maintained source: **it is not regenerated**.  The translation keeps
Fortran semantics: arrays are 1-based column-major views (`FArr<T,R>`, `CArr<R>`), scalars are passed by reference,
`COMMON` blocks are structs or (where different routines declare a block differently, mostly inside the HONDO package)
raw byte blocks with typed views, `EQUIVALENCE`/`DATA`/`SAVE` are reproduced, `FORMAT`-driven I/O goes through the
run-time library.  Array dummy arguments carry `__restrict__` as the Fortran standard promises no aliasing, and
`-ffp-contract=off` keeps floating point results identical to the Fortran build.

Hand edits after generation: the `IntegralEngine` seam (`READ1E/READ2E/IJKLGG`, `VBENGINE`, main program), the
per-phase scratch allocation, struct layouts for `GENINF/IAA/IBB/NFACT`, wrap-around instead of signed-overflow UB in two table builders
(`IBINOM`, Yang diagram), and performance specialisations of the run-time library.  The code was run under
AddressSanitizer/UBSan on the whole test suite without remaining findings (see WORKSPACE_MIGRATION.md).

To reproduce the Fortran reference: `tools/build_reference.sh` (gfortran) and
`tools/run_regression.sh reference/build/vb2000_ref.exe OUTDIR [job ...]`; `SET=all` also runs `TESTINP/extra`.
The reference builder uses the same platform detection as `../install`. Set
`VB2000_REFERENCE_BUILD_DIR` to use a different reference build directory.
Run `python3 tests/build_scripts_test.py` to test build-script platform selection
and `python3 tests/fortran_map_test.py` to test dynamic Fortran MAP allocation.

## Known differences from the Fortran program

* output lines that depend on the compiler or run-time library differ (compiler banner, gfortran's
  "floating-point exceptions are signalling" note at STOP);
* GAMESS/Gaussian/SMILES couplings are not available;
* the scratch files (`.V8x`) written by the integral package are unchanged, but are now private to the engine.
