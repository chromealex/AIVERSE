# Dedicated voxel server selection

Base `c750d8dcb3`. Implementation `771d377e13`.

The voxel subdirectory previously linked `games/voxel-sandbox/apps/server.cpp`
and `nemi_voxelgame` even after the parent selected standalone networking.
It now uses the existing `voxel-server` builder and
`games/voxel-sandbox/apps/fledge/server.fdg` for that selection. The target
name and `voxel_server` CTest arguments remain unchanged. Other selections
retain the C++ path. The native client, game tests and game host registration
still use the C++ game library.

`apps/headless/fledge/Standalone.cmake` accepts an absolute entry dependency
for games outside apps. The voxel target tracks the transport modules, links
the same three socket support sources as the builder and receives no project
rules or server extensions. The child inherits the parent's settings from
`apps/server/fledge/Programs.cmake`. Keep the standalone include guard scoped
so a function-local community host include cannot suppress this initialization.

## Checks

`python3 -B tests/tools/fledge_voxel_target.py` passed four configurations on
macOS in one build directory. Deterministic OFF selected native, deterministic
ON and eligible AUTO selected Fledge, and float AUTO returned to native.
The fixture uses a version-only compiler stub and the actual parent programs
and voxel subdirectory. It checks generated make dependencies, linkage, CTest
arguments and the function-local include followed by the parent include.
`git diff --check` passed.

This check did not build a server or open sockets. Run the existing
`voxel_server` test with a real pinned checkout and check a native client
against the standalone server before retiring any native dependency.
Last shared progress was 31.3% switched and 58.4% written. This selection
alone removes no counted C++ source.
