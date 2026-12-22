# Windows 11 unit tests

Google Test unit tests for the static `DWP` library on 64-bit Windows. The
tests are the ones in `DigitalWorkprint/test/linux/libDWP-test`, so a change
there affects both platforms.

They need Visual Studio 2022 or later with C++, CMake 3.22 or later, Git and an
internet connection, because CMake downloads Google Test.

Build `DigitalWorkprint/lib/win32/build/msvc17/DwpAccess.sln` first, which
installs the libraries into `MLE_ROOT`. It needs `mle-core-util` and
`mle-core-math` installed there. Then, from the root of the repository:

```
cmake -S DigitalWorkprint/test/win32/libDWP-test -B build/libDWP-test -A x64
cmake --build build/libDWP-test --config Debug
ctest --test-dir build/libDWP-test -C Debug --output-on-failure
```

Use `Release` in place of `Debug` to test the Release libraries.

* The build folder must be on the same drive as the sources. `libdwp` does not
  open a path such as `C:\dir\file.dwp`, so the tests give it paths without the
  drive letter.
* The tests of `DWPChecker` are built if it is in `MLE_ROOT\bin64`.
* The tests that look for memory leaks run in the Debug build only.

## Tests that are left out

Some tests fail on Windows because of defects in the libraries. They are listed
in `CMakeLists.txt`; configure with `-DDWPTEST_KNOWN_FAILURES=ON` to run them.

* The `Cast`, `CastRef` and `File` items are read as unknown items, because
  `mleDwpInit()` does not register them.
* `fuzz-mutate` ends on an unknown item keyword that contains a `%`, such as
  `( Bog%s )`, because `mlFilenameExpand()` in `mle-core-util` passes it to
  `strftime()`.

The GitHub Action *Unit Tests (Windows 11)* runs these tests after the Windows
build of `master` has completed.
