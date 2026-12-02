# Engine header ownership migration

Implementation commit 0dffac440 moves 35 public headers. The complete old and new paths are in docs/features/engine-layer-ownership.json. Consumers now include the corresponding engine path. Existing namespaces, declarations and component types are preserved.

Local verification on macOS ran python3 tools/layers/check_layers.py (zero edges), python3 tools/libraries/catalog.py check (162 entries), python3 tools/skills/catalog.py check (309 skills), and python3 tools/skills/audit.py --strict (zero errors and warnings). Build and combined-tree CTest acceptance are pending.

The maintainer approved include-migration and consumer validation for the one include changed in WorldProcessesNativeModule.h. Its existing full feature manifest retains its outstanding GPU and multi-plant measurements. The policy checker will still flag that legacy manifest when comparing this branch to main.

GitHub CI on b78125f4b passed the layer job. Its public-header consumer identified an undeclared fxNormalize in SurfaceGravitySupport.h. Commit edc92bd05 includes the fixed math declaration directly. The CrowdGameCoreSurface.h standalone translation unit then compiled with Apple Clang and warnings as errors.

Apple Clang accepted 35/35 independent header translation units with C++20, -Wall -Wextra -Werror -pedantic, the repository root and Box3D includes. Seven macOS CTests passed: inspector, authoring, map hydration, linked world processes, cross-genre locomotion, policy mechanics and voxel library. The voxel-world package pin and verify commands also passed in a fresh project; its lock includes engine/systems/voxel/VoxelTypes.h through the new root-relative path.

Standalone consumer coverage also found missing fixed-point trigonometric declarations in EvolveSurfaceRegions.h. With its direct FixedMath.h dependency, all 76 public world headers compiled independently on Mac.
