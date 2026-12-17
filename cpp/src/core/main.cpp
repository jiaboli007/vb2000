// Program entry point: initialises the Fortran-style runtime and runs the translated main program.
#include "vb2000_decl.hpp"

int main(int argc, char** argv) {
    f77_init(argc, argv);
    f77_data_init();
    PROGRAM_VB2000();
    f77_finish();
    return 0;
}
