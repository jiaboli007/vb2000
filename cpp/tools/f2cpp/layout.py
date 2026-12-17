"""Output file layout: routines are grouped in source order into themed files.

Each entry is (first routine of the group, output path relative to src/, description).  Groups run until
the next breakpoint of the same source file.
"""

VB = [
    ("VB2000", "vb/main_program", "Main program, start-up, geometry alignment"),
    ("VBENGINE", "vb/engine", "Top level VB engine and ALGEBRANT driver"),
    ("DMTRAN", "vb/energy", "Density matrices, energy and Hessian building blocks"),
    ("DVDCON", "vb/optimize", "Orbital optimisation drivers (rigid rotation, group function, CASVB)"),
    ("IOVBINIT", "vb/input", "I/O units, control values, VB input processing and restart"),
    ("FINDNB", "vb/setup", "Bond finding, ionicity and structure set-up"),
    ("READ1E", "vb/aofiles", "AO integral/orbital file access and Hessian helpers"),
    ("VBOPARSER", "vb/vbo_parser", "VB orbital (VBO) parsing, generation and directions"),
    ("VBSCF", "vb/vbscf", "VBSCF and LHF SCF iteration drivers"),
    ("GSYMBO", "vb/structures", "Spin-coupling structure symmetry generation"),
    ("MAPADD", "vb/algebrant", "Algebrant algorithm: map files, Laplace expansion, VB matrices"),
    ("BASLOW", "vb/orbitals", "Orbital orthogonalisation and integral transformations"),
    ("NRDATER", "vb/newton", "Newton-Raphson and linear solvers"),
    ("BASTRN", "vb/basis", "Basis transformations, DIIS"),
    ("LOCAPM", "vb/localization", "Orbital localisation"),
    ("MPRINTX", "vb/print", "Matrix printing"),
    ("CANLMO", "vb/lmo", "Localised molecular orbital labelling and canonicalisation"),
    ("MATSYM", "vb/linalg", "Small linear algebra utilities"),
    ("ABORT0", "vb/errors", "Abort and size checks"),
    ("PRECALC", "vb/keywords", "Input line parsing and keyword handling"),
    ("VBOLGN", "vb/hybrids", "VBO assignment, hybrids and localisation helpers"),
    ("VISUAL", "vb/visual", "Orbital visualisation, cube, GAMESS/Molekel orbital output"),
    ("VBRAND", "vb/utility", "Random numbers, clock, data storage"),
    ("SPDEN", "vb/spin_density", "Spin density"),
    ("DPENALTY1", "vb/penalty", "Penalty functions"),
    ("VBPOPL", "vb/population", "Populations, density cubes, input check"),
]
INTS = [
    ("CALCINT", "integrals/hondo/driver", "Integral driver"),
    ("SECINI", "integrals/hondo/sections", "Sector / direct-access file handling"),
    ("CINIT", "integrals/hondo/setup", "Initialisation and index helpers"),
    ("STVINT", "integrals/hondo/oneelec", "One-electron integrals"),
    ("JANDK", "integrals/hondo/twoelec", "Two-electron integrals"),
    ("START", "integrals/hondo/input", "Input, atom data, symmetry and derivatives"),
]
SO = [
    ("RHND1E", "scf/scf", "Hartree-Fock SCF"),
    ("BASISA", "scf/basis_molden", "Basis set set-up and Molden reader"),
    ("DSCAL", "scf/blas", "BLAS level 1/2/3 subset"),
    ("GIVEIS", "scf/eigen", "Eigenvalue solvers (EISPACK)"),
]
LAYOUTS = {"vb2000.f": VB, "vb2000ints.f": INTS, "vb2000-so.f": SO}


def assign(unit_names_by_file):
    """unit_names_by_file: {srcfile: [unit names in order]} -> {unit name: (path, description)}"""
    out = {}
    for src, names in unit_names_by_file.items():
        lay = LAYOUTS[src]
        points = {n: (p, d) for n, p, d in lay}
        missing = [n for n in points if n not in names]
        if missing:
            raise SystemExit(f"layout breakpoints missing in {src}: {missing}")
        cur = None
        for n in names:
            if n in points:
                cur = points[n]
            out[n] = cur
    return out
