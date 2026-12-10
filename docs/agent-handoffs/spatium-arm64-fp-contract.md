# SPATIUM arm64 parity fix (FP contraction)

- Commit: b71d2c2d on claude/spatium-arm64-fp-contract-1796923101, base main 5050a77e.
- Path: CMakeLists.txt (aiverse_spatium_migrations_render_tests, aiverse_spatium_lod_obb44_tests get -ffp-contract=off on non-MSVC).
- Cause: Linux arm64 GCC CI (PR 388) failed spatium_migrations_render:149-150 (hybrid SDF BVH export) and spatium_lod_obb44:868 (local fog weight). GCC contracts a*b+c into FMA per inlined call site, so the moved code and its verbatim legacy copy round differently. Production code is unchanged.
- Evidence (x86-64 GCC, -O3): with -mfma the two tests fail (10 and 19 FAIL lines, same lines as arm64 CI); with -mfma -ffp-contract=off both pass. Default build after the change: both pass. spatium_migrations, spatium_migrations_voxel and spatium_path_migration45 pass under -mfma too.
- Not run: real arm64 runner (pending PR CI), Mac quick gate.
- Next: confirm Linux arm64 gcc job on the PR, then squash into main.
- Follow-up 1b3ce948: the PR's "Layer dependencies" job failed on an existing main edge, engine/spatial/GpuConvexQuery.h -> aiverselib GeometryEPA.h (stage 45). gpuConvexReference moved to libraries/include/aiverselib/algorithms/GpuConvexReference.h; GpuConvexQuery.h now includes GpuRadixSort.h directly. Evidence: check_layers.py OK; header-alone compile OK; convex GJK/EPA parity PASS on lavapipe and llvmpipe (18/18 stage-45 PASS lines each).
