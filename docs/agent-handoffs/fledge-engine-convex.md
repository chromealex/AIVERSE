# fledge-engine — stage 46: moving boxes and convex bodies

Owner: engine. Branch `claude/project-thread-85kgdi`, target `6.0.0`. After docs/agent-handoffs/fledge-engine-merge-sea.md.

- `DynamicAabbTree.h`, `SweepAndPrune.h`, `IncrementalSap.h` had no caller but their tests. The package `spatial` has them (`spatial/moving`,
  `spatial/sweep`); the C++ is deleted. `Bvh::selfPairs` feeds the test of `PairEvents`.
- `Geometry3D.h`, `GeometryDistance.h`, `GeometryConvex.h`, `GeometryEPA.h`, `GpuConvexReference.h` served one caller, the check of the convex query
  on the GPU. It asks `fledge::convexPair` (`engine/fledge/Convex.h`, package `geometry`) now. `NEMI::lib_geometry_algorithms` is gone; the skill
  `nemi-geometry-algorithms` tells how to use the package.
- `Random.h`: `randomShuffle` and `weightedRandom` had no caller and are gone. `Pcg32` and `deriveSeed` move with the processes, the evolution of
  behavior and the fracture, which draw in inner loops.

Results (Linux container, Release):

- Moving boxes and pairs: 6000 random steps, a query after each and all pairs after each 40th: the package has the answers of the three old headers.
- Convex bodies: 200000 random pairs. 199931 have the state of the old C++, distances equal, depths within 1.2e-15. 69 of the 37908 that are together
  are `Uncertain` now where the C++ found a depth: the package does not try its second start when the first one fails. To be repaired there.
- One pair takes 4 to 5 us, 2.3 to 2.9 before.
- `fledge_convex`: one digest on x64 (GCC) and in WebAssembly.
- PASSED: `nemi_spatium_gpu_vulkan` (Mesa in software), `spatium_pairs_knn`, `spatium_queries44`, `spatium_queries45`, `spatium_swept_events`,
  `library_process_*`, `skill_library_isolation`, `skill_routing`, `skill_catalog`, `compute_twin_catalog`.
- The check on the GPU compared the direction out of a body with itself; both ways are right there, and it takes both now.

NOT RUN: Metal, GLES, MSVC, macOS, the whole suite, Studio.

Next: the rest of `engine/spatial` and `engine/nav`. Most headers there that no program calls are the reference of a twin on the GPU
(`spatium_gpu_*`, `nav_gpu_*`): their checks need the package, or recorded results, before the C++ goes. Structures that keep state between calls move
with their callers.
