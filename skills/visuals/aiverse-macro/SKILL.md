---
name: aiverse-macro
description: Author and integrate MACRO virtual material microgeometry for sand, snow, soil and other granular surfaces; verify bounded deterministic render detail.
---

# MACRO

Read docs/macro.md, docs/features/macro-microgeometry.json and the latest
docs/handoffs/macro-stage*.md. Current source includes opt-in renderer tile replay, material authoring and resident relief; full native build, GPU parity and measured performance remain pending. Do not claim rendered grains or GPU performance from virtual counts or encoded work.

Use engine/render/Macro.h and the in-tree AIVERSE::macro target.
Supply stable surface IDs, absolute lattice cell origins, immutable profiles
and tangent frames relative to the owning render origin. Use sampleGrain
for reference samples and planView for bounded per-pass region selection.
Use planScene for shared per-view root/node/region/cell budgets; the host owns
expansion and GPU budgets. Regions are disjoint and aggregate fallback
must retain base surface coverage. MACRO never modifies ECS gameplay state.
Use GRANULAR for authoritative loose solids and TerraWeave for canonical soil;
consume owner revisions rather than recreating their state. Renderer3D owns
submission and shading; reuse STRATA, RHI, material/Shader Graph and LENS.
No genre gates. Do not assign each cosmetic grain an Entity.

Canonical detail ladder, from finest to coarsest: macro3 -> macro2 -> macro1
-> lod0 -> lod1 -> ... (or macro3 -> macro2 -> macro1 -> strata).
macro1 is the first microgeometry level above base; macro3 is the finest.
Use Region::detailLevel() and detailLevelName(); keep logical tier separate
from backend representation and the existing base mesh LOD/STRATA owner.

Normal-first material modes: normal (periodic least-squares height reconstruction),
normalHeight (explicit linear height), granular (normal relief plus stable grains).
Use Material::macro and existing normalTex/normalScale, not a separate texture owner.
Metric repeat extents and bounded height are mandatory. prepareMaterialRelief is
an import/bake-time reference, never a per-frame solver. See docs/macro.md.

MACRO is meshless: never create a replacement Model, vertex/index mesh or
per-grain Entity. Use buildReliefCells for analytical relief and buildGranularRegion
for stable grain candidates. MacroVirtualPoints.h exposes grain-centred double
precision pointShape, sampleVirtualPoint and bounded planVirtualPoints; internal
quadtree depth is independent of macro1/2/3 and normal texture resolution.
Keep physical detail limits, per-view budgets and base coverage fallback.

MacroScreen.h adds screen-driven point sampling of the selected base LOD0/STRATA
geometry. Use makeScreenGrid and screenLocation for a constant-size dispatch
descriptor; default densities are 1 sample per 2x2 pixels (macro1), 1/pixel
(macro2), and 2x2/pixel (macro3), with configurable 1x1, 2x2 or 4x4 density.
Actual render-target resolution and a shared view sample/time budget control
work, never the number of source triangles or normal texels. The renderer
must supply the frontmost eligible surface, UV/tangent frame and derivatives;
sampleProjectedTriangle is a perspective-correct CPU reference, not a second
rasterizer. makeScreenPoint evaluates a supplied normal sample and optional
signed height. Points are ephemeral evaluations, not grain identities.
The virtual grain hierarchy is optional local physical refinement, not a
fixed maximum on screen sampling. Keep the two budgets independent.

MacroGpuScreen.h adds a Metal/Vulkan RHI compute evaluator for borrowed
visible-surface batches, not a renderer visibility pass. Link AIVERSE::macro_gpu.
Use GpuScreenEvaluator with a valid device generation lease, real frame fence,
bounded input/output Storage buffers and a shared view budget. The renderer
must supply sampled normal/height, UV, tangent frame and frontmost base hit.
No full-resolution point allocation, no CPU readback for production, no
separate Model. Zero tier preserves base coverage; encoded work is not
proof of GPU completion or a visible draw.

MacroAppearance.h provides the CPU oracle of opt-in procedural albedo detail.
Use existing unlit linear material colour and a stable canonical metric
chart/grain-local coordinate, never a shaded screen buffer or pixel random
seed. AppearanceProfile supplies strength, chroma and physical octave
scales; fade by projected footprint, preserve the base when disabled and
use separate authored material morphology/presets for realistic detail.
GPU/Shader Graph evaluation, residual shading and visual parity are pending.

MacroAppearanceShared.h and MacroAppearanceShaders.h define a portable hash,
48-byte U6 and optional GLSL/MSL colour injection. Renderer3D binds this only
for admitted main opaque PBR permutations; on failure retry base. Respect
the existing texture/normal slots, shader key, material-state identity,
and U6 ownership. ICB/unsupported paths keep base. Float UV precision is
bounded; use canonical local charts for deeper physical detail. No point
visibility/depth resolve from this colour variant.

MacroAnalytic.h and MacroAnalyticShaders.h implement the first bounded
per-fragment granular hit and depth path in the existing Renderer3D PBR
submission. Use only admitted original rigid opaque metric charts, positive
relief, bounded 3x3 cells and the current 112-byte U6; retry colour-only then base
if the optional pipeline is unavailable. Actual depth is written only
inside source raster coverage. Do not equate this one-hit-per-fragment
route with the Stage 07 tiled compute producer/resolve or claim verified
STRATA, auxiliary-pass or supersampling parity. No replacement mesh.

For grain-local appearance use evaluateGrainAppearance and the analytic
hit's stable cell, centre-relative metric coordinates and conservative
footprint. grainMix blends the chart field towards the grain field;
grainTint blends the local bands towards stable grain pigment. Strength
is still the master opt-in. The GLSL/MSL analytic path uses this field
inside existing PBR shading. No pixel-dependent keys, no second texture
authority, no persistent cloud. Grain-local evaluation does not fix
precision lost in the incoming float chart. Material-specific physical
microstructure, real multi-sample point coverage and GPU parity remain pending.

MacroReliefRay.h provides intersectContinuousRelief for the existing periodic
normal-derived or explicit NormalHeightTile. Use a canonical double UV, unit
metric U/V/N toward-eye ray, physical footprint and bounded cell count.
Solve the bilinear field continuously; return nearest positive intersection and
geometric height gradient normal. Never displace the base on invalid input,
budget exhaustion, a miss or an unsupported view; preserve source coverage.
This is a CPU oracle, not a new renderer or a live continuous GPU height pass.
Do not apply the original normal-map slope twice. The analytic grain shader
uses pre-hit chart gradients widened by the actual hit footprint for PBR
texture and procedural chart sampling; never differentiate discontinuous hit UVs
across distinct grains. Existing U6 and texture ownership remain unchanged.

For Stage 12 explicit normalHeight, MacroReliefGpu.h resolves a matching
periodic resident linear RGBA8 height texture owned by Model (tex13 only
if free); packHeightReliefGpu reuses 112-byte U6. MacroReliefShaders.h
injects bounded 64-cell quadratic traversal and positive-depth output in
the ordinary PBR shader, not a second render owner. Keep the existing
normal map shading at hit UV without a second height slope. On missing
resources, unsupported views or traversal budget, preserve base coverage.
No automatic normal-derived GPU bake, granular/substrate composition,
screen supersampling or native parity claim yet.

Stage 13 normal-only: call prepareNormalReliefImage on the unpublished CPU
Model before texture upload (glTF import does this automatically). Reuse the
normal solver and ordinary Model image lifetime. Keep authored heightTex=-1
and runtime macroDerivedHeightTex separate. Signed RG16 in RGBA8 is read at
integer texels; exact zero must not create a positive hit. Respect 32 charts /
1 Mi texels per Model and immutable normal generation provenance, including
cache borrowers and promotion. Source/metric changes or allocation failure
fall back to normal PBR, never render-thread bake or readback. The existing
normal map still supplies shading once. Granular composition, live graph
rebake, device depth parity and multisample coverage are pending.

Stage 14: granular materials may prepare the same normal-derived chart
as normal-only materials. Use intersectCompositeRelief and
MacroCompositeShaders.h (PBR mode 4). Anchor each deterministic grain at
the footprint-filtered substrate height; clamp its radius to the total
signed displacement budget. Bound the swept positive ray by min(total cap,
faded substrate bound + visible grain height), then expand the rectangle
by the grain radius, at most 64 candidate cells. Select the
nearest complete positive hit, never add depth. Incomplete substrate
trace uses base; incomplete grain search uses complete substrate.
Only grain winners apply grain-local pigment and ellipsoid normal
rotation. Reuse tex13, the 112-byte U6 and existing Model resource owner.
No tilted grain axes, new mesh, persistent cloud, signed recession,
multisample visibility or real GPU parity claim.

Stage 15A: use ScreenGrid's exact stride=1 sample sites and gather complete
pixel-major 1/4/16-lane groups with screenPixelSampleId. ScreenResolveSample
is 80 bytes: base and candidate colours/depths, owner tokens, separate site
IDs, readiness and source eligibility. Use resolveScreenPixelAt for grid
validation; a missing base invalidates the whole pixel. Wrong owner/site,
ineligible or farther candidates preserve the corresponding base. Resolve
linear colour and coverage masks; never average depth or publish mixed depth
as a scalar attachment. GpuScreenEvaluator::initResolve/dispatchResolve share
the existing lease and budget; host owns and retains buffers to the fence.
No live visibility producer or render-target composite yet. Never assume a
normal-displaced point has exact same-ray coverage.

Stage 15B: optional whole-view reference path via Prisma::setMacroRasterSampling
or AIVERSE_MACRO_SSAA=2/4. Use the existing renderSizeForOutput before beginScene
and PRISMA scene/resolve owner. Budget max 16 Mi raster sites, 8192 per axis;
choose 4/2/1 without partial coverage. Admit only compatible High/HDR native
views after colour/depth/resolve preflight. Exact integer HDR box resolve
before display composite; keep original high-resolution depth. No second
temporal history, no new mesh. This is not the local tiled Stage 15A producer;
native scene and STRATA parity are unverified.

Stage 15C1: use MacroScreenTiles.h to schedule sparse 32x32 viewport tile
demands; merge duplicates, prioritize deterministically, clip edges, select
whole 4x4 or 2x2 tiles within budgets. Demand is not actual visibility.
Use makeTileScreenGrid and screenTileSampleId for the exact rate-specific
global site identity, never tile-local sample IDs. GpuScreenEvaluator::
dispatchResolveTile shares the existing lease/budget and compute pipeline
(32-byte resolve params with rowPixels/viewportHeight). Keep original
samples and masks for depth; no full-frame point storage. Actual
Renderer3D/STRATA visibility producer and live composition remain pending.

Stage 15C2a: enable Renderer3D::beginMacroTileDemandCollection after
beginScene (or AIVERSE_MACRO_TILE_DEMANDS=1) for native-size views. Actual
encoded main opaque MACRO depth draws contribute conservative projected
source bounds; indirect commands can still emit zero triangles. No
visibility inference from bounds. MacroScreenDemand.h bounds projected
regions, tile visits and unique demand storage, then planMacroTiles uses
the existing scheduler. Respect truncation. makeScreenTileRasterView
preserves the full-view camera ray and clip z/w under local raster crop;
the eventual tile pass must replay all relevant occluders. This stage
does not yet produce exact frontmost samples or modify scene targets.

Stage 15C2b: MacroTileCapture.h defines borrowed raster tile attachments,
scene-linear RGBA16F/32F colour and RGBA32F (depth01, owner low16,
owner high16, state). Source state 0/1/2 = missing/known/eligible,
candidate 0/1 = missing/known. Require exact same-ray frontmost
producer, current fence and nonzero per-view epoch, viewport/tile/rate
identity and orientation. Use GpuScreenEvaluator::initTileCapture,
dispatchTileCapture and dispatchCapturedTileResolve; shared budget
charges both dispatches. No filtering of owner metadata, no CPU
readback, no new texture owner or mixed depth write. Actual raster
attachment production/replay and live composition remain pending.

### Stage 15C3a — conservative native HDR composition boundary

`GpuScreenEvaluator::dispatchCapturedTileResolve` now carries the exact
capture key and source buffer through to the resolve submission.
`initTileComposition` and `dispatchTileComposition` provide an optional
Metal/Vulkan in-place storage RGBA16F colour update. Native centre metadata
must be the actual frontmost centre-ray RGBA32F attachment in the same
owner namespace; both native images share a physical row orientation.
Only complete, fully covered, single-owner pixels with an accepted MACRO
lane and matching eligible native centre owner are stored. Missing,
mixed-owner, edge, stale, malformed or ordinary centre-ray cases preserve
native colour. Scene depth is read-only and no approximate depth is written.

Register `Renderer3D::setMacroOpaqueTilePass(tileSampleBudget,maxJobs,fn)`
after beginScene. The callback receives current view epoch, real submission
fence, actual projection, scene targets and tile plan after final opaque
draws (including mirrors), before transparency. It must close all its own
encoders and keep resources alive through actual completion. The native
pass resumes with colour and depth loaded. PRISMA optionally upgrades its
existing size-owned HDR target with storage usage, preserving ordinary HDR
on failure; the screen-lighting and LumaWeave wrappers forward the request.
The hook is inert without registration, disabled for whole-view MACRO SSAA,
LDR and diagnostic colour paths. Charge gather and resolve per subsite,
composition per native pixel, all against one shared budget.

This is the checked composition endpoint and scheduling boundary, not the
actual renderer raster producer. Do not register an approximate visibility
producer: it must replay the original selected LODs, all opaque occluders,
native centre provenance, and same-ray base/candidate colour. Mixed-owner
edge composition and per-sample depth, SSR/GI/temporal consistency and
real-scene GPU acceptance remain separate gates.

### Stage 15C3b — local raster replay producer

Use `MacroTileReplay.h::replayMacroTile` from the optional
Renderer3D opaque callback only with a complete original selected draw
set. The helper opens native-centre metadata/depth at rate 1 and
base/candidate colour+metadata/depth MRT at rate 2 or 4, closes every
pass and calls capture -> checked resolve -> guarded colour composition.
All scratch attachments and buffers are borrowed and distinct from
scene colour/depth. Native metadata is local (max 32x32 RGBA32F),
with independent explicit orientation; full-view metadata still works.
Keep original clip z/w and apply the existing crop only after projection.
Clear native/base as complete background, candidate as missing.
Do not declare success when a draw subset or occluder is missing.
Preflight exact extents, key, aliases and both budgets. Charge attempted
raster passes/sites separately from compute. Retain even failed scratch
work to the real GPU fence or proven ordered reuse. No CPU readback or
point cloud in production. Actual selected-command/PBR replay integration
and native full renderer evidence remain pending.

### Stage 15C3c1 — exact selected geometry replay

Use the sealed `MacroOpaqueTileContext::selectedCommands` span and
`sceneClear` for `replaySelectedMacroTile`, not a second LOD/cull pass.
Owner tokens are renderer source slots (distinct mesh/model ranges);
CPU cluster splits retain one owner, instances get distinct slots.
CPU MDI records actual packed command ranges and member ordinals.
GPU indirect and STRATA use the original borrowed GPU command buffers.
The replay helper binds one source instance through a compatible phase
binder and submits actual indexed calls. Budget GPU cluster capacities,
not guessed visible triangles; all three passes must fit. ICB is
recorded but rejected by replay preflight. Unknown custom opaque,
mirror, legacy outline, SSR capture, surface MRT, truncated or invalid
inventory suppresses the renderer callback. This is intentional safe
fallback. Do not retain source slots or GPU handles past the view.
Production PBR/metadata binding and scratch ownership remain pending;
a recorded command is not proof of actual visibility or GPU completion.

### Stage 15C3c2 — experimental renderer-owned PBR replay

Call `Renderer3D::enableMacroLocalTiles` after beginScene, or use
`AIVERSE_MACRO_LOCAL_TILES=1` with active PRISMA and a live GPU-device
lease. The default route is unchanged. The PBR tile permutation reserves
U7 (Metal buffer 8) for clip crop, original physical screen coordinates,
and exact owner low/high words. Preserve full-view projection for
shading/analytic rays. Native centre uses the original recorded mode,
base disables depth relief, candidate publishes a complete hit only.
Use checked pipeline and indexed encode status; missing state rejects
the whole scratch tile. GPU single and STRATA use original indirect
arguments. Do not retry with a different LOD or approximate occluder.

Scratch colour/metadata are homogeneous single-sample RGBA32F,
native scene remains storage-capable RGBA16F owned by PRISMA.
Metal/Vulkan now have explicit FP32 raster target support; Vulkan
validates RGBA16F render+storage usage. The bounded renderer scratch
pool uses eight slots and actual backend completion, not CPU frame
serials. Partial failures retain allocations until their real fence.
No CPU wait during rendering; do not reuse an in-flight slot.
Inspect per-view encoded/failed/scratch stats and replay blockers.
Current automatic path requires compatible rigid built-in model-only
opaque scenes; unknown mesh/terrain/custom, ICB, palette, deformed,
graph/VT/GI/SSR/MRT remain native fallback. Native depth equality,
hardware image acceptance, temporal/edge behaviour and broader scene
support are still gates; never describe source integration as proof.

### Stage 15C3c3 — mixed Mesh occluders and native depth admission

Ordinary opaque Mesh now uses the same native lit draw uniform packing
via `bindMeshDrawState` and the three optional FP32 scratch permutations
from `MacroTileMeshShaders.h`. Preserve original fixed-function depth,
geometry, lighting and tint; crop only clip xy. Publish owner state 1
at native/base and missing state 0 at candidate, while still writing
candidate depth. Do not mark an ordinary Mesh as MACRO eligible. The
automatic path admits compatible Mesh + model scenes; marked water,
custom opaque terrain and other unsupported sources remain fail-closed.

`GpuNativeTileTarget::sceneDepth` must be the actual original full-view
depth attachment in the scene colour's physical orientation. Compare
the replay native-centre depth with the actual depth at every
destination pixel; maximum four adjacent float32 values, reject clear
depth 1, nonfinite/out-of-range depth. This supplements, not replaces,
the owner and coverage checks. Never compare only the scratch depth or
write scene depth; no store on mismatch. The same contract applies to
Metal, Vulkan and the CPU oracle. Coplanar ownership still requires
exact command/coverage parity. No hardware acceptance claim yet.

### Stage 15C3d — ordinary ICB sources and deterministic focus

TerraWeave integration is delegated; do not modify terrain-owned
implementation in this stage. For ordinary homogeneous Metal GPU ICB,
`attachIcbSourceReplay` validates original near/far source commands and
buffer extents, requires a valid original ICB token plus same-view GPU
argument buffer and source-slot offset, and retains the actual GPU
selection for scratch replay via drawIndexedGpuIndirect. The original
ICB PSO/token is not rebound. Reject per-command VT/PBR, graph,
nonordinary material or unproven commands; token alone is insufficient.
Never reselect LOD or read back indirect geometry.

The automatic local tile path selects `ScreenTileOrder::CentreFirst`:
descending material priority, exact squared distance to viewport centre,
then tile ID. Existing explicit callback/default planner order is
Scanline. Deterministic order is not temporal accumulation; real
motion/zoom, scratch throughput, and native GPU ICB image parity
remain unverified. Keep the existing safety budgets and fallback.

### Stage 15D1 — temporal scheduling and scratch pressure

The automatic local renderer borrows PRISMA's per-view
`ScreenTileHistory` (up to 16 independent views), reset on camera cut,
profile/motion reset, view retirement, shutdown, resize, nonconsecutive
frame or unfinished transaction. Only successfully encoded tiles
enter the next preference set. At equal material priority retain
recent tiles within a bounded centre-distance bias; hold a previous
2x2 rate until two consecutive low-rate encoded frames before allowing
4x4 promotion. Never restore missing current demands or reuse old
colour/depth/geometry. CPU serial controls scheduling, not GPU lifetime.

The eight-slot scratch pool still uses actual GPU completion. Automatic
planning is capped at two acquisitions per renderer per submission and
available free/completed slots, shared by its views. Explicit callbacks
retain the original budget policy. This is a conservative coverage
tradeoff, not full-screen throughput or a temporal image resolve.
Inspect retainedTiles, deferredPromotions, submissionJobLimit; native
visual motion, multi-view fairness and higher throughput remain gates.
TerraWeave is delegated to the terrain agent.

### Stage 15D2 — spatial feathering

Automatic local replay uses four-pixel smoothstep feathering at every
internal tile border; true viewport edges do not fade. Explicit replay
defaults to radius 0, optional 1..8. Read current native HDR in a
separate compute encoder, write a distinct local feather result, then
run the existing owner/coverage/native-depth guarded compositor.
Preserve raw resolve records. Zero weight and invalid colour suppress
the store; a failed feather dispatch never authorizes HDR composition.
Budget the extra native pixel visit and fourth compute dispatch; retain
all three buffers through actual GPU completion. Extra pool storage is
at most 384 KiB logical bytes. No history colour, full-screen copy or
new geometry. All internal seams fade even between two refined tiles;
native motion/zoom quality is still unverified.

### Stage 16A — material authoring in Studio

Use the existing project material library `aiverseMacro` version-1
block, `material_set` / `material_apply`, and the Materials inspector.
The project heightTexture is a project-relative image path; Studio
resolves new references from existing asset GUIDs. Validate all 20 flat
Studio fields together, including coupled metric bounds, and preserve
uint64 seed as decimal text. Explicit off is the disabled override;
missing block retains imported state. Resolve the nearest inherited
block as a whole. A successful override invalidates derived height;
do not rebake a GPU-resident normal or claim live preview acceptance.
Normal-derived library bake, asset lifecycle, full Studio build and
hardware checks remain pending. TerraWeave is delegated.

### Stage 16B — metric Studio material preview

Use the existing material inspector and explicit Apply & save. Enabled
MACRO preview uses a canonical X/-Z metric plane, not the distorted
sphere UVs. Bind the real authored images with the existing safe
project asset loader; solve derived normal relief only on the
unpublished CPU preview model before upload. Preview-only camera
distance can reach 10 micrometres, with independent near-plane policy.
Use a dedicated PRISMA preview owner and the existing experimental
local tile path; do not claim native visual completion from the camera
limit or CPU encode stats. Restore ordinary sphere preview when off.

Track the nested aiverseMacro.heightTexture reference, including
dormant off profiles, in existing dependency discovery and material
relocation repair. Resolve new Studio bindings from asset GUIDs only.
Preserve existing derived height only for compatible metric edits
and retain the actual renderer provenance guard. Explicit invalid
library profiles disable stale active MACRO.

### Stage 16B2 — resident normal relief at authoring boundary

Use MacroResidentNormalBake for an explicitly authored common normalMap
and compatible normal/granular MACRO2/3 profile. Require the exact retained
CPU generation of the original full-size periodic linear RGBA8 upload;
never reload a filename as proof of uploaded contents. Reuse an existing
or pending matching chart even after CPU eviction. Otherwise solve using
the bounded normal integrator and stage exclusive RG16-in-RGBA8 through
the existing ModelImageUploadTransaction. Keep resident plus pending
32-image / 1 Mi-texel caps; no raw GPU readback or per-frame solve.
The existing appearance host uses its bounded decode cache and native
transaction. Missing provenance, incompatible or evicted source, or
optional allocation failure leaves fallback. Later separate layer edits
and unconnected hosts may still fall back; renderer generation checks
remain mandatory. TerraWeave remains delegated.

### Stage 17A — adaptive replay admission

Automatic local tile replay uses CoverageFirst: admit complete 2x2 tiles
before promoting to 4x4 with leftover samples, preserving material rank,
centre retention and promotion delay. Explicit callbacks retain
QualityFirst. Cache ranking per unique demand. Before ending the main
opaque pass, clamp jobs by the existing fence-owned scratch capacity and
the complete selected inventory's three-pass worst-case draw cost.
Never omit occluders to meet the cap. Inspect replayJobLimit,
drawLimitedJobs, replayDrawsPerPass, uniqueDemands, skippedTiles,
downgradedTiles, plannedSamples/Pixels and encodedSamples/Pixels.
These count admitted/encoded work, not GPU timing or proven coverage.
Native throughput, adaptive timing and default enablement remain pending.

### Stage 17B1 — GPU pressure and scratch burst

Use AdaptiveReplayGovernor in the bounded existing per-view history.
PRISMA feeds only its accepted completed scoped view query sequence
and completed fence at read. Whole-view pressure, not MACRO-only
timing; no nested queries, FPS or CPU timing. Four slow / 24 fast
samples at the default 60 Hz target, six-sample cooldown, tiered one
low-rate / one full-rate / two full-rate / three full-rate budgets.
Ignore duplicate samples; remove burst on stale/missing data without
promoting a reduced view. Preserve caller, draw and sample caps.
A third job needs actual free/completed slots with two spare; the
same eight-slot pool and fence ownership remain unchanged. No global
fairness claim. Explicit callbacks keep the previous behavior.
Inspect adaptive tier, timingFresh, sampleSequence, viewGpuMs,
adaptiveSampleBudget; native timing/throughput and host coverage
remain pending.

### Stage 17B2 — multi-view admission and scratch reuse

ReplayViewScheduler is renderer-owned, bounded to 32 eligible identities.
Register requests even when scratch is exhausted. For consecutive
submissions with multiple previous contenders, reserve one stable job
per selected view in rotating generation-identity order. Do not steal
late-camera reservations or claim twice; stale roster expires on gaps.
New cameras join next submission; anonymous hosts share one identity.
Single-view burst remains possible. Not a global GPU-time fairness claim.
TileScratchPool retains exact texture groups and sufficiently large
storage buffers only in actually completed slots. Prefer exact ready
or partial shapes before eviction; keep partial failures quarantined.
No same-fence reuse, oversized texture attachments or new resource
owner. Inspect fairness and scratch diagnostics. Native performance
and host timing acceptance remain pending.

### Stage 18A — strict focused acceptance

Run python3 tools/macro/acceptance.py from a clean checkout with mounted
KINGSTON (default macOS build path) or provide an external build path.
Default macOS run includes Studio and Metal; select --backend vulkan
or cpu, --no-studio when appropriate. Each run records separate compile,
CTest and exact JUnit evidence results. Missing, duplicate, skipped,
failed or incomplete native cases are errors. Full HDR storage and
all capture/resolve/composition/feather comparisons are mandatory.
Read report.json; focused PASS is not production raster/visual,
physical Vulkan hardware, performance or merge acceptance.
Do not enable default local replay on this evidence alone.

### Stage 18B1 — production Metal raster acceptance

Use macro_renderer_metal (AIVERSE_MACRO_GPU_TESTS=ON) separately from the
uploaded-attachment compute fixture. Real Renderer3D/PRISMA, metric
granular PBR normal map, opaque blocker, 96x96 direct LOD0 scene, local
2x2/4x4 centre tile, 10x closer view, deterministic repeat and blocked
fallback. Require encoded work AND actual HDR pixel changes; preserve
native depth, blocker and all outside pixels. Save real output PNGs.
Known owner bytes are not VRAM or GPU timings. Native execution and
human visual review pending; no STRATA/ICB/GI/Vulkan coverage claimed.

### Stage 18B2a — multi-view and native scoped timing

Use macro_renderer_multiview_metal: one real renderer, three stable
PRISMA view IDs, 192x192, fixed render order, three matched moving
zoom phases (off / analytic / local), 24 warmup and 60 measured frames
each. No image readback or CPU fallback in measured submissions.
Use tagged completed per-view GPU queries; require >=54 valid of 60
per phase/view and actual governor consumption. Verify all requesting
views encode work, <=2 jobs per shared submission and <=1 per view
after roster discovery. Inspect timings, grant gaps, tiers, scratch
reuse and known owner bytes (not VRAM). No absolute performance gate
or native PASS claimed until the actual run.

### Stage 18B2b1 — materials and portable STRATA

Use macro_renderer_materials_metal with the existing portable STRATA
target. Stage the actual uploaded normal generation through
ModelImageUploadTransaction; verify exact derived chart reuse. Exercise
explicit Macro1/2/3 caps with real HDR/depth, 2x2 height and 4x4 composite
replay, stale scale fallback, tier return, odd extent and view recreation.
Verify exact portable parent/leaf selected geometry against native source
and actual granular local replay. Do not infer derived-relief STRATA
support from this test: portable borrowed images still need a validated
source-owned derived texture lifetime contract. No Vulkan indirect or
native PASS claim before execution.

Run macro_reference, macro_material, macro_scene, macro_virtual_points, macro_screen, macro_appearance, macro_appearance_shaders, macro_analytic, macro_gpu_screen and the skill catalog check before claiming a verified CPU
stage. Real Metal/Vulkan draws, captures, mobile/web fallback and native
Studio/MCP integration are separate pending delivery gates. Use KINGSTON for
Mac builds. Record exact SHA, checks and limitations in a separate handoff.


### Stage 18B2b2 — combined STRATA provenance

PortableSource issues a weak source-generation/device/thread proof, never a
texture lease. Resolve original MACRO normal/height descriptors and require an
exact borrowed alias match before applying unchanged source admission guards.
Source mutation/destruction/move or sidecar shutdown invalidates the proof;
GeometryScene cached alias reuse must validate the staging generation. Run both
macro_renderer_materials_metal (dedicated) and
macro_renderer_materials_pooled_metal (explicit Metal CPU MDI) plus strata_portable.
The native combined path is not a GPU PASS until both actual runs succeed.


### Stage 18B2c — Vulkan production scene gates

18B2b2 user-reported Metal 3/3 PASS, total 12.79 s, including combined
normal-derived relief and portable exact-frontier replay in both storage modes.
Use macro_renderer_vulkan and macro_renderer_materials_vulkan in addition to
macro_gpu_screen_vulkan. Require real D32 depth readback and exact native/local
HDR/depth oracles. Do not substitute colour depth, quantized D16/D24, or treat a
software Vulkan device as physical GPU evidence. Focused runner checks complete
scene/material markers, includes strata_portable. Vulkan compile/run pending.


### Stage 18B3a — screen-scale tier admission

Full user-reported Metal focused acceptance e5f88fa2 PASS, Studio 4/4.
Enable AIVERSE_MACRO_AUTO_DETAIL=1 or setMacroAutoDetail(true) per view only
for authored metric charts. Screen projection and viewport choose possible
colour/height/grain routes under maxDetail; actual derivative fades and
resident/native resource guards remain authoritative. Union batch masks;
replay the recorded native mode (never reselect from local crop).
macroDetailDraws reports encoded logical model members, not pixel coverage.
New regression requires one unchanged profile selecting all four logical
tiers, retreat, cap and STRATA height replay. Native execution pending.


### Stage 18B3b — sampled zoom parity and review captures

18B3a targeted Mac 3/3 PASS, evidence parser 7/7, catalog 310 validated.
The material test now visits 31 matched fixed-viewport poses from 0.24 m to
0.003 m orthographic half-height, including threshold brackets. Verify all
four actual encoded tiers, matched full-profile native HDR/coverage/depth,
and byte-identical HDR/depth on exact reverse poses. Inspect zoom-sweep
PNG pairs and metrics.csv; display differences are diagnostic. Do not call
sampled capture parity real-time temporal stability or visual acceptance.
Native targeted rerun reported PASS 2/2 (14.04 s wall) in a clean worktree. The review archive was created on the host but not supplied; visual review, current-code full focused acceptance, Vulkan and merge gates remain open.


### Stage 18B3b — supplied capture review

Both 31-pose CSVs report zero HDR/depth difference; all 93 matching
Dedicated/Pooled PNG pairs are pixel-identical. Auto/full and auto/retreat
PNG maximum delta 1/255. Sampled synthetic fixture visual parity PASS;
not a production material/temporal quality gate. Inspect high-resolution
realistic material and oblique views separately. Vulkan and merge pending.


### Stage 19A — full-HD material review

Use macro_renderer_gallery_metal or macro_renderer_gallery_vulkan (or
acceptance.py --gallery). Five deterministic procedural swatches with
matched PBR disabled/auto pairs at four poses each, real derived texture
ownership, 1920x1080 native captures and metrics. Separate continuous
wood/stone from granular sand/concrete/rust. Require real supported
relief, exact coverage, finite HDR, bounded depth and grazing fallback.
Review image quality separately; no photorealistic or performance claim.
New native tests not yet run.


### Stage 19B1 — varied grain layout

19A user-reported Full-HD Metal gallery PASS 1/1, parser 8/8, catalog 310.
For granular materials use aiverseMacro.grain.layoutVersion=2 (default 1
preserves legacy layout). Wider deterministic jitter, varied height and
rotation in the tangent plane; bounded swept candidates, no new mesh.
U6 keys.w is 2 only in the varied analytical path. Exact batch identity
must include the version. Studio numeric layout field is 1/2. Test native
repeat, STRATA parent/leaf, local replay and Full-HD layout2 comparison.
Do not infer natural packing, photorealism or timing from test success.
New code has not been run on native hardware.


### Stage 19B2 — rounded facet grains

Use grain.layoutVersion=3 for bounded convex clipped ellipsoids. Retain the
same layout2 sites and axes; five half-spaces in normalized local space
produce deterministic flat and slanted facets with rounded remaining sides.
Clip the entire ray interval; the selected exit gradient yields its normal.
No larger candidate radius or new ABI bytes. Preserve legacy layout1/2,
metric guards and grazing fallback. CPU facet boundary tests, native exact
STRATA/repeat/local oracles, and layout3.csv + 12 full-HD comparisons versus
layout2. 19B1/19B2 build and hardware acceptance remain pending. Do not
claim physical grain packing or micro self-shadowing.


### Stage 19B3 — bounded micro-shadow visibility

Use grain.microShadowStrength=0..1, default 0. Existing U6 pigment.z
carries it; exact batch identity must include it. Trace from real primary
base/substrate/grain point toward sun in the same metric chart, reusing
canonical layout1/2/3 shapes. Exclude own grain; 3-cell range, <=32
candidates, fully lit incomplete query fallback. Apply to direct sun
visibility only, skip subtractive baked sun. Preserve depth and AO.
Require CPU segment/containment/budget tests, native no-sun/depth/repeat/
local/STRATA checks, 12 gallery comparisons against unshadowed layout3.
Not full substrate shadows or global illumination. No hardware evidence
for 19B1–3 yet; keep release_ready=false.

### Stage 19B4 — bounded packed faceted grains

Stage 19B4 adds opt-in grain.layoutVersion=4: size-biased radius sampling t*(2-t), same deterministic orientation and facet clipping, and center sampling inside the exact rotated ellipse's per-axis projected extent. For maxDiameter<=cellMetres, footprints are confined to canonical cells, with no projected overlap. One site per cell; density holes, aspect and height remain authored. CPU primary and micro-shadow rays share material grain geometry; GLSL/MSL use identical radius and packed-jitter helpers before substrate anchors. No new mesh, persistent sites, buffer bytes, extra candidates, or true global close-packing claim. Native tests and 12 Full-HD layout4 comparisons authored; source build, GPU acceptance and visual quality NOT RUN.

Keep layout4 CPU/shader primary and secondary site identity, exact footprint containment, material validation, legacy defaults, native/STRATA/local evidence and gallery layout4 markers in sync. Do not equate this with a new MACRO zoom tier or globally optimal packing.

### Stage 19B5 — bounded grazing-angle relief

Stage 19B5 replaces the hard cos(view)>=0.6 gate with smoothstep(0.2,0.6,cos) for analytical grain layouts 1–4, continuous height, shared anchors and directional micro-shadows. Angular fade scales the height field and shading weight, not a truncated ray. Conservative L1 travel limits: 60 height texels, plus an 8-grain-cell substrate reserve in composite; grain height <=0.5 cell and angle fade keep the combined sweep inside the existing 64-candidate guard. Layout1 uses swept enumeration below cos=0.6. Preserve hard caps, base depth and source coverage, no extra buffers, no temporal or silhouette claim. Front-facing ordinary materials are unchanged where travel caps are inactive; unusually high relief can now be scaled even above cos=0.6 rather than returning an incomplete result. Five Full-HD poses per material, including active grazing yaw 1.14 and inactive horizon yaw 1.42; 25 base/auto pairs, 45 layout comparisons, 15 micro-shadow comparisons. CPU/source/evidence tests authored; compile, native GPU, catalog and visual acceptance NOT RUN.

Keep CPU and both shader view fade functions, continuous substrate/anchor budget scaling, layout1 swept fallback, micro-shadow amplitude and five-pose evidence in sync. The near-horizon fallback is not the former 1.14 rad grazing pose. Do not treat authored or previous GPU tests as current hardware acceptance.

### Stage 19B6 — deterministic per-grain temporal prefilter

Stage 19B6: deterministic temporal-stability prefilter. Use each grain's actual minor diameter and chart footprint for its height and shading visibility; the material maximum remains only a conservative trace envelope. Smoothly attenuate grain normal and pigment by the normalized clipped upper-half ray chord near a tangent hit. Depth remains the actual admitted nearest ray hit, not a blended or invented depth. Directional micro-shadow rays use the same per-grain height and filtered chord; strongest weighted blocker wins, no additive shadow or nearest-tangent masking. CPU and MSL/GLSL parity, stable hashed identities, existing 64/32 candidate limits, no new buffer/history, no ABI or material schema change. New CPU tests and nine-pose native subpixel pan/reverse capture plus CSV; adjacent-frame HDR differences are diagnostic, not measured flicker suppression. Compile, Metal/Vulkan, catalog and visual acceptance NOT RUN.

Keep per-grain height admission identical in primary and shadow rays; use the conservative global maximum only for work bounds. Preserve exact depth and canonical IDs, bounded strongest-blocker visibility and the mandatory nine-pose native return marker. Do not equate stateless prefiltering or reverse-pose equality with proven temporal anti-aliasing or a real TAA history.

### Stage 19B7a — canonical temporal history admission

Stage 19B7a: canonical PRISMA temporal integration for static MACRO surfaces. Track actual encoded main opaque MACRO members with a bounded order-independent CPU fingerprint of applied route, source geometry/material revisions, buffer/range identity, GPU material state and world transforms. Pass via PostFrame into the existing per-view TemporalView; reject canonical HDR history on changed membership, transform, tier, material, unknown GPU-selected frontier, deforming/overridden source or local replay. Suppress inaccurate base-plane rigid/cutout velocity overlays only for marked MACRO depth members while canonical temporal is requested, allowing the existing actual scene-depth camera reprojection instead. Existing camera cuts, depth/neighborhood/reactive confidence, history quotas and retirement remain authoritative. No extra history textures or per-grain allocations. Whole-view conservative rejection, not motion-compensated moving grain reprojection; existing FP16 history depth cannot certify microscopic receiver identity. CPU fingerprint tests and 12 native jittered temporal captures (pan, movement, material, tier, off, cut, interleaved views) with actual resolve/admission stats authored. Compile/native GPU/catalog/visual acceptance NOT RUN.

Use the existing PRISMA owner; never allocate competing history. Do not equate admission with pixel-level history acceptance. Retain the conservative moving/unknown/local rejection until exact displaced previous receiver/LOD and motion evidence exist. The authored native test checks encoded resolve and CPU admission, not temporal quality.

### Stage 19B7b1 — bounded rigid displaced-depth motion

Stage 19B7b1 adds a bounded displaced-depth rigid motion route in canonical PRISMA. On a freshly cleared isolated scene attachment whose complete actual main-opaque command inventory consists only of one stable rigid MACRO node (up to 32 direct/canonical/CPU-MDI members), record a separate pose-free source/material/tier fingerprint and its rigid world matrix. Both prior and current proofs must match. Compose previous camera projection * previous world * inverse current world and use that same matrix for the existing actual depth-derived motion vectors and prior-depth validation. Suppress conflicting object overlays for this exclusive route and disable the jitter-only neighborhood depth rescue / previous sky acceptance during mapped motion. No new GPU texture, pass, shader ABI size or per-grain state. Moving isolated source retains history; mixed or uncertain scenes, local replay, scale/shear, material/LOD change and camera cut retain conservative rejection. CPU displaced-point transform oracle and native translated/rotated/mixed/interleaved-view admission fixtures authored; compile, GPU, catalog and visual acceptance NOT RUN.

Preserve complete exclusive source ownership and exact per-view prior stamp gating. The same previous receiver projection must feed both motion and temporal expected depth. Never apply the moving-node matrix to an unproven mixed depth attachment. Do not equate encoded admission with actual GPU velocity readback or exact previous grain identity.

### Stage 19B7b2a — native receiver identity producer

Stage 19B7b2a: opt-in native-centre temporal receiver producer (AIVERSE_MACRO_TEMPORAL_RECEIVERS=1). Reuse sealed actual main-opaque CPU-selected commands and existing MACRO native-centre model shader with identity crop. Rigid opaque model-only scene, up to 32 sources, <=1920x1080 pixels by area and <=32 Mi raster sites (conservative member*pixel budget); reject GPU-selected, custom, translucent, unsupported or incomplete sources and duplicate identities. PRISMA size cache owns one RGBA32F current metadata target (16 bytes/pixel), reuses scratch depth; no separate history texture. Metadata is replay depth, exact low/high owner words, ordinary/analytical route state. Synchronous PostFrame borrows frame-local owner->stable entity/node/model/primitive/range key, pose-free revision and world transform, tagged with exact view/fence/frame/extent and original native depth. CPU decoder checks coverage, two ULP native depth agreement, integral owner words and route; matching previous source compares stable key/revision, not transient owner. The production temporal resolver reports encoded publication only; previous pixel identity, local history rejection and multi-object GPU motion consumer remain pending. CPU contract tests and native two-owner readback/depth oracle authored. Build, native GPU, catalog and visual acceptance NOT RUN.

Require complete selected command inventory, exact borrowed native-depth/fence/view/extent, bounded source table and opt-in owner. Preserve selected replay order. Never compare raw owner tokens across frames or claim pixel-level history acceptance from the encoded publication alone. Keep source key/revision checks, native depth guard, and future per-pixel previous ownership consumer separate.

### Stage 19B7b2b — receiver-aware temporal resolve

Stage 19B7b2b: opt-in receiver-aware canonical HDR temporal resolve, no second colour history. One extra RGBA32F validated receiver history per admitted view (stable output grid, native D32 depth, exact previous owner words and route), written after use. CPU bounded mapping of up to 32 actual current/prior stable source keys and pose-free revisions to previous rigid receiver projections, independent of frame-local owner order. GPU reconstructs actual displaced native depth texel point, computes per-receiver velocity in the canonical resolve (not an exported motion texture), maps previous HDR taps to their prior owner words, rejects unknown/mismatched owner or route, out-of-bounds/background and prior FP32 depth mismatch. Current bilinear mixed-owner footprint rejects history; no jitter neighborhood depth rescue or cross-owner sharpening in this mode. Material/LOD revision change rejects only that source when remaining mappings valid. Same existing HDR colour ping-pong and per-view cut/resize/retirement, optional metadata stored after consumption; owner history included in memory accounting, total per-view history quota 32 B/px, <=4 live receiver histories. Native 1:1, no DoF/shutter blur/raster supersampling on this optional route, existing producer limits/flag and conservative fallback retained. CPU mapping/quota tests and native independent mixed rigid motion, actual local cold-HDR equality on edited source, view/cut/opt-out readback fixtures authored. Source build, shader compilation, GPU, catalog and visual acceptance NOT RUN.

Retain current/prior frame owner table matching, exact current depth guard, stable-grid previous metadata and previous owner/depth check on each tap. Never use raw owner tokens across frames. No duplicate HDR history. Keep receiver history allocation/retirement and diagnostic memory in PRISMA; preserve conservative fallback and native 1:1 gating. No claim of exported moving-object velocity or arbitrary scene support.

### Stage 19B8a — compact temporal history and adaptive replay admission

Stage 19B8a: lossless compact receiver temporal history and early/adaptive replay admission. Preserve raw current native RGBA32F receiver metadata; replace only verified previous receiver history with RGBA16F storing three exact numeric integer chunks (11+11+10 bits of native D32) and 2*bounded owner+routeBit, zero invalid. No depth quantization or reliance on half NaN/subnormal payloads. Validate compact source IDs 1..32 and decode prior taps before existing owner/route/depth checks. Private metadata 8 B/px instead of 16; total camera-private history quota 24 B/px instead of 32. Existing certified exclusive rigid route bypasses full native replay even with multi-source opt-in. Before replay, reject unsupported output scale, local tile/raster SSAA, motion blur/DoF, quotas, live-view cap, preflight failure, unsupported capabilities and known adaptive memory pressure. Scoped GPU hysteresis counts only distinct fresh completed view queries: two samples >=1.25*authored target suspend extra replay, four <=0.8*target recover; no synthetic timing and no default enablement. Existing canonical fallback and fence-retirement preserved. CPU bit-roundtrip and governor tests, native actual half readback exact D32 bits, isolated bypass and quota fixtures authored; source build, shader compile, native GPU, catalog and visual acceptance NOT RUN.

Keep raw current metadata separate from compact verified history. All depth chunks are exactly representable half integers, not quantized float depth. Bound owner tags and validate every previous tap after decoding. Do not equate replay admission, estimated bytes or governor state with measured GPU savings; require native half readback and completed scoped timing evidence. Do not broaden RHI typed render-target support as an implicit dependency.

### Stage 19B8b1 — native receiver MRT

Stage 19B8b1: experimental native receiver MRT (AIVERSE_MACRO_TEMPORAL_RECEIVERS=1 plus AIVERSE_MACRO_TEMPORAL_MRT=1). Homogeneous RGBA16F scene colour and compact current receiver metadata share the actual native depth attachment and the original sorted opaque direct geometry sequence. The fragment-only permutation leaves vertex source and PBR colour expressions unchanged, writes exact packed depth/owner at every return, retains programmable depth only for modes 2–4 and ordinary fixed-function depth for 0/1. Preflight every supported source and permutation; preserve checked source order/ranges, commit actual command provenance only after complete encoding. On partial failure clear native colour/depth and continue normal renderer then legacy replay; no partial receiver publication. PRISMA same size-cache role switches raw FP32 replay vs compact FP16 native MRT with fenced retirement; temporal store/resolve decode the current format and keep prior history interoperable. Isolated rigid fast path still bypasses both. Initial gate: complete model-only rigid opaque direct scene, authored tier caps, no instancing/MDI/GPU selection/auto detail/geometry clusters/conflicting G-buffer or custom passes. No separate geometry replay on successful native path; one extra attachment, existing receiver history store retained. At Full HD current+prior compact metadata and HDR ping-pong total 63.28 MiB (known image bytes, not total VRAM), vs 79.10 for compact-history replay. Shader source tests for modes 0–4 and native mixed motion HDR/depth/owner parity plus fallback/format transition fixtures authored. Compile, native GPU, catalog and visual acceptance NOT RUN.

Do not treat the direct-only admission as arbitrary scene support. Require complete actual selected source order and checked encoding before committing metadata. On partial native failure clear the freshly owned colour/depth transaction and run the original path; no partial provenance. Keep native metadata compact, ordinary fixed depth unchanged, and the same PRISMA cache/history owner. Preserve replay fallback and per-view scoped GPU admission. Require actual GPU readback and native parity, not a claimed measured speedup.

### Stage 19B8b2 — native CPU-instanced receiver MRT

Stage 19B8b2: extend experimental native receiver MRT to actual CPU-instanced direct batches. Share the original sorted contiguous batch boundaries and instance limit with the ordinary renderer; certify exact geometry/ranges, rigid members and homogeneous material grouping, reject rather than regroup. The existing per-instance 144-byte U0 lod.z (unused when material palettes are excluded) transports exact compact owner IDs 1–32 through existing flat varyings; route is common per batch in U7. No new vertex outputs, mesh, texture, U0 stride, or per-instance GPU allocation. Preflight every source and native permutation, issue one checked indexed draw per original batch, publish one source/ordinal per member and actual batch/draw counters only after all batches succeed. Failure clears native colour/depth and returns to ordinary rendering/replay. MDI, GPU-selected ICB/STRATA, automatic detail, nonrigid or ambiguous geometry remain unadmitted. Source shader tests now cover 1 and 32 instances and existing GLSL/SPIR-V compile checks; native oracle authors real same-primitive/material two-instance HDR/depth and per-pixel stable owner parity against raw replay, independent motion, actual instance statistics and MDI fallback. New compile, GPU, performance and catalog results NOT RUN.

### Stage 19B8b3 — native CPU MDI receiver MRT

Stage 19B8b3: native receiver MRT for one deterministic homogeneous same-Model CPU MDI group (max 32 members, actual primitive-run threshold, modes 0–2). The ordinary cache-miss and native paths share the ordered CPU command packer; exact firstInstance, instanceCount, vertex/index ranges and primitive order preserved. Native uses the existing snapshot-on-update indirect buffer and real RHI multi-draw submission, not per-source draws. Native receiver route is compiled as a literal, eliminating U7 and avoiding Metal buffer 8 conflict with ICB PBR argument textures. Metal admits only marked homogeneous RGBA16F two-target receiver permutations; stale U7 snapshots no longer overwrite the PBR fragment argument table. Complete transaction publishes per-member identity, actual indirect and instance counters after success; failure clears scene colour/depth then resumes original renderer/replay. Multi-group, cross-model, adaptive/palette/VT/height, GPU-selected paths remain fallback. Authored source checks and native 16-run/32-member mixed motion HDR/depth/owner/readback parity with actual MDI counters. Pooled Metal mandatory evidence; Vulkan capability-conditioned. Build/shader compile/Metal/Vulkan/catalog NOT RUN.

### Stage 19B8b4 — mixed CPU groups and height MDI

Stage 19B8b4: native compact receiver MRT consumes a bounded ordered sequence of direct, CPU-instanced and same-Model CPU MDI groups. The ordinary and certified scans share exact compatibility predicates, group cap and primitive-run threshold; native preflight rejects any unsupported member/group without regrouping, and stages one immutable command list per MDI group. firstInstance is local to its original instance array; owner remains frame-local per source. Reuse snapshot-on-update indirect buffer with separate submissions, commit counters/source table only after complete encoding. Existing Metal PBR argument table now exposes resident height tex13 at ID 26 for modes 3/4, with mutually exclusive direct texture declaration, explicit fragment residency and mandatory PBR ICB pipeline. GPU-authored ICB refuses these CPU-only permutations. No extra texture/mesh, U0 stride or receiver-history change. Authored two-group 32-member height/composite case and 19-member mixed direct/instanced/composite MDI case, native HDR/D32/source/motion and actual submission-count oracles, strict capability-specific evidence. Adaptive/palette/VT/cross-model MDI, automatic detail, GPU-selected and nonrigid sources remain fallback. Build, shader compiler, Metal/Vulkan, performance and catalog NOT RUN.

### Stage 19B8b5 — GPU-selected STRATA receiver MRT

Stage 19B8b5: extend native receiver MRT to Vulkan GPU-selected STRATA. Share the exact ordinary pass/pose/material/source-revision packet admission, borrow the existing guarded GPU-authored indirect buffer and capacity unchanged, and bind one original source instance with frame-local owner. Do not read back, reconstruct or reselect the GPU cut; validate command extent/budget and reject ambiguous CPU grouping of a packet. Commit actual GPU submission counters/provenance only after complete transaction; no estimated triangle count. GPU frontier identity is not stable geometry: mark its source current-only even if a persistent entity ID exists; allow transient ordinary sources in the same STRATA transaction as current-only. Stable ordinary receivers still map independently, but current-only sources never map in either temporal direction; canonical fallback remains uncertain. GeometryScene retains persistentId=0 and existing selector/lifetime ownership. Authored CPU mapping regressions and Vulkan real pooled metadata/guarded compute parent-to-leaf, native HDR/D32/owner parity, cold-colour rejection, stable neighbor history, and wrong-view fallback; asynchronous cut readback diagnostic only. Metal STRATA GPU draw not supported by existing route, GPU ICB/automatic detail and adaptive/cross-model CPU selection remain fallback. Build, shader compiler, physical GPU and catalog NOT RUN.

### Stage 19B8b6a — native GPU ICB base receivers

Stage 19B8b6a: first native Metal GPU-authored ICB receiver integration for existing homogeneous rigid opaque base-material groups beside analytical CPU MACRO surfaces. Preserve the actual GPU-encoded token prefix/member order, followed by the same sorted CPU routes; reject any unresolved GPU single, overlapping CPU batch, heterogeneous/graph/VT/material palette/LOD group or failed ticket. Pack unique compact owner in the existing CPU-authored GPU instance snapshot lod.z (144-byte stride) only for opted-in bounded views. Validate source commands and exact owner mask, execute the original GPU ICB with its GPU_INSTANCE_BUFFER native MRT PBR pipeline, never expand into per-source CPU draws. Metal rejects CPU/height permutations and missing owner masks; consumed native tokens cannot rewrite in-flight uniforms/arguments during fallback (ordinary renderer uses its existing failure route). GPU ICB sources are current-only; stable CPU MACRO receivers retain independent history. No new persistent GPU allocations. Authored CPU owner-lane tests and a separate explicit physical Metal fixture comparing actual ICB prefix HDR/depth, unique owner readback, mixed-history rejection and opt-out; mandatory evidence parser marker. Active MACRO materials themselves are still excluded from GPU ICB; fused grain/height modes, heterogeneous/per-command ICB, GPU single route, automatic detail and cut-history certification remain future work. Build, shader compiler, physical GPU and catalog NOT RUN.

### Stage 19B8b6b — fused MACRO GPU ICB

Stage 19B8b6b: explicit AIVERSE_MACRO_GPU_ICB=1 enables homogeneous rigid built-in MACRO materials in the original Metal GPU-authored ICB route. Physical mode 1=colour, 2=grains, 3=height, 4=composite, retaining logical MACRO1–3. Existing GPU instance record and command token are unchanged. Shared exact material profile/normal/height/revision checks, fixed source ranges and live homogeneous resource ticket; no per-command PBR/VT, GPU LOD, automatic detail, graph or custom/deformed sources. Shader mode tag and shared U6 contract (48/112 bytes) enforce correct GPU-instance PBR argument variant. Height uses original resident linear RGBA8 chart at argument ID 26; explicit residency, no new textures. Native MRT preserves original token/member order, compact owner and actual physical mode. Source argument attachment for scratch provenance requires explicit fused certification and one fixed range; selected GPU receiver histories remain current-only. Protected consumed tokens cannot overwrite in-flight argument buffers on fallback. Real Metal fixture extended for all four modes, CPU/GPU ordinary/native HDR/D32 parity, actual token counters, owner and independent history checks, positive relief and disabled route. CPU ABI and source-provenance regressions plus strict evidence markers. Build, shader compiler, physical GPU and catalog NOT RUN.

### Stage 19B8b7 — automatic native receiver detail

Stage 19B8b7: one shared native/ordinary batch screen mask and analytical eligibility, original full-view resolution/metric projection, union over all actual members. Base/colour retreat retains opt-in native receiver MRT if a MACRO-capable material is present, and mode changes cannot match old receiver mappings. Fixed-range homogeneous Metal GPU ICB can select all physical modes including deliberate Base when mask=0; reject accidental base shader downgrade. CPU portable STRATA aliases use their actual selected primitive bounds and borrowed source proof, current-only history because index offsets may be reused across cuts; Vulkan GPU-selected STRATA and unknown LOD retain authored detail conservatively (no readback or CPU cut selection). Authored approach/retreat and physical ICB four-tier regressions, CPU mask/admission tests and strict evidence. Existing rigid fast path, quotas and unsupported-route fallback retained. Build, shader compiler, physical GPU and catalog NOT RUN.

### Stage 19B8b8 — MACRO Focus (far defocus)

Stage 19B8b8: PRISMA MACRO Focus, a presentation-only far depth-of-field effect driven by the highest actually submitted logical MACRO tier and metric camera projection. The default follows submitted MACRO detail and centre D32. At close range the focal plane tilts about the camera horizontal axis. Outside the protected focal interval, the automatic circle of confusion grows gradually with metric separation and approaches its aperture limit in the far background. Full-frame overview remains sharp once the vertical half extent at focus reaches 18 cm. Set `AIVERSE_PRISMA_MACRO_FOCUS=0` to disable the default, or supply explicit per-view settings. Authored DoF and tilt-shift retain priority.

```cpp
// Per LENS/PRISMA view; global opt-in is not required for this override.
Prisma::MacroFocusSettings focus;
focus.maxBlurPixels = 18.f;          // 0..24 native pixels
focus.strength = 1.f;
focus.autofocus = true;              // current centre D32, target fallback
focus.focusDistanceMetres = 0.f;     // >0 sets fixed camera-space focus
focus.sharpRangeFraction = .20f;
focus.minSharpRangeMetres = .002f;
focus.fullBlurHalfHeightMetres = .02f;
prisma.setViewMacroFocus(viewId, focus);
// focus.enabled=false disables that view even if the global flag is set.
```

### Stage 19B8b9 — MACRO autofocus adaptation

Stage 19B8b9: per-view GPU MACRO autofocus adaptation. Optional checked 1x1 RGBA32F ping-pong stores filtered and current metric focus plus filtered tier radius cap; no runtime readback. Default responseSeconds=.15 (0 stateless, 2 max), exponential time response, 100 ms delta cap and 2 s idle reset. Current and filtered focal planes both protected; radius can ramp up but never exceed the current tier cap. Fixed focus, disabled/failed/skipped passes, explicit cuts, resize, changed depth projection and unsupported RGBA32F do not reuse old state. Fenced retirement and per-view memory accounting; no changes to canonical colour/D32 history or geometry. CPU policy and actual native 1x1 readback/transition/interleaved-view/cut/opt-out fixtures authored; strict native evidence requires actual adaptation PASS, unsupported devices retain stateless runtime fallback but cannot certify this feature. Native compilation, shader compiler, physical GPU and catalog NOT RUN.

`Prisma::MacroFocusSettings::responseSeconds` sets the optical time constant. Set it to `0` for the original stateless autofocus. `macroFocusMeterEncoded` reports the committed 1x1 meter; `macroFocusHistoryUsed` reports encoded prior-state use, not a measured depth. `macroFocusHistoryForDiagnostics` returns a borrowed per-view handle only for an admitted frame; runtime never reads it back.

### Stage 19B8b10 — MACRO autofocus spot

Stage 19B8b10: foreground-biased nine-probe MACRO autofocus spot in the existing 1x1 GPU meter. Default autofocusSpotPixels=3 native pixels, integer 0..8, zero is centre-only; bounded to distinct pixels on tiny targets. Keep valid nearer centre; otherwise choose second-nearest valid D32 sample, rejecting a lone nearer off-centre hit and sky/invalid samples. If no eligible sample, use the existing camera target. Same jitter UV as native meter. At most eight extra depth fetches total per metered view per frame, no additional pass, texture, history bytes or runtime readback. Spot-spacing changes cold seed; far-only gather protects the selected current and filtered planes; when the centre is farther than a supported near edge it can intentionally blur. Stateless/unsupported meter remains centre-only. CPU spot oracle and actual near-edge versus far-centre native readback, raw HDR/D32 parity, and radius-change reset fixtures authored with strict evidence. Source anchor and manifest structure checked; native compilation, shader compiler, physical GPU and catalog NOT RUN.

`Prisma::MacroFocusSettings::autofocusSpotPixels` sets native pixel spacing (0 = original centre-only meter; default 3). `PrismaStats::macroFocusSpotPixels` reports the encoded spacing, zero for disabled/stateless fallback. The effect remains optional, native-size HDR only, and independent of MACRO geometry selection.

### Stage 19B8b11 — MACRO adaptive disk bokeh

Stage 19B8b11: deterministic equal-area golden-angle far bokeh in existing MACRO focus gather. MacroBokehMode LegacyRings=0 (24 taps), UniformDisk=1 (24 taps), AdaptiveDisk=2 (default, 24 to 48 taps). Second rotated 24-site group ramps by smoothstep at native CoC radius 8..16 px, not a hard weight switch; disk onset blends from the sharp copy at .25..1.25 px. Clipped disk rejects outside taps and renormalizes. Snap colour sample to the actual texel before sampling jitter-adjusted D32, use actual snapped pixel distance for disk footprint reach, preserve sharp foreground, alpha and canonical HDR/D32. Legacy rings available with corrected depth alignment. No new passes, textures or history; additional per-pixel cost bounded by 24 extra depth/colour taps at large radius. CPU disk area/moment/ramp checks and native matched checker, independent repeat, isolated far highlight and sharp foreground captures authored, strict evidence updated. Native compilation, shader compiler, physical GPU and catalog NOT RUN.

Set `Prisma::MacroFocusSettings::bokehMode` to `macro::MacroBokehMode::LegacyRings`, `UniformDisk` or `AdaptiveDisk`. `PrismaStats::macroFocusBokehMode` and `macroFocusBokehTapLimit` report the encoded policy and upper bound, not measured per-pixel work. Current depth-aware gather is a bounded artistic far-defocus approximation, not physical aperture scattering or an upscaled/transparent-depth solution.

### Stage 19B8b12 — MACRO bokeh budget

Stage 19B8b12: resolution/quality-aware MACRO adaptive disk budget and precomputed aperture coordinates. Automatic default: High up to FHD 48 taps max, above FHD through UHD 24, above UHD 12; Medium up to FHD 24, above FHD 12. Small radius <=3 px uses 12 even sites, odd sites fade in at 3..6 px where admitted, rotated extra group 8..16 px where admitted. MaximumQuality override preserves 24/48 sampling at any extent, Economy caps at 12; explicit LegacyRings/UniformDisk stay 24. Static 48-point equal-area table shared numerically by C++ and shader, removing disk per-tap trig and radial sqrt. Reuses existing uniform lanes, passes, textures and history. Preserves native colour/depth pairing, foreground rejection and normalized weights. Stats report encoded maximum, not observed GPU samples or time. CPU policy/geometry tests and actual native matched economy/max checker fixture authored; optional AIVERSE_MACRO_BOKEH_BUDGET_REVIEW=1 adds real FHD and 4K captures. Fixed prior fixture's invalid Capture field reference. Source structure checked; native build, shader compilation, physical GPU and catalog NOT RUN.

Use `Prisma::MacroFocusSettings::bokehBudget = macro::MacroBokehBudget::Automatic` (default), `MaximumQuality` or `Economy`. Budget is deterministic from native pixel area and PRISMA quality; no timing feedback or measured speedup is claimed. Native lens radius is still in pixels, capped at 24. The 4K High upper bound drops from 48 to 24 non-centre taps, not from 48 to 24 measured milliseconds.

### Stage 19B8b13 — MACRO bokeh scoped GPU governor

Stage 19B8b13: opt-in MACRO lens Automatic bokeh now consumes fresh distinct scoped whole-view GPU timings through existing Prisma::acceptViewGpuTiming, with authored bokehTargetGpuMs default 16.67 (0 disables, positive clamped 4..50). Native extent/quality ceiling remains authoritative. Lower one step 48->24->12 after three consecutive samples above 115% target; raise one step after twelve below 80%, four accepted-sample cooldown after either transition. Deadband clears streaks, duplicate tokens do not advance, gaps/stale/invalid samples clear streaks and hold current cap; cold seed baselines existing sequence, no timing initially retains extent budget. Explicit maximum/economy/legacy/uniform bypass; fixed-focus and autofocus share only the CPU policy, not history. Per-view state commits only on successful gather, invalidated on skip/cut/resize/policy change, retired with view. Freshness requires nonzero completed fence at host readout within 8 completed-fence increments; not actual query submission age. No CPU timing fallback, nested queries, new shader uniforms or GPU allocations. CPU hysteresis/guard tests and actual native renderer integration with injected synthetic timing values on real fences authored. Stats distinguish extent ceiling, effective cap, fresh consumed whole-view timing and pressure limitation, not measured bokeh cost. Native build, shader compilation, physical GPU and catalog NOT RUN.

`Prisma::MacroFocusSettings::bokehTargetGpuMs = 16.67f` targets total scoped view GPU work, not the lens alone; `0.f` restores extent-only Automatic. Only already completed host-fed samples participate. After a successful pass, `macroFocusBokehCeiling`, `macroFocusBokehTapLimit`, `macroFocusBokehTimingAdaptive`, `macroFocusBokehTimingUsed`, `macroFocusBokehTimingLimited` and `macroFocusBokehGpuMs` describe actual encoded policy and the newly consumed sample, if any. Changes are discrete and hysteretic, not cross-faded between quality caps. Without fresh timing an existing reduction is held until valid recovery or reset.

### Stage 20A — material-specific microstructure

Stage 20A: material-family authoring defaults and real directional synthetic appearance. Nine explicit v1 presets (sand, stone, wood, brushedMetal, polishedMetal, glass, concrete, fabric, rust) expand into existing MaterialProfile geometry/appearance parameters, overridden by explicit authored fields. Smooth glass/polished metal default to Off; no transmission, metallic, roughness or other PBR override. Add Isotropic/FibresU/FibresV/BrushedU/BrushedV appearance patterns, 8x or 32x along the canonical metric chart axis, conservative shortest-axis footprint fade, stable seeds and unchanged legacy isotropic field. CPU, GLSL, MSL use identical power-of-two coordinate scaling; U6 keys.y low 8 bands, next 8 pattern, existing 48/112-byte ABI, analytic layout remains keys.w. Material equality/hash include pattern; receiver/temporal signatures consume the existing material hash. glTF extras and C++ material-library validators accept preset and appearance.pattern; actual normal/height/PBR admission remains. Wood gallery uses directed colour. This is colour morphology, not explicit fibres, pores, scratches, anisotropic BRDF, woven yarn geometry or glass micro-optics; Studio editor controls and those geometry/optical routes remain pending. CPU parser/preset/packing/coordinate/filter tests and native directional A/B/repeat/D32 oracle authored. Build, shader compiler, physical GPU and catalog NOT RUN.

```json
{"version":1,"preset":"wood","tileMetres":[0.30,0.15],
 "appearance":{"pattern":"fibresU","strength":0.55}}
```

| Preset | Existing geometric route | Appearance morphology |
|---|---|---|
| sand | Granular, packed faceted grains | Isotropic grain-local pigments |
| stone | Normal-derived height, cap 2 | Isotropic mineral-like colour field |
| wood | Normal-derived height, cap 2 | FibresU |
| brushedMetal | Colour only, cap 1 | BrushedU |
| polishedMetal / glass | Off | Existing PBR only |
| concrete / rust | Granular | Isotropic |
| fabric | Colour only, cap 1 | FibresV |

Explicit authored mode, metric scales, grain and appearance parameters override preset defaults. `tileMetres` remains required for enabled profiles. Preset dimensions are artistic starting values, not measured physical material constants. Orientation is along the existing canonical UV axes; arbitrary direction maps, geometry-specific fibres/pores/fractures, layered wetness/coating, and transmission/microfacet refinement are future work. MACRO1/2/3 remain common logical detail tiers, not material family names. No new mesh, persistent element, texture, UBO size or rendering pass.

### Stage 20B — analytical fibre segments

Stage 20B: bounded analytic fibre segments in existing MACRO3 geometry. Grain layoutVersion=5 aligns the major axis with metric chart U, 6 with V. Each is a seeded tapered upper-half ellipsoid with cell-contained footprint, authored length in min/maxDiameter, transverse aspect sampled [minAspect,min(.25,2*minAspect)] with valid minimum .02.. .25; max length <= cell, existing height envelope. New layouts skip facet clipping (3/4 only). Existing ray intersection yields actual depth/normal, standalone and normal-derived substrate composite, stable IDs/pigment, short-range directional visibility from the same shapes and existing 64/32 candidate caps. Coarse admission and footprint fade use transverse width, not length. Existing U6 keys.w and 48/112-byte ABI; no new geometry buffers, texture allocations, passes or ECS state. Wood preset now expands to Granular cap 3/layout 5 with normal-derived substrate; fabric remains colour-only pending weaving. Studio explicit layout 5/6 and appearance pattern editing exposed, typed native patch validation extended. Preset expansion/selection UI still pending. Reference explicit-point sampler retains its distinct historical surfaceId/64-bit namespace, adds aligned bounded morphology (not exact native point/depth parity). Authored CPU ray/shape/filter/anchor/secondary/ABI and native standalone/anchored U/V/repeat/local/portable STRATA evidence; Studio tests authored. This is finite fibre segments, not continuous curved fibres, bundles or woven topology. Native compilation, shader compiler, physical GPU and catalog NOT RUN.

```json
{"version":1,"preset":"wood","tileMetres":[0.30,0.15],
 "grain":{"layoutVersion":5,"cellMetres":0.0012,"minDiameter":0.0008,
 "maxDiameter":0.00114,"minAspect":0.1,"maxHeight":0.00009},
 "appearance":{"pattern":"fibresU"}}
```

In layouts 5/6, diameter fields mean **long-axis length**, not fibre width. Actual transverse width is length times the sampled aspect ratio. U/V are canonical authored metric chart directions. Switch both geometry layout and appearance pattern independently as needed. Continuous normal-derived substrate is retained with a compatible resident chart; legacy layouts 1–4 retain their original meaning. Existing source coverage and positive-ray depth bound remain; no new silhouettes outside the source triangle. No authored yarn crossings, bent or multi-cell fibres, directional BRDF, or new physics.

### Stage 20C — porous microstructure and snow foundations

Stage 20C: analytic porous rims in existing MACRO3 positive-depth geometry. Grain layoutVersion=7 subtracts a central elliptical cylinder (normalized radius .45) from the bounded upper ellipsoid. Exact ray interval subtraction selects the nearest solid piece for the primary ray and first solid piece for secondary light rays; inward wall normals are geometric, cavity floor remains original base or compatible substrate. This is negative relief relative to the raised rim, NOT depth behind the original mesh, holes through objects, free-form crack networks or arbitrary signed depth. Own-cell microshadow exclusion remains for surface hits; cavity floor can see rim occlusion, but full self-shadowing and multi-bounce cavity optics are not certified. Shape remains cell-contained with bounded height, existing 64/32 primary/secondary candidates, rim-width footprint/admission filtering and existing 48/112-byte GPU ABI. Explicit point/surfel reference cannot model cavities and falls back to aggregate instead of emitting a false solid. Added porousStone, porousConcrete, leather and snow, packedSnow, frost, ice presets; loose snow and frost are distinct granular proxy profiles, packed snow uses normal-derived relief, smooth ice defaults Off so PBR owns optics. Snow presets do not override base colour, roughness, transmission or scattering. Hexagonal plates/columns, six-arm dendrites, snowflake instances and snow optics are next stages, not delivered here. Studio shape layout 7 exposed. CPU interval/shape/normal/filter/ABI/parser and Studio tests plus native pore floor/rim, repeat, standalone/anchored, local, STRATA and loose snow aggregate fixtures authored. Full native compilation, shader compiler, physical GPU, Studio and catalog NOT RUN.

```json
{"version":1,"preset":"porousStone","tileMetres":[0.30,0.30]}
```

```json
{"version":1,"preset":"snow","tileMetres":[0.12,0.12]}
```

The new presets are optional authoring defaults; all metric values are illustrative starting points. Their optics remain in the existing PBR material. Snow/frost are not a new physics system, nor a renderer for airborne particles. The future crystal morphology should use the same deterministic, metric shape contract for surface crystals and, through a shared bounded evaluation interface, independent SpectraFX snowflake particles. Keep state/accumulation, melt and transport in genre-independent world/nature/terrain systems, not in presentation MACRO. Do not equate faceted aggregate proxies with sixfold crystalline morphology. Existing modes, presets and layout 1–6 retain their meanings.

### Stage 20D — crystal and snowflake microgeometry

Stage 20D: analytic hexagonal crystals and sixfold branched snowflakes. Layout 8 is a hexagonal prism, layout 9 is a central hexagonal prism plus six radial stems and twelve side branches (19 convex components). Exact clipped ray intervals choose the last exit for a primary ray or first entry for a light ray. Component chord is conservative for edge filtering, not integrated union coverage. Stable seeded lengths and a seeded material-chart rotation preserve sixfold symmetry within each flake. Shapes fit the existing bounded circular cell footprint and positive height envelope. Layouts 8/9 require minAspect=1; branch-width admission and fragment filtering avoid generating unresolved flakes. Shared normalized C++ shape contract is independent of scene/particle state; GLSL/MSL implement the same shapes and existing 64/32 primary/shadow candidate caps. Broad-phase slab rejection precedes piece clipping. No new mesh, GPU buffer, texture, pass or ABI. Explicit point/surfel reference falls back to aggregate for these non-ellipsoid shapes. Frost now uses hexagonal crystals; iceCrystals and snowflakes presets added, distinct from loose/packed snow and smooth ice. PBR optical parameters are unchanged. Studio layout 8/9 validation and explicit editing exposed. Airborne snowflakes, true volumetric ice optics, snow accumulation, and physically simulated crystal growth are not implemented. Authored CPU interval, symmetry, branch-gap, orientation, shadow, anchor, ABI, preset and Studio tests plus native hex/flake depth-gap, repeat, standalone/anchored/local/STRATA fixtures; full native build, shader compiler, physical GPU and catalog NOT RUN.

```json
{"version":1,"preset":"snowflakes","tileMetres":[0.12,0.12]}
```

```json
{"version":1,"preset":"iceCrystals","tileMetres":[0.12,0.12]}
```

Layout 8 uses the normalized regular hexagonal footprint (apothem 0.8), thickness from the existing maxHeight. Layout 9 uses the same hexagonal family for a central hub (apothem 0.20), stems and paired branches; the two seeded length parameters are shared by all six arms, preserving symmetry rather than independently perturbing each arm. The normalized shape coordinate convention is xy within unit radius and z in [0,1]. Existing diameter/cell values describe physical size, not screen pixels. At most 19 convex pieces are clipped per admitted crystal candidate, after a common slab broad phase; existing 64/32 candidate limits are not timing guarantees. Intersections retain the source triangle coverage and ordinary PBR integration. Use `snow` for aggregate granules, `packedSnow` for compact height relief, `frost` for small hex crystals, `iceCrystals` for larger plates/columns, `snowflakes` for settled branched crystals, and `ice` for base optical material. The grain profile's minAspect must equal 1 for 8/9 so that metric sixfold symmetry is not silently distorted. Shape lengths and sizes are illustrative artistic defaults, not measured snow crystal growth laws.

`MacroCrystal.h` defines a reusable normalized ray-shape contract without ECS or particle state. A future SpectraFX adapter must supply per-particle orientation, size, thickness, seed and coverage policy. The present feature does not render airborne snowflakes or provide transmission/subsurface scattering or accumulation/melt simulation.

### Stage 20E — optical microfacet refinement

Stage 20E: independent optical microstructure for opaque PBR MACRO materials. AppearanceProfile adds roughnessVariation and anisotropy, each 0..1 and default 0. Packed into the formerly unused high two bytes of U6 keys.y; low band/pattern bytes, tier/layout and 48/112-byte ABI unchanged. Optical-only materials can select the existing appearance route even at zero albedo strength. Coherent metric, independently salted, single-band roughness field uses the authored firstScaleMetres and pattern axis scaling; signed variation is bounded by symmetric headroom around the existing roughness in [.045,1], then the original specular anti-aliasing runs. Anisotropic GGX direct-sun lobe with bounded alpha axes and height-correlated Smith masking smoothly blended from the legacy masking as strength increases; transformed UV axis reconstructed from source position/UV derivatives and projected onto final shading normal. Brushed/Fibres V chooses V, other patterns U. Optical fields fade with the existing conservative physical footprint, retain source derivatives and widen the field footprint for analytic hits. Directional appearance is not an explicit cut scratch or normal perturbation, and does not change depth. Local-light/environment BRDFs remain isotropic; they receive the refined scalar roughness. No added specular lobe, new mesh, texture, pass or GPU buffer. Existing F0, PBR ownership and depth admission remain. Defaults set in brushedMetal, wood and fabric; smooth glass/polished metal/ice stay unchanged. Parser, native library and Studio explicit fields updated; material hash/equality include optics. CPU, source/shader, native optical-only U/V, no-sun, roughness, depth, composite and STRATA checks authored. Full engine, shader compilation, physical GPU and catalog NOT RUN.

```json
{"version":1,"preset":"brushedMetal","tileMetres":[0.20,0.20],
 "appearance":{"strength":0,"pattern":"brushedU","firstScaleMetres":0.00008,
 "roughnessVariation":0.45,"anisotropy":0.8}}
```

The base metallic-roughness material still owns albedo, metallic, Fresnel and roughness. MACRO adds a resolved, achromatic spatial variation to that roughness; the brush pattern stretches its correlations along the material UV axis rather than along screen pixels. Both optical controls are independent of colour strength. Positive values are quantized to UNORM8; values below half a step encode zero. No optical detail is drawn when the band cannot be resolved. The direct-sun GGX distribution narrows along the pattern axis and widens across it, with bounded roughness axes. The legacy direct specular term is replaced, not added twice. The direct lobe transitions continuously from legacy masking toward correlated Smith masking; physical energy conservation for a complete anisotropic BRDF/IBL is not certified. Local lights and indirect illumination are still isotropic. The new implementation has no carved scratches, independent scratch depth, transmission, snow multiple scattering or new environment convolution. The existing rigid opaque normal-map admission and unsupported-path fallback remain authoritative.

### Stage 20F — resolved dielectric micro-optics

Stage 20F: resolved dielectric micro-optics on the existing opaque MACRO PBR path. AppearanceProfile adds dielectricIor (0 legacy, 1..2.5 authored) and diffuseCoupling (0..1), packed into U6 keys.z bits 8..15 and 16..23; tier remains low 8, reserved top byte stays zero, 48/112-byte ABI unchanged. IOR is quantized to 255 valid codes with 0 disabled. Micro-optics-only materials admit the existing appearance path at zero albedo/roughness/anisotropy strength. Conservative source or widened analytic-hit metric footprint fades the correction to the original PBR at unresolved scales. Dielectric F0 uses ((IOR-1)/(IOR+1))^2; exact unpolarized air-to-dielectric Fresnel corrects the existing direct-sun Schlick lobe only for the dielectric fraction. Existing ambient/local-light/SSR approximations use the adjusted scalar F0 where already supported by admission, not a new BRDF or new capture. Optional diffuse coupling multiplies existing direct diffuse by a bounded incident/exit interface transmission factor, bypassing the authored thin-sheet and legacy SSS paths. No added light or volumetric scattering, no background read or transparent refraction, no depth/normal/alpha change. Shared CPU two-medium Snell/Fresnel/TIR and Beer-Lambert reference utilities are available for a future optical transport route; they are not yet a transparent renderer. Snow, packedSnow, frost, iceCrystals and snowflakes opt into illustrative ice IOR 1.31 and bounded coupling; frostedGlass is a new explicit opaque surface proxy with IOR 1.50 and micro-roughness. Existing glass/ice/polishedMetal Off defaults preserved; transparent and incompatible SSS/graph paths remain original PBR. Native parser/Studio fields, hashing, CPU/source/native fixtures and strict evidence updated. Full engine, shader compiler, physical GPU and catalog NOT RUN.

```json
{"version":1,"preset":"iceCrystals","tileMetres":[0.12,0.12],
 "appearance":{"dielectricIor":1.31,"diffuseCoupling":0.65}}
```

`dielectricIor=0` keeps the legacy dielectric normal-incidence reflectance 0.04; a positive value in [1,2.5] is a local resolved microstructure interface, NOT an intrinsic far-LOD optical replacement. `diffuseCoupling` is a fractional attenuation of the original direct diffuse term, not diffuse transmission into the scene. The correction fades over footprint/firstScaleMetres 0.125..0.5. Fully metallic materials retain their metallic reflectance and have no diffuse term. IOR does not introduce scene-color refraction or a transparent route. The existing MACRO admission still requires a compatible normal-mapped opaque PBR material and excludes conflicting passes. Smooth ice/glass remain ordinary PBR; use `frostedGlass` only for an explicitly opaque approximation. The reference `MacroMicroOptics.h` provides two-medium interface and absorption primitives for future bounded transmission/volume integration. No physical snow BSSRDF, full energy-conservation certification, refraction through multiple surfaces, or anisotropic IBL claim is made.

### Stage 20F2 — dielectric slab transmission

Stage 20F2: opt-in single-layer dielectric slab transmission for ordinary alpha-blended HDR PBR models. Independent TransmissionProfile strength, IOR, metric thickness and RGB absorption coefficients; bounded parallel-interface Snell displacement, exact unpolarized Fresnel at entry and exit, first-pass Beer-Lambert transmission and existing approximate GGX/environment/local reflection. No energy added by omitted internal reflections. Reuses Renderer3D's existing opaque HDR/color-depth snapshot and depth-restoring blit; may trigger that capture/blit and its size-cache allocations when no other consumer requested them. Separate phase-2 shader key and 32-byte U6 packet; opaque MACRO1/2/3 48/112-byte ABI, depth output and GPU ICB remain unchanged. Single-sided rigid normal-mapped nonmetallic AlphaMode::Blend, with ordinary alpha as coverage and no transparent depth-after flag. Original sorted blend/depth test retained; same-pixel opaque depth and color checked against virtual exit, 32-pixel displacement clamp, one distorted and one undistorted fallback at most, legacy PBR on failure. Current-view capture readiness reset on entry and after phase 2; no attachment feedback. Excludes low quality, non-HDR, loaded main attachments, mirrors, conflicting forward SSR/RT, local MACRO tile replacement, environment/SSS/graph/VT/dynamic GI and unsupported draw routes; no automatic transparency or shadow flag mutation. clearGlassSlab and clearIceSlab presets plus typed Studio fields. Only the opaque background is refracted, not other translucent layers, and no offscreen/world ray march, caustics, spectral dispersion, true closed-mesh thickness, or volume scattering. CPU reference, parser, source shader, native HDR color-boundary/absorption/depth/repeat/fallback and Studio fixtures authored; full native build, shader compilation, physical GPU and catalog NOT RUN.

Example `aiverseMacro` block for a thin glass pane (metres and inverse metres):

```json
{"version":1,"preset":"clearGlassSlab","tileMetres":[1,1],
 "transmission":{"strength":1,"ior":1.5,"thicknessMetres":0.008,
 "absorptionR":12,"absorptionG":2,"absorptionB":1}}
```

Set the owning material to ordinary Alpha Blend (not additive), nonmetallic PBR, single-sided, compatible normal map, geometric alpha coverage 1 for a fully covered sheet. Do not set the separate transparent/depth-after flag. Disable ordinary opaque shadow casting if inappropriate for glass. The preset does not silently alter these PBR flags. `clearIceSlab` uses IOR 1.31 and illustrative thickness .02 m; the old `glass`, `ice` and `frostedGlass` meanings remain unchanged. Strength 0 disables the route. IOR [1,2.5], thickness [0,1] m, RGB absorption [0,10000] m^-1; enabled slabs require normal mode and maxDetail 1. The uniform packet belongs solely to phase 2, separate from the opaque material ABI. Alpha still describes coverage, not physical transmission.

For incident cosine ci and transmitted cosine ct, the authored slab path is thickness/ct, the transmitted fraction is (1-F)^2 exp(-sigma*path) per channel, and the lateral offset is the refracted exit position minus the unrefracted exit position. Internal reflected bounces are omitted. Only the displaced opaque background sample is used; test its depth against the virtual exit and cap shift at 32 native pixels, then try the undistorted sample or keep ordinary PBR. At most one existing opaque snapshot and blit per view, not per sheet. The snapshot does not contain transparent layers or off-screen geometry; sorted alpha composition is not physical multi-layer refraction. This is the first live single-slab approximation, not an arbitrary solid glass or snow volume renderer. `macroSlabDraws()` reports encoded phase-2 slab draws, not successful fragment samples or measured cost.

### Stage 20G — independent surface coatings

Stage 20G: one independent effective opaque surface coating (wet, dust, rust, snow). CoatingProfile separates kind, nominal coverage, optical thickness in metres and patch scale in metres from substrate geometry and appearance. Existing U6 48/112-byte ABI retained: keys.z high byte kind; keys.w low byte existing analytic layout, high bytes UNORM8 coverage, square-root-coded thickness 0..0.05 m, log2-coded scale 2^-16..1 m. Local geometry/shadow kernels mask the layout byte; coating reads the original packet. Legacy disabled packet and hash retained. Stable independently salted canonical source-chart field modulates coverage; footprint/scale fade 0.125..0.5 resolves to nominal coverage instead of removing the layer. Invalid chart precision retains nominal coverage. Coating-only route remains admitted at unresolved distances. Optical weight is coverage*(1-exp(-thickness*illustrative extinction)); fixed type-specific effective linear color/roughness/metal response blends with existing material, and suppresses substrate anisotropy/IOR coupling in proportion to coverage weight. Wet darkens dielectric base and reduces roughness without changing metal fraction; dust/rust/snow blend toward nonmetallic targets. Source-chart mask stays fixed as analytic hit UV changes; no new depth, normal, alpha, mesh, GPU buffer, texture, pass or material permutation. This is a one-coating effective PBR approximation, not a physical layered BSDF, added snow geometry, snow mass/accumulation, transparent dust layer, or arbitrary stack; active slab transmission plus active coating is rejected. Existing opaque/normal-map/conflicting-pass admission still applies. CPU, parser, packing/hash, source, native coating HDR/D32/automatic mean/composite/local/STRATA, Studio and strict evidence fixtures authored. Full build, shader compilation, physical GPU and catalog NOT RUN.

```json
{"version":1,"preset":"wood","tileMetres":[0.30,0.15],
 "coating":{"kind":"snow","coverage":0.65,"thicknessMetres":0.005,"scaleMetres":0.01}}
```

Coating kinds: `none`, `wet`, `dust`, `rust`, `snow`. Coverage 0..1 is a nominal area weight, not measured physical area or snow mass; zero coverage/thickness or kind none disables the route. Thickness is optical hiding power only (0..0.05 m); it does not raise source depth. The mask scale is independent from appearance.firstScaleMetres and grain diameter. At coarse footprints the layer retains its nominal coverage. Extinction constants and effective linear color/roughness targets are illustrative artistic defaults, not measured material spectra. Wet remains an approximate damp surface, not a water volume or thin-film interference model. A coating cannot be combined with active slab transmission in this version. Geometry remains owned by the substrate. To render actual snow height, flakes, coating displacement or stacked material layers, a later validated geometry/optical contract and independent world-state owner are required.

### Stage 20H1 — airborne analytical crystals in SpectraFX

The existing SpectraFX GPU-emitter renderer now accepts `appearance.shape`: `billboard` (legacy/default), `hexCrystal` or `snowflake`. `radius` is the world-space circumscribed radius in metres; `crystalThicknessRatio` is full thickness divided by radius (0.01..1, default 0.10); `crystalNormal` is a nonzero finite world-space normal (default [0,0,1]). The same shared 1/19-piece normalized crystal clipping shader is used by surface MACRO (seeded cell variation) and SpectraFX (fixed midpoint variation). No per-particle mesh, texture, state buffer or simulation duplicate. The optional program shares the existing instanced quad and GPU/CPU-twin position texture; direct, alpha-sorted and compacted paths keep their existing index mapping. Heterogeneous shape/active crystal settings cannot share one homogeneous GPU arena. Ordinary billboard shader and 128-byte U0 are unchanged; crystal-only U0 is 208 bytes. Call `renderer.prepareAppearance(appearance)` during resource-safe admission for direct native use; existing HybridEmitter/shared-arena calls do so automatically.

Each vertex projects the eight corners of the conservative oriented box and draws a clipped screen rectangle. Each resolved fragment reconstructs a ray from the current inverse VP, traces the exact normalized prism union, and outputs the nearest intersection depth against existing scene depth. No depth write (existing sorted alpha/additive presentation), no physical ice refraction/scattering, no actual particle collision shape or accumulation. Screen radius 5..24 pixels (smaller projected half-axis) smoothly blends the cheap area-weighted disc with resolved geometry; unresolved fragments skip the analytic intersection. Coarse/transition depth is approximate; the far disc's opacity weights are artistic, not exact projected area. Fixed world orientation and midpoint arm/branch lengths are identical under CPU-twin packing and GPU sort; per-particle seed/generation, spin/tumble, edge coverage AA and physical optics are future work. Eye-plane-crossing bounding boxes are conservatively rejected; extreme-coordinate and invalid/invertible-view handling are fail-closed; no performance claim. The sample `examples/spectrafx/crystals/snowflake.gpu.json` can be placed at a project's `fx/gpu/snowflake.gpu.json`. Explicit separately authored CPU-effect fallback keeps its own appearance; CPU twin uses the same crystal shader.

Authored CPU/parser/source tests and a real Metal RHI image oracle (shared CPU silhouette away from edges, hex/flake difference, CPU-twin parity, scene depth crossing, coarse visibility and repeat). Full engine build, shader compilation, physical Metal/Vulkan, Studio authoring, visual and performance acceptance NOT RUN. See `docs/handoffs/macro-stage20h1-crystal-particles-2026-12-01.md`.

### Stage 20H2 — stable crystal birth identity, 3D tumble and edge coverage

Opt-in `appearance.crystalVariation` [0,1] and `crystalTumbleTurns` [0,8] (nominal turns per normalized lifetime, not angular velocity in seconds) seed each crystal's arm/branch lengths, initial orientation, world-space tumble axis, direction and rate from its exact 32-bit batch-local birth ID and `crystalSeed` (0..16777215). Defaults are zero variation and zero turns, seed 1. `crystalEdgeAA` (default false) enables deterministic four-ray 2x2 subpixel analytic coverage; the nearest covered sample supplies depth, not four separate hardware depth tests. At <=5 projected radius pixels, zero shape intersections are performed, with or without AA. No additional mesh, simulation shader, position-buffer ABI change or GPU readback.

Only animated/varied crystal emitters allocate one nearest, linear RGBA8 identity texture: 4 bytes per padded slot, at most 256 KiB for 65,536 slots. A new accepted live-slot write advances a batch-local uint32 serial, zero reserved; wrap/reinit can reuse IDs (not an ECS handle). GPU alpha sorting and compaction resolve the same original texel address for positions and IDs. CPU twin packs the ID with its original slot's position through the same order map; checked ordered texture uploads preserve successive camera draws in the same frame. GPU publishes dirty identity only with accepted storage writes and evolution dispatch. Incomplete publication rejects animated drawing; GPU slot-write retries retain their pending ranges and index map, CPU twin rolls back candidate evolution on checked upload failure. Requires checked texture uploads and, for GPU birth writes, checked ordered storage uploads. The legacy GPU compute and ordinary billboard shaders/128-byte U0 are unchanged; crystal-only U0 is now 224 bytes and uses optional tex2. Static crystal/AA-only configurations allocate no birth texture. CPU twin additionally retains CPU-side packed identity and pre-reserved rollback arrays; GPU path retains a CPU ID array and uploads its full padded image when dirty. No measured performance budget.

The updated `examples/spectrafx/crystals/snowflake.gpu.json` enables variation .9, 2.5 nominal turns per lifetime, seed 42 and four-ray AA. Authors can disable AA for dense effects. Existing GPU-emitter JSON v1 and shared-pool admission validate the new fields; typed Studio controls remain pending. Still unlit alpha/additive presentation, not physical ice scattering, rigid-body dynamics, accumulation, or exact per-sample occlusion.

Verification: standalone Clang C++17 compiled the exact repository `SpectraFxCrystalIdentity.h` (blob c2baad5db021a78521861586d5ece94cd9c20ce1) with strict warnings; 1,000,000 sequential and mixed ID round trips, deterministic range/hash and wrap checks PASS. 18 source/JSON checks PASS. Authored `spectrafx_contract` and `spectrafx_metal_rhi` regressions for variation, birth recycling, sorting, same-frame CPU-twin opposite-view repacks, silhouette tumble and AA/LOD. Full engine compile, CTest, shader compilation, physical Metal/Vulkan, Studio, catalog, visual and performance acceptance NOT RUN. See `docs/handoffs/macro-stage20h2-crystal-identity-2026-12-01.md`.

### Stage 20I1 — PHYSIS authoritative snow columns and terrain/MACRO adapters

Native opt-in: `physis::InstallOptions::enableSnowpack=true`, with `SnowpackConfig` rates in integer mm/hour (snowfall SWE at normalized intensity 1, melt SWE per positive Celsius degree, geometrical compaction depth, mobile SWE drift), density in permille relative to water, wind thresholds in m/s. Native install binds the actual Simulation tick rate; standalone World users call `initializeSnowpack(world,config)` before the first tick and use the existing PHYSIS advance path once per committed tick. A map opts in via `physis.snowpack` with explicit `topology:"plane"`:

```json
{"topology":"plane","snowfallMmPerHour":8,"meltMmPerHourPerC":2,
 "compactMmPerHour":1,"driftMmPerHour":15,"freshDensityPermille":120,
 "packedDensityPermille":600,"windStartMps":5,"windFullMps":20}
```

`Surface::snowpack` remains the single authoritative SWE value. Optional `SnowpackLayer` stores physical depth, four rational sub-quantum rate carries, accepted/rejected snowfall, actual melt SWE, completed layer tick. Separate version-1 component/resource schemas are registered only when enabled; the existing Surface codec and default manifest stay unchanged. Restore validator checks configured tick rate/parameters, layer ownership, depth/mass/carry/tick consistency. The old per-material accumulation/melt rates are replaced only in the opt-in model; material freezing point, legacy wetness/ice and atmosphere remain. Local mass ledger is exact in Q47.16: after = before + accepted snowfall - melted SWE; wind redistributes that mass between equal-area cells, using the dominant local atmospheric wind component, cold/density mobility and one cardinal outgoing edge per donor. No same-tick cascading; inactive/destroyed/boundary edges closed. Deterministic row-major capacity contention; maximum 10 m SWE/cell, 262,144 cells; transient per-grid work is allocated for the serial snow pass. Compaction changes depth without adding/removing SWE. This is a bounded degree-day and density proxy, not a thermodynamic or avalanche solver. No local wind-zone/shelter gust, slope/footstep/vehicle compaction, sublimation or NEREID water-body modification; melt is tick-stamped input available to a later water-owner adapter.

`physis::snowSurfaceAt` returns committed SWE, physical depth, density and current-tick melt, distinguishing stale dormant layers. `terraweave::sampleSnowTerrainSurface` composes actual owner-provided substrate height (signed cm) + depth (Fixed m); no write to soil/terrain, no replacement of authored height, no automatic mesh/collider update. `render::macro::applySnowpackCoating` copies an explicitly active authored compatible material and replaces its single optical layer with a snow coating when present; defaults full nominal coverage at 2 cm physical depth, patch scale 5 cm, optical thickness capped at 5 cm, zero snow restores immutable authored base. Does not enable Off or change active slab transmission; no physical snow depth is written into MACRO displacement. Host must explicitly consume the adapters; live terrain mesh/collider/renderer material publication and per-surface masks remain pending. The native adapter is planar-only (planet maps rejected); pure column/transfer policy is coordinate-neutral but unequal-area planet flux and seam/body-aware topology require the next integration. No render time, particle count or camera-dependent physics.

Verification: exact repository Fixed.h, PhysisSnowpack.h and retained standalone oracle compiled in Linux Clang C++20 with warnings-as-errors and UBSan, both native and portable Fixed multiplication PASS. One simulated hour at 20/60 Hz identical (SWE raw 524, depth raw 4367); 160,000 random column updates per variant, exact integer mass conservation. 15 source/identity checks PASS. Authored native `physis_snowpack` fixture for ECS COW/replay, save/load validation, closed streaming, parser and read-only adapters; full engine/CMake CTest, native Mac, Studio, catalog, geometry/visual acceptance NOT RUN. See `docs/agent-handoffs/physis-snowpack-stage20i1-2026-12-01.md`.

### Stage 20I2 — canonical planetary snow columns

Planetary hosts explicitly install `physis::installPlanetSnowpack` (`engine/world/PhysisPlanetSnowIntegration.h`) with immutable sparse `PlanetSnowSeed` coverage (body ID, face, x, y), a canonical Surface provider and a deterministic weather provider. Native scheduling uses the Simulation tick rate and completed tick. `initializePlanetSnowpack` / `advancePlanetSnowpack` are also available at serialized World barriers. No automatic map opt-in; the old planar map snowpack block continues to reject planet maps. Existing planar PHYSIS and its save schema are unchanged. `readMappedPlanetSnowWeather` can consume a committed, active PHYSIS atmosphere cell explicitly associated with the requested planet site by its host; the host supplies body-local 3D wind. No automatic XZ projection, new atmosphere solver or implicit body association.

`PlanetSnowCell` owns exact integer water-equivalent volume and geometric bulk volume, in units of cm² × Q47.16 metres (one unit = 1/(10000 × 65536) m³). Area comes from two canonical CubeSphere reference-shell chord triangles, vertices quantized to mm and area rounded to cm². It is an approximate reference footprint, not exact curved or terrain-slope area; stable under terrain edits. Bounded coverage: 1..4096 sparse cells, reference radius <=1500 simulation metres, positive area <=100000000000 cm² per cell, total <=1000000000000 cm², 10 m SWE capacity. Existing local snow rate/temperature/density policies and rational carries operate on exact volumes, retaining incoming fractions smaller than one SWE depth quantum. Bulk compaction changes volume/height, not mass. Portable overflow-safe proportional transfer and exact water ledger (after = before + accepted - melted); one frozen donor budget and deterministic ordering; canonical cardinal seam neighbors and body-local tangent wind, no cross-body transfer or same-tick cascading. Missing sparse cells are closed. Bulk is normalized to authored density bounds after transport; exact mass conservation is for the quantized water volume, not bulk or analytic sphere area.

Separate opt-in component/resource schemas `physis.planet_snow_cell` / `physis.planet_snowpack_state` v1 persist columns, rates, coverage and tick. Staged load validates authored keys, config, reference radius/resolution/area and bounds; scheduler rejects mismatched completed ticks. A rejected snow batch publishes no snow writes (not a rollback of unrelated earlier systems). World staging/copy, transient planning arrays and sparse lookup require performance profiling. `samplePlanetSnowpack` exposes committed rounded SWE/depth, exact water/melt volume and radial snow top at the cell centre. `terraweave::samplePlanetSnowTerrain` samples the existing canonical ground at a supplied grounded point in the same body/cell and adds snow along radial up. MACRO's existing `applySnowpackCoating` consumes the returned snow sample without becoming simulation authority. Terrain corners/colliders remain unchanged. No live geometry/collision update, seam-blended mesh, automatic Studio authoring, contact compaction or NEREID meltwater delivery yet.

Verification: exact area kernel and standalone oracle Git blobs built with Linux Clang C++20, warnings-as-errors and UBSan, default and portable Fixed multiplication PASS. Each variant: 100000 full-width proportional transfer comparisons to a 128-bit reference, 160000 randomized unequal-area columns with exact water conservation, sub-quantum melt, compaction, 20/60 Hz hour parity (water=646913108, bulk=5390942567). 15 source/identity checks PASS, legacy planar core files unchanged. Native `physis_planet_snowpack` fixture authored for all six faces, reciprocal seams, unequal area, two bodies, stale/wrong-site weather rejection, no cascade, radial sampling, edited substrate, COW/replay/save/restore; full engine/CMake CTest, native topology fixture, Metal/Vulkan, Studio, catalog, geometry/visual/performance acceptance NOT RUN. See `docs/agent-handoffs/physis-snowpack-stage20i2-2026-12-01.md` / `docs/handoffs/macro-stage20i2-planet-snow-2026-12-01.md`.

### Stage 20I3 — dynamic planar and planetary snow-top publication

PHYSIS remains the only snow authority. No snowfall/rate/SWE/planet volume schema or canonical Earthworks/Surface mutation was added. `TerraWeaveSnowLattice.h` is a standalone centimetre-depth, Q16 cell-centre bilinear sampler with zero outside coverage. `freezeSnowHeightField` captures validated committed PHYSIS physical depth (not SWE or optical thickness), including dormant depth, into a compact immutable grid. `SnowTerrainBinding::reconcile` compares quantized content (not camera, wall time or tick alone); unchanged geometry skips reuploads. Changed row runs include the full interpolation halo; changed topology, restore-force or >4096 runs conservatively invalidate all resident tiles.

Opt-in native host: pass a persistent `SnowTerrainBinding*` and a long-lived reader-exclusion proof to `publishNativeTerraWeaveFrame` / Auto. `TerrainMutationCoordinator::setHeightOverlay` queues only affected resident tiles after initial activation, then `composeTerrainHeightOverlay` adds offsets to the existing full-resolution substrate patch and recreates its matching visible and SpatialWorld triangle geometry, preserving soil revision. A separate monotonic surface epoch tags dirty notifications, collision and existing GI/Box3D listeners. Derived collision publication uses the existing checked SpatialWorld copy/commit path; GPU replacements require the existing real idle barrier. No readers/steps/draws during partially published batches, and downstream Box3D/GI owners must independently confirm readiness. Existing NavMesh source samples the same frozen height offset at column centres (not exact triangle contacts). Existing adaptive visual LOD is disabled while this full-height owner is active; a cut/cavern owner cannot be combined implicitly. Zero snow restores exact substrate heights, not the disabled/adaptive mode. No automatic foliage/grass/Horizon snow geometry or dynamic MACRO material publication. Native caller must explicitly install/use this path; the default driver is unchanged.

Planet: `freezePlanetSnowSurface` derives a separate immutable Surface from the committed sparse PHYSIS planet columns and current substrate. Each canonical CubeSphere corner averages the incident cell depths (zero for unregistered cells); all 2/3 seam aliases get the same 1/16m radial offset. The derived mesh is geometric smoothing, not exact mass-volume reconstruction. Source Surface and its corners remain untouched; topology tables shared, identical offsets + substrate reuse geometry identity, complete melt returns the original substrate pointer. Copy bounded to 8,000,000 source corners. `GameView::bindPlanetSnowSurface` uses existing height/chunk invalidation and retains the bound snapshot through ordinary draw sync; stale substrate/failed publication quarantines drawing. Changed bodies require coarse corner terrain (no independently synthesized/authored detail or cave cuts). Collision uses the host's EXISTING body-local `PlanetTerrainCollision` publishers via `PlanetSnowTerrainPublication` with monotonic owner epoch and complete pin sets (including previously snowy bodies on melt). Exclusive readers must stay stopped until ready; per-owner publication reuses existing transactional creation, multi-body/render failures are retry/quarantine, not global rollback. GameCore movement, authoritative terrain queries and soil are unchanged; coarse LOD and vegetation are not contact-exact. No implicit weather/host setup or second overlapping physics scene.

Verification: exact standalone lattice header and retained oracle compiled on Linux Clang and GCC C++20 with warnings-as-errors and UBSan. Each PASS: 400000 randomized points, 90349 changed points covered by dirty halo, negative seams, melt, extreme extents, fragmentation. Total 800000 samples. 20 source/identity checks PASS; PHYSIS and canonical Surface source files absent from diff. Native mock-RHI/SpatialWorld regression added to `terraweave_review_fixes`, corner seam/melt fixture added to `physis_planet_snowpack`, optional real Box3D raycast/retry fixture `terraweave_planet_snow_collision` authored (renderer callback is a test oracle only). Full engine build, CMake CTest, actual Mac/Metal/Vulkan/Box3D/GameView/Studio, skill catalog and live visual/performance acceptance NOT RUN. See `docs/agent-handoffs/physis-snowpack-stage20i3-2026-12-01.md`. Next: pressure/contact-driven compaction and footprints, live snow materials/vegetation/LOD, NEREID meltwater delivery.

### Stage 20I4 — pressure contacts and sparse fine snow imprints

PHYSIS still owns the water-equivalent mass; snow contact changes geometric bulk/depth only. Opt-in native host calls `installPlanarSnowContacts` or `installPlanetSnowContacts` after existing snow/climate and actual contact producers, before persistence seals; explicit standalone initialize/advance APIs are also available. One shared `SnowLoadContact` ECS input per preallocated sample entity, with canonical snow-column Entity generation, local sub-bin u/v, completed tick, actual normal load in mN, covered area in cm² and active flag. No automatic contacts from actor Transform, camera, wheel visuals or particles. The producer owns real support/contact geometry, distributes load among feet/wheels/pads and splits footprints at coarse-cell/planet chart boundaries. `locatePlanarSnowContact` and `locatePlanetSnowContact` map actual supplied positions, the planet path also requires expected stable body ID. `rasterizeSnowContactRectangle` resolves a bounded half-open Q16 local rectangle to <=256 occupied bins, quantizes covered area to cm² and preserves its integer normal load exactly via prefix differences. `publishSnowContactSamples` writes existing sample slots and disables unused ones. Repeated real contacts form tracks; no guessed path across an airborne gap. Arbitrary rotated/mesh contact rasterization and automatic physics producers are not included.

`SnowContactConfig`: default 64 subdivisions per side (2..1024, sparse), yield 5 kPa, full response 120 kPa, indentation rate 150 mm/s, cap 250 mm, fillPermille 1000; native fixed tick rate bound to snow owner. These are authored response coefficients, not a measured constitutive snow model. Pressure = normalLoadMilliN * 10 / coveredAreaCm2 in Pa, scaled by fraction of bin covered. Multiple same-bin samples combine loads once per tick with capped covered area (approximate union for overlap). Sub-bin integer areas partition each parent area exactly; planet uses uniform parametric subareas of the existing approximate reference footprint. Limits: 4096 sample entities, 32768 sparse track records, 4096 touched parent columns, parent area <=1e11 cm² with >=1 cm² per bin. No dense per-cell fine allocation. The fixed-point indentation kernel retains fractional rate carries and caps bulk loss by existing packed-density floor; actual SWE/water volume is unchanged. Planet writes exact existing AreaSnowColumn.bulk only; plane writes ceil Q16 SnowpackLayer.depth and persists a bounded fractional geometric-loss remainder (not a second water ledger). Climate still operates on rounded planar depth; exact conservation is water mass, not a full physical fine-volume reconstruction. Local shape recovery uses actual accepted fresh snowfall, clamps on shrinking/fully melted snow and does not restore physical bulk. Inactive planar chunks retain their traces without new contact compaction. Stale input ignored; future/bad current samples reject the batch; stable sorted planning and staged World publication. No automatic eviction at caps.

Separate opt-in schemas `physis.snow_load_contact` / `physis.snow_contact_state` v1 serialize bounded track/remainder state, configuration and tick; staged load validates owner identity, sites and area bounds. Existing PHYSIS climate/plane/planet snow schemas are unchanged when disabled. Planar immutable `SnowHeightField` now captures same-tick sparse fine residual. Global cell-centre bilinear interpolation across negative coordinates, climate and tile boundaries, approximate area-weighted mean correction (coarse depth already includes compaction) and nonnegative clamp. Fine and mean changes/removals enter existing dirty halos even when coarse centimetre samples are unchanged. Existing mesh/SpatialWorld collision publication consumes identical offset samples; actual track visibility/contact resolution depends on terrain tessellation (not automatic adaptive subdivision). Planet exact bulk compaction reaches existing coarse snow-top geometry; `samplePlanetSnowTrackRelief` exposes fine residual inside canonical cell with a zero-at-edge taper. Fine planetary mesh/collision and continuous across-face footprint reconstruction are still pending. IMPRINT gameplay traces remain a separate mechanic, no duplicate snow authority.

Verification: exact standalone pressure kernel, sparse track lattice and retained oracle compiled on Linux Clang C++20 with UBSan and GCC C++20/portable Fixed multiply with UBSan, warnings-as-errors. Both PASS with identical output: 20/60 Hz indentation=9830 Q16 raw, 100000 randomized bounded bulk updates (94497 compacted), unchanged SWE, 400000 relief samples (201115 changed covered by dirty halo) per variant. 19 source/identity checks PASS; canonical snow/Surface files unchanged. Native `physis_snow_contacts` and extended `terraweave_review_fixes` fixtures authored for ECS sample/rectangle, replay/save, stale/future guard, fill/melt, same-body planet compaction and actual mock-RHI/SpatialWorld fine-only invalidation. Full engine/CMake CTest, real native contacts/Box3D, GPU, Studio, catalog, visual/performance acceptance NOT RUN. See `docs/agent-handoffs/physis-snowpack-stage20i4-2026-12-01.md` / `docs/handoffs/macro-stage20i4-snow-contacts-2026-12-01.md`.

### Stage 20I5A — native contact loads, snow materials and grass burial

Opt-in single-authority `engine/physics/PhysisSnowBox3D.h` reads real touching Box3D manifolds after the existing Scene step and before collider replacement. It uses `totalNormalImpulse` across substeps, projects the ground-to-body normal onto local up, quantizes impulse once and combines points into canonical snow bins. Explicit live ground-owner filter, scene and climate/contact tick guards, awake dynamic sources, sensor and unsupported normal rejection. Native handles stay outside ECS. The host supplies per-source effective contact area; integer allocation distributes it once across occupied bins by load with capacity bounds and reports actual versus requested area. No measured pressure footprint, no cached sleeping impulse, no inferred gait or automatic native installation. Planar and expected-body planetary site resolvers use existing PHYSIS columns; motor proxies can submit an explicitly supplied normal load only from their actual grounded state. Record quantized samples for replay; do not treat float physics as deterministic lockstep. Publish through existing persistent SnowLoadContact slots before compaction.

The planar native SnowTerrainBinding now enables snow optics and grass burial using the same immutable height offset. TerrainPatch retains optional centimetre depths at its existing physical vertices; classify each original triangle into six buckets (0..5 cm), emit it once into a bounded material group. Compatible active normal-mapped opaque MACRO materials use shared `applySnowDepthCoating` on a copy of the authored profile; no invented SWE or new shader. Ordinary opaque PBR can use an explicitly approximate untextured factor proxy, unsupported graph/transparent/slab/team materials remain unchanged. Dry restores the authored material, and uniform flat quads remain indexed. Native frame/auto driver accepts an optional authored material provider. Grass samples the same frozen snow offset, keeps roots at original substrate, omits conservatively fully buried blades/heads at existing LODs, preserves fire/wind and authoritative coverage, dirties only intersecting patches. Partial burial relies on terrain occlusion; no plant mortality/canopy snow or new fine tessellation. Existing PHYSIS SWE and planetary water/bulk owners unchanged.

Exact standalone C++20 policies compiled and run on Linux Clang and GCC (portable Fixed on GCC), warnings-as-errors and UBSan: both PASS, identical 100000 area allocations, 1649666 bins, 91785 clipped requests, 2848500 triangle buckets per variant; load unit and burial checks. 20 source/identity checks PASS. Authored optional real `physis_snow_box3d` fixture and extended `terraweave_review_fixes` material/burial regressions; native CTest, full build, actual renderer/Box3D, Metal/Vulkan, Studio, catalog, visual/performance NOT RUN. Fine planar tessellation, planet fine seam tracks/material rendering, sleeping/load policy and automatic native app wiring remain. See `docs/agent-handoffs/physis-snowpack-stage20i5a-2026-12-02.md` / `docs/handoffs/macro-stage20i5a-snow-native-2026-12-02.md`.

### Stage 20I5B1 — physically triggered nested snow terrain

Opt-in `SnowTerrainBinding(SnowRefinementConfig)` derives a complete immutable `SnowRefinementPlan` from the committed, centimetre-quantized sparse snow-track depressions and their conservative interpolation support. No camera, distance, visual LOD, or current pin set participates in the physical resolution decision. Default factor=1 retains the previous uniform geometry. Explicit factor=2..8 uses nested resolution (base-1)*factor+1 <=129, maxMarkedTiles <=4096, and a caller-reserved stable disjoint collider-ID block per tile at least 2*(fine-1)^2 and <=65534. Example: 16m tile, base 33, factor 4 -> fine 129 and reserve >=32768 IDs per tile. Reject incompatible base/factor or coverage budget overflow rather than silently choose view-dependent precision.

Fine tiles whose track support touches a common edge request identical fine segments on both sides; a fine/coarse edge retains precisely the coarse vertices/segments. `visitSnowNestedTriangles` collapses unused fine boundary vertices to canonical coarse indices and omits zero-area triangles, preserving +Y winding and complete projected coverage. Compose physical heights from existing Earthworks and snow offset, emit one actual triangle list for model, SpatialWorld, existing Box3D publisher and LumaWeave GI. MACRO material buckets use the same stitched vertex indices, not a second tessellator. Existing uniform/non-snow/cave paths remain unchanged; no implicit cave composition. Coarse vs refined geometry remains an approximation of the continuous depth field. Fine geometry is whole marked tiles, not per-blade or arbitrary sub-tile tessellation; actual resolution is capped by configured base/factor and may still undersample very narrow marks. Existing NavMesh samples the continuous frozen height offset; it is not exact triangle contacts.

Runtime preflights all physical pin reservations, retained leases, unused reserved ID space and old/new triangle high-water (<=4M) before publishing any tile in this call. Reservation and nested grid policy remain immutable for coordinator lifetime; host must hold reader exclusion across partial publication, allocate unique stable blocks for gameplay pins and keep original terrain owner disabled. Changes to track halo or edge mask queue affected resident replacements; no track means base resolution; restore-force rehydrates. Native frame driver uses the existing binding argument. Per-tile copy/commit and RHI idle gates remain correctness-first; no measured performance claim or automatic app enablement. No new authoritative snow mass/state.

Exact standalone C++20 topology kernel and oracle compiled with Linux Clang and GCC -O2 -Wall -Wextra -Werror -pedantic -fsanitize=undefined -fno-sanitize-recover=all; both PASS: 736 stitched meshes, 3709504 triangles, 2000 randomized plans each, exact boundary segment multiplicity, +Y projected winding, projected area and symmetric seam flags. 17 source/identity checks PASS. Native review fixture authored for real PHYSIS pressure contacts, 3D fine/fine and fine/coarse edges, reserved range refusal, matching mesh/GI triangle counts and rollback. Full native/CTest, Box3D, Metal/Vulkan, Studio, catalog, actual visual/performance NOT RUN. Planet fine seam tracks/material rendering, tree/canopy cover, sleeping support and meltwater owner routing remain. See docs/agent-handoffs/physis-snowpack-stage20i5b1-2026-12-02.md.


### Stage 20I5B2a — seam-continuous planetary contact relief
Opt-in `engine/world/TerraWeavePlanetSnowTrackField.h` freezes the same-tick committed planetary snow/contact ECS into immutable sparse per-body depressions and area-weighted mean corrections in Q16 metres. `PlanetTrackChart` uses the actual `game::kSphereFaces` basis, integer half-grid nodes averaging incident physical bins (two at an edge midpoint, three at a cube vertex, four at an ordinary bin corner), and bilinear interpolation; exact shared chart coordinates match across rotated/reversed face seams. No dense fine sphere, invented diagonal through a cube corner, new persisted state, or camera/genre-dependent physics. Missing bins are zero. `PlanetSnowTrackField::snowDepth` applies a bounded residual to owner-supplied coarse depth; positive correction is limited by existing depth, so dry surfaces remain dry. Derived geometric smoothing is not exact fine-volume reconstruction. `PlanetTrackChart::plan` marks all parent cells touched by depression or mean support including face seams, returns reciprocal fine-edge masks, and rejects invalid input or more than 4096 marked cells across the entire field. Existing tapered PHYSIS query is unchanged for compatibility. Live fine mesh, collision, GI and MACRO material publication remain pending in 20I5B2b; this source does not install a runtime owner. Standalone exact C++20 kernel and test blobs: Linux Clang/GCC UBSan both PASS, each 144961 seam alias comparisons, 41760 boundary nodes, 4814 exact representable bin centres and 20 plans. Native PHYSIS contact regression and CTest target authored, full native/engine/GPU/Studio/catalog/performance NOT RUN. See `docs/agent-handoffs/physis-snowpack-stage20i5b2a-2026-12-02.md`.


### Stage 20I5B2b1 — shared physical planetary snow triangles and Box3D source
Opt-in `freezePlanetSnowFineSurface(world,substrate,PlanetSnowFineConfig,previous)` captures the existing committed coarse snow and contact field at the same tick. Default physical factor 16; explicit powers of two 2..128, maximum 4096 marked cells and 4M fine triangles across bodies. No camera dependence. The shared nested chart kernel keeps the old planar ratio limit of 8. Fine vertices interpolate the actual existing coarse chord triangles with the original diagonal, apply the bounded radial contact residual and retain Q16 physical depth and cell UV; unrefined edges collapse to coarse vertices. Exact rational CubeSphere alias selection and all shared sampled boundary positions/depths checked before returning a snapshot; corners shared with unmarked cells must stay coarse. Reject inverted/degenerate geometry and out-of-range vertices. Immutable per-cell meshes are reused when identical. The existing coarse 1/16m snow corner quantization remains the baseline, so very shallow or undersampled tracks may not affect geometry; this is not exact fine mass reconstruction or a curved replacement terrain authority.
`PlanetTerrainCollision::publish` optionally consumes the snapshot's `PlanetSnowFineMeshSet`. Replace (not overlay) existing cell triangles within the same tile owner, weld exact body-local positions, keep untouched tile handles and reject over 65536 vertices/131072 triangles per tile or float-degenerate triangles before native writes. Existing per-body transactional creation and old handle retirement preserved; no overlapping second physics scene. `PlanetSnowTerrainPublication::publish` requires explicit fine-consumer opt-in, tracks fine identity with the monotonic epoch, requires affected and previously affected body pins, and passes the same immutable snapshot to the render callback. **GameView currently rejects/quarantines fine snapshots**: actual renderer/GI/MACRO material binding must consume this geometry in 20I5B2b2 before a game enables fine publication. No claim of live rendering or complete cross-system acceptance.
Exact standalone Linux Clang and GCC C++20 with warnings-as-errors and UBSan: both mesh oracles PASS, each 672 stitched meshes, 4146624 triangles, 3132 shared synthetic cube edge segments. Both original planar topology oracles rerun PASS after refactor, each 736 meshes, 3709504 triangles, 2000 randomized plans. Authored optional real Box3D contact-seam/raycast/rollback fixture; full native/engine/CMake, actual CubeSphere+ECS adapter, GameView, GPU, Studio, catalog, visual/performance NOT RUN. See `docs/agent-handoffs/physis-snowpack-stage20i5b2b1-2026-12-02.md`.


### Stage 20I5B2b2a — exact planetary snow leaf render publication
`PlanetSnowRegionMesh.h` / `buildPlanetSnowSurfaceRegion` project the immutable fine set and existing coarse Surface into bounded chart regions (up to 16x16 cells). Fine cells replace coarse triangles, exact Q16 positions/depth are welded by chart coordinate; mismatched samples, invalid triangles and region caps (65536 vertices, 131072 triangles) reject. Complete six-face coverage is checked, including rejection of missing odd-size quadtree strips. `PlanetRenderer::bindFineSnowMesh(fine,substrate,exclusive)` stages all physical leaves of each affected body, compares actual boundary segments and depth/position across canonical CubeSphere aliases, converts the exact body-local positions to float as Box3D does, preserves the existing terrain color/splat/fog attributes, computes area-weighted normals from the actual triangles, and uploads indices without skirts or geomorph. Explicit aggregate 4096 leaves, 4M total triangles, 256 MiB candidate GPU buffers and 262144 unmatched boundary-segment cap; old+candidate fine buffers may coexist until commit. On any failure discard staged allocations, keep old leases; on success replace after exclusive resource-idle proof. No reuse across changed complete fine identity yet. Same immutable identity/substrate avoids reuploads; physical edits mark stale, shutdown/world reset retire buffers, cave selection/capture/cut and authored/synthesized detail composition refused. Affected body draw uses only its physical leaf buffers with conservative frustum bounds and no parent/far-sphere/horizon fallback, ocean projection consumes the same buffers. Ordinary bodies retain old CDLOD. `GameView::bindPlanetSnowSurface` now accepts the fine snapshot through the existing barrier, validates geometry/substrate identity, invalidates pending frame leases, and quarantines failure/stale bindings; clearing fine restores ordinary render. Host still must opt in to fine collision publication with exclusive readers. Whole-body leaf rendering is correctness-first and can be costly or refused on large/odd topologies. Existing material shading is unchanged; normals may differ between leaves, and camera/picking/vegetation queries still use coarse PlanetSurface. Actual MACRO optical shader/material buckets and LumaWeave geometry publication remain pending 20I5B2b2b. No actual native draw/visual or end-to-end physics/render proof yet.
Exact standalone region helper/test built and run on Linux Clang and GCC C++20 with -O2 warnings-as-errors and UBSan: both PASS, each 600 mixed regions, 1692484 exact source triangle comparisons and 851642 welded vertices, coverage holes/duplicates and malformed/budget refusal. Previous nested grid and cell mesh dependency hashes matched. Authored `planet_snow_leaf_publication` recording-RHI native fixture for actual upload bytes, identity reuse, failed allocation rollback, stale geometry/idle refusal and clearing. Native fixture and full engine compile, CMake/CTest, real GameView/Box3D/Metal/Vulkan, Studio, catalog, visual/performance NOT RUN. See `docs/agent-handoffs/physis-snowpack-stage20i5b2b2a-2026-12-02.md`.


### Stage 20I5B2b2b1 — physical planetary snow GI and optical proxy
`engine/world/PlanetSnowGiPublication.h` replaces explicit existing host-owned terrain GI chunk IDs through the existing GiGeometryScene and CPU/GPU target publication API. The host supplies complete six-face region covers, ownership/no-overlap proof, frozen body-local -> GI projection, actual linear substrate albedo per triangle, and reader/target/frame proof. Uses the identical fixed physical region triangles (fine replaces coarse), caps aggregate work (default 1M triangles, max 4M, 4096 regions), rejects malformed geometry/IDs, conflicting epoch and foreign chunk identity, and stages the existing scene before target acknowledgement. Unrelated chunks retain identities; target refusal leaves the live GI scene unchanged. Frame revision changes require explicit host reprojection of unrelated sources and full probe invalidation. Dry/current snapshots rebuild existing slots rather than restoring stale baseline. Scope is fixed for adapter lifetime; host owns initial baseline and retirement. `PlanetSnowTerrainPublication::publish` adds optional GI callback receiving the same snapshot and epoch after collision/renderer. Once opted in it cannot be omitted, including melt; readers must remain excluded until global readiness (no multi-owner rollback).
`MacroSnowOpticalWeight.h` shares the existing bounded far-opacity approximation from MACRO coating depth. Fine planet vertices carry quantized opacity in the existing color alpha byte; existing GLSL/MSL planet shading blends a linear snow tint after authored triplanar shading, only on exact fine bodies and never on ocean/ordinary terrain. No vertex/uniform size change. GI uses the mean of the three exact alpha bytes for diffuse color with the same tint and supplied substrate albedo. Planar PBR fallback reuses the helper. This is an optical proxy, NOT real MACRO grain replay or BRDF; coarse-only planetary appearance remains legacy. Exact picking/ground queries still pending. Native host must explicitly bind GI; no automatic application wiring or live probe proof. Existing `CavePlanetGiViewFrame::capture(...).projector()` can supply the actual LENS/body transform without another projection implementation.
Actual isolated Linux Clang/GCC C++20 UBSan both PASS: each 200001 depth samples and all 16777216 alpha triplets, monotonicity, quantization bound, mean/permutation, invalid input and dry preservation. Exact Git blobs verified. Authored native GI scene/BVH target-refusal/rebase/melt/lease fixture, recording-RHI alpha check and optional Box3D multi-owner GI acknowledgement regression, **NOT RUN**. Full engine, native CTest, actual GI/Metal/Vulkan shaders, Studio, catalog, visual/performance NOT RUN. See `docs/agent-handoffs/physis-snowpack-stage20i5b2b2b1-2026-12-02.md`.

For transitions between two authored materials, see “Authoring a transition between two materials” in docs/macro.md. Use a constant fraction for uniform deposits or an opaque mesh's vertex alpha for painted coverage. Compare pure endpoints, inspect resolved particles at an intermediate weight, and move the camera to check that the pattern stays on the surface.

For granular ground seen from metre distances, select `appearance.pattern` `sedimentLight` for light mineral deposits or `sedimentDark` for darker inclusions in earth. Set `firstScaleMetres` from the measured extent of deposits and inspect the same surface at grazing and overhead angles. The existing per-grain profile controls millimetre close-ups.

For granular materials, bind the tangent normal on the material and place the signed height image in `aiverseMacro.heightTexture` when available. Use a matching periodic metric chart for both. The resolved centre samples the height at the jittered grain site. The tangent normal at that same site orients the grain and its microshadow. Set the normal scale to zero for a flat-orientation control, or keep the normal and swap only the height image for a constant image to check displacement separately.
## Stage 6b canonical MACRO integration

Use integration/terraweave-macro-20261130 for joint terrain/MACRO work.
Pinned parents: TerraWeave 3c8786c8 and MACRO bba31435; merge 126c8bdf.
TerrainControlMacroProfiles.h adapts existing macro::MaterialProfile and
NormalHeightTile at asset time, never create a second normal solver or
profile. Optional TerrainControlPbrAssets::macroPalette and per-view
detail cap publish 32 canonical appearance records in U5. Use
GeometryClipmapMacroShaders.h's canonical macroRefineAlbedo injection
for direct/VT/near/far/seam color; original depth/feedback unchanged.
TerrainControlMacroSampling.h uses actual selected triangle references,
canonical ScreenGrid / sampleProjectedTriangle / makeScreenPoint,
normal relief, per-sample controls and mixed/detiled material inputs.
This is an ephemeral CPU candidate, not native scene visibility.
Never bypass SelectedOpaqueBlocker::CustomOpaque; actual complete
custom terrain raster replay/point/analytic depth remains pending.
No main merge, native tests and GPU acceptance NOT RUN.

## Stage 6c1 — exact selected Clipmap occluder replay

On the isolated TerraWeave+MACRO integration branch, use the canonical
SelectedOpaqueCommands custom source kind and
Renderer3D::drawCustomOpaqueReplayable. Register before the main draw
with the MACRO tile hook already armed. Only actual indexed ranges are
recorded; customOrdinal is a binding index, not an owner ID. Keep
unknown custom sources and all other incomplete-scene blockers.
GeometryClipmapMacroReplayCapture retains the exact view/mask/material
lease and U0/U1/route, using the existing canonical replay helper to
issue draws. U7 crop preserves clip Z/W and original shadow sampling
coordinates. Native/base state 1, candidate state 0: terrain is an
ordinary occluder, not an analytic MACRO hit. Never mark it eligible
until a real same-ray relief candidate path is present. No separate
mesh, point cloud, recull or automatic tile callback. Native/Metal
acceptance NOT RUN; see docs/terrain/geometry-clipmap.md.

## Stage 6c2a — terrain grain shader source contract

Reuse TerrainControlMacroGrains.h (32 canonical AnalyticGpuParams in U6)
and GeometryClipmapMacroGrainShaders.h (main/native-centre/base/candidate)
with the existing U5 fixed chart. Never bind an analytic replay mode
unless the actual main native mode was selected. Per-fragment near
single-slot, flat, neutral, non-detiled chart admission and categorical
boundary/precision guards are mandatory. Candidate state 1 requires
complete canonical grain hit; miss preserves ordinary depth. Baked relief,
already displaced base and mixed controls need the canonical composite/
residual path. Source-only staging: no production eligibility/demand
change, no native/Metal acceptance. See stage 6c2a handoff.

## Stage 6c2b — optional native grain route

GeometryClipmapGpuRenderer::prepareMacroGrains publishes a frame-local
immutable view/material/projection/fence U6 lease. Prewarm all four grain
phases (main/native-centre/base/candidate) for each possible selected
direct/VT and regular/seam route. The optional final draw argument is
admitted only on the matching actual route with all phases ready.
GeometryClipmapReplayDraw retains the actual main pipeline and grain flag;
bindMacroReplay must use the exact matching lease/U0/U1 and distinct
phase pipeline. Never upgrade an ordinary draw to analytic replay.
Renderer3D enables native depth only inside the armed negotiated HDR
opaque route with no known blocker or incompatible receiver/MRT/debug
request. The capture submits broad near-control demand only after actual
grain draws; existing shared tile budgets apply. No extra geometry or
uploads. Grain-only charts with U5 appearance remain the initial scope;
mixed/detiled/height substrate and displaced-base residual relief are
pending. Host scratch ownership and real native acceptance NOT RUN.
See the stage 6c2b handoff.

## Stage 6c3a — canonical continuous terrain relief

TerrainControlMacroRelief.h packs existing canonical NormalHeightTile
charts into a bounded signed RG16-in-RGBA8 mip-0 array, preserving
heterogeneous logical extents and zero padding. Existing material owner
allocates/unpublished-upload/publishes macroRelief and retains/marks
actual resource usage; no per-frame bake or second texture owner.
The relief-capable U6 retains 32 canonical records; nonzero keys.w is
one-based layer and shape.xy logical dimensions. Grain-only keys.w=0.
GeometryClipmapMacroReliefShaders.h adapts only array fetch/dimensions
in canonical height traversal, using actual terrain phase UV/gradients.
Single near non-detiled neutral-scale detailed charts only, rotation
and mild metric slopes allowed; complete actual hits certify candidates.
Main/native/candidate share the field; base keeps depth. Keep authored
normal shading for continuous relief. Slot 14, 15 texture slots; 64
grain/relief phase keys; exact original lease and pipeline in replay.
U5 chart independent of albedo strength; optional uniform/array/warmup
failure preserves ordinary or supported grain-only path. Continuous
demand 2x2, grain-only up to 4x4, existing budgets. Mixed/detiled/scale,
composite grains over height, displaced residual, importer and default
scratch host are pending; native/Metal acceptance NOT RUN. See 6c3a handoff.

## Stage 6c3b — certified combined relief

Use GeometryClipmapMacroCombinedReliefShaders.h with the canonical
height array/phase table and terrainVirtualTap hash, quarter turns and
smoothstep weights. Actual mixed relief uses terrainControlHeightBlend;
retain fixed explicit gradients at the final hit. No averaging of
separate depth hits. Asset upload publishes conservative periodic RG16
partial derivative bounds (logical extents, wrap edges, rounded outward).
Existing U6 relief grain.yz carries slopeUv and shape.w the certified
normalized height extent. No new resource, geometry or draw-time upload.
Host sets macroHeightBlendLinearCertified only for certified normalized
R8/RGBA8 repeat linear/trilinear height sampling; actual max extent
16384. Nonzero contrast on VT and missing active-slot relief are refused.
Paint-only blend, detile, rotation and UV scale supported on qualified
near charts. World-Y combined relief over selected plane: require
normal.y>0.99, finite chart/boundary envelope and strict monotonicity
rise > 1.1 * L * length(toward.xz). Bracket unique positive root,
18 bisections, conservative farther endpoint. Unsupported/nonmonotone
or incomplete rays keep ordinary depth. Single-chart exact quadratic
solver and grain route remain. Base never traces; main/native/candidate
share field/projection and certify only a complete actual hit. No
normal slope duplication. Nonmonotone nearest-root search, VT continuity,
composite grains, displaced residual, host/importer/scratch owner and
real GPU acceptance remain pending. See stage 6c3b handoff.

## Stage 6c4b — exact displaced-base residual

Use certifyTerrainDisplacementResidual once per immutable displacement
asset publication. Require same explicit NormalHeight source, dimensions,
physical amplitude and every actual level-zero red byte matching the
canonical signed bake; retain exact asset and relief leases. Pass proof
to prepareGeometryClipmapDisplacement (optional; uncertified unchanged).
The existing R32F atlas optionally retains ONE extra original finest
height slice (plan.count), charged to the same budget/fence/slot.
No new mesh or texture slot; ordinary displaced fallback if unavailable.
GeometryClipmapMacroResidualShaders.h uses the canonical periodic
height anchor and unchanged vertex/clip position. Interpolate original
Y and grid; subtract actual displacement D and affine gradD in the
bounded ray equation fade*strength*H - fade*D - (riseBase+fade*gradD*d)*t.
No second full height addition. U0 mask.w=original slice, U6 pigment.z=2,
pigment.w=strength, shape.w=pin width. Finest regular fully pinned
same-word cell, single explicit slot/no detile, actual UV rotation and
scale, both normals y>0.6 and finite front/monotonicity/triangle/control
clearance guards. Up to 18 bisections, positive complete hit only;
negative/incomplete preserves existing depth. Exact proof and atlas
lease in all phases, base ordinary displaced depth. CPU oracle reuses
MacroCombinedReliefRay. Both original parents merged including MACRO
16B2 at a09fd260. Host certificate/importer, mixed/detiled/composite
residual, arbitrary slope/multi-root, receiver parity and real GPU QA
pending. See stage 6c4b handoff.

## Stage 6c5a — stable grain identity and local pigment

Use splitTerrainMacroGrainAxis for integer-cm chart delta divided by
the exact binary32 cell width; mathematical floor modulo 2^32 and
local phase [0,1) in cell units. Do not reconstruct a large global
float grain coordinate. U6 terrain-only prefix remains 3584 bytes,
append 32 x 16-byte chart records at offset 3584 (total 4096 bytes).
Pack actual origin for grain-only and promoted composite slots.
Use geometryClipmapMacroDetailShaderSource as the final analytical
terrain shader builder; lower-level builders are staging sources.
Canonical grain body uses local lattice and unsigned origin+local
cell for hashing, unchanged height anchor and geometry. Preserve
actual immutable U6 in all phases and refuse collapsed local
position offsets. Reuse macroGrainAlbedo on actual complete grain
hits in Main/Candidate with existing chart-colour and raw PBR base
before chart refinement. U5 owns appearance controls, U6 owns actual
grain seed/cell/local metric/footprint. No double chart refinement
or new pigment algorithm; general model MACRO ABI unchanged.
Coarse U5 chart precision fade, mixed/steep composite limitations
and camera-local raster/depth precision remain. Canonical hash
period is 2^32 cells. Isolated split C++20 and source checks PASS;
full native/Metal acceptance NOT RUN. See stage 6c5a handoff.

## Stage 6c5b — bounded nonmonotone and exact mixed residual

Retain the strict monotone path. MacroBoundedReliefSearch and its shared
GLSL/MSL helper traverse a complete certified positive-ray envelope
right-first, with endpoint Lipschitz exclusion, 24 pending intervals
and 128 visits. Require a positive witness and bounded rightmost root
envelope; clipped, invalid or incomplete results keep ordinary depth.
A negative initial residual is not a miss for a nonmonotone field.

For the displaced residual, require both participating explicit-height
slots to certify the actual level-zero red bytes and physical amplitude.
Reconstruct UNORM8 from normalized RG16 before periodic bilinear
filtering; certificate requires at most one RG16 code error per texel
so existing two-code slope headroom covers recovered edges. Reuse
canonical four detile taps, rotation/scale and height-contrast blend.
Subtract the actual interpolated displacement and affine gradient,
never add full displacement again. Preserve exact original slice,
proof/lease, finest regular pinned same-word triangle, control clearance,
native/replay and base depth rules. No new resource or ABI.
Direct combined height contrast retains its existing source certificate;
VT combined height contrast, arbitrary slopes, residual composite grains,
automatic importer/proof publication and full GPU acceptance pending.
Isolated exact C++20 headers: 100000 analytic-oracle cases PASS
(88549 hit, 9208 miss, 2243 safe incomplete). Canonical source adapter
checks and 3840 binary32 red-recovery cases PASS. Repository native
CTest, shaders, hardware, visual/performance and catalog NOT RUN.
See `docs/agent-handoffs/terraweave-geometry-clipmap-stage6c5b.md`.

## Stage 6c6a — imported terrain MACRO asset publication

Use TerrainControlMacroAssetImport.h at the asset/worker barrier:
buildTerrainMacroImport consumes the exact immutable original PBR
publication, terrain palette and decoded source records tied to that
generation and its resolved layers. Preserve authored metric; require
actual explicit height source match, canonical linear normal pixels,
complete certified red mip chain for displacement. Canonical normal/
height bake and padded relief budget; per-slot refusal retains other
materials and ordinary PBR. Never infer displacement strength.

At render-owner asset commit, publishTerrainMacroAssets validates
live array dimensions/layers/mips/format and exact plan/source evidence.
TerrainMacroReliefPool owns only optional signed relief arrays under
the shared Device ledger; reuse exact immutable palette, evict only
completed/unretained slots, quarantine failed partial transfers.
Compose original asset markUsed with exact relief fence, retain original
base/VT owners. Rebind displacement to the enriched publication and
certify residual source once at commit. Keep asset lease; never rebake,
upload signed array or scan proof per frame. Explicit pool shutdown
after all view/material leases and GPU work are released.

prepareGeometryClipmapImportedView consumes the asset publication and
existing atlas/phase owners, prepares optional displacement/canonical
geometry and reuses an exact unchanged previous view. Optional failure
keeps ordinary geometry when healthy. drawTerraWeaveImportedClipmapDiagnostic
delegates to the existing sparse masked ownership barrier, not default
production activation. Actual host decoded-source loader and production
switch, VT continuity and receiver/pass parity remain pending.
Exact isolated C++20 pool/validator bodies with test doubles:
46080 mip, 18432 normal and 1000 lifecycle scenarios PASS. 13 source
contract checks PASS. Repository/native GPU and catalog NOT RUN.
See `docs/agent-handoffs/terraweave-geometry-clipmap-stage6c6a.md`.

## Stage 6c6b — stable MACRO height source with VT color/normal

VT gutters alone do not certify a continuous streamed height field:
different resident mips/parent fallback may disagree across pages.
TerrainControlPbrAssets::macroStableDirectHeightMask is an immutable
per-slot policy (default zero for legacy materials). Apply only with
the actual owner's linear/repeat certificate and normalized live
R8/RGBA8 direct array extent <=16384. Reuse shared
terrainControlMacroBlendExtent for the existing U6 slope contract.
Imported MACRO plans default stableHeightBlend=true, can opt out;
choose planned relief slots independent of optional allocation success
or view detail cap. Original asset mappings are not mutated.
Use existing U3 height layer -1; keep color/normal VT bindings, U3
640 bytes and U6 4096 bytes. No extra texture, resource or owner.
Combined nonzero height contrast reads both ACTUAL direct height
sentinels from the bound U3 (direct shader uses true); require both
slope certificates. Naturally direct VT height also works. Retain
same tex5 explicit gradients at the final hit. Actual virtual height
fields remain refused for contrast rays until continuity is proven.
Guarantee concerns residency independence at fixed UV/gradients,
not invariant mip choice across cameras or raster sampling rates.
Feedback session identity includes exact logical routes and stable
mask; retire stale session before changing routes. Skip inactive
channels in canonical 48-entry cycle without dropping active
overlay/tap/mip selections or advancing on refused capture.
Exact isolated C++20 routing/metadata and scheduler tests PASS:
10000 masks, 11560000 slot pairs, 60000 identities, 46092 metadata,
1152 schedule cases and 336 cycles. All 32 final relief source
variants PASS. Full native/visual/performance/catalog NOT RUN.
See `docs/agent-handoffs/terraweave-geometry-clipmap-stage6c6b.md`.
