# C-only headless module policy

Base `ad25acdc8c`. Registration `f64bb336d5`. Implementation and regression
test `4980a1dadf`. Last overall measurement 31.4% switched, 58.9% written.

## Scope

The root CMake configuration returns from Only.cmake before the full
desktop build declares its module defaults. This previously allowed
NEMI_GAME_WITH_RAID=OFF to configure with an unused-variable warning
and rejected the stock voxel template with its explicit native path.

`apps/headless/fledge/Only.cmake` now enforces the thirteen exclusions
registered through nemi_game_module plus the three explicit checks for
actor systems, voxel systems and user scripts. All are for packaged clients
only. The explicit voxel check now sees the desktop default ON after
validation. Its pinned source check remains active. C-only configuration
does not run native module CMake or compile the packaged client stubs.

## Evidence

On macOS, configured the regular project with NEMI_HEADLESS_ONLY=OFF,
NEMI_BUILD_HEADLESS=ON, NEMI_FLEDGE_HEADLESS=OFF and tests, server and
client disabled. Applied one NEMI_GAME_WITH_* exclusion per configuration,
clearing those options between runs. All 16 returned exit code 1, naming
the option and the packaged client restriction.

`tests/tools/fledge_headless_only.py` discovers those switches from the
root declarations. Ran its exercise function with an isolated directory
and the pinned checkout. The all-enabled case initially reused the
intentionally rejected project fixture. Selecting the known Pulse project
for that case fixed the fixture. The complete matrix passed in 12.43 s,
including each disabled flag, positive defaults, explicit ON, prior
protection tests and the build-time factory check.

Also configured fresh deterministic and float C-only builds with CXX
pointing to an absent executable, the installed voxel_sandbox template,
explicit NEMI_NATIVE_DIR=games/voxel-sandbox/native (absolute at runtime),
portable paths and AUTO. Both passed nemi_headless_factory_check. Neither
cache had a C++ compiler. Both compilation databases listed exactly
program.c, gpu.c, jpeg.c, png.c, stb.c and deflate.c. The new build
directories used 4 MiB total.

No application recompilation or new runtime measurement. The simulation
and runner implementation are unchanged. See [voxel runtime checks](fledge-apps-voxel-headless.md).
Next run the existing fledge_headless_only CTest after integration.
