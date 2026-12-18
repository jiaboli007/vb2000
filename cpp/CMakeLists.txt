cmake_minimum_required(VERSION 3.16)
project(VB2000 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release)
endif()

# The numerical code was translated from Fortran COMMON-block / sequence-association style code.
# -fno-strict-aliasing and -fwrapv keep that behaviour; -ffp-contract=off keeps floating point
# results identical to the reference Fortran build.
set(VB2000_FLAGS -ffp-contract=off)
set(CMAKE_CXX_FLAGS_RELEASE "-O2 -g")

file(GLOB_RECURSE VB2000_SOURCES CONFIGURE_DEPENDS src/*.cpp)

add_executable(vb2000 ${VB2000_SOURCES})
find_package(ZLIB REQUIRED)
find_package(Threads REQUIRED)
target_link_libraries(vb2000 PRIVATE ZLIB::ZLIB Threads::Threads)
# A unity build lets the compiler inline the many tiny Fortran-style helper routines across files, as
# the single-file Fortran build did.  Disable with -DVB2000_UNITY=OFF for faster incremental builds.
option(VB2000_UNITY "Combine sources into unity-build batches" ON)
if(VB2000_UNITY)
  set_target_properties(vb2000 PROPERTIES UNITY_BUILD ON UNITY_BUILD_BATCH_SIZE 12)
endif()
target_include_directories(vb2000 PRIVATE src)
target_compile_options(vb2000 PRIVATE ${VB2000_FLAGS} -w)

# ----------------------------------------------------------------------------- tests
enable_testing()
add_executable(node_plan_test tests/node_plan_test.cpp src/core/task_pool.cpp src/vb/node_plan.cpp)
target_include_directories(node_plan_test PRIVATE src)
target_compile_options(node_plan_test PRIVATE -UNDEBUG)
target_link_libraries(node_plan_test PRIVATE Threads::Threads)
add_test(NAME node_plan COMMAND node_plan_test)
set(VB2000_ROOT "${CMAKE_SOURCE_DIR}/.." CACHE PATH "Directory containing BASET, MAP, VBOLIB and TESTINP")
find_package(Python3 COMPONENTS Interpreter)
if(Python3_FOUND)
  add_test(NAME parallel_nodes
           COMMAND ${Python3_EXECUTABLE} ${CMAKE_SOURCE_DIR}/tests/parallel_nodes_test.py
                   $<TARGET_FILE:vb2000> ${VB2000_ROOT}
                   example01_h2ovb example02_h2ocas example05_c2h2sp example07_c2h210
                   example18_h3bovb extra30_h2bovb extra36_h2triplt extra38_h3cas3
                   extra41_h4casvb extra43_h5scvb)
  set_tests_properties(parallel_nodes PROPERTIES TIMEOUT 1800)
  add_test(NAME gzip_map
           COMMAND ${Python3_EXECUTABLE} ${CMAKE_SOURCE_DIR}/tests/gzip_map_test.py
                   $<TARGET_FILE:vb2000> ${VB2000_ROOT})
  set_tests_properties(gzip_map PROPERTIES TIMEOUT 600)
  add_test(NAME no_preallocation
           COMMAND ${Python3_EXECUTABLE} ${CMAKE_SOURCE_DIR}/tests/memory_limit_test.py
                   $<TARGET_FILE:vb2000> ${VB2000_ROOT})
  set_tests_properties(no_preallocation PROPERTIES TIMEOUT 600)
  add_test(NAME population_density_cube
           COMMAND ${Python3_EXECUTABLE} ${CMAKE_SOURCE_DIR}/tests/density_cube_test.py
                   $<TARGET_FILE:vb2000> ${VB2000_ROOT})
  add_test(NAME orbital_restart
           COMMAND ${Python3_EXECUTABLE} ${CMAKE_SOURCE_DIR}/tests/orbital_restart_test.py
                   $<TARGET_FILE:vb2000> ${VB2000_ROOT})
  set_tests_properties(orbital_restart PROPERTIES TIMEOUT 1200)
  foreach(t lhf_h2 lhf_water lhf_penalty rotation_twice rotation_full disk_batches)
    add_test(NAME ${t}
             COMMAND ${Python3_EXECUTABLE} ${CMAKE_SOURCE_DIR}/tests/scratch_calculations_test.py
                     $<TARGET_FILE:vb2000> ${VB2000_ROOT} ${t})
    set_tests_properties(${t} PROPERTIES TIMEOUT 600)
  endforeach()
  foreach(t extra36_h2triplt extra38_h3cas3)
    add_test(NAME spin_${t}
             COMMAND ${Python3_EXECUTABLE} ${CMAKE_SOURCE_DIR}/tests/spin_scratch_test.py
                     $<TARGET_FILE:vb2000> ${VB2000_ROOT} ${t})
    set_tests_properties(spin_${t} PROPERTIES TIMEOUT 600)
  endforeach()
  add_test(NAME rotation_enabled
           COMMAND bash ${CMAKE_SOURCE_DIR}/tests/rotation_regression.sh $<TARGET_FILE:vb2000>
                   example01_h2ovb ${CMAKE_SOURCE_DIR}/tests/reference)
  add_test(NAME rotation_disabled
           COMMAND bash ${CMAKE_SOURCE_DIR}/tests/rotation_regression.sh $<TARGET_FILE:vb2000>
                   extra28_hfsplit3 ${CMAKE_SOURCE_DIR}/tests/reference_extra)
  add_test(NAME vbscf_diis
           COMMAND bash ${CMAKE_SOURCE_DIR}/tests/rotation_regression.sh $<TARGET_FILE:vb2000>
                   example18_h3bovb ${CMAKE_SOURCE_DIR}/tests/reference)
  add_test(NAME vbscf_diagonalization
           COMMAND bash ${CMAKE_SOURCE_DIR}/tests/rotation_regression.sh $<TARGET_FILE:vb2000>
                   extra37_h3bovb2 ${CMAKE_SOURCE_DIR}/tests/reference_extra)
  add_test(NAME vbscf_penalty
           COMMAND bash ${CMAKE_SOURCE_DIR}/tests/rotation_regression.sh $<TARGET_FILE:vb2000>
                   extra30_h2bovb ${CMAKE_SOURCE_DIR}/tests/reference_extra)
  set_tests_properties(rotation_enabled rotation_disabled vbscf_diis vbscf_diagonalization vbscf_penalty PROPERTIES
                       ENVIRONMENT "VB2000_ROOT=${VB2000_ROOT}" TIMEOUT 600)
  foreach(t example01_h2ovb example02_h2ocas example05_c2h2sp example06_c2h2bn example07_c2h210
            example10_tmm_t example11_tmm_s example13_bzGF14 example17_h2ocub example18_h3bovb
            example20_h2oloc example23_mcsc
            test01_321g test02_321gs test03_631g test04_631gs test05_631gsp test06_631gss
            test07_631gsspp test08_augccd test09_ccpvdz test10_d95 test11_midi test12_sto3g test13_tzvp)
    add_test(NAME ${t}
             COMMAND ${CMAKE_SOURCE_DIR}/tools/run_test.sh $<TARGET_FILE:vb2000> ${t})
    set_tests_properties(${t} PROPERTIES ENVIRONMENT "VB2000_ROOT=${VB2000_ROOT}" TIMEOUT 600)
  endforeach()
  # same jobs with the integrals served from memory through the IntegralEngine interface only
  foreach(t example01_h2ovb example02_h2ocas example19_ohloc example23_mcsc test03_631g test12_sto3g)
    add_test(NAME cached_${t}
             COMMAND ${CMAKE_SOURCE_DIR}/tools/run_test.sh $<TARGET_FILE:vb2000> cached_${t})
    set_tests_properties(cached_${t} PROPERTIES ENVIRONMENT "VB2000_ROOT=${VB2000_ROOT}" TIMEOUT 600)
  endforeach()
  foreach(t example03_h2o86 example04_c6h6v6 example09_c2h614 example12_etOH example14_si4h6 example15_clmecl
            example19_ohloc example21_c6h6sn example22_SCnm test15_h13 example16_react test14_v5z)
    add_test(NAME ${t}
             COMMAND ${CMAKE_SOURCE_DIR}/tools/run_test.sh $<TARGET_FILE:vb2000> ${t})
    set_tests_properties(${t} PROPERTIES ENVIRONMENT "VB2000_ROOT=${VB2000_ROOT}" TIMEOUT 1800 LABELS long)
  endforeach()
  add_test(NAME map_disk_mode
           COMMAND ${Python3_EXECUTABLE} ${CMAKE_SOURCE_DIR}/tests/map_limit_test.py
                   $<TARGET_FILE:vb2000> ${VB2000_ROOT})
  set_tests_properties(map_disk_mode PROPERTIES TIMEOUT 1200 LABELS long)
  # Systems of 16 and 18 electrons (MAP1600t, MAP1800t): about 1 and 3 minutes.
  foreach(t testh16 testh18)
    add_test(NAME electrons_${t}
             COMMAND bash ${CMAKE_SOURCE_DIR}/tests/electrons_regression.sh $<TARGET_FILE:vb2000>
                     ${t} ${CMAKE_SOURCE_DIR}/tests/reference_electrons)
    set_tests_properties(electrons_${t} PROPERTIES
                         ENVIRONMENT "VB2000_ROOT=${VB2000_ROOT}" TIMEOUT 3600 LABELS long)
  endforeach()
  # 20 and 22 electrons need 5 GB and about 42 GB of memory and run for 15 minutes and hours:
  # cmake -DVB2000_HUGE_TESTS=ON to register them (label "huge").
  option(VB2000_HUGE_TESTS "Register the 20 and 22 electron tests" OFF)
  if(VB2000_HUGE_TESTS)
    foreach(t testh20 testh22)
      add_test(NAME electrons_${t}
               COMMAND bash ${CMAKE_SOURCE_DIR}/tests/electrons_regression.sh $<TARGET_FILE:vb2000>
                       ${t} ${CMAKE_SOURCE_DIR}/tests/reference_electrons)
      set_tests_properties(electrons_${t} PROPERTIES
                           ENVIRONMENT "VB2000_ROOT=${VB2000_ROOT}" TIMEOUT 86400 LABELS huge)
    endforeach()
  endif()
  add_test(NAME example08_c2h412
           COMMAND bash ${CMAKE_SOURCE_DIR}/tests/rotation_regression.sh $<TARGET_FILE:vb2000>
                   example08_c2h412 ${CMAKE_SOURCE_DIR}/tests/reference require-convergence)
  add_test(NAME extra14_b2h6vb12
           COMMAND bash ${CMAKE_SOURCE_DIR}/tests/rotation_regression.sh $<TARGET_FILE:vb2000>
                   extra14_b2h6vb12 ${CMAKE_SOURCE_DIR}/tests/reference_extra require-convergence)
  set_tests_properties(example08_c2h412 extra14_b2h6vb12 PROPERTIES
                       ENVIRONMENT "VB2000_ROOT=${VB2000_ROOT}" TIMEOUT 1800 LABELS long)
endif()
