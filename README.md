# FreeCADMbD

Assembly Constraints and Multibody Dynamics code.

## ASMT model units

ASMT files, C++ model inputs, expressions and results use coherent SI units.
Use metres for length, kilograms for mass, seconds for time, radians for angles,
newtons for force and newton-metres for torque. For example, convert
90.0 degrees to π/2.0 radians before setting an angle.

Convert external values to SI before constructing or writing a model and
convert results for display in the calling application. The file layout is
unchanged. C++ clients that configured model units must remove those settings,
convert their data and rebuild against the updated headers.

## Scheduled simulation

ASMT kinematic, dynamic and quasi-static runs select solver scales automatically.
Inputs and results remain in SI. See the [run and tolerance contract](docs/MbDNondimensionalization.md)
and [verification results and known limits](docs/MbDVerification.md).
The [ASMT completion report](docs/ASMT-completion-report.md) lists the
working files for 19 cases that previously stopped.
The [ASMT round-trip survey](docs/ASMT-round-trip.md) covers 232 models
and explains when saving preserves simulation results. After editing
simulation inputs, rerun the model to save fresh results.
The [simulation investigation](docs/ASMT-simulation-survey.md) compares
runs before and after reloading and lists the remaining exceptions and
working alternatives.

## Build on Windows with the Microsoft toolchain

1. Install **Visual Studio 2026** or **Build Tools 2026**. In the installer,
   select **Desktop development with C++**, including the **v145 x64 toolset**
   and a **Windows SDK**.
2. Install **CMake 4.2 or newer** and add it to `PATH` so `cmake` and `ctest`
   work in your terminal.
3. Clone or download this repository. Open PowerShell in the **repository root**:
   the folder containing `CMakePresets.json` and the top-level `CMakeLists.txt`.
4. Run these commands in order:

   ```powershell
   cmake --preset windows-vs
   cmake --build --preset windows-vs-debug
   ctest --preset windows-vs-debug
   ```

The first command configures the project, the second builds the library,
executable, and tests, and the third runs the tests. Build output goes into
`build-vs`. The first configuration needs internet access to download GoogleTest.
The project uses C++20; Boost and vcpkg are not required.

To run the standalone executable from the same PowerShell window:

```powershell
& .\build-vs\FreeCADMbDMain\Debug\FreeCADMbDMain.exe
```

For Release, keep the same configure command and use `windows-vs-release`
in the build and test commands. The executable then goes into the `Release`
folder instead of `Debug`.

If configuration reports that `build-vs` uses a different Visual Studio
version, run `cmake --fresh --preset windows-vs`, then build again.

## C++ regression tests

The [GitHub Actions workflow](.github/workflows/cpp-regression.yml) builds
Release on three platforms for pushes and pull requests. For a manual run,
open **Actions → C++ regression tests** and select **Run workflow**.

| Platform | Compiler | Results artifact |
| --- | --- | --- |
| Windows x64 | MSVC | `windows-msvc-release-results` |
| Ubuntu 24.04 x64 | GCC | `linux-x64-release-results` |
| macOS 15 Apple Silicon | Apple Clang or GCC 15 | `macos-arm64-release-results` |

The macOS job checks whether Apple Clang can compile and link both elliptic
integrals required by `ExactPendulum`. If the check fails, the job uses GCC 15
and reports the compiler in the run summary.

Each platform runs the enabled tests serially. A failure on one platform lets
the others finish. GitHub retains each platform's JUnit report and CTest logs
for 14 days, including runs with test failures.

To run the same suite on Linux or macOS with a compatible C++20 compiler,
run these commands from the repository root. To select Homebrew GCC 15 on
macOS, set `export CC=gcc-15 CXX=g++-15` before the first configuration.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DFREECADMBD_BUILD_TESTS=ON -DFREECADMBD_BUILD_EXE=ON
cmake --build build --parallel 2
ctest --test-dir build --parallel 1 --no-tests=error --output-on-failure
```

## Manual ASMT round-trip survey

In GitHub Actions, select **232-model ASMT round-trip survey → Run workflow**.
The [workflow](.github/workflows/asmt-round-trip.yml) runs on Windows, Linux
and macOS only when dispatched manually. Each platform publishes a summary
and a CSV with one row per model. See the [checks and local commands](docs/ASMT-round-trip.md#running-the-survey).

## Use VS Code or Visual Studio

For **VS Code**, install VS Code with its `code` command on `PATH`, plus the
**C/C++** and **CMake Tools** extensions. From the repository root, run:

```powershell
.\VSCodeFreeCADMbD.cmd
```

The launcher opens this repository in VS Code with the Microsoft x64 compiler
environment. Open **Terminal > New Terminal** and use the build and test
commands above. **Ctrl+Shift+B** configures and builds only `FreeCADMbDMain`;
use the full build command above before running tests.

For the **Visual Studio IDE**, configure with the command above, then open
the generated `.sln` or `.slnx` file inside `build-vs`. Select **Debug | x64**
and choose **Build > Build Solution**. To debug the executable, set
`FreeCADMbDMain` as the startup project and press **F5**.

When adding or removing source files, update the corresponding `CMakeLists.txt`,
then configure and build again.

## Notes and documentation

The C++ API supports maintained, frictionless planar curve contact. See
[curve-curve contact](docs/cvcv-contact.md) for setup, solver behavior,
and current limitations.
See [intermittent contact and collision](docs/IntermittentCVCVContact.md)
for separation, recontact, and restitution behavior.

Tests run serially because some write shared temporary output filenames.

Run `FreeCADMbDMain input.asmt output.asmt` to save the original initial
conditions with the calculated time series. Give concurrent runs distinct
output paths. Omitting the output path selects `tempAssembly2.asmt` in the
working directory. Simulations no longer produce `tempAssembly.asmt`.

The destination directory must exist and allow creation of a temporary
subdirectory. The writer replaces the destination only after closing the
completed file. A failed export raises an exception in C++ and returns a
nonzero exit code from the executable.

`ExactPendulum` uses standard elliptic integrals and a local arithmetic-geometric
mean implementation of Jacobi functions, which C++20 does not supply.
Its public interface is unchanged.

The MbD theory is at https://github.com/Ondsel-Development/MbDTheory.

For the GUI version, download `freecad9a.exe` from
https://www.ar-cad.com/freecad/download.html. In the program, open
**Explain > Quick Start** for instructions.
