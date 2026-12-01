---
name: aiverse-macro
description: Author and integrate MACRO virtual material microgeometry for sand, snow, soil and other granular surfaces; verify bounded deterministic render detail.
---

# MACRO

Read docs/macro.md, docs/features/macro-microgeometry.json and the latest
docs/handoffs/macro-stage*.md. Current stages are CPU reference planning, normal-height reconstruction, material import and virtual points only; do not
claim rendered grains, GPU parity or performance from virtual counts.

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

Run macro_reference, macro_material, macro_scene, macro_virtual_points, macro_screen, macro_appearance, macro_appearance_shaders, macro_analytic, macro_gpu_screen and the skill catalog check before claiming a verified CPU
stage. Real Metal/Vulkan draws, captures, mobile/web fallback and native
Studio/MCP integration are separate pending delivery gates. Use KINGSTON for
Mac builds. Record exact SHA, checks and limitations in a separate handoff.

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
