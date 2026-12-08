---
name: aiverse-strata
description: Analyze STRATA virtual geometry assets through AIVERSE MCP, integrate native staging and routing, or verify STRATA LOD, streaming and batching changes.
---

# STRATA

Read `docs/strata.md` for current implementation and verification coverage; numbered stages are historical. Read the latest applicable `docs/agent-handoffs/strata-*.md` before editing. Keep a separate handoff commit after each implementation stage, recording exact SHA and actual checks.

## Asset authoring through MCP

Use the existing AIVERSE editor connection (`tools/mcp/main.cpp`), with a rebuilt editor and server. Discover tools before calling them. Call `strata_capabilities` first: builder availability is a compile-time property, not device capability or GPU acceptance. Open the intended game using `open_game`, then call `strata_model_analyze` with a project-relative model path, for example `{"model":"models/scenery.glb"}`.

Analysis loads real assets and calls the shared model adapter with conservative default options. Inspect eligible primitives, skipped reasons and seam results. Limits are 250000 vertices, 750000 indices and 64 MiB cumulative input reads; external model dependencies must remain inside the project. Decoded asset memory can exceed file size. No persistent archive, scene setting or GPU resource is created. Unsupported assets stay on the legacy route; do not delete them or force opt-ins to hide a rejection.

## Prepare static geometry before play

Save via `geometry_scene_set` or use Static Geometry in Studio (`geometry_strata_set`).
Keep the saved `strata.cooked` folder in the exported content. Ordinary game loads
only read the hierarchy. Re-save after source changes and check the cook records
for missing, stale or rejected entries. Use `AIVERSE_METAL_MESH=off` for an indexed
comparison and `AIVERSE_REQUIRE_MESH=1` in the Metal portable parity fixture to
require real mesh dispatch. Check meshDrawCount() for hardware dispatch and meshletTableDrawCount() for
vertex reuse. For a repeated rigid model, compare `--mode mesh --instancing`
and `--mode lod-hiz --instancing` in `tools/strata/metal-hiz-scene.py`.
Match the camera, resolution, instance capacity and tessellation between legs.
Count mesh dispatches per batch and Hi-Z retests per logical slot. Re-save
archives older than version 3 in the editor to add tables.
Vulkan submits selected STRATA ranges through the indexed path.

## Vulkan verification

Run vulkan_lod_fade with GPU compaction both enabled and disabled. Run
vulkan_two_pass_hiz to verify both LOD slots, depth loss and disocclusion.
Record device and driver.

## Metal two-pass Hi-Z verification

Eligible single-sample Metal main-camera opaque offscreen passes use Hi-Z automatically. Disable with `AIVERSE_GPU_TWO_PASS_HIZ=off` or `AIVERSE_GPU_AUTHORED_DRAWS=off`. Use `Renderer3D::gpuOcclusionRetestSlots()` to confirm indirect slots were submitted for retest. This is a CPU submission count, not a GPU rejection count. Run `strata_metal_two_pass_hiz` with Metal validation and check disocclusion and the one-pixel holes before timing. See `docs/strata.md` for exclusions. Verify both GPU LOD slots on disocclusion. Auxiliary passes retain their own command lists.

## Debug visualisation

To see chunks (selected clusters) and geometry, use `engine/render/StrataDebugView.h` through `GeometryScene::setStrataDebugView` (runtime) and `setStrataDebugGeometryCaptureEnabled` (before load, needed for wireframe/fill). It draws the frontier the portable selector already published; it is not a selection or parity tool. Read the "Debug visualisation" section of `docs/strata.md` for colour modes, route colours, caps and what is not shown.

## Native integration

Use `engine/render/StrataModelAdapter.h`, `engine/render/StrataView.h`, `engine/render/StrataRenderRouting.h` and `engine/render/GeometryScene.h`; reuse existing ownership and fallback paths. STRATA is presentation data, never authoritative ECS state. Do not duplicate genre engines or claim that staging enables rendering. Preserve animated/skinned/morph/material exclusions and source-wide seam checks.

For independent auxiliary camera planning, `PortableSource::prepareResidentViewAlias` reuses the fully resident immutable sidecar with separate host-owned alias metadata. It refuses streaming, compacted and partial sources and does not invalidate the primary capture or publish debug/history state. Keep the source and sidecar alive through consumption; this is not VSM receiver or GPU acceptance. For native submissions seal the alias with `prepareResidentViewPacket` and retain it in `ResidentViewPacketPool`; exact camera/pass/fence identity is checked, and CPU detachment plus actual GPU completion are both required before collection. Drain the pool before source/sidecar retirement. Run `strata_portable` for the CPU isolation and retention contracts. For native Metal ordinary raster/pixel parity and fence retirement, run the existing `aiverse_strata_metal_portable_parity` executable with `AIVERSE_STRATA_AUX_PACKET=1`; require submitted and collected packet counts to agree. This is not a VSM shader test. For the restricted exact-leaf directional receiver, use `Renderer3D::submitCheckedSunVsmResidentPacket` only with a retained pre-upload-certified packet during checked atlas borrowing. Run `sun_vsm_renderer_casters_metal` for actual receiver/fallback pixel parity; coarse or uncertified packets stay on the original-geometry route. GeometryScene exposes explicit `submitCheckedSunVsmResidentReplay` / `finishCheckedSunVsmResidentReplay` for native owner tests. Finish only after every CPU/post/replay consumer and closed encoders. The narrow `detachCompletedSunVsmViewReplay` barrier preserves the primary VSM publication; no further replay of the detached view before `beginScene`. Native multi-camera acceptance remains required.

Before batching or renderer edits read `docs/metal-batching-agent-handoff.md`. Keep experimental flags and GPU parity gates default OFF. CPU hierarchy/seam validation is distinct from backend execution, visual parity and same-scene CPU/GPU A/B/A measurements. Vulkan compile-only success is not GPU execution; unavailable runtime is SKIP, strict device acceptance must fail when unavailable.

For this workspace, place builds, temporary files, caches and evidence on KINGSTON under /Volumes/KINGSTON/AIVERSE-builds. Run focused STRATA CTests and skill catalog/audit checks; run real backend fixtures only where devices are available. Report architecture, backend, skips and NOT RUN coverage explicitly. Do not infer speedups from fewer nodes, commands or copied bytes.

## Metal and Vulkan model LOD chains

For rigid static models with a single material-compatible primitive per level,
test automatic Metal and Vulkan selection against AIVERSE_GPU_ICB_LOD=off. Keep
AIVERSE_GPU_ENCODED_ICB, AIVERSE_GPU_ICB_ADAPTIVE and AIVERSE_BATCH_AUTO
unset. Enable model multi-draw and set Renderer3D::setModelLodFadeWidth(0.15f).
Run the opt-in aiverse_metal_lod_fade test on macOS to check transition
coverage and indirect base-instance decoding. This route selects model LOD
pairs, independent of the STRATA cluster frontier. No global ICB enablement.

For the restricted GameClient benchmark, opt in with `AIVERSE_VSM_FIXED_TERRAIN=1 AIVERSE_VSM_CHECKED_LENS=1 AIVERSE_VSM_CHECKED_LENS_STRATA=1` together with the existing geometry/terrain benchmark and LENS camera configuration. Use fully resident STRATA with `mergeClusters:false` (no compacted-only route). `AIVERSE_LENS_LOG=1` reports `resident_strata_draws`, not a triangle saving. A zero counter is not acceptance. Host compilation and native multi-camera A/B are required before production.

The separate `matchesCoarseReceiver` receipt requires complete pre-upload leaf and bounded parent-index proof plus strictly fewer selected triangles. It does not imply pixel parity or permission to replace original shadow casters. The diagnostic-only `Renderer3D::submitDiagnosticSunVsmCoarseResidentPacket` splits full original caster/auxiliary raster from primary coarse colour using a per-item role. The coarse alias uses conventional receiver shading, never the exact VSM marker. Keep it off automatic host routes until real native fallback, depth, reflection and virtual receiver acceptance; source-only fixtures are NOT RUN.
The split diagnostic uses checked indexed commands and per-pass `ModelRenderStats::sunVsmResidentRaster` triangle/failure counters; no coarse mesh shader shortcut. Native auxiliary fixtures remain NOT RUN.
For the isolated native experiment only, pass `SunVsmCoarseReceiverMode::DiagnosticDirectional` explicitly. This is approximate surface sampling of the checked original atlas, never exact coverage or local VSM permission; conventional remains the default. Inspect separate coarse virtual/conventional draw counters. Native acceptance NOT RUN.
The native auxiliary A/B uses true LDR reflection RTT and spot/far Depth32Float readback (`requestFarSunShadowDepthReadback`, `LightSystem::requestSpotShadowDepthReadback`), not a screen surrogate. Require a current same-fence primary publication, closed encoders and a non-clear baseline. NOT RUN.
Native split diagnostics additionally exercise actual reflection probe bake and planar mirror pass activation, counting original-only indexed submissions and no coarse auxiliary geometry. NOT RUN; these counters are not pixel parity.
GeometryScene checked resident replay accepts explicit per-call `SunVsmResidentSelection` (ExactOnly default, PreferCoarseConventional or PreferCoarseDirectional) with finite positive error up to 64 camera pixels. Uses the existing bounded packet pool and coarse→exact→original refusal chain; inspect `sunVsmResidentReplayStats()` separately from actual renderer counters. Always finish after all CPU consumers and drain completed fences before source reload. No automatic host opt-in; NOT RUN.
For explicit owner backpressure tests, set `GeometryScene::setSunVsmResidentPacketLimit` before pool creation (1..128); live pools cannot be replaced. `poolExhaustedInstances` distinguishes packet capacity and `coarseRefusals` now counts all instances not admitted as coarse when requested. Native deterministic cooked 4-to-2 owner fixture NOT RUN.
For the unverified native fixed-terrain checked LENS experiment only, retain all existing exact flags and add `AIVERSE_VSM_CHECKED_LENS_COARSE_EXPERIMENT=1`, `AIVERSE_VSM_CHECKED_LENS_COARSE=conventional` or `directional`, and optional `AIVERSE_VSM_CHECKED_LENS_COARSE_PIXELS=1|2|4|8|16|32|64` (default 1). Invalid configuration retains exact. Use `AIVERSE_LENS_LOG=1` for actual per-view selection and encoded submission diagnostics. Native acceptance NOT RUN; production off.
Optional `AIVERSE_VSM_CHECKED_LENS_TIMING=1` routes per-view asynchronous timings; ordinary/unmatched and mixed modes are not comparable pure lanes. The standalone `SunVsmResidentCostPolicy` requires independently certified workload identity, native and quality approval and nonoverlapping clean measurement windows. No automatic runtime selection yet; logical records are not GPU memory bytes. Native acceptance NOT RUN.
Timing logs now include captured projection bits and view/epoch configuration, actual encoded triangles, clean admission, detach result, page writes and renderer-owned known allocation lower bounds. Do not equate projection equality with complete workload certification or logical records with VRAM; independent image quality approval still required. NOT RUN.
