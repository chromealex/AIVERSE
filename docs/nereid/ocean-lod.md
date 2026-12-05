# NEREID open sea over large worlds: patch coverage and LOD rings (2026-11-22)

Applies to `shape: "infinite"` NEREID surfaces (`kind: "ocean"`). Presentation only:
no ECS, save, checksum or sampling change.

## What was wrong (found by analysis, now covered by a test)

The infinite ocean is one square patch, re-uploaded when the camera crosses a
`oceanPatchRadius` (r) cell. The patch was centred on the cell *anchor*
`floor(camera/r)*r`, so it covered `[anchor-r, anchor+r]` while the camera can be
anywhere in `[anchor, anchor+r)`. Just before the next cell switch the far edge
of the sea was **0 m** in front of the camera (default r = 256: the sea ended at
the camera, then jumped 256 m on the switch). The patch is now centred on its
cell (`anchor + r/2`): at least r/2 of water in every direction, same cell key,
same upload frequency. `ecs_nereid_ocean_lod_test` asserts the r/2 margin at
eight camera positions including 0.01 m before a switch.

The default r = 256 m also means a several-km map sees open sea only ~128-384 m
around the camera; from altitude it disappears entirely (measured below).

## LOD rings (`"oceanLod": "rings"`)

```json
{"id": 1, "kind": "ocean", "shape": "infinite", "surfaceY": 0, "bottomY": -200,
 "oceanLod": "rings", "oceanPatchRadius": 6000, "oceanInnerCell": 4, "oceanInnerCells": 16,
 "lod": "medium", "rippleTileGrid": 4}
```

- An inner square of `2*oceanInnerCells` cells of `oceanInnerCell` m (0 = by `lod`:
  near 2, medium 4, far 8) is surrounded by square rings whose cell size doubles
  until the half extent reaches `oceanPatchRadius` (at most 16 levels).
- Ring seams are stitched: a coarse cell touching the finer level gets the finer
  midpoint and is fanned into three triangles; all vertices sit on one integer
  lattice and are shared, so there are no cracks or T-junctions (the test checks
  that every interior edge is shared by exactly two up-facing triangles and that
  the area equals the covered square).
- The centre snaps to `oceanInnerCell*oceanInnerCells/2` (32 m by default), so the
  camera is always within 16 m of the centre of the 128 m fine square, and a
  rebuild is one async CPU job + one upload per 32 m of travel. Vertices are
  relative to the snapped centre in double precision (exact 1e8 m from origin).
- `rippleTileGrid > 1` splits the inner square into N x N draw ranges (ripple and
  wind packets stay local to the camera) plus four disjoint strips per outer
  ring. The strips share the original whole-ring ripple, wind and fallback
  current sample; their exact indexed geometry bounds are tested independently
  per camera. `1` retains the original single draw. For N=4, L=8 there are
  44 submitted ranges (16 + 4*7) before culling, compared with the historical
  23 in the measurements below. Sectorization does not change vertex/triangle
  counts or LOD stitching. Native GPU parity and performance are pending.
- The flow field of the sea covers the ring extent (bounded 256 x 256 texels).
- Default stays `"patch"`; nothing changes for existing scenes except the
  coverage fix above. Invalid ring settings or more than `maxVertices` fail closed.

Cost: `2*(2k)^2 + (L-1)*(6k^2+4k)` triangles for k = `oceanInnerCells`, L levels:
k = 16, 6 km -> 13 248 triangles / 6 689 vertices, independent of world size.
k = 8 halves the fine square and gives 3 840 triangles for the same extent.

## Measured (Metal, renderbench, `tests/render/verify_nereid_ocean_lod.py`)

Fixture: open sea at y = 0, cameras ~3.9 km from the origin, far plane 12 km,
960x540, profile `low`, frozen time, 30 samples x 3 runs.

| camera | variant | water tris | water draws | ocean in 5.5 km region | to horizon |
|---|---|---|---|---|---|
| low (6 m), 0.5 m before a 256 m cell switch | patch 256 (default) | 8 | 1 | 0.92 | 0.93 |
| | patch 6000, 8x8 tiles, near | 2 048 | 64 | 1.00 | 1.00 |
| | rings 6000 | 13 248 | 23 | 1.00 | 1.00 |
| high (400 m) | patch 256 | 8 | 1 | **0.00** | 0.00 |
| | patch 6000 tiled | 2 048 | 64 | 1.00 | 0.94 |
| | rings 6000 | 13 248 | 23 | 1.00 | 0.96 |
| grazing (30 m, 5 km) | patch 256 | 8 | 1 | 0.74 | 0.74 |
| | patch 6000 tiled | 2 048 | 64 | 1.00 | 1.00 |
| | rings 6000 | 13 248 | 23 | 1.00 | 1.00 |

"Coverage" = share of sampled pixels below the projected 5.5 km point (or the
true horizon) that differ from a no-water render. Any finite sea leaves a thin
sliver below the true horizon from altitude (0.94-0.96 at 400 m).

Ring rebuild popping: moving 0.4 m across a 32 m snap boundary changed the image
by mean 0.388/255, moving 0.4 m inside one cell by 0.379/255 - no visible pop.

Frame time: whole-frame CPU median 0.17-0.23 ms for every water variant. In the
first (quiet) run the GPU median was 0.05-0.19 ms with water vs 0.03-0.09 ms
without, for all three variants alike; the second run shared the GPU with other
work (2-6 ms spikes even without water). No variant is measurably faster on the
GPU here; the wins are coverage, fewer draws than an equally large tiled patch
(23 vs 64) and camera-local ripple tiles. The additional camera checks below cover underwater views and editor terrain.

### Underwater views and shorelines

The native test places three vertical panels across the waterline. At depths
of 0.35 m and 4 m the panels remain visible and lose contrast with depth.
The effect clears above the surface and below the 200 m bottom. Moving 0.4 m
across a ring boundary underwater changed the image by 0.34 out of 255 on
average in the Metal test.

Run `python3 tests/render/verify_nereid_studio_shore.py <studio-executable> <output>`
on macOS to compare the same terraced coast with and without the ocean.
In two 1280 × 800 Studio captures the water reached the shore without gaps
on all 520 sampled rows. The rightmost quarter of the image, entirely above
water, matched pixel for pixel. This checks one stepped terrain profile.

### Android rendering

On Galaxy A05s (OpenGL ES, 1200 × 540), the same camera viewed a valley with
a river. An infinite ocean at elevation 2 m covered the valley floor while
the roofs remained visible. The control omitted only the ocean. Both scenes
used the same native library and application code. With captures deferred
until after four five-second intervals, the last three intervals measured
56.5, 56.3 and 56.0 fps without the ocean and 14.0, 13.9 and 14.0 fps with it.
This measures the cost of enabling the entire ocean pass in this scene.
It does not isolate the cost of the rings from shading and scene capture.

The updated OpenGL ES shader keeps the six wave trains in the same order.
It uses constant indices and omits terrain and reflection ray tracing when
the selected shadow quality already disables both. Refraction still samples
opaque colour and depth. On the same phone the last three five-second windows
of two runs measured 15.2, 15.3, 15.2 and 14.9, 14.9, 14.9 fps. These figures
exclude loading and shader preparation. At fixed times, 48 RGBA8 comparisons
with the previous shader and 48 with the full shader matched exactly.

## Files

`engine/world/nereid/NereidWaterSurfaceMesh.h` (ring mesh and policy),
`engine/render/NereidSurfaceResident.h` (keys, cell-centred patch),
`engine/world/NereidWaterScene.h` (basis, flow bounds, `drawStats()`),
`engine/world/NereidWaterManifest.h` (`oceanLod`, `oceanInnerCell(s)`),
`apps/renderbench/Bench.h` (`nereidWater*` per-frame counters), editor `geometry_stats`
(`nereidWaterDraws/Triangles`), tests `ecs_nereid_ocean_lod_test`,
`tests/fixtures/nereid/ocean-large-world.json`, `tests/render/verify_nereid_ocean_lod.py`.

### Adjacent visible range batching

Consecutive visible ranges with identical material and resource state may share an indexed draw after per-view rejection. Culled gaps are never filled. Source-range counts and encoded draw/triangle counts are separate. Renderbench `--nereid-no-range-batching` disables only this optimization; `--range-batching-ab` in the verification script compares fixed-time pixels and counters. GPU validation and performance measurements are pending.

### Experimental GLES screen-space wave LOD

`AIVERSE_NEREID_WAVE_LOD=1` at renderer startup requests an experimental low-shadow GLES program. Only tiled ring packets with exact range bounds receive its marker. It uses the unadvected world-XZ derivatives to estimate metres per pixel, smoothly enables filtering from 24 to 64 m distance, and attenuates the six existing wave bands at 0.7–2.4 radians/pixel. Fine procedural noise fades separately at 0.35–1.1 m/pixel. Near/unmarked water uses the full gradient; the default program, Metal and planetary water stay unchanged. Macro color patches, advection phases, wakes, optics and foam stay on the original path, though different distant normals can change reflected/refracted pixels. The footprint is approximate for strongly warped currents. The standalone GLES fixture accepts `--wave-lod` and `--wave-lod-profile`; review distant captures and timing before enabling by default. No device performance claim.

### Automatic GPU-tier selection policy

Unset `AIVERSE_NEREID_WAVE_LOD` (or `auto`) selects the candidate only for an accepted weak GLES GPU via `NereidWaveLodPolicy.h`. The approval table is intentionally empty: no final-scene physical device acceptance of this shader revision exists yet. `1`/`on` and `0`/`off` force diagnostic A/B modes; invalid values fail closed. Force-on never overrides non-GLES or the existing read-only inspection shader, and actual rendering remains conditional on the mobile Low quality path. Startup compilation failure falls back to the full shader. Renderbench reports mode, requested, reason, status and active eligibility independently. Promotion requires measured native evidence, not just a GPU name or an old benchmark.

### Lite mobile water program (GLES Low, exact)

On OpenGL ES with Low shadows, `Renderer3D` builds a second program next to the mobile NEREID program: the same `kLitFS` source with `AIVERSE_NEREID_MOBILE_LITE` and the same wave/optics LOD defines. It leaves out the branches an open-water packet never takes: the local flow texture, whitewater, cascade streaks, contact-wake depth probes, interior volumes and the Studio visualizer. Its ripple loop stops at the first empty slot. A packet uses it only when all of those branches would be inactive. `engine/render/NereidMobileLite.h` decides this from the shader's own thresholds: marked water, not a cascade, no flow texture, whitewater intensity <= 0.001, no contact foam or a current below 0.009 m/s, no interior volume and no debug view. For these packets the renderer moves the active ripples to the front, in their original order. Other packets, and every packet on Vulkan, Metal or WebGL, keep their program. `tests/render/nereid_gles_parity.cpp --mobile-lite` requires identical RGBA with the mobile program for 1728 eligible images: still and drifting water, optics, gapped ripple slots, both reflection planes, near and LOD-marked far footprints, and all four LOD program variants. `--variant-profile` reports synthetic GPU throughput of the variants. It is opt-in (`AIVERSE_NEREID_MOBILE_LITE=1`): on the Galaxy A05s (Adreno 610) the driver compiles it into a slower program, 50.8 / 66.8 / 54.8 ms against 30.2 / 35.8 / 41.9 ms for the mobile program per full-coverage 1200 × 540 draw (still water / optics / ripples, `--variant-profile`). On the wet ocean map no packet was eligible either (lite draws 0). Logcat reports `[nereid] mobile lite program ready` and the route of the first water frame.

### Experimental adaptive optics LOD (GLES Low)

The independent `AIVERSE_NEREID_OPTICS_LOD=auto|1|0` policy reuses the same screen footprint and GPU-tier checks as wave LOD, but has its own initially empty device approval list. For tiled ring packets only, contact-wake probe contribution fades at 0.4–1.6 m/pixel, procedural contact-foam breakup fades to its mean at 0.35–1.1 m/pixel, and refraction distortion fades at 0.8–2.0 m/pixel. At zero distortion, the identical undistorted captured depth and reconstructed position may be reused; color sampling, thickness, absorption, Fresnel, depth fade, shoreline coverage, planar reflection, and authored current/wake signals remain. SSR is already absent in the existing Low mobile variant. Stronger backends and legacy/non-ring water retain the original path. No new GPU buffers, textures or uniform layout. The single mobile program attempts combined, then individually requested variants, then ordinary mobile fallback. Both approvals require combined native evidence before joint automatic promotion. `--optics-lod`, `--combined-lod` and their `-profile` variants extend the standalone GLES fixture. Far optical pixels intentionally differ; final-scene quality and physical performance are pending.

The combined approval gate is enforced in code: two independently approved Auto features cannot silently activate the combined program. Without combined evidence, keep wave LOD (or the explicitly forced single feature). Both ForceOn controls may request combined for diagnostic validation. `awaiting-combined-acceptance` reports the blocked decision.

### Full-resolution adaptive scene capture (experimental GLES Low)

The existing opaque capture is the source of the main scene's restored color **and depth**, not merely an optical texture. Never downscale that target to optimize water. `AIVERSE_NEREID_CAPTURE_OPT=auto|1|0` selects an independently gated capture candidate. Auto has an empty physical-device approval list until the real native A/B passes. In eligible GLES Low water-only views, an optional native `gfx::Device::copyColorDepth` transfers the full-size matching single-sample RGBA8/RGBA16F and Depth attachments between passes. The GLES backend validates non-aliasing, format, actual sample count, texture storage and FBO completeness; the old fullscreen color/depth restoration remains the fallback. No new GPU texture, no format conversion, and no new shader uniform. Ineligible screen/default framebuffer, multisample, mismatched and unrelated SSR/MACRO routes keep their old behavior. GL texture metadata now reports actual sample count and renderbuffer readability. A separate conservative visibility policy can omit capture demand when all relevant water ranges are outside the current view; unknown bounds, disabled culling, capture-only and other capture consumers keep their original demand. Camera packets and reflection selection are unchanged. The renderbench switches `--nereid-no-native-capture-transfer` and `--nereid-no-capture-demand-culling` isolate each route. The verifier's `--capture-transfer-ab` and `--capture-demand-ab` require actual route telemetry and exact fixed-time image equality. Isolated software GLES attachment-copy parity is not final-scene or physical-device performance evidence. Downsampling a **separate** optical color copy, while retaining full-resolution scene depth and primary color, requires its own bandwidth/quality study; no such allocation or reduction was introduced here.


### Bounded full-resolution scene capture cache

The shared opaque capture cache is keyed by exact width, height and HDR format. After a successful capture acquisition it retains at most four resident pairs and targets a soft 128 MiB estimated color/depth budget. Oldest-use eviction and expiration after 120 capture requests apply on both hits and misses; the active pair is never evicted or downsampled even when it alone exceeds the budget. Failed allocations preserve existing cache entries. Hosts can override the soft budget through Renderer3D::setSceneCaptureCacheBudget; zero keeps only the active pair. Retired resources remain fenced in the existing retirement owner, so this is not a hard total GPU memory cap. Renderbench reports hit/allocation/eviction and resident estimated byte counters on capture requests. No optical proxy or changed rendering quality.


### Transitional refraction depth reuse

Within the experimental mobile optics LOD shader only, a nonzero attenuated distortion can reuse the undistorted nearest-depth sample when both UVs lie strictly inside the same captured depth texel (1/16-texel interior margin, extents up to 8192). The shader still unprojects the displaced coordinate and samples the original full-resolution color at the displaced UV; only the redundant depth read is a candidate for elimination. Exact-UV position reuse remains unchanged. Near/full-strength optics, shoreline coverage, Metal and the default full shader are unchanged. The shader fixture compares the new and old reuse paths with identical optics, actual Depth24 input, SDR/HDR shader variants and flipped UVs; it requires exact RGBA parity and explicit fresh/texel/position route evidence. Physical GPU benefit and native parity are not yet established. The existing optics approval list remains empty.


### Adaptive contact-wake probe budget

The existing opt-in GLES mobile optics candidate now uses nested, weighted subsets of the authored 4/8/16 depth probes. At <=0.4 m/pixel all original taps remain; between 0.4 and 0.8 the weights fade to 4 of 8 or 8 of 16. Between 0.8 and 1.2 the 16-tap path transitions to 4. Both endpoints and total quadrature weight are retained; zero-weight taps skip projection and depth sampling. Existing wake fade to zero at 1.6 m/pixel is unchanged. The direct contact foam, undistorted shoreline depth, refraction and alpha are untouched. Metal/full/unmarked paths remain unchanged. The reduced quadrature is approximate: distant RGB may differ and requires native visual/performance acceptance. Auto approval remains empty.


### Adaptive procedural whitewater LOD

The existing opt-in GLES mobile optics program filters procedural whitewater on marked ocean-ring packets. Derivatives of both transported world-coordinate phases are evaluated before divergent water branches; their maximum screen footprint is multiplied by authored rapid scale, lattice factor 1.3 and the existing 24–64 m distance gate. Noise-band weights fade smoothly over 0.35–1.1 lattice cells/pixel, with the original 0.23, 1, 1.855 and 3.36 relative frequencies. Zero-weight fine bands skip noise; when the base band is fully unresolved the entire rapid field returns 0.5 and skips the second phase. The nonlinear foam threshold is then replaced by an approximate single-phase mean coverage (0.22/0.18/0.16 for low/medium/high detail), multiplied by original hydraulic intensity. This is not exact area integration and phase correlations can change apparent density. Direct current/foam texture sampling, transport direction, authored intensity, shore coverage calculation, nearby/unmarked water and Metal are unchanged; distant RGB and transitional refracted alpha can differ because whitewater perturbs surface normals. No new texture, uniform or pass. Auto optics approval remains empty; quality/performance acceptance pending.


### Adaptive event ripple / directional wake LOD

The existing opt-in GLES mobile optics program filters authored ripple packets only on marked ring geometry. A radial Gaussian approximation widens unresolved rings and lowers amplitude while preserving the one-dimensional radial integral before independent event fade. Slope uses the derivative of the widened envelope; directional wakes scale the filter by transverse stretch while preserving the original wake mask and heading. The filter starts continuously above 0.1 m/pixel. Whole events fade over footprint/(radius+0.5)=1–4 and skip before geometry and exponential work at zero weight. This is not exact 2D integration, especially for curved/small rings and anisotropic wakes; distant RGB and transitional refracted alpha can change. Physical simulation, ripple packets, near/unmarked and Metal/full shader paths unchanged. No new uniforms or GPU buffers. Auto approval remains empty; quality and performance pending.


### Spatial ripple packet index

For >=16 live presentation events, tile queries use a lazy body-keyed X interval index with prefix-max pruning and Z overlap. Exact prior circular/elliptical annulus rejection and deterministic distance/index tie-break remain; a fixed candidate array and partial sort select at most the authored packet budget (1–16, default 16). Smaller sets or invalid index data fall back to scanning. Ingest, rollback, age/current drift, visual wind and capacity changes invalidate the index. Whole-body queries retain legacy nearest-centre semantics. Renderbench reports query counts, inspected entries, candidates, selected slots, index use and rebuilds. This preserves existing 2.5m annulus support, not the broadened shader Gaussian tail beyond that legacy support; adaptive screen-aware packet coverage and actual GPU uniform traffic reduction remain separate. No ECS or simulation changes.


### Compact GPU ripple packet atlas (experimental)

`AIVERSE_NEREID_RIPPLE_ATLAS=1` opts into a separate native GLES mobile translucent pipeline with a per-view immutable RGBA32F data texture, 256 texels per row, maximum 4096 events. Each active event is two texels, identical ordered packets share offset/count ranges, inactive slots omitted. Compact U0 is 176 bytes instead of 672; ordinary shaders, Metal, WebGL and other passes retain the original layout. Candidate uses the same selected mobile wave/optics defines, no new visual LOD. Before the main-view encoder, prepare the matching color variant and create texture; invalid data, capacity, shader or resource failure uses the old mobile pipeline. Texture is retired through existing GPU-fenced target owner, never overwritten between LENS views. Raw uniform payload reduction is 496 bytes per encoded draw; texture upload, padding, allocation, repeated CPU copies and sampling overhead must be measured, so no net bandwidth or FPS claim. Default off.


### Persistent ripple atlas slots

The opt-in native GLES atlas uses six lazily allocated 256×32 RGBA32F slots (128 KiB each, 768 KiB maximum requested texture storage). Exact immutable payloads may be shared across cameras and in-flight frames without uploads. Changed contents only write a slot whose last submission fence is confirmed complete; unknown/failed timeline or pool exhaustion falls back to original uniforms without waiting. Dirty spans are one bounded horizontal region per row; inactive tail is never read, regrown tail rewritten. Checked partial upload failure invalidates the slot until a complete active-prefix upload can repair it. No texture allocation per view after warmup if capacity suffices. Renderbench reports actual submitted successful upload bytes, regions, allocation/reuse/hit/fallback counters and resident bytes; total bandwidth and physical FPS pending.


### Compute-driven ripple packet mask (experimental)

`AIVERSE_NEREID_RIPPLE_ATLAS=1 AIVERSE_NEREID_RIPPLE_GPU_CULL=1` requests a native GLES3.1+ compute refinement of the CPU-selected atlas packets. One work item per draw emits a 16-bit keep mask as four exact nibbles in RGBA16F; the fragment shader reads it without CPU readback. Certified translation-only circular events with the ordinary Gaussian are rejected only when the entire draw bound lies more than 17 m outside the radial envelope. Directional, unknown, optics-filtered and out-of-range coordinates remain on the ordinary path. The compute variant currently disables adjacent water batching while per-item masks are bound; this tradeoff requires profiling. Six fence-protected mask/input slots cap requested additional GPU storage at 960 KiB. Failed capability/allocation/upload/dispatch/pressure leaves original atlas or uniform route; default off. This is post-selection GPU refinement, not a complete GPU Top-K over the ECS event stream. No performance or final image parity claim.


### GPU primary ripple Top-K (experimental)

`AIVERSE_NEREID_RIPPLE_ATLAS=1 AIVERSE_NEREID_RIPPLE_GPU_SELECTION=1` requests native GLES compute selection from the full immutable presentation snapshot (up to 256 events). The tiled draw carries the original material-group query rectangle, 64-bit body identity and explicit 1–16 budget through LENS. Compute applies the legacy annular overlap approximation and stable ascending source-index tie rule in float32; four RGBA16F texels encode 16 one-based source indices. Fragment shader consumes them directly from GPU, no production readback. A separate RGBA32F texture preserves original ring/shape payloads. Six fence-protected slots bound additional resource storage. CPU packets are still generated as fallback (no CPU speedup claimed), only one complete source per view is GPU-admitted; unsupported/failed/oversized paths use existing CPU atlas/uniforms. Selection takes precedence over GPU refinement and disables adjacent water batching while selected per-item ranges are active. Non-tiled draws use CPU. Float32 can differ at double-precision overlap/ranking boundaries, especially near ties; default off and physical visual/performance acceptance required.


### Lazy CPU ripple fallback

For admitted tiled translucent GPU-selection queries the world scene now retains an immutable double-precision fallback snapshot and does not eagerly compute the CPU top-K. The renderer dispatches GPU selection before CPU atlas packing, materializes only non-admitted rows, and uses the white dummy texture on GPU-only views rather than allocating a redundant CPU atlas. Pipeline/resource/slot failures materialize the original double-space annular selection from the owned snapshot; the CPU fallback does not depend on a live ECS field. Non-tiled, opaque and unsupported paths stay eager. LENS copies the query including the owned snapshot. Counters separate deferred group queries, deferred draw packets and materialized packets. This remains an opt-in GLES experiment with native verification pending.


### Adaptive CPU/GPU ripple scheduler

With the separate atlas opt-in, `AIVERSE_NEREID_RIPPLE_GPU_SELECTION=off|auto|adaptive|on` routes selection. Auto (default) requires exact device identity and native acceptance; its list is empty. Adaptive explicitly enables the experimental workload policy; on forces GPU subject to hard capability, frame fence, capacity and pool availability. The scheduler estimates useful work as events × distinct material-group queries, and transfer bytes from actual dispatch rows (including padding/non-water rows), source SSBO and fixed 8 KiB sampled source texture. Initial heuristic requires at least 32 events, eight distinct queries, 8192 candidate pairs (2048 at measured CPU pressure, 16384 at high GPU pressure), and rejects sparse or transfer-heavy work. Host can provide measured per-view CPU/GPU busy fractions via setNereidRippleSchedulerLoad after beginScene; unknown values are not invented. Adaptive refuses GPU at >=90% GPU busy. These thresholds are uncalibrated, not performance evidence. Failed GPU setup/dispatch uses lazy exact CPU fallback. Renderbench reports mode, reason, estimated costs and optional supplied loads. No device promoted.


### Measured ripple scheduling feedback (experimental)

`AIVERSE_NEREID_RIPPLE_FEEDBACK=1` enables a bounded 32-key workload history for admitted adaptive/approved-auto selection. Native GLES scoped timing uses the existing opt-in EXT_disjoint_timer_query support (`AIVERSE_GLES_GPU_TIMING=1`); scoped and whole-frame queries share the non-overlapping elapsed target but are collected separately via their routers. GPU observations include CPU upload/dispatch encode time plus valid GPU upload/compute scope time (conservative sum; may double-count overlap). CPU observations time exact lazy materialization of the same admitted deferred rows. Keys include event count, unique queries, eligible/dispatch rows and total budget; spatial distribution can still differ. Without a real GPU sample, no CPU exploration. Once GPU evidence exists, periodic CPU probes gather comparison data; three observations per route, 20% hysteresis and eight-view minimum dwell, periodic re-probes and expiry at 240 views. Missing/invalid/stale timing, resource failure and hard scheduler gates never promote a path. This optimizes selection-stage proxy only, not total frame time or fragment/batching cost. Default off; physical A/B still required.


### Global water frame governor (experimental)

Host-owned NereidWaterGovernor accepts ordered CPU/GPU milliseconds for a specific budget revision and a visible-water flag. Disabled by default; target 15–240 FPS. Uses max of valid CPU/GPU times (not their sum), EWMA, 108% over-budget threshold and 80% recovery threshold, 12-sample minimum dwell, 6 high / 45 low samples; one tier per transition. Tiers full/moderate/reduced/minimum: finite authored auto-LOD distance scales 1/.85/.70/.55, distant tile ripple caps 16/12/8/4, existing admitted GLES footprint filters 1/1.25/1.5/2, planar reflection divisors 2/2/3/4. Geometry keeps the original distance policy inside 24 m of its selection reference; unmarked/infinite geometry is unchanged. Ripple cap applies only to tile groups outside 24 m of the scene observer. Reflection uses a freshly rendered scaled target, not stale camera content. Full-size capture, absorption and shoreline coverage retained. Existing GLSL experiment gates still apply: no shader promotion by governor. No ECS or physics changes. Host must apply budget before residency update and after beginScene; shared residency requires a host-selected common tier. Renderbench explicit scene config `"nereidGovernorFps":60` supplies CPU wall time and matching asynchronous GPU benchmark sample when available, per camera index, only during measured owned frames. It does not infer a GPU timer or claim water-specific causality; whole-scene bottlenecks may be elsewhere. Native quality/performance acceptance remains pending.
