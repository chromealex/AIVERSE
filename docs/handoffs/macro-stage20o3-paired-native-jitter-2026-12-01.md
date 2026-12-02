# MACRO Stage 20O3 — exact paired native jitter history

Parent: `39624b2aaabd22ff845a95e6094e4d1e32476335`. Branch: `feature/macro-surface-graph-20261201`.

### Stage 20O3 — exact integer native graph history and paired jitter fixture

Both labelled graph routes fetch prior canonical HDR and packed D32/owner with the same bounded integer storage index (including backend Y flip). Route 4 fetches current raw receiver metadata by its native integer slot; current depth is sampled at that texel centre using the existing nearest depth target. Ordinary history sampling is unchanged. The paired plan validates the auxiliary inverse mapping and empty auxiliary owner tag as well as the forward projection, and binds expected route and native height in previously reserved metric lanes. The specialized shader checks the route, native extent and integer index before scheduling a pair; a selected invalid or unscheduled site remains current-only. No new render target, uniform bytes, persistent allocations, or site/program cap.

CPU/source checks cover both phases, wrong current/prior phase, mixed grid, stale auxiliary mapping and exact graph texture fetches. The shared native Metal/Vulkan material fixture adds independent warm/cold real Halton phase views, checks current HDR/D32 and exact route-4 slots, and requires every changed history pixel to pass the independent paired-root oracle and site cap. Positive accumulation, disabled/re-enabled proof rejection and camera cut are mandatory. Native shader compilation, CTest, GPU performance and catalog NOT RUN. The sparse single-source policy remains experimental; nonplanar charts, thin/masked/transmitting surfaces, and LumaWeave remain open.

## API and ownership

- `SurfaceRayPlanarResolveUniforms::metric.zw` records expected full-hit route and native height without ABI growth.
- `makeSurfaceRayPlanarResolvePlan` checks the complete point mapping row pair.
- PRISMA shader generator exposes non-depth integer `FETCH5` / `FETCH6`; graph prior colour and metadata use the same validated storage index.
- Existing PRISMA ownership, 2048-site cap and 4-program cache remain unchanged.

## Changed paths

- `engine/render/Prisma.cpp`
- `engine/render/PrismaMacroReceiverShaders.h`
- `engine/render/MacroSurfaceRayPlanarResolve.h`
- `engine/render/PrismaMacroPlanarResolveShaders.h`
- `tests/render/macro_material.cpp`
- `tests/render/macro_renderer_materials_metal.cpp`
- `docs/macro.md`
- `skills/visuals/aiverse-macro/SKILL.md`
- `docs/features/macro-microgeometry.json`
- `docs/devlog/systems.json`
- `docs/handoffs/macro-stage20o3-paired-native-jitter-2026-12-01.md`

## Verification

Exact source anchors and both JSON documents validated during authoring; no compiler or physical GPU execution. Run macro_material, macro_scene, macro_renderer_materials_metal, macro_renderer_materials_pooled_metal, macro_renderer_materials_vulkan, texture_graph_metal_gpu, texture_graph_vulkan_gpu, skill_catalog and skill_audit. Require real nonzero `PASS production planar graph jitter history` evidence in addition to Stage 20O2. No main merge.

## Next

Native verification and measured GPU scope, then coverage policy and broader chart support. Thin/masked/transmitting surfaces and LumaWeave remain open.
