# Shared workspace migration

The standalone C++ program (GAMESS and Gaussian couplings excluded) no longer owns a pre-allocated scratch block.
Each item below was converted to independent dynamic allocation, keeping its original offset chain and size checks,
and was verified before it was ticked. `Workspace`, `Workspace::Frame`, `ScratchView`, `ScratchBuffer`, `FREEMEM`,
`LOFFS` and the `phase_storage` copy-back are gone.

## Allocation and state

- [x] `SETMEM` / `FREEMEM` / `Workspace`: `SETMEM` only records `$MEMORY` as a limit (`MEMWRK`); nothing is allocated.
- [x] `VBENGINE`: the Hartree-Fock phase uses its own arrays; the 9 x NBASIS^2 reservation became a limit check.
- [x] `ALGEBRANT`: owns `state` (orbitals, window orbitals, densities up to `LGDMP - 1`); phase buffers and
  copy-back removed; `DVDCON` and `ROTRAN` work on `state` directly.
- [x] `COMPSIZE`, `MSCRATCH`, `MEMWRK`, `MHIGH`, `$MEMORY`: kept as limits and statistics, no longer allocations.

## Initialization and orbital setup

- [x] `INPUTVB`: overlap/orbital/localization work (`CHALMO`, `CANLMO`) in its own vector; sizes and creates `state`.
- [x] `IGUESS` (`DISLMO`, `GUESS2`, `LOCVBO`, `GETSPH`, `PROJEC`, `ORTHAB`, `SETNORB`, `INIBAS`): own work vector.
- [x] `INIBAS`, `BASTRN`, `BASLOW`, `LOWD`: scratch supplied by their owners; `BASTRN` allocates its own.
- [x] `VISUAL`: density-cube data in its own vector; orbitals read from `state`.

## Group optimization and algebrant calculations

- [x] `DVDCON`: group density and transformation work are local.
- [x] `GENSCF`, `CASVB`, `SCVBSCF`, `RVBSCF`: no shared work array is passed any more.
- [x] `PROJHF`: one local work vector for the core matrices, eigenproblem and localization.
- [x] `VBSCF`: integrals, structure matrices, Hessian, penalty, DIIS and solver work are independent.
- [x] `LHFSCF`: integrals, penalty, DIIS, solver, Lowdin and density-transform work are independent.
- [x] `RESONA`: transformation, VB-matrix and spin-density work are independent.
- [x] `SYMVBO`, `LSFIT`, `VBDIIS`, `LOCANVBO`: private scratch.
- [x] `VBMATR` and `VBHESS`: lazily grown private recursion storage (cap = original limit), no copy-back.
- [x] `RVB`, `STRWEIT`: private scratch, no copy-back.

## Rotation, energy, and Hessian

- [x] `ROTRAN`: overlap, Fock, Hessian, penalty and solver work are local; no reserved slots remain.
- [x] `DMTRAN`, `BASTRN`, `M4TRAN`: private transformation work.
- [x] `TENERGY`, `ONETENE`, `HF2EENE`: private work.
- [x] `HESSTE`: private Fock, one-electron, in-core and disk transformation, integral and effective-Hamiltonian storage.
- [x] `TRAN1E`, `TRANN2E`, `TRANP2E`: callers supply private regions; `TRANP2E` sizes its own staged scratch.
- [x] `MIXGIJ`, `MIXHFK`, `MIXVIR`, `HESSGAB`, `HESSVIR`: receive the private integral array.

## Analysis and removal

- [x] `VBPOPL`: density and transformation work are local; reads `state`.
- [x] `VISUAL`, `PUNCHS`: consume `state`.
- [x] Shared block, reservations and copy-back removed; `$MEMORY` still limits as before.
- [x] Verification (below).

## Verification

- All 61 CTests pass, including `no_preallocation` (a 32 GB `$MEMORY` limit does not reserve memory), `disk_batches`,
  and the two `MAP1200t` convergence jobs.
- All 81 supplied jobs (`TESTINP`, `TESTINP/extra`) match the stored Fortran outputs under
  `compare_outputs.py --strict --tol 1e-6 --etol 1e-8`. Some baselines stop early (missing restart or basis files);
  see the README.
- The whole suite, including the long jobs, passes under AddressSanitizer + UBSan (optimized build) except for one
  artifact: `vbscf_penalty` there shows eight extra `LMO LABELS ARE TRUNCATED` lines because `CVBOLAB` reads
  uninitialized atom indices for undefined initial orbitals. That hazard was already in the code and is untouched.
- The sanitizers found two out-of-range reads of element 0 in the algebrant routines (the old shared block hid
  them); the inputs are now `PaddedArray`s with a zero guard word. The value read is always multiplied by zero.
- Compare numerics with the optimized build: an `-O0` build differs from it at the 1e-12 level and can flip an
  orbital sign in `rotation_enabled`.
