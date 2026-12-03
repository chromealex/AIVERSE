# MACRO Stage 20F — native direct graph PSO and bounded raster admission

Parent: `49cb72124bc0a08b9aadba4a3687ae4e86b8e5b3`. Branch: `feature/macro-surface-graph-20261201`.

### Stage 20F — renderer-owned direct Surface Graph PSO and view admission

Opt-in native route: `AIVERSE_MACRO_SURFACE_RAY=1` or `Renderer3D::setMacroSurfaceRay(true, rasterSites)` after beginScene. First ordinary HDR opaque pass on Metal/Vulkan only, with exact current colour/depth extent, rigid single-instance full source CPU range and existing mode-3 admission. The original screen-selected baked/base PSO and validated chart remain available before attempting the source-specialized PSO. Physical feature/projected-scale check and fragment footprint filter limit the direct route; the direct-only mask can admit mode 3 when the procedural feature is potentially visible even if the original baked chart mask omitted it. On failure the original screen-selected mode and resources are unchanged. Checked native binding is mandatory for the single-sample PSO; reported multisampled resources are excluded. Alpha/mask/transmission, instancing/MDI, GPU-selected LOD/STRATA/ICB, alternate/coarse ranges, G-buffer/capture/temporal/Luma receiver paths retain the previous route. No new mesh, texture slot, uniform ABI, depth attachment, graph or ECS owner. This is a conservative experimental route, default off; not general MACRO3/volumetric SDF or universal receiver parity.

Renderer-owned source cache uses canonical immutable entries as the additional ModelShaderKey field. Existing shader/PSO caches and fenced retirement own native handles; at most 32 graph-specific native pipeline variants (including failed variants) per program generation, existing 16/512 KiB source cap. No async warmup/automatic native compilation for incompatible permutations. On source cache, shader/pipeline creation or checked binding failure use the already valid baked route, retaining diagnostics as counters. A failed checked draw is reported and blocks composition; no guessed duplicate draw or completion claim.

Before attempting a direct PSO or a direct local replay, charge viewport/raster width*height times original selected triangle count, no refund on failed attempt. 8 Mi default, 32 Mi hard cap raster sites and 64 draw attempts per view; each ray separately has the Stage 20D bounded interval work. This is a conservative accounting estimate of candidate raster sites, not a measured GPU time, GPU invocation count, MSAA support proof or a GPU timer. Native graph source draw is checked; only actual encoded direct commands carry the material binding plus exact canonical source receipt. Local native-centre/candidate replay forces that receipt, base remains ordinary. Missing/stale receipt, failed compilation/bind or insufficient replay budget aborts the scratch transaction rather than substituting baked depth for an already direct native draw. Temporal histories remain baked until matched receiver acceptance.

Authored CPU budget/overflow/variant regressions and matched production Renderer3D HDR/D32 acceptance (8x8 baked chart vs direct grains, depth/colour, local receipt and budget fallback) in the shared Metal/Vulkan material fixture. Corrected Stage 20E test shader namespace. No native build, CTest, shader compiler, physical GPU, Studio or catalog run. Default-off status stays until real-device acceptance.

## Native API

- `setMacroSurfaceRay(enabled, rasterSites)` is per-view; beginScene resets the default from the environment, discard clears the setting. The optional route must not be changed during rendering.
- `macroSurfaceRayStats()` exposes charged sites, attempted draws, budget rejection, PSO/bind fallbacks, checked draw failures, encoded main direct draws and checked replay binds. No completion or measured pixel coverage is implied.
- `SelectedOpaqueCommand::surfaceRay` and `surfaceRaySource` must be both present or both absent and only describe a single checked direct mode-3 CPU draw; native centre/candidate reuse the identical source.
- `SurfaceRayRasterBudget::charge(w,h,indexCount)` refuses zero/malformed or out-of-budget draws without changing the remaining counters.

## Changes

- `engine/render/Renderer3D.h`
- `engine/render/Renderer3DModels.cpp`
- `engine/render/Renderer3D.cpp`
- `engine/render/MacroSelectedCommands.h`
- `engine/render/MacroSurfaceRayRasterBudget.h`
- `tests/render/macro_material.cpp`
- `tests/render/macro_renderer_materials_metal.cpp`
- `docs/features/macro-microgeometry.json`
- `docs/devlog/systems.json`
- `docs/macro.md`
- `skills/visuals/aiverse-macro/SKILL.md`
- `docs/handoffs/macro-stage20f-native-ray-pso-2026-12-01.md`

## Verification

Authored CPU/source tests (`macro_material` / `aiverse_macro_material_tests`) and real HDR/D32 fixture in `aiverse_macro_renderer_materials_metal` and its Vulkan counterpart. The physical result must show PASS direct surface graph HDR/D32, a nonzero checked native draw count and matched baked fallback. No native build, CTest, physical GPU, shader compilation, Studio or catalog execution from this connector. Existing Stage 20D compute acceptance remains unexecuted.

## Next

Run focused native builds and fix any compiler/driver failures before widening the route. Add actual multi-view, temporal and receiver HDR/D32 parity, GPU-time-based work tuning, stable transitions and selected STRATA/GPU/ICB identities. Extend alpha/thin surfaces and LumaWeave only after receiver parity. Do not merge main without acceptance.
