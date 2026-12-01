# MACRO Stage 20P3 — complete sixteen-face paired history

Parent: `576b21e55f2034bf7a07fe593815f79891f29d13`. Branch: `feature/macro-surface-graph-20261201`.

### Stage 20P3 — complete 3..16-face GPU replay with compact active rows

Additional opt-in `AIVERSE_MACRO_SURFACE_RAY_TRIANGLE_LARGE_RESOLVE=1` extends the existing triangle resolve to complete certified patches of 3..16 faces; the 1/2-face variant stays unchanged. All face charts and original smooth normals fit in a fixed 3856-byte UBO: 13 temporal vec4, 8 active mapping rows (40 vec4), existing 27-vec4 paired prefix, and 161 vec4 for count and sixteen complete faces. Compress the existing mapping inventory without separating a point row from its inverse or dropping ordinary/exact-grid rows. If more than eight active mapping slots are needed, disable the selected large-patch point row and retain the other mappings in the existing full receiver variant. Uncertified/excess point rows remain current-only. A device below the large UBO limit uses the existing 1/2-face admission. No GPU texture/buffer allocation, new pass or readback. A distinct large-graph PSO uses the same bounded four-entry cache and 512 KiB source cap.

The large fragment predicate reconstructs each of the nine native rays once per frame, checking all competing faces with incidence-conditioned uncertainty, expanded-edge, normal and projection gates. The winning base sample is retained for footprint and graph direction, eliminating the extra nine planar-base reconstructions per frame of the two-face algorithm. This is a reduced reconstruction count, not measured speedup or a BVH. Require all nine neighbours and both frames to have the same unique face, independently trace both roots, reject displaced edge crossings, and verify both actual D32 depths. No heuristic skipping of parallel/uncertain competitors. Early veto on ambiguity or incompatible neighbours. Up to 18*faces competitor checks per site. The additional hard ceiling is 294912 competitor tests per view; clamp the fixed/adaptive candidate cap to floor(16384/faces), so a full 16-face patch has at most 1024 sites (512 when governor lowers it). Stats report an encoded conservative test upper bound, not GPU-accepted pixels or measured time.

CPU/source assertions cover complete 16-face metric geometry, packing, active-row compaction and overflow, field order, shader source and cap invariants. Shared Metal/Vulkan fixture uploads a bent 4x2 grid, requires the two-face route to reject it, then verifies production large-patch history against the independent CPU native-root oracle, including nonzero blends beyond face index 1, exact native HDR/D32 and cut rejection. Full engine compile, physical GPU, native shader compiler, CTest, catalog and measured performance NOT RUN. This is a bounded affine, rigid, piecewise-planar patch, not arbitrary triangulated mesh, continuous curvature, cross-face reuse or general UV deformation support.

## API and ownership

- `MacroSurfaceRayTriangleLargeBudget.h`: bounded competitor ceiling, `surfaceRayTriangleLargeSiteCap`, all-or-nothing `compactSurfaceRayTriangleMappings`.
- `MacroSurfaceRayTriangleLargeResolve.h`: exact 16-face UBO packing and named field inventory.
- `PrismaMacroTriangleLargeResolveShaders.h`: shared raster base/footprint, complete competitor verification, independent native depth checks.
- `Prisma::macroPlanarReceiverProgram(p,second,triangle,largeTriangle)` and the existing per-view resolve owner. No new persistent resources.
- `PrismaStats::macroSurfaceRayReintersectionTriangleTestLimit`: conservative encoded competitor bound.

## Changed paths

- `engine/render/MacroSurfaceRayTriangleLargeBudget.h`
- `engine/render/MacroSurfaceRayTriangleLargeResolve.h`
- `engine/render/PrismaMacroTriangleLargeResolveShaders.h`
- `engine/render/MacroSurfaceRayTriangleResolve.h`
- `engine/render/PrismaMacroReceiverShaders.h`
- `engine/render/PrismaMacroPlanarResolveShaders.h`
- `engine/render/Prisma.h`
- `engine/render/Prisma.cpp`
- `tests/render/MacroRendererTestScene.h`
- `tests/render/macro_material.cpp`
- `tests/render/macro_renderer_materials_metal.cpp`
- `docs/macro.md`
- `skills/visuals/aiverse-macro/SKILL.md`
- `docs/features/macro-microgeometry.json`
- `docs/devlog/systems.json`
- `docs/handoffs/macro-stage20p3-large-triangle-pairs-2026-12-02.md`

## Verification

Source anchors and both JSON documents validated during authoring. Engine compile, shader compiler, CTest, physical Metal/Vulkan and catalog NOT RUN. Run macro_material, macro_scene, macro_renderer_materials_metal, macro_renderer_materials_pooled_metal, macro_renderer_materials_vulkan, texture_graph_metal_gpu, texture_graph_vulkan_gpu, skill_catalog and skill_audit. Require nonzero `PASS production large triangle graph history` beyond first two faces, alongside earlier stages. No main merge.

Isolated CPU C++20 verification PASS in the Linux container, using exact committed headers checked by Git blob hashes `06e04bfb0dd46aa5ac4b198f82dd9bc723a31d2b` (scheduler) and `a094d3f6bef85ec216f436c96f7e356d8f31a2fa` (large budget). Compiled with `c++ -std=c++20 -O2 -Wall -Wextra -Werror`. Enumerated 141481 ten-slot synthetic mapping layouts (114848 preserved, 26633 correctly rejected on overflow), including point/inverse adjacency and ordinary/grid rows; separately checked orphan, truncated and occupied auxiliary rejection. Exhaustive 114688 cap/face-count combinations, 631 rotating 96x96 schedule phases: exact counts and 294912-test bound PASS. This exercises the actual standalone policy templates, not full AIVERSE compilation, shader compilation, physical GPU execution or CTest. The authored sixteen-face renderer fixture is still unexecuted.

## Next

Native verification and measured GPU scope, then larger immutable patch storage/acceleration and broader chart metrics. Thin/masked/transmitting receivers, deforming geometry, cross-face reuse and LumaWeave remain open.
