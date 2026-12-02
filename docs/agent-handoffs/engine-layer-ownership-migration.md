# Engine header ownership migration

Implementation commit 0dffac440 moves 35 public headers. The complete old and new paths are in docs/features/engine-layer-ownership.json. Consumers now include the corresponding engine path. Existing namespaces, declarations and component types are preserved.

Local verification on macOS ran python3 tools/layers/check_layers.py (zero edges), python3 tools/libraries/catalog.py check (162 entries), python3 tools/skills/catalog.py check (309 skills), and python3 tools/skills/audit.py --strict (zero errors and warnings). Build and combined-tree CTest acceptance are pending.

The maintainer approved include-migration and consumer validation for the one include changed in WorldProcessesNativeModule.h. Its existing full feature manifest retains its outstanding GPU and multi-plant measurements. The policy checker will still flag that legacy manifest when comparing this branch to main.

GitHub CI on b78125f4b passed the layer job. Its public-header consumer identified an undeclared fxNormalize in SurfaceGravitySupport.h. Commit edc92bd05 includes the fixed math declaration directly. The CrowdGameCoreSurface.h standalone translation unit then compiled with Apple Clang and warnings as errors.
