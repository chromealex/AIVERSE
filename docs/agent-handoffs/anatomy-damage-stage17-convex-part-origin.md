# Convex parts of a shard lie where the shard is

Branch `fix/convex_parts_half_voxel`, base main 62917c929f. The owner asked for the fix on a branch of its own and
on 23 Dec 2026 agreed to land it if Mac quick passes.

**Fault.** `computeShardConvexDecomposition` in `engine/geometry/fracture/ShardProperties.h` started its voxel grid half a voxel below
the lower corner of the mesh. Vertices snap to grid corners with `lround`, which rounds a half up, so every hull moved by half a
voxel along each axis. A box from 0 to 1 × 2 × 3 at resolution 8 gave hulls from 0.19 to 3.19 along z.

**Change.** The grid starts at the lower corner of the mesh and has no spare cells. The lower sides are now exact, and so is the
upper side along the longest axis; the other upper sides are at most half a voxel off, as the resolution allows. Nothing in
the engine calls the function yet, only the test. The API is unchanged.

**Test.** `tests/libraries/mesh_fracture_tests.cpp` compares the bounds of the parts with those of the mesh for two boxes and the L-shaped mesh at
resolutions 8, 12, 16 and 32. It fails with the old header.

**Run** (arm64 Mac, Apple clang, this one test built on its own): passes at `-O2`, and under AddressSanitizer and UBSan.

**Mac quick** on 8cde28d6cb, whose base is main 62917c929f: 1,080 passed, 0 failed, 7 skipped by the tests themselves, in one run.
Record: `docs/evidence/anatomy-damage-convex-part-origin-mac-quick-8cde28d6.json`.

**NOT RUN.** Windows and Linux. `check_feature.py --ready` does not pass for `anatomy-damage` for the reasons given in the stage 16
handoff; the owner allowed this landing without it as well.
