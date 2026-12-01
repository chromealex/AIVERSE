# MACRO Stage 20O2 — production paired planar graph history

Parent: `0eb1cfac49c8835475506e36f0ad678e0f0b7b43`. Branch: `feature/macro-surface-graph-20261201`.

### Stage 20O2 — bounded production PRISMA paired planar reintersection

Separate experimental `AIVERSE_MACRO_SURFACE_RAY_REINTERSECTION_RESOLVE=1` requires the Stage 20O1 chart capture flag at model upload, existing labelled graph/point history and canonical native receiver replay. It upgrades at most one already admitted graph point mapping per view to an immutable graph-specialized PRISMA fragment pipeline. Existing exact-grid, ordinary and other point rows remain unchanged. Current and prior sources must share the exact uploaded chart/program, buffer/range generations and stable receiver identity. The selected point row is checked against its actual previous projection. This is native-resolution 1:1 only; existing native jitter admission may supply route 4, while route 3 stays unjittered.

The graph-specific fragment helper reconstructs both actual raster rays from the selected local projection/inverse matrices, validates an interior 3x3 neighbourhood of one triangle, checks physical footprint and precision, and runs both existing bounded analytic interval searches. It consumes only a previous native texel with the already validated mapped owner and full graph-hit route. The two independent computed roots must agree in unwrapped physical material coordinates, including reconstruction reserves and normal/interval tests. Each computed depth is checked against its OWN actual native D32 within two ULPs. Do not compare prior D32 against projected current D32 as a substitute for reintersection. History weight remains capped at 0.25. Any rejected or unscheduled pixel of the selected source remains current-only rather than falling back to approximate point matching. Other receivers retain their existing history rules.

Budget: at most 2048 candidate sites per view per resolve, selected by deterministic integer raster stride; at most 524288 analytic interval visits per view in the worst case, not measured GPU time. This sparse experimental policy is not full-coverage TAA. At most four immutable graph PSOs per Prisma lifetime (failed variants also occupy slots), with a 512 KiB generated-source cap per specialization and existing GPU-idle shutdown ownership. If compilation/admission fails after selecting a paired row, disable that row instead of silently reusing approximate history. Reuse existing canonical colour/depth/packed metadata textures and pass; the specialized UBO adds 27 vec4 (432 B) within the 4096-byte budget. No additional render target, readback, mesh or history texture in production. Stats count a successfully encoded paired source and an upper bound on scheduled sites, NOT GPU-accepted pixels.

CPU/source assertions cover admission, uniform order, site cap, stale/mismatched rows, disabled-row fallback and independent root-depth shader gates. Native Metal/Vulkan material fixture authors a narrow-perspective warm/cold test using the real production specialization, checks actual HDR/D32 invariance and validates every changed history pixel against the independently reconstructed current/prior native roots and integer site budget. Require nonzero changed pixels and cut rejection. Native jitter production-pair acceptance is still open; the source path reuses its existing certified grid but only the unjittered paired fixture is added here. Compile, native GPU, CTest, catalog and performance measurements NOT RUN.

## API and ownership

- `SurfaceRayPlanarResolvePlan`, `makeSurfaceRayPlanarResolvePlan`, `surfaceRayPlanarResolveStride` / `surfaceRayPlanarResolveSite`, `disableSurfaceRayPlanarResolveRow`.
- `Prisma::macroPlanarReceiverProgram` owns a bounded graph-specialized PSO cache; `macroPlanarReceiverResolveBody` extends only the selected point history row.
- `PrismaStats::macroSurfaceRayReintersectionMappedSources` and `macroSurfaceRayReintersectionSites` report encoded scope/upper bound, not accepted pixels.

## Changed paths

- `engine/render/MacroSurfaceRayPlanarResolve.h`
- `engine/render/PrismaMacroPlanarResolveShaders.h`
- `engine/render/Prisma.cpp`
- `engine/render/Prisma.h`
- `tests/render/macro_material.cpp`
- `tests/render/macro_renderer_materials_metal.cpp`
- `docs/macro.md`
- `skills/visuals/aiverse-macro/SKILL.md`
- `docs/features/macro-microgeometry.json`
- `docs/devlog/systems.json`
- `docs/handoffs/macro-stage20o2-prisma-paired-planar-resolve-2026-12-01.md`

## Verification

Source anchors and JSON structure checked. CPU/native assertions authored, not executed. Run macro_material, macro_scene, macro_renderer_materials_metal, macro_renderer_materials_pooled_metal, macro_renderer_materials_vulkan, texture_graph_metal_gpu, texture_graph_vulkan_gpu, skill_catalog and skill_audit. Require real nonzero `PASS production planar graph history` evidence and actual device shader compilation. No main merge.

## Next

Native verification, paired native-jitter fixture, GPU timing and broader chart/coverage policy. Thin/masked/transmitting surfaces and LumaWeave remain open. No general mesh or full-coverage temporal acceptance claim.
