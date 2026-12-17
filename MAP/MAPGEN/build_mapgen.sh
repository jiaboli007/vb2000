# mapgen64.f is used for generating MAP for 22 electron systems
gfortran -O2 -fallow-argument-mismatch -finit-local-zero -fno-automatic -o mapgen mapgen.f
gfortran -O2 -fallow-argument-mismatch -finit-local-zero -fno-automatic -o mapgen64 mapgen64.f

