// Copyright (C) 2018 Jiabo Li, Brian Duke, and Roy McWeeny
//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License
// along with this program.  If not, see <https://www.gnu.org/licenses/>.

// Interface between the VB code and the package that evaluates Gaussian AO integrals.
//
// The VB code (src/vb, src/scf) only talks to the integral package through this interface.  To replace
// the built-in HONDO-derived package (src/integrals/hondo) by another C/C++ library, implement
// IntegralEngine, register it in createIntegralEngine() (integral_engine.cpp) and select it with the
// environment variable VB2000_INTEGRALS (default "hondo").
//
// Conventions (inherited from the Fortran implementation):
//   * Basis functions are Cartesian Gaussians numbered 1..nbasis, grouped by atom in the same order as in
//     the VB2000 ".source" description file.
//   * Matrices S (overlap) and H (core Hamiltonian) are returned as packed lower triangles,
//     S[i*(i-1)/2 + j] for i >= j (1-based i, j), nbasis*(nbasis+1)/2 elements.
//   * Two-electron integrals (ij|kl) are produced in the "chemists" notation with i>=j, k>=l and
//     ij>=kl, the compound index being ij = i*(i-1)/2 + j.
#pragma once

#include <cstdint>
#include <memory>
#include <string>

namespace vb2000 {

struct MolecularIntegralInfo {
    int64_t natom = 0;               // number of atoms
    int64_t nbasis = 0;              // number of basis functions
    int64_t nelectrons = 0;          // number of electrons of the neutral molecule (sum of nuclear charges)
    double nuclear_repulsion = 0.0;  // nuclear repulsion energy (Hartree)
};

class IntegralEngine {
public:
    virtual ~IntegralEngine() = default;
    virtual const char* name() const = 0;

    // Evaluate (or prepare) all AO integrals for the molecule described by the VB2000 ".source" file.
    virtual MolecularIntegralInfo compute(const std::string& source_file) = 0;

    // Overlap and core Hamiltonian, packed lower triangles (see above); callable any number of times.
    virtual void read1e(double* S, double* H) = 0;

    // All two-electron integrals scattered into G[ij*(ij-1)/2 + kl] (ij >= kl, compound indices as above).
    // G must be large enough for the highest index and zero-initialised for integrals that are skipped.
    virtual void read2e(double* G) = 0;

    // Streaming access to the two-electron integrals: rewind2e() starts a new pass, each call of
    // next2eBlock() returns the number n of integrals in the next block, with (i,j|k,l) = value[m],
    // m = 0..n-1 (1-based orbital indices, not necessarily ordered).  It returns 0 after the last block.
    // The arrays must hold at least maxBlockSize() elements.
    virtual void rewind2e() = 0;
    virtual int64_t next2eBlock(double* value, int64_t* i, int64_t* j, int64_t* k, int64_t* l) = 0;
    virtual int64_t maxBlockSize() const { return 4095; }

    // Called once at the end of the run.
    virtual void finish() {}
};

// The engine used by the VB code; created on first use from the VB2000_INTEGRALS environment variable.
IntegralEngine& integralEngine();
void setIntegralEngine(std::unique_ptr<IntegralEngine> engine);
void releaseIntegralEngine();

// Factory; known names: "hondo" (built-in package, file based), "hondo-cached" (same integrals held in
// memory, see cached_engine.cpp).  Returns nullptr for unknown names.
std::unique_ptr<IntegralEngine> createIntegralEngine(const std::string& name);
std::unique_ptr<IntegralEngine> createHondoEngine();
std::unique_ptr<IntegralEngine> createCachedEngine(std::unique_ptr<IntegralEngine> inner);

}  // namespace vb2000
