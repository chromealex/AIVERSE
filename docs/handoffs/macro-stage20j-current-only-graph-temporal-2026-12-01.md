# MACRO Stage 20J — current-only direct graph temporal receivers

Parent: `ab2e69bb1284454d4e4c5bf2eb1091a699106683`. Branch: `feature/macro-surface-graph-20261201`.

### Stage 20J — current-only direct graph temporal integration

Optional `AIVERSE_MACRO_SURFACE_RAY_TEMPORAL=1` or `Renderer3D::setMacroSurfaceRayTemporal(true)` after beginScene, together with the existing graph opt-in. The post owner must explicitly implement the canonical graph history veto (`acceptsMacroSurfaceRayTemporal`); PRISMA does, and its screen-lighting wrapper forwards the veto only when not using its legacy history. Ordinary HDR native CPU-selected rigid source draws/instancing/MDI are eligible. GPU STRATA/portable cuts/ICB, temporal + local tiles, native receiver MRT, captures and incompatible receiver paths do not acquire a graph temporal specialization. A potential supported graph temporal view uses ordinary opaque rendering rather than a native MRT that cannot certify the graph source.

The actual successfully encoded graph route contributes a separate current-only member count to the canonical and rigid temporal stamps. A mode-3 baked draw is NOT a graph draw. Canonical unlabelled history and exclusive rigid reprojection are refused if either previous or current frame contains graph members, including graph-to-baked and baked-to-graph changes. This deliberately does not pretend the view-dependent ray solver, footprint filter, angle or fallback produced the same displaced material point in both frames.

For bounded CPU receiver scenes, the existing native-centre metadata pass now reuses the actual selected command's exact graph source and chart provenance. Before allocating any receiver targets or beginning replay, preflight the aggregate graph index/member cost at the full native extent against the same view budget. On rejection publish no receiver metadata; keep the already rendered HDR/D32. Charge each attempted graph bind independently, without refund. The receiver source table marks actual graph members current-only (never eligible for a mapping in either direction), while a stable ordinary neighbouring receiver may still reuse its own previous colour with existing exact D32/owner validation. A graph receipt is not a new depth or motion ABI. No graph history smoothing, per-grain velocity, geometry morphing, persistent GPU frontier identity or cross-view history borrowing. Existing shader-level physical footprint filtering is unchanged; genuinely seamless transitions across simplified nonidentical meshes and budget/fallback boundaries remain to be implemented.

Authored CPU checks for canonical/rigid veto, current-only per-source mapping in both directions, and one-pass receiver budget preflight; native fixtures for graph camera pan, graph/baked transition, insufficient receiver budget preserving native HDR/D32, and independent ordinary neighbour history. Native build, shader compilation, physical GPU, CTest, Studio and catalog NOT RUN. Both experimental graph and temporal options remain off by default.

## Native API

- `setMacroSurfaceRayTemporal(enabled)`: per-view explicit opt-in reset at beginScene/discard.
- `PostProcess::acceptsMacroSurfaceRayTemporal()`: fail-closed capability for canonical history veto, independent of receiver allocation.
- `TemporalStamp::surfaceGraphMembers`: actual graph member count, not a material flag. `permitTemporalHistory` rejects any pair containing graph members. Rigid identity cannot certify graph motion.
- `TemporalReceiverSource::graphCurrentOnly`: valid only in physical mode 3 with historyEligible=false. Both previous/current lookup and previous projection reject graph members.
- `SurfaceRayRasterBudget::admitTemporalReceivers`: atomic non-consuming graph work preflight. `temporalReceiverBinds` and `temporalReceiverBudgetRejected` are submission/preflight diagnostics.

## Changed paths

- `engine/render/Renderer3D.h`
- `engine/render/Renderer3DModels.cpp`
- `engine/render/Renderer3D.cpp`
- `engine/render/MacroTemporalStamp.h`
- `engine/render/MacroRigidMotion.h`
- `engine/render/MacroTemporalReceivers.h`
- `engine/render/MacroSurfaceRayRasterBudget.h`
- `engine/render/Prisma.h`
- `engine/render/PrismaScreenLighting.h`
- `tests/render/macro_material.cpp`
- `tests/render/macro_scene.cpp`
- `tests/render/macro_renderer_materials_metal.cpp`
- `docs/features/macro-microgeometry.json`
- `docs/devlog/systems.json`
- `docs/macro.md`
- `skills/visuals/aiverse-macro/SKILL.md`
- `docs/handoffs/macro-stage20j-current-only-graph-temporal-2026-12-01.md`

## Verification

Authored CPU and native tests; no execution from this connector. Required focused targets: macro_scene, macro_material, macro_renderer_materials_metal, macro_renderer_materials_pooled_metal, macro_renderer_materials_vulkan, existing macro_renderer_icb_metal. Real device must emit PASS current-only direct graph temporal receivers and transition veto. Do not equate code with hardware acceptance.

## Next

Native acceptance and fixes, graph footprint/fallback temporal parity (previous-view intersection certification), smooth transitions on real simplified metric charts, multiview/selected GPU receiver routes and alpha/thin surfaces, LumaWeave. No main merge until acceptance.
