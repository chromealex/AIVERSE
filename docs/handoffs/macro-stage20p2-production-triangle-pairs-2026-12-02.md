# MACRO Stage 20P2 — production triangle pair history

Parent: `c0ec6fd29b202b3313abb19792286e5d4cb1ebb4`. Branch: `feature/macro-surface-graph-20261201`.

### Stage 20P2 — production paired reintersection on a complete one/two-face patch

A separate experimental `AIVERSE_MACRO_SURFACE_RAY_TRIANGLE_RESOLVE=1` requires existing labelled point history, native receiver replay, paired resolve and the upload-time triangle certificate. At most one complete triangle patch with one or two faces is selected, before the planar candidates. Larger captured patches (up to 16 faces in the CPU reference) are never truncated. A selected triangle patch uses its own graph PSO, exact forward and auxiliary inverse mapping rows, current/prior local raster matrices, and the original per-face affine charts and smooth normals. If no triangle is eligible, existing planar admission is used. In triangle mode any point row without a selected paired plan is current-only; ordinary and exact-grid rows retain their existing priority. Failure to compile/admit a selected specialization disables its point row. A failed native local resolve cannot fall back to whole-view macro history in triangle mode.

The fragment shader reconstructs each actual ray and tests BOTH face competitors at all nine native sample centres in each frame. Ambiguity, expanded seams, grazing/parallel competitors, poor precision or smooth normal alignment below .995 reject the sample. The same unique face must own both neighbourhoods; re-run both analytic roots, propagate incidence-conditioned reserves, reject displaced UV outside that face, and check both actual D32 depths independently within the existing two-ULP gate. Existing owner, route, integer texel, site schedule and .25 history weight are reused. The two-face path performs at most 36 competitor tests and 18 additional planar-base reconstructions per scheduled site before the existing two 128-visit interval searches; not measured GPU time. No additional pass, texture, history or readback. UBO adds 13 vec4 (208 B) to the single planar variant, total 3408 B; four existing cached PSO slots and 512 KiB source cap remain shared. Fixed/adaptive site cap remains 2048/8192. Dual planar and triangle PSOs are mutually exclusive in this stage. Triangle face count stats are encoded scope, not accepted pixels.

CPU/source tests author complete patch admission, stale auxiliary rejection, refusal to truncate larger patches, UBO layout and shader predicates. The existing folded native Metal/Vulkan fixture now adds a warm/cold production history comparison requiring nonzero independently validated history on BOTH faces, combined site cap, current HDR/D32 parity, and cut rejection. Full compile, native shader/device tests, CTest, catalog and GPU timing NOT RUN. This is bounded piecewise-planar rigid geometry, not arbitrary mesh or continuous curvature support; larger patches, general UV stretch, deformation, cross-face reuse and thin/masked/transmitting receivers remain open.

## API and ownership

- `MacroSurfaceRayTriangleResolve.h`: bounded complete patch admission, `SurfaceRayTriangleResolvePlan`, 208 B extra UBO and field inventory.
- `PrismaMacroTriangleResolveShaders.h`: competitor/normal/edge/independent depth gates and specialization body.
- `Prisma::macroPlanarReceiverProgram(p,second,triangle)`: separate triangle key in existing cache; no dual triangle program.
- `PrismaStats::macroSurfaceRayReintersectionTriangleFaces`: encoded complete patch scope.

## Changed paths

- `engine/render/MacroSurfaceRayTriangleResolve.h`
- `engine/render/PrismaMacroTriangleResolveShaders.h`
- `engine/render/Prisma.h`
- `engine/render/Prisma.cpp`
- `tests/render/macro_material.cpp`
- `tests/render/macro_renderer_materials_metal.cpp`
- `docs/macro.md`
- `skills/visuals/aiverse-macro/SKILL.md`
- `docs/features/macro-microgeometry.json`
- `docs/devlog/systems.json`
- `docs/handoffs/macro-stage20p2-production-triangle-pairs-2026-12-02.md`

## Verification

Source anchors and both JSON documents validated during authoring. Full compile, shader compiler, CPU CTest, native Metal/Vulkan and catalog NOT RUN. Run macro_material, macro_scene, macro_renderer_materials_metal, macro_renderer_materials_pooled_metal, macro_renderer_materials_vulkan, texture_graph_metal_gpu, texture_graph_vulkan_gpu, skill_catalog and skill_audit. Require nonzero `PASS production triangle graph history` for both faces, alongside existing planar/jitter/adaptive/dual fixtures. No main merge.

## Next

Native verification, bounded larger-patch GPU representation and face acceleration, then broader UV metric/deformation and cross-face policy. Thin/masked/transmitting surfaces and LumaWeave remain open.
