# Desktop float headless selection

Implementation ed0d50fdfe.

Base efb57ddf0d. Last tracker 31.3% switched and 56.0% written.

The same-architecture comparisons in fledge-clients-headless-float.md
covered the native ActorRunner and the standalone runner for fps_training,
fps_arena, fps_tactical, fps_survival and racing. The test compares
checksums, exact saves and continuation in both directions. Float results
between different CPUs can differ. The existing single-target condition
remains in force.

Enable those five in fresh float builds with the pinned compiler. Keep
voxel and other RTS projects except skirmish on their prior float path.
No change to the 36 deterministic defaults, explicit options or projects
with native factories.

cmake -P tests/tools/fledge_headless_default.cmake first failed on the
actor float expectation, then passed for AppleClang, GNU and Clang,
including custom projects, hot reload, unsupported modes and universal
build exclusions. This stage checked selection only. Repeat the native
cross-load test after rebuilding both programs on the same architecture.
