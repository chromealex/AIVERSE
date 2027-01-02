# Default standalone runner in builds with a pinned checkout

Implementation 878e1dfaa8.

Tested on 8a69937aeb, before the separate project snapshot extension.
CMake now chooses the Fledge target on fresh standard desktop builds
with NEMI_FLEDGE_SOURCE, one architecture and a native GCC or Clang
toolchain. The option remains cached. The native branch retains its
game, net, puzzle and actor libraries and project registrars.
Builds with arbitrary native registrations, other project content,
cross toolchains, MSVC and no pinned checkout retain the native default.
Standalone cannot run arbitrary Lua or attest native Lua twin parity.

Checked the selection matrix with cmake -P tests/tools/fledge_headless_default.cmake.
Reconfigured the Debug tree with -UNEMI_FLEDGE_HEADLESS and the pinned
source. Verified NEMI_FLEDGE_HEADLESS:BOOL=ON in the resulting cache and
built nemi_headless. All ten selected CTests passed in 147.60 s, including
the default matrix, standalone CLI, eight RTS projects with native log
digests, playtest, three importers and three voxel checks. This was a
Mac build. Other platforms were covered only by selection tests.

Next enable compiled project rule bindings for CMake. Preserve the native
host until the remaining external consumers have equivalents.
