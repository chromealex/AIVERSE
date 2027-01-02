# Headless defaults for actor and voxel packages

Implementation 2521629fde.

Branch `codex/nemi-dec29-port`, starting revision `25ba69f6bb`.
Engine progress is 31.3% switched and 56.0% written at handoff.

`apps/headless/fledge/Default.cmake` adds six names for deterministic
desktop builds. The installed packages fps_training, fps_arena,
fps_tactical, fps_survival and racing declare the actor module.
voxel_sandbox declares voxel and has voxelGame rules. Each installed
manifest names one readable map. I checked the rules and map for
scripts and nativeModules and found none. None has native/CMakeLists.txt.

The [actor comparison](fledge-apps-headless-cmake.md) covered the five
packages with native seed 7, identical saves and both continuations.
The [actor path check](fledge-sim-headless-actor-map.md) covers the
later map override change. The [voxel comparison](fledge-apps-voxel-match.md)
covered seed 1 through tick 200, both replay and save directions,
restore, dump, benchmark rejection and playtest. These comparisons
use the actor and voxel paths of the current standalone CLI. Each
uses its own fixture outside the 32 opening checksum cases.

The CMake branch now selects the standalone runner for 36 canonical
package names in supported fresh deterministic builds with the
compiler configured. Apple universal builds, cross builds, MSVC,
native projects, hot reload, external copies and float retain their
previous defaults. Existing cache values and explicit choices still
win. The native executable remains available for C++ factories,
runtime Lua and actual Lua twin comparisons. The community host
has a separate opt-in and is unchanged.

The old CMake test passed. The new cases failed first for fps_training
on the old selector. After the change,
`cmake -P tests/tools/fledge_headless_default.cmake` passed the GNU,
Clang and AppleClang selection matrix including negative cases. A
temporary CMake script also selected all six installed package paths.
These were configuration checks. No binary builds, runtime comparisons
or CTest reruns in this stage. Next rerun the actor and voxel Python
comparisons against the rebuilt binaries before release.
