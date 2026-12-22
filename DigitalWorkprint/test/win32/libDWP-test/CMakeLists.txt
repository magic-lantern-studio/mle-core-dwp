# COPYRIGHT_BEGIN
#
# The MIT License (MIT)
#
# Copyright (c) 2026 Wizzer Works
#
# Permission is hereby granted, free of charge, to any person obtaining a copy
# of this software and associated documentation files (the "Software"), to deal
# in the Software without restriction, including without limitation the rights
# to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
# copies of the Software, and to permit persons to whom the Software is
# furnished to do so, subject to the following conditions:
#
# The above copyright notice and this permission notice shall be included in all
# copies or substantial portions of the Software.
#
# THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
# IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
# FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
# AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
# LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
# OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
# SOFTWARE.
#
#  For information concerning this header file, contact Mark S. Millard,
#  of Wizzer Works at msm@wizzerworks.com.
#
#  More information concerning Wizzer Works may be found at
#
#      http://www.wizzerworks.com
#
# COPYRIGHT_END

# Unit tests of libdwp for Windows 11, built with Visual Studio 2022 or later.
# The tests are the ones in ../../linux/libDWP-test. See README.md for how to
# build and run them.

cmake_minimum_required(VERSION 3.22 FATAL_ERROR)

project(libDWP-test VERSION 1.0.0 LANGUAGES CXX)

if (NOT WIN32 OR NOT MSVC)
  message(FATAL_ERROR
    "This build is for Windows. The Linux build is in ../../linux/libDWP-test.")
endif()
if (NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
  message(FATAL_ERROR "libdwp is built for x64. Configure with -A x64.")
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CONFIGURATION_TYPES Debug Release CACHE STRING "" FORCE)

# The static libraries link the C runtime statically. The tests must use the
# same one.
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

# The tests run against the static libraries that the Debug and Release
# configurations install into MLE_ROOT\lib64\tools. Debug libraries end in "d".
set(MLE_ROOT "$ENV{MLE_ROOT}" CACHE PATH "The Magic Lantern installation to test")
file(TO_CMAKE_PATH "${MLE_ROOT}" root)
set(MLE_LIB_DIR ${root}/lib64/tools)
if (NOT EXISTS ${MLE_LIB_DIR}/DWP.lib AND NOT EXISTS ${MLE_LIB_DIR}/DWPd.lib)
  message(FATAL_ERROR
    "Could not find libdwp in '${MLE_LIB_DIR}'. Set MLE_ROOT, and build "
    "DigitalWorkprint/lib/win32/build/msvc17/DwpAccess.sln first.")
endif()
message(STATUS "Using libdwp in ${MLE_LIB_DIR}")

set(MLE_LIBRARIES "")
foreach(lib DWP DWPModel DWPType DWPBase mlmath mlutil)
  list(APPEND MLE_LIBRARIES ${MLE_LIB_DIR}/${lib}$<$<CONFIG:Debug>:d>.lib)
endforeach()

include(FetchContent)
set(gtest_force_shared_crt OFF CACHE BOOL "" FORCE)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
set(BUILD_GMOCK ON CACHE BOOL "" FORCE)
FetchContent_Declare(googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG v1.17.0
  GIT_SHALLOW ON)
FetchContent_MakeAvailable(googletest)

# Tests that fail on Windows because of defects in the libraries, and not in the
# tests. They are left out unless DWPTEST_KNOWN_FAILURES is ON; remove them
# from this list as the defects are fixed.
#
# Cast, CastRef and File: mleDwpInit() does not register these items. On Linux
# they are found by name in libdwp.so, which a static Windows library cannot do.
#
# fuzz-mutate (below): an unknown item keyword with a "%" in it, such as
# "( Bog%s )", ends the process. mlFilenameExpand() in mle-core-util passes it
# to strftime().
option(DWPTEST_KNOWN_FAILURES "Also run the tests that are known to fail" OFF)
set(KNOWN_FAILURES
  "Items/*.*/Cast"
  "Items/*.*/CastRef"
  ItemCompatibilityTest.OlderWorkprintsStillLoad
  FuzzFindingTest.FileItemThatCannotBeOpenedIsAnError)

set(TEST_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../../linux/libDWP-test)
cmake_path(NORMAL_PATH TEST_DIR)

# libdwp only treats a path that starts with "/" as absolute, so the tests are
# given their directories without the drive letter. The build tree therefore
# has to be on the same drive as the sources.
string(REGEX REPLACE "^[A-Za-z]:" "" TEST_DIR_NO_DRIVE "${TEST_DIR}")
string(SUBSTRING "${TEST_DIR}" 0 2 source_drive)
string(SUBSTRING "${CMAKE_CURRENT_BINARY_DIR}" 0 2 build_drive)
string(TOLOWER "${source_drive}" source_drive)
string(TOLOWER "${build_drive}" build_drive)
if (NOT source_drive STREQUAL build_drive)
  message(FATAL_ERROR "The build folder must be on the same drive as the sources.")
endif()

# The files that the tests write go in the build tree.
set(TMP_DIR ${CMAKE_CURRENT_BINARY_DIR}/tmp)
file(MAKE_DIRECTORY ${TMP_DIR})
string(REGEX REPLACE "^[A-Za-z]:" "" TMP_DIR_NO_DRIVE "${TMP_DIR}")

# MLE_DEBUG must match the libdwp build because it changes the layout of some
# of its classes.
add_compile_definitions(
  ML_MATH_DEBUG=0
  ML_FIXED_POINT=0
  ML_CDECL
  MLE_NOT_UTIL_DLL
  MLE_NOT_MATH_DLL
  MLE_NOT_DWP_DLL
  MLE_REHEARSAL
  $<$<CONFIG:Debug>:MLE_DEBUG>)

add_compile_options(/utf-8)

include_directories(
  compat
  ${TEST_DIR}/include
  ${root}/include)

# The test runner. On Linux the tests are in a shared library, libdwptest; here
# they are compiled into the program.
add_executable(exampleProgram
  ${TEST_DIR}/exampleProgram/exampleProgram.cxx
  ${TEST_DIR}/libdwptest/libdwptest.cxx
  ${TEST_DIR}/libdwptest/testString.cxx
  ${TEST_DIR}/libdwptest/testInt.cxx
  ${TEST_DIR}/libdwptest/testFloat.cxx
  ${TEST_DIR}/libdwptest/testMlVector2.cxx
  ${TEST_DIR}/libdwptest/testMlVector3.cxx
  ${TEST_DIR}/libdwptest/testMlVector4.cxx
  ${TEST_DIR}/libdwptest/testFloatArray.cxx
  ${TEST_DIR}/libdwptest/testWorkprint.cxx
  ${TEST_DIR}/libdwptest/testDatatypes.cxx
  ${TEST_DIR}/libdwptest/testItems.cxx
  ${TEST_DIR}/libdwptest/testFuzzFindings.cxx
  ${TEST_DIR}/libdwptest/testBase.cxx
  ${TEST_DIR}/libdwptest/testRoundTrip.cxx
  ${TEST_DIR}/libdwptest/testChecker.cxx
  compat/testSupportWin32.cxx)
target_compile_definitions(exampleProgram PRIVATE
  DWPTEST_WORKPRINT_DIR="${TEST_DIR_NO_DRIVE}/workprints"
  DWPTEST_TMP_DIR="${TMP_DIR_NO_DRIVE}"
  DWPTEST_TIMEOUT_COMMAND="")
target_compile_options(exampleProgram PRIVATE /bigobj)
target_link_libraries(exampleProgram ${MLE_LIBRARIES} psapi GTest::gtest GTest::gmock)

# The DwpChecker command line tool is tested if it is installed in MLE_ROOT.
find_program(DWPCHECKER_TOOL
  NAMES DWPChecker
  HINTS ${root}/bin64
  NO_DEFAULT_PATH)
if (DWPCHECKER_TOOL)
  message(STATUS "Using ${DWPCHECKER_TOOL}")
  target_compile_definitions(exampleProgram PRIVATE
    DWPTEST_CHECKER_TOOL="\\"${DWPCHECKER_TOOL}\\"")
else()
  message(STATUS "DWPChecker not found in ${root}/bin64; its tests are not built")
endif()

# The fuzz target for the workprint reader, built with the driver that replays
# and mutates the test workprints.
add_executable(fuzzDwpInput
  ${TEST_DIR}/fuzz/fuzzDwpInput.cxx
  ${TEST_DIR}/fuzz/standaloneDriver.cxx
  compat/testSupportWin32.cxx)
target_link_libraries(fuzzDwpInput ${MLE_LIBRARIES} psapi)

enable_testing()
file(GLOB_RECURSE FUZZ_SEEDS
  ${TEST_DIR}/workprints/*.dwp
  ${TEST_DIR}/workprints/*.wpf)
list(SORT FUZZ_SEEDS)
add_test(NAME fuzz-replay COMMAND fuzzDwpInput ${FUZZ_SEEDS})
if (DWPTEST_KNOWN_FAILURES)
  add_test(NAME fuzz-mutate COMMAND fuzzDwpInput -mutate=20000 -seed=1 ${FUZZ_SEEDS})
endif()

# Register each test with ctest, so a failure is reported for the test that
# failed and tests can be selected with "ctest -R".
include(GoogleTest)
if (DWPTEST_KNOWN_FAILURES)
  set(filter "*")
else()
  list(JOIN KNOWN_FAILURES ":" filter)
  set(filter "-${filter}")
endif()
gtest_discover_tests(exampleProgram
  WORKING_DIRECTORY ${TEST_DIR}
  PROPERTIES TIMEOUT 60
  DISCOVERY_TIMEOUT 30
  TEST_FILTER "${filter}")
