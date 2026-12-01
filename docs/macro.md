# MACRO — Virtual Microgeometry

Status: Stage 15C2a/b renderer demand, raster crop and exact tile attachment GPU gather; live frontmost tile producer and scene composition/native acceptance pending.
A virtual grain lattice allows materials such as sand, snow, dust, soil, gravel,
crystals, rust and other microgeometry to use a bounded, camera-dependent representation.
The design is genre independent, works in an arbitrary local surface frame, and
does not create an entity for every grain or a parallel physical world.

## Material-driven activation (owner proposal, accepted design direction)

Keep the existing mesh and PBR material assets as the canonical source. MACRO is
an opt-in extension of the material, not a second model or a required point-cloud
asset. Store a stable profile reference, seed, physical grain dimensions, packing,
height/displacement limits, shape palette and response parameters. Reuse existing
material UV transforms and texture/Shader Graph owners. The optional density,
height and type masks are scalar data, not sRGB colour. Existing base colour,
roughness, metallic and normal textures still control the base appearance.
No automatic classification from RGB alone: texture-only inference cannot
establish real grain scale, thickness or physical composition. Asset tooling may
suggest a profile, but untagged/unsupported materials render exactly as before.

Material binding is per primitive/material, using a stable instance/surface
identity and metric surface coordinates. Mesh UVs sample textures; they are
not necessarily a physical length or unique identity (overlaps, seams, tiling).
Use a canonical surface chart/patch mapping with stable cell coordinates and
local tangent frames. Terrain/planet owners supply canonical body and surface
mapping; arbitrary curved mesh sampling and seam ownership must be implemented.
Do not place independent grains twice on shared chart or tile boundaries.

Select representation from projected grain size, view and quality budget:
aggregate base material -> procedural normal/height detail -> point/surfel
-> analytic microgeometry. Per-pass LOD, hysteresis and a stable
spatial transition avoid frame-to-frame popping. These transitions are planned,
not present in Stage 1. Near detail uses the source PBR evaluation plus grain
variation; conserve coverage and approximate reflectance/roughness as detail
is removed. Do not double-add the original normal-map relief or lighting.
Keep the base surface as a coverage/depth fallback (including all budget or
residency failures); establish one depth/coverage ownership per patch and
consistent shadows/reflection/velocity handling. Do not simply blend two opaque
depth-writing surfaces or coplanar layers. Unready/unsupported paths retain the
original mesh and material. GPU generation/culling is bounded per scene and view,
not proportional to the entire virtual lattice; profile sharing and streamed
textures are preferred to per-grain assets. Mobile can use the same material
with normal/height detail only.

Implementation sequence: material/profile schema and persistence, per-primitive
binding with validated surface frames and texture sampling; scene budget and
CPU/GPU descriptors; actual Renderer3D/RHI paths and transition/shading tests;
Studio authoring, import and Shader Graph integration. Current Material in
engine/render/Model.h owns baseTex, mrTex, normalTex and UV transform; extend
that ownership rather than introducing a competing material system.

## Unified detail ladder (Stage 03 naming contract)

Canonical public names, closest/highest detail first:

- macro3: finest explicit microgeometry (Analytic: ray/volume or analytical surface intersection, with independently refined virtual points). No micro-mesh.
- macro2: intermediate detail (initial reference intent: Surfel).
- macro1: first explicit microgeometry tier above the base (initial intent: Point).
- lod0, lod1, lod2, ...: the existing ordinary mesh LODs, unchanged.
- strata: the alternative base mesh route with independently selected virtual
  geometry clusters, not an additional fixed LOD index.

The ordinary ladder is macro3 -> macro2 -> macro1 -> lod0 -> lod1 -> ...
The virtualized ladder is macro3 -> macro2 -> macro1 -> strata.
MACRO is an overlay of logical detail on the selected source surface, not a
second independent whole-object LOD system. The base route (ordinary LOD or
STRATA) still supplies the substrate and canonical surface mapping when MACRO
is active. STRATA may select mixed cluster levels while MACRO independently
selects mixed detail per surface patch/material/view. Do not equate Aggregate
with lod0: it means the current base route retains responsibility, which may
be lod0, any other lodN, or strata.

The initial reference thresholds use projected grain diameter in pixels:
macro3 >= 8; macro2 >= 2 and < 8; macro1 >= 0.5 and < 2;
below 0.5 return to the selected base route. Thresholds are configurable,
not measured defaults. Logical tier names are stable, higher macro number
means finer detail; do not infer draw topology from the tier number.
Representation (Analytic/Surfel/Point/Aggregate) is a separate internal execution
choice. Backends may use equivalent validated techniques; quality/budget/
residency limitations may choose a coarser tier or base. No fixed world-distance
switch; independent views, projection, physical grain size, hysteresis and
coverage-preserving transitions determine the eventual production choice.

Expose the effective macro tier and base route separately in diagnostics
and Studio (e.g. macro2 + lod0, macro3 + strata, lod2, strata). A future
authored tier extension must define its order explicitly and preserve existing
IDs. Do not repurpose existing LOD or STRATA metadata or add a competing mesh
LOD owner. Base-only and unsupported materials preserve legacy behavior.

Stage 03 reference API maps Representation to DetailLevel (Base, Macro1,
Macro2, Macro3); detailLevelName returns canonical lower-case labels. "base"
is a neutral internal routing label, not a new artist-authored mesh LOD.
Actual base route integration, tier transitions and render diagnostics are
still pending.

## Stage 1 native API

`#include "engine/render/Macro.h"`, target `AIVERSE::macro` (in-tree).
`aiverse::render::macro::Patch` is a read-only render snapshot: canonical surface ID,
absolute cell origin, power-of-two side length, profile, and local tangent frame.
One virtual grain per lattice cell; up to 32768^2 = 1,073,741,824 per patch.
`sampleGrain` is an O(1) CPU reference sample; identity is the tuple of surface ID,
seed and absolute lattice cell, not a 64-bit hash alone. Repartition and rebase
preserve attributes when the owner preserves this tuple and the cell scale.
Positions are local patch metres. The caller must handle curved surfaces,
surface discontinuities, render-origin precision and patch lifetime.
`planView` accepts per-pass matrix, camera, projection scale and budgets.
It returns disjoint quadtree regions, not draw calls. Each grain belongs to a
culled, aggregate or explicit region; each explicit region uses Point, Surfel
or Analytic. Aggregate retains the source material. Defaults .5, 2, 8 pixels are
starting thresholds, not profiled quality settings. A conservative bounding
sphere determines visibility and projected size; refinement is bounded by
node, region and explicit-grain limits. Unrefined regions fall back to aggregate.
It does not generate a billion particles, simulate them or render them.

```cpp
#include "engine/render/Macro.h"
using namespace aiverse::render::macro;
Patch p;
p.surfaceId = 42; // stable ID provided by the owning surface
p.sideCells = 32768;
p.profile.seed = 13;
ViewConfig view;
view.frustumCull = false; // reference example only; runtime uses actual pass matrix
view.orthographic = true;
view.pixelScale = 20000.f;
view.maxExplicitGrains = 4096;
ViewPlan plan;
if (planView(p, view, plan)) {
    // Consume metadata only. Renderer integration is NOT implemented.
}
```

## Material-driven virtual detail (design decision, not yet implemented)

Ordinary mesh/STRATA assets remain the source geometry on disk. A material may
opt in through a shared MACRO profile reference; an unannotated material follows
the existing renderer path. Store the profile, seed, stable surface chart IDs,
physical grain size/distribution, shape family, coverage, height range and map
bindings, not explicit grains or a duplicate mesh. Profiles may be reused across
many materials and instances. The host chooses whether instances share or vary seeds.

At visible source patches, obtain position/normal/tangent and canonical material
coordinates (UV with actual metres-per-UV metric, or stable object/surface-space
mapping for terrain and planets). Resolve existing material textures and Texture
Graph outputs through their owners. BaseColor determines linear grain tint;
height determines displacement; density/masks determine presence and mixtures;
roughness/metalness and optional shape channels affect appearance. Normal maps
supply orientation/detail, not actual height. An RGB image alone cannot recover
unique microscopic structure. Authored profiles or inferred, explicitly accepted
presets are needed for physical scale and material semantics. Respect texture
color space, transforms, mip/residency, material boundaries and UV seams.
No camera/world-origin-dependent random seeds or automatic per-frame texture classification.

Select an aggregate BRDF/base-surface response for subpixel grains, point/surfel
representations for resolvable grains, and analytic volumes or implicit surfaces for close-up grains. Use projected physical diameter, per-view
hysteresis, filtered stochastic transitions and global GPU time/memory/primitive
budgets. Preserve coverage, energy and depth across LODs; the base surface
continues to provide substrate, silhouette and collision, but must not duplicate
explicit microgeometry shading. Preserve existing PBR, shadow, reflection and
multiview contracts. Missing textures, disabled MACRO or unsupported platforms
retain the ordinary material without holes.

Generate only selected pages near visible surfaces (GPU preferred, bounded CPU
fallback); use stable grain keys and optionally cache disposable pages in VRAM.
Keep texture sampling and graph bindings in the existing renderer/texture
residency owners. Start with rigid meshes and terrain; skinned/deforming meshes,
planet chart seams, runtime material changes and physical ECS-driven dirty
regions require explicit acceptance cases.

## Stage 04: normal-first material reference

Material-driven MACRO is opt-in. The normal map is the primary orientation
and relief source; the existing material, texture transform, normalScale,
texture residency and graph pin ownership are unchanged. No unique geometry
can be inferred from normal data alone: metric scale and a maximum signed
relief range must be authored. Three modes:

- normal (default when opted in): reconstruct a periodic height field
  from tangent-space normals by least-squares integration of slopes.
- normalHeight: use explicit linear height R as signed displacement,
  mapped from [0,1] to [-maxDisplacementMetres,+maxDisplacementMetres].
  The normal remains the orientation source.
- granular: normal-driven height plus canonical seeded grain samples,
  physical grain sizes and deterministic density. Does not simulate mass.

In glTF/GLB, the existing Material owns the optional block:
```json
{
  "normalTexture": {"index": 0},
  "extras": {
    "aiverseMacro": {
      "version": 1,
      "mode": "normal",
      "tileMetres": [0.25, 0.25],
      "maxDisplacementMetres": 0.003,
      "maxDetail": 3
    }
  }
}
```

For normalHeight, add heightTexture: {"index": 1} inside aiverseMacro
and use the same material UV channel and transform. For granular, add
density (0..1) and grain {seed,cellMetres,minDiameter,maxDiameter,maxHeight,
minAspect}; seed accepts an unsigned decimal string or integer.
Off or absent metadata retains the original rendering. Invalid extras,
missing normal texture or missing required height texture warn and leave
MACRO disabled. This is native glTF import support; general material
document round-trip/export/shared profile registry are pending.

Native reference: MacroMaterialBlock.h stores material data,
MacroNormal.h provides buildNormalHeightTile and sampleNormalHeight,
MacroMaterial.h provides parseMaterialProfile, prepareMaterialRelief,
materialViewConfig, configureGranularPatch and sampleMaterialGrain.
The normal integration uses a bounded periodic finite-difference Poisson
solve with conjugate gradients and a zero-mean height convention. It accepts
already decoded linear RGBA8 tangent maps (including decoded BC5 XY), from
2x2 to 512x512, with explicit metric repeat extents. Maximum displacement
scales reconstructed relief uniformly; the original orientation is retained.
Mean slope/DC height cannot be recovered, and a nonintegrable normal field
is fitted approximately. A failed solve preserves the output. The reference
requires repeating tiles, matching normal/height dimensions and CPU source
pixels; no per-frame texture readback. The caller must bake before upload
evicts source pixels, using the existing image owner. No automatic bake/cache
or live material graph evaluation is wired yet. Real asset import should
choose a suitable mip or offline resolution for larger maps and cache by
texture generation, metric, UV convention and profile.

Granular patch bounds include signed relief magnitude; grain hashes remain
stable under rebase and camera changes. The host supplies canonical UV at
the grain centre. Density deterministically removes candidates, not ECS mass.
The per-material tier cap limits macro1..macro3, not base LOD/STRATA.
Static merging and palette batching decline opted-in materials pending a
canonical chart remap. Existing rendering remains unchanged otherwise.

Production work still required: actual analytical relief intersection and
splat/surfel draw paths, mesh/terrain/planet chart adapter, cache/streaming,
scene-wide budgets, view transitions, GPU generation, residual normal
shading/coverage, Studio/MCP and real device verification. The current
stage implements CPU APIs and import data, not a visible renderer.

## Stage 05: shared scene planning and CPU surface candidates

`planScene(span<ScenePatch>, ViewConfig, ScenePlan)` applies one view's node,
terminal-region and explicit-cell budgets to the entire submitted set. It
validates at most 65,536 roots and sorts their conservative near bounds, with
canonical ID/cell/seed tie breaking. It reuses the bounded quadtree reference
per root; this is nearest-root-first, not globally optimal child selection.
Unready, disabled or budget-exhausted roots have implicit base coverage and
consume no terminal-region slot. PatchSelection maps each original input to its
range of regions and statistics; the base renderer never drops such a patch.
A scene plan is metadata only; it cannot authorize replacing the base draw.

`MacroSurface.h/.cpp` adds pure CPU geometry generation:
- configureReliefPatch: regular square grid with metric pitch equal to the
  smaller physical normal-texel spacing. Normal/normalHeight use grid cells,
  not randomized grains. The caller constructs the canonical surface chart
  with that pitch. GrainProfile in this case is only a cell-count proxy.
- SurfaceUv: post-transform periodic UV origin and derivatives supplied by
  the chart owner. The metric check permits rotation/reflection but rejects
  scale mismatch and skew. The owner must use coherent UV mapping at seams.
- buildReliefCells: meshless analytical cell descriptors with four signed
  corner heights, centre tangent normal and periodic UV. Adjacent cells share
  canonical boundary samples. No vertices, indices or tessellation.
- buildGranularRegion: actual explicit candidate records for macro1..3, stable
  density, seed and texture UV sampled at the grain centre; height and normal
  come from the normal/height tile. No per-grain ECS state.
- SurfaceBudget bounds per-call relief cells and grain candidates before
  allocation; the caller must decrement one additional expansion budget over
  all selected regions in a view. Failure leaves output unchanged.

No RHI buffer creation, draw submission, arbitrary curved-chart extraction,
residual normal shading, mixed-resolution stitching or GPU transition parity
yet. Do not remove the ordinary base draw using these CPU candidates.

## Stage 06: owner-mandated meshless deep zoom

MACRO never creates its own Model, vertex/index mesh, triangle topology or
per-grain ECS entity. The original LOD/STRATA surface remains the substrate.
A temporary indexed ModelDraw experiment was withdrawn; historical commits
and handoffs are retained but are superseded by this contract.

Keep screen sample density and physical refinement depth independent:
- MACRO1: point splats; MACRO2: oriented surfels; MACRO3: analytical
  ellipsoid/height-cell intersections with depth and normal evaluation.
- A screen-driven renderer should evaluate visible surface samples, not
  materialize the full world point cloud. Normal-map texels are input data,
  not the upper bound on the number of sampling sites.
- Inside MACRO3, virtual grain surface pages may refine hierarchically even
  when a single grain covers the whole screen. Stable grain-local coordinates
  and a physical minimum detail scale bound meaningful refinement.

MacroVirtualPoints.h/.cpp implements a CPU reference for a rotated ellipsoid
grain. Six cube-sphere charts have an implicit quadtree each; PointCell IDs
store face, depth and two integer coordinates, with the parent grain identity
supplied by the host. A point is generated on demand with double-precision
grain-centre-relative position and analytic normal. No global point array or
mesh is generated. Depth 10 describes 6,291,456 possible sampling sites;
depth 24 describes 1,688,849,860,263,936 logical sites. These are address-space
sizes, not simultaneously rendered or stored points. Physical detail below
the authored minimum spacing is not claimed to be real material structure.

planVirtualPoints performs conservative sphere-frustum rejection and best-first
projected-footprint refinement. It keeps a bounded adaptive frontier, stops
at target pixel size, minimum physical spacing, maxDepth or shared caller
budgets. Default per-call limits are 65,536 frontier cells and 262,144 node
visits, configurable under explicit hard caps. Each face has an independent
chart; adjacent-level samples are not identical, so production transitions
and screen coverage need verification. No occlusion, GPU dispatch, point
splat raster, analytic depth, residual shading or actual visual proof yet.
An ellipsoid is only a reference grain; crystal/microcrack detail needs
material-authored procedural shape fields at meaningful physical scales.

Future GPU work: per-view screen tiles, stable virtual page keys, screen-space
binning/Hi-Z, analytic ray hits and point splats generated in compute or from
invocation IDs. Bound candidates, samples, bytes and time per camera and
preserve the base depth/coverage when any backend cannot complete the work.
Do not allocate a mesh per region or replace the source ModelDraw with another
Model.

## Stage 06B: screen-driven point density

Owner requirement: distribute virtual points over the already selected LOD0
or STRATA geometry, based on the actual framebuffer resolution. A single
magnified triangle may cover millions of sampling sites. The screen density
is not limited by the physical lattice page count, grain count or normal-map
resolution. No replacement Model or triangle mesh, no world-wide point array.

MacroScreen.h/.cpp provides:
- ScreenConfig / ScreenGrid: constant-size descriptor, bounded by a configurable
  sample count; defaults macro1 one per 2x2 pixels, macro2 one per pixel,
  macro3 2x2 samples per pixel. Override with 1, 2 or 4 samples per axis.
  Budget pressure reduces density over the whole view, never truncates the
  last part of the screen. Zero budget keeps the base route.
- screenLocation: random-access pixel/subpixel centre and clipped footprint
  by linear invocation ID; supports odd extents and uint64 sample counts.
- sampleProjectedTriangle: a CPU reference for perspective-correct position,
  material UV, tangent frame, depth and position derivatives on one
  already eye-plane-clipped triangle. Shared edges have one owner. Work
  per invocation is constant even when source geometry extends far beyond
  the viewport. The renderer is responsible for clipping and occlusion
  against all geometry, not only MACRO-enabled materials.
- makeScreenPoint: position and point footprint from the base sample,
  existing material normal and optional signed relief. The renderer must
  resolve the actual displaced depth and coverage. Screen samples are
  transient; canonical material coordinates and virtual grain IDs remain
  separate from pixel coordinates and camera history.

At 3840x2160 and 2x2 samples/pixel, the logical dispatch has 33,177,600
sites; 7680x4320 has 132,710,400. These are potential evaluation sites,
not verified GPU throughput or persistent particles. The default 64 Mi
sample cap reduces the latter to one sample per pixel; the caller can
raise the cap if the device's measured time/memory budget permits.
No full-size point buffer is needed for the grid itself. The production
path should generate/evaluate samples in compute or shader invocations,
tile/bin only where necessary and avoid CPU enumeration. The CPU reference
uses double screen interpolation and rebased float positions; extreme
world-scale precision still requires local origins. Grain-local double
precision in MacroVirtualPoints is complementary, not a second draw.

Pending: actual renderer visibility/material/UV handoff from LOD0/STRATA,
GPU execution, per-material quality gating in the pass, analytic depth,
coverage and temporal stability, device benchmarks and real captures.

## Stage 07: bounded GPU screen evaluation

`MacroGpuScreen.h/.cpp` adds a meshless Metal/Vulkan compute reference
using the existing RHI. The producer owns visible base-surface samples
from the actual LOD0/STRATA view. Each site has position/base depth,
geometric normal, tangent frame, sampled tangent normal, bounded relief,
position derivatives, material UV and material tier cap. A zero cap marks
an ineligible/occluded site. No new Model or geometry buffers.

`GpuScreenEvaluator` owns one compute pipeline only. It accepts a borrowed
storage-buffer batch of at most 65,536 samples, with one shared view budget
for samples and dispatch attempts. No full-resolution point array is
allocated by MACRO. The host chooses smaller batches as needed, retains
the input/output buffers to their GPU completion fence, and orders producer,
compute and consumer. Both Metal and Vulkan kernels evaluate displaced
centres, projected depth, shading normals, point half-footprints, UV and
effective tier. Invalid sites write zero tier. Material normal and height
samples are provided by the existing renderer/texture owner; this kernel
does not fetch material textures itself.

Input/output record sizes are 96/80 bytes, so a maximal batch needs
11,534,336 bytes (11 MiB) of borrowed logical storage; this is capacity
arithmetic, not a measured total VRAM figure. A 64-bit screen grid can
describe up to 2^32 sites while each dispatch uses a bounded 32-bit slice.
The host supplies a camera-relative frame and exact projection. CPU
reference packing and evaluation are provided for parity checks. Explicit
device generation and GPU fence checks reject stale/unsupported work.
Failed encode attempts are charged to the view budget; caller must retain
borrowed buffers until safe even on failure. Shutdown requires the real
resource-idle barrier and never destroys caller-owned buffers.

No actual GPU timing, hardware execution, renderer visibility capture or
point raster/analytic composition is claimed. The output is a point
candidate, not permission to discard base coverage. Next: connect the
existing renderer's visible LOD0/STRATA surface and material evaluation,
resolve displaced depth and coverage without a separate mesh, and validate
on real Metal/Vulkan. Production should avoid unnecessary full-screen
intermediate buffers and fuse evaluation where feasible.

## Stage 08A: material-space colour beyond texture resolution

Owner concern: magnifying BaseColor alone produces blurry colours even
if the screen contains millions of virtual points. A texture is the
low-frequency authored appearance, not an upper bound on MACRO detail.

- Preserve the existing renderer's unlit linear albedo (BaseColor factor,
  source texture, vertex/tint rules, texture colour space and graph outputs).
  Never derive albedo from a shaded screen-colour buffer.
- Generate additional material-dependent bands in canonical metric surface
  coordinates, or in canonical grain-local coordinates at extreme zoom.
  Do not hash screen pixels, current LOD triangles, or transient draw IDs.
  The same physical point must have the same appearance across cameras.
- The authored normal/height maps describe known detail. Procedural material
  profiles or graph fields may extend beyond those maps, but do not claim to
  reconstruct unique unknown real structure. Different material presets
  require different morphology and colour fields (grain mineral pigments,
  fibres, pores, crystalline inclusions), not indiscriminate white noise.
- Filter frequencies by projected footprint; fade unresolved bands, keep
  normalization independent of view, and shade the result using the
  existing PBR material path. A far-view aggregate must retain the authored
  average; actual energy/BRDF conservation and temporal parity require
  device and visual tests.

`AppearanceProfile` is an optional block of `Material::macro` and is
accepted by version 1 `extras.aiverseMacro.appearance`:
```json
{"strength":0.6,"chroma":0.3,"firstScaleMetres":0.002,
 "minScaleMetres":0.0000001,"persistence":0.9,"maxOctaves":20}
```
Default strength is zero: legacy/normal-only materials retain their exact
appearance until the author chooses a profile. Example numbers are
illustrative, not measured sand or stone properties.

`MacroAppearance.h/.cpp` implements a CPU oracle of deterministic coherent
2D value-noise bands, continuous across integer lattice boundaries, seeded
by the material and stable domain key. Screen footprint fades unresolvable
bands. Constant normalization and symmetric colour headroom bound linear
albedo in [0,1] and approximately preserve its statistical mean; saturated
black/white channels intentionally remain unchanged. No per-pixel allocation.
Up to 24 authored bands, independent of MACRO1/2/3 naming, with physical
minimum scale and precision guard. This initial generic field is NOT a
material-specific microstructure library; shapes, pigments, palette mixtures,
roughness/normal/height correlations and live procedural graphs remain to
be implemented. The CPU oracle is not invoked for every screen point.

Pending: GPU/fused shader implementation and parity, exact renderer-owned
visibility/UV/material capture and point/analytic depth/coverage resolve.
A real renderer should evaluate the same material field at the visible
point in the existing lighting pass, not store a separate full-resolution
RGB point cloud or magnify a rendered screenshot.

## Stage 08B: fused procedural colour in the existing PBR path

MacroAppearanceShared.h defines a portable unsigned 32-bit lattice hash,
material/domain seed folding and the 48-byte AppearanceGpuParams U6 ABI.
MacroAppearance.cpp uses the same hash as GLSL/MSL; this supersedes the
unreleased Stage 08A hash. The CPU oracle retains double metric coordinates;
the shader uses ordinary float UVs, conservative derivative/precision
filtering and a 2^20-cell per-band coordinate guard. Exact CPU/GPU parity
is not claimed outside that shared domain, and the 32-bit lattice hash
period is 2^32 cells. Grain-local chart rebasing remains necessary for
extreme zoom at large UV coordinates.

MacroAppearanceShaders.h transactionally injects the band-limited field
into the existing model fragment shader before tint and PBR lighting. It
adds no textures, Model, mesh, point buffer or render pass. The field uses
the existing transformed UV and authored tile metric, never pixel-seeded
noise, and uses a stable material seed (domain 0) in this first fused path.
Instances of one material intentionally share its UV pattern. New material
detail is revealed as the footprint shrinks; unresolved bands fade smoothly.
No new depth, silhouette or actual point visibility is produced yet.

Renderer3DModels.cpp admits this opt-in path only for the main opaque PBR
pass with a valid normal map, medium/high material quality, no active
vertex deformation, LOD fade, Shader Graph, VT, dynamic GI, environment,
subsurface or mesh material palette. The existing source draw remains
authoritative. The shader/pipeline key has a distinct appearance bit;
optional compile/pipeline failure retries the legacy variant. The shader
consumes one additional U6 block, bound per eligible draw. Existing MRT
surface/specular output injection is applied afterward. No source geometry
or LOD ownership changes, including STRATA's selected ranges.

GpuMaterialState.h includes active appearance parameters in equivalence and
hashing. Disabled materials keep legacy grouping. GPU ICB admission and
live submission revalidation decline appearance materials until their U6
ABI supports it; standard CPU batching and homogeneous instance palette
can share matching appearance state. The new path is a material colour
refinement, not completion of MACRO's meshless microgeometry rendering.
No real-device colour capture, performance or shader parity has run.

Next: renderer-owned visibility/point resolve, GPU point material sampling
with canonical grain-local coordinates, realistic morphology/pigment presets,
normal/height/roughness coupling and temporal/BRDF/coverage acceptance.

## Stage 09: analytical per-fragment granular surface

First depth-writing meshless rendering source, integrated in the existing
Renderer3D opaque model submission. This is a fused point evaluation on
the actual base triangle raster footprint, **not** a new mesh, a complete
point-cloud rasterizer or the tiled compute visibility/resolve path.

For an eligible granular profile, the original visible geometry supplies
material UV, source position and their screen derivatives. The shader
validates a locally orthogonal, metrically calibrated chart. It hashes
the canonical material lattice (no screen/pixel/triangle/draw seed) and
intersects the ray toward the camera with the upper portions of up to nine
nearby ellipsoidal grains. Ray work is in cell-local normalized units.
For a hit it selects the closest valid point, shifts the original UV and
world position, rotates the existing mapped normal onto the analytical
normal, and emits projected fragment depth (GLSL gl_FragDepth / MSL
depth(any)). The existing PBR path samples and shades the point, including
the optional Stage 08B procedural colour field. A miss retains base
position, UV, normal and depth. The material lattice seed is stable; it
is a separate canonical UV field from the earlier planar patch oracle.

The initial contract admits only rigid original-node opaque PBR geometry
and locally calibrated orthogonal UVs, no deformed meshes, material palette,
LOD fade, actor reveal, MRT, RT reflection or baked/dynamic GI variants.
Compatible original-node STRATA draws use the same material path, but actual
STRATA parity has not been verified. Standard depth convention only.
The positive relief is capped by half the cell spacing; maximum diameter
must not exceed that spacing. The view direction must have cosine >= 0.6
to the base normal, so the 3x3 neighbourhood remains bounded. A smooth
2-to-8 projected-diameter-pixel ramp attenuates height and grain normals;
the float-coordinate precision guard and all invalid cases preserve
the base. Perspective and orthographic ray direction are supported by the
96-byte extended U6 ABI (Stage 09; extended to 112 bytes in Stage 10). Failed optional depth shader creation falls back
to procedural colour and then to the original PBR pipeline.

No silhouette expansion, negative relief, arbitrary chart seam continuity,
grain rotation/morphology library, per-view supersampled coverage resolve,
shadow/reflection/depth-motion parity, or live normal-to-height bake cache
in this path. One candidate hit per raster fragment at current render
resolution; overdraw can evaluate additional fragments, and writing depth
may prevent early-Z. Not a claim of 4/16 points per pixel or measured GPU
throughput. The Stage 07 tiled compute evaluator remains independent and
its producer/consumer integration is still pending. No new geometry
buffer or persistent point allocation is introduced.

## Stage 10: grain identity, pigment and grain-local appearance

The analytical MACRO3 hit now carries its canonical cell ID, two
grain-centre-relative metric coordinates and a conservative local
footprint derived from the source chart and the actual grain normal.
This is a material-domain sample, not a stored point or a second mesh.
The same grain and same local location have the same procedural colour
under different views, subject to the normal screen-frequency filtering
and floating-point accuracy.

An opt-in `Material::macro.appearance` can set:
```json
{"strength":0.8,"chroma":0.35,"firstScaleMetres":0.00025,
 "minScaleMetres":0.0000001,"persistence":0.9,"maxOctaves":20,
 "grainMix":0.8,"grainTint":0.4}
```
Both new parameters are in [0,1]. grainMix (default 0.65) blends the
ordinary chart field towards the grain field on valid analytical hits;
grainTint (default 0.5) blends the local multiband field towards a
deterministic constant pigment for that grain. Strength remains the
master opt-in (default 0); no hit or a disabled profile preserves the
ordinary chart appearance. At full grainMix and grainTint the procedural
modulation is constant for a particular grain. BaseColor can still vary.
The hash uses the existing material seed and signed lattice coordinates,
never camera/pixel/triangle/draw IDs. Both fields share the existing
linear-albedo reference and use bounded, symmetric colour headroom.

MacroAppearance.h/.cpp provides evaluateGrainAppearance as the CPU
reference. MacroAnalytic.h returns the local hit coordinates/footprint
and extends U6 to 112 bytes (the 48-byte colour-only prefix is unchanged).
MacroAnalyticShaders.h implements the corresponding GLSL/MSL evaluation
before the original PBR shading. It preserves the chart field on misses;
the contribution of the grain field fades with projected grain size.
The additional coherent bands use local metric coordinates and a
footprint widened near glancing grain normals. They are not a magnified
image or a camera-seeded random colour. The existing GPU material
hash/equality includes both authored controls; no new texture or point
storage, render pass or geometry submission is required.

Limitations: the field is still generic synthetic 2D coherent pigment,
not measured mineral spectra or a true 3D microstructure library. The
CPU reference supports double chart coordinates but the live shader
still obtains hit positions from float UVs; grain-local evaluation avoids
large coordinates *after* a hit but does not restore lost input precision.
GPU numerical/visual parity, filtered BRDF/energy, material graph
integration, actual multi-sample coverage/depth resolve and shadow/
reflection/motion parity remain pending. The live path still evaluates
one candidate hit per covered fragment. It is not the independent
Stage 07 compute pipeline and does not establish 4/16 samples per pixel
or measured throughput.

## Owners and milestones

- MACRO: read-only material microgeometry, virtual page selection, render
  representations, quality budgets, procedural variation.
- Renderer3D and existing RHI: submission, GPU resource lifetime, material/depth/
  shadows/lighting/reflection integration; STRATA is reused for mesh detail where valid.
- TerraWeave: canonical terrain and soil; GRANULAR: ECS loose-solid state;
  PHYSIS: authoritative environmental fields; NEREID: water contact and flow;
  SpectraFX: detached dynamic effects. MACRO must never author their state.
- LENS: independent pass/camera plans. PRISMA: final scene effects, not grains.

Stage 2: shared scene/view budgets, GPU packing and deterministic generator,
actual draw path (CPU fallback, Metal and Vulkan first; no pretend draws).
Stage 3: depth-correct analytic surfels, analytic grain intersection, point splats,
material shading, shadows, transition/coverage conservation and anti-aliasing.
Stage 4: surface binding (mesh/terrain/planet), asset persistence and ECS-derived
revision/dirty regions, GRANULAR/TerraWeave/PHYSIS/NEREID/SpectraFX adapters.
Stage 5: Studio, Inspector, MCP, skill and shader graph/material integration,
mobile/web fallback, examples, real device captures and performance evidence.

## Stage 11 — continuous normal-derived relief and stable texture footprints

`MacroReliefRay.h` adds `intersectContinuousRelief(profile, tile, ray, out)`:
the source remains the periodic `NormalHeightTile` baked by the existing normal
integration or explicit-height importer. Input is a canonical double UV, a unit
toward-eye direction in metric U/V/N, a physical sample footprint and a bounded
cell budget. The oracle walks texel-centred bilinear cells and solves the
quadratic height/ray equation in each cell, selecting the largest positive ray
parameter before the camera. It returns periodic hit UV and the geometric normal
derived from the same faded height field, not a second application of normal-map
slope. Macro1, grazing views and unresolved texels retain the base raster;
negative-only relief never removes base coverage. Invalid inputs and budget
exhaustion preserve output and require fallback; at most 4096 cells per call,
64 by default. No allocation, no mesh, no new texture authority.
The reference supports normal, normalHeight and granular substrate relief but
does not combine continuous and grain hits or integrate GPU texture residency.
Bilinear height is continuous at texel seams; its gradient can change there.

The existing GLSL/MSL granular hit permutation now retains pre-hit chart UV
derivatives for the procedural chart field, base colour, team mask, normal,
metallic/roughness, emissive and AO texture lookups. The gradients are widened
by the hit's conservative local footprint rather than derived from unrelated
adjacent grain hits. Misses use the original chart derivatives. Injection is
still all-or-nothing and uses the existing 112-byte U6, texture slots and shader
fallbacks. No change to ordinary non-MACRO materials.

The continuous height oracle is CPU reference only: a runtime baked-height
resource owned by the texture pipeline, GPU ray/coverage integration, signed
recession/silhouette handling, multiple screen samples, STRATA/auxiliary
parity and device verification remain pending.

## Stage 12 — GPU explicit height relief

`normalHeight` materials with Macro2/3 may use a separate analytic depth
permutation (macroAppearance=3). Reuse the existing model-owned height
texture (linear RGBA8 red channel, periodic chart, 2..512 texels per axis,
matching the normal texture, resident full-resolution level zero).
The existing RHI owns its lifetime. Slot tex13 is borrowed only if free;
no additional mesh, allocation, readback or per-frame normal integration.
A missing/unsupported resource, camera/pipeline failure or ineligible
draw retries appearance-only then base PBR. The 112-byte U6 is unchanged,
using grain.w for the maximum signed height in metres.

`MacroReliefShaders.h` traverses at most 64 periodic bilinear texel cells
per covered fragment and chooses the nearest positive root of the local
quadratic before the eye. Traversal exhaustion returns the original
surface. Source chart derivatives, footprint fade and depth tests are
shared in spirit with the CPU reference; float shader precision is more
conservative than the double oracle. Negative relief does not recess base
depth or alter silhouette. Shading uses the authored normal map at the
hit UV, not an extra rotation by the geometric height gradient. PBR map
sampling uses the stable pre-hit derivatives and widened hit footprint.
No grain pigment for the continuous-only permutation.

The renderer admits only rigid opaque metric base-surface main-view draws
on Metal/Vulkan/GL33/GLES3, excluding conflicting slots, reflection
probes, graph/VT/GI/environment and unsupported depth/MRT permutations.
Height texture identity and metric parameters participate in batching;
the unsupported GPU ICB path is excluded. Device compilation and depth
parity remain unverified. Automatic normal-derived GPU bake and
composition with granular hits, multisample resolve, silhouette/auxiliary
passes, STRATA parity and Studio/MCP remain pending.

## Stage 13 — automatic normal-derived relief

For an opted-in `normal` Macro2/3 material, `prepareNormalReliefImage` runs
on an unpublished CPU Model (the glTF importer calls it before upload).
It uses the existing periodic `buildNormalHeightTile` solver, not a second
solver or a GPU readback. The material keeps its authored mode and
`heightTex == -1`; `macroDerivedHeightTex` is a runtime-only Model image
index. No additional mesh, ECS entity or persistent point cloud is created.

The derived chart stores a signed 16-bit code in the RG channels of a
linear RGBA8 image: code 32768 is exactly zero, codes 1 and 65535 are
the negative and positive displacement bounds. Integer level-zero texel
reads avoid byte interpolation before the continuous bilinear ray solve.
The existing 112-byte U6 and tex13 are reused; grain.x is the encoding
flag in this height-only permutation. Explicit normalHeight still uses its
original red UNORM8 encoding. The source normal map supplies shading
at the hit UV once, not a second rotation by the height gradient.

Within a Model, identical normal pixel generation and physical parameters
reuse a derived chart. The immutable source pixel generation is tracked
with weak shared ownership identity, which survives CPU pixel eviction
without retaining the pixel array. The texture cache copies the actual
resident owner's identity into each borrower and promoted image.
Stale source, changed normalScale/metric/displacement, missing resident
texture, unsupported format, or optional upload failure fall back to
ordinary normal/PBR or appearance. Internal images are hidden from
ordinary material and graph binding/name lookup, not promoted as a
second independent texture cache. Per-model limits: 32 derived charts
and 1,048,576 total texels (4 MiB level-zero RGBA8 data), each 2..512
texels per axis.

Current automatic import admission: uncompressed periodic common UV0
normal maps without independent texture transforms, opaque PBR and
Macro2/3. Native callers can use the preparation API before publishing
the model. No automatic rebake for in-place GPU texture edits or
Texture Graph generations, no persistent derived asset/cache sharing
across Models, no granular substrate composition yet. A cache generation
identity mismatch is a conservative miss even if bytes are identical.
The ordinary GPU relief restrictions from Stage 12 still apply.
Isolated GLSL kernel compilation and readback passed in software Mesa
for both desktop and ES profiles; integrated C++/Metal/Vulkan rendering,
performance, coverage/silhouette and actual scene captures remain pending.

## Stage 14 — composite normal substrate and analytical grains

Granular Macro2/3 imports can prepare the same normal-derived RG16 chart
as normal-only materials. No new texture owner, authored height field,
mesh or stored per-grain geometry. The existing texture generation and
physical-parameter provenance checks still apply.

`intersectCompositeRelief` first finds the nearest positive continuous
substrate hit. Each candidate grain uses the signed, footprint-filtered
height at its stable canonical centre. Clip its upper ellipsoid radius
to the remaining `maxDisplacementMetres` above that anchor. Recenter
the quadratic ray at the anchor plane to avoid a large vertical offset
in the ellipsoid equation. Grain axes remain aligned to the original
chart, not tilted by the local slope. Use the closest positive hit of
the union; never add two independently resolved depths.

The swept projected ray interval uses the smaller of the displacement cap
and the sum of the footprint-filtered substrate bound and the visible grain
height. Expanded by half a grain cell it supplies a conservative candidate
rectangle; a fully faded substrate no longer consumes the grain budget. Reject
windows exceeding 64 grain candidates before evaluation. The continuous
height trace retains its separate 64-cell budget. An incomplete substrate
trace returns base coverage; an incomplete grain search retains the
completed substrate. No partial candidate winner escapes. Negative-only
relief does not remove source coverage. Existing small-ellipsoid profile
admission and view-angle/float precision guards remain in effect.

`MacroCompositeShaders.h` adds Renderer3D mode 4 on the existing analytic
PBR shader. The 112-byte U6 is unchanged; shape.w is the total displacement
bound, grain.w the authored grain upper radius. Reuse tex13 for the
resident signed RG16 chart and the stable material-cell seed. Only grain
winners use grain-local pigment and rotate the already evaluated normal-map
normal onto their ellipsoid normal. Substrate winners preserve the normal
map once. One depth output and source-gradient PBR sampling are retained.

Granular Macro2 or profiles outside analytic grain admission can use
height-only mode 3. Missing/stale normal-derived resources retain the
previous grain-only/appearance/base routing. Optional depth pipeline
failure retries appearance then ordinary PBR. One hit per covered fragment;
no silhouette, signed recession, multi-sample resolve, device acceptance
or verified STRATA/auxiliary-pass parity yet.

## Stage 15A — exact screen-sample coverage resolve

The existing ScreenGrid remains the sample-address authority. Only stride=1
grids supply exact pixel groups (1, 4 or 16 samples). Use screenPixelSampleId
to gather the row-major grid into complete pixel-major batches. A coarse
Macro1 grid never invents independent visibility at neighbouring pixels.

MacroScreenResolve.h defines ScreenResolveSample (80 bytes), with base and
candidate scene-linear shaded colour/depth, view-local surface owner tokens,
separately stamped global sample IDs, source eligibility and readiness.
The host must produce the base sample even for background and non-MACRO
occluders, and must prove that a candidate was evaluated on the same ray.
Use resolveScreenPixelAt to validate the actual grid site. A bad base record
invalidates the entire group; a stale, ineligible, wrong-site or farther
candidate retains that lane's base. The 48-byte ScreenResolvedPixel retains
coverage and selection masks, colour average and selected depth range.
The original input plus selectedMask recovers exact per-sample depths.
UniformDepth and UniformOwner are independent diagnostics, not authority to
write a single-sample depth attachment. Never average mixed depths.

GpuScreenEvaluator owns an optional second compute pipeline via initResolve,
sharing its existing device-generation lease and view budget. dispatchResolve
validates complete groups, borrowed buffer capacities and submission fence,
charges actual sample counts and publishes only successfully encoded batches.
The 16-byte GpuScreenResolveParams includes viewport width to check the exact
sample ID on Metal/Vulkan, including UINT32_MAX at 16384x16384 with 4x4
sampling. Invalid pixel output has zero completion flags. Input and output
storage remain host-owned and GPU-fenced. No readback in production.
The input records must belong to the same current view/frame generation;
surface tokens must not alias unrelated surfaces.

This stage implements and tests an isolated resolve consumer, not a live
Renderer3D visibility producer, multisampled render target or final scene
colour/depth composite. Do not feed normal-displaced GpuScreenPoint centres
as if they were proven same-ray hits. Temporal history, occluder coverage,
STRATA parity and actual render-target integration remain open.

## Stage 15B — first whole-view raster sampling baseline

The existing PRISMA render-size negotiation can now opt into integer 2x
or 4x internal extent, equivalent to 4 or 16 independent raster sites
per output pixel. Native callers use Prisma::setMacroRasterSampling(rate,
sampleBudget); zero selects AIVERSE_MACRO_SSAA=2 or 4, one explicitly
disables. Existing clients that call renderSizeForOutput before beginScene
use the larger size with the SAME Renderer3D, base geometry and analytic
MACRO PBR shader, not a second geometry renderer. Ordinary opaque objects
also rasterize and depth-test at each site. This is intentionally a
whole-view reference/fallback route, not a local tile optimization.

MacroRasterSampling.h caps the requested internal extent at 8192 per
axis and 16,777,216 raster sites. If the requested rate exceeds the budget,
try the next lower integer rate (4 -> 2 -> 1). Do not cap the ordinary
native viewport on fallback. A 1280x720 output can use 4x; 1920x1080 at
the default budget can use 2x; 3840x2160 stays native. This is a sample
budget, not a guarantee of total frame VRAM or frame time.

Prisma preflights its existing size-owned scene HDR colour/depth,
output-size HDR scratch colour/depth and box shader before returning a
larger extent. The request belongs to the current sequential view and is
consumed by resolve. HDR/High, Metal/Vulkan/GL33, and compatible display
effects only; active temporal resolve/upscalers, depth-based effects,
authored compositor, sky/fog/underwater prevent admission. The existing
PrismaScreenLighting wrapper suppresses its legacy temporal history only
for admitted raster sampling; it does not add another history.

After scene rendering, the exact box shader reads all 4/16 source HDR
texels by integer coordinates before the existing display composite.
The colour pass is owned by PRISMA and uses its existing target retirement
mechanism. The full-resolution source depth remains intact for all scene
depth tests; no mixed depth average, fabricated owner IDs or output
depth replacement. Stats report macroRasterSamplesPerAxis,
macroRasterBudgetLimited and macroRasterResolved (encoded, not GPU
completion). Native device/scene acceptance is not yet demonstrated.

This path does not feed Stage 15A's stamped SSBO resolve, does not yet
produce local transient tiles, and does not establish explicit STRATA
microgeometry parity or temporal flicker elimination. The next local
producer must preserve exact frontmost sample identities and use the
existing tile resolve without forcing whole-view supersampling.

## Stage 15C1 — sparse local screen tiles

MacroScreenTiles.h schedules host-supplied potentially visible tile demands.
The fixed 32x32 pixel lattice is aligned to the native output viewport; edge
tiles are clipped. At most 65536 demands and 2048 selected jobs, bounded
sample budget, no full-frame scan or point allocation. Duplicate demands
merge max priority and rate; sort by descending priority then tile ID.
Choose 4x4 or 2x2 samples per pixel for the whole tile, downgrade to 2x2
if needed, otherwise retain native rendering. A demand is not visibility
proof; the existing renderer must still provide exact frontmost samples.

Use makeTileScreenGrid to construct an O(1) full-viewport logical descriptor
for the tile rate (not full-resolution storage). screenTilePixelId and
screenTileSampleId map local tile row/lane to the exact global pixel/sample.
Every record belongs to the current view/frame and matching rate; global
sample IDs from different rates must not be interchanged. Use
resolveScreenTilePixelAt as the CPU reference.

GpuScreenEvaluator::dispatchResolveTile uses the SAME resolve pipeline,
borrowed buffers, device-generation lease and shared per-view budget as
dispatchResolve. GpuScreenResolveParams grows to 32 bytes: rowPixels=0 for
the existing contiguous range; positive for a clipped tile row width,
plus viewportHeight and reserved zeros. Metal/Vulkan compute calculate the
actual global pixel from local row and column, then perform the existing
site/owner/eligibility/depth validation. Each complete 32x32 tile has at
most 16384 input records (80 bytes each) and 1024 output records (48 bytes
each). Keep the original samples and mask for exact selected depths; no
scalar mixed-depth write. Submission metadata includes rowPixels and
viewportWidth. All input/output storage remains host-owned to its fence.

The planner and tile resolve consumer are implemented. They are NOT yet
connected to a live Renderer3D/STRATA tile demand or exact-visibility
producer. No live local colour composite, GPU timing or native parity
claim. Stage 15B whole-view raster baseline remains separately available.

## Stage 15C2a — renderer-owned conservative tile demand

Renderer3D now collects demand from the existing main opaque model submission
path, after the actual MACRO depth permutation is selected and the indexed draw
is encoded. Enable once per beginScene with beginMacroTileDemandCollection,
or use AIVERSE_MACRO_TILE_DEMANDS=1 for the existing hosts. Default off.
Collect direct/instanced, CPU indirect, accepted STRATA GPU-indexed and
GPU-indirect draws. Do not collect shader warmups, colour-only fallback,
shadow/auxiliary passes or later forward SSR replays. A GPU indirect command
may still emit zero triangles; its source bound is a conservative demand.
No GPU completion or frontmost coverage is inferred from draw submission.

MacroScreenDemand.h projects the selected primitive AABB conservatively in
homogeneous clip space, using the existing current view transform and depth
convention. Reject only a common outside plane; an eye-plane crossing uses
the full viewport. Clip and pad the projected rectangle by one native pixel.
The sparse collector merges max priority/rate by stable tile ID; material
tier supplies priority and requested 2x/4x rate. It does not measure screen
footprint, geometry occlusion or actual grain coverage. Bound to 65536
projected regions, 65536 unique tiles and 262144 visited tiles per scene.
If truncated, leave unplanned areas at base. Admission under truncation
can depend on encoded draw order. Clear on beginScene and scene discard.
After the opaque pass planMacroTiles uses the existing sparse scheduler;
macroTileDemandStats reports projection and truncation counts.

makeScreenTileRasterView provides a local raster extent and homogeneous
clip-space crop (scale/bias applied after the original vertex projection).
tileRasterClip preserves clip z/w and the original camera ray, within
float precision. The crop is a producer contract, not yet a live tile
replay shader. A local pass must retain original geometry/LOD selection
and rasterize all relevant occluders, not only MACRO items. Use native-size
views for demand collection; do not combine this diagnostic with Stage 15B
whole-view supersampling. No scene colour/depth changes, separate camera,
full-frame point cloud or additional geometry owner.

## Stage 15C2b — exact raster tile attachment gather

Use the Stage 15C2a homogeneous crop and native raster coverage to produce
two matching colour/metadata capture pairs at tile.width*rate by
tile.height*rate. These are borrowed from the scene renderer, not owned
by MACRO. MacroTileCapture.h defines the interchange and CPU reference.
Colour is scene-linear RGBA16F or RGBA32F. Metadata is RGBA32F with exact
device depth01, low16/high16 halves of a nonzero view-local 32-bit surface
owner, and state. Base state 0=missing, 1=known ordinary/background,
2=known MACRO eligible. Background owner zero is valid only at depth 1
with state 1. Candidate state 0=missing, 1=known. No blend, sRGB, filtered
owner reads or aliasing unrelated surfaces. All ordinary occluders must
write their own base visibility, and a candidate producer must prove
same-ray coverage before publishing. The host clears/reinitializes each
metadata image before capture.

TileCaptureKey carries actual submission fence, nonzero unique per-view
render epoch, full viewport extent, tile ID and rate. Both captures
must have that current identity and explicitly matching texel row
orientation. The renderer is responsible for matching generation,
projection, depth convention and single-sample mip0 2D textures;
RHI textureInfo verifies dimensions and format, not texture provenance
or subresource sample counts. Host retains borrowed images and buffers
through GPU completion or proven queue-ordered reuse.

GpuScreenEvaluator::initTileCapture/dispatchTileCapture gather integer
texels into pixel-major ScreenResolveSample records using existing
global sample addressing. The 32-byte GpuTileCaptureParams and
Metal/Vulkan TextureResources compute pipeline are optional under the
same lease. Invalid base records remain unready (the entire pixel must
fall back); invalid candidates leave the exact base sample. The existing
resolve compares owner, eligibility and depth. dispatchCapturedTileResolve
checks capture key, count and current GPU fence before the rectangular
resolve. Capture and resolve each charge the shared sample and dispatch
budget; plan for two operations per admitted tile. No production CPU
readback or extra texture owner; no mixed scalar depth publication.

This is the GPU bridge for actual local raster attachments, tested on
uploaded fixture textures. It does NOT create those attachments,
replay the renderer's scene, evaluate the tile's MACRO rays or composite
the resolved result into the live frame. Live frontmost visibility,
actual scene/STRATA parity and integration remain open.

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

### Stage 15C3b — cropped native-centre raster producer

`MacroTileReplay.h` adds `replayMacroTile`, a bounded renderer-side
producer of three real render-target passes: native centre at clipped
native tile size (one metadata output and scratch depth); base at 2x/4x
(two MRT outputs and scratch depth); candidate at the same sample rate
and projection (two MRT outputs and cleared scratch depth). The actual
draw callback binds its compatible shaders and replays the original
selected geometry and all ordinary occluders with stable surface-owner
tokens. Native/base clear metadata explicitly represents background;
candidate clear means missing, not a hit. It then encodes capture,
checked resolve and guarded HDR composition. A failed/incomplete replay
does not encode composition. No pass opens on invalid keys, aliasing,
incompatible extents or insufficient shared budgets.

The native centre metadata may now be tile-local RGBA32F: at most
32 x 32 texels (16 KiB logical colour storage), including clipped edges.
Its row orientation is explicit and independent of the full scene;
legacy full-view centre metadata remains supported with the scene row
orientation. The producer uses the existing tile crop at rate 1 for
the native centre, not one of the rate-2/4 subsamples. The scene colour
is borrowed and scene depth is read-only. Scratch resources and the
evaluator remain host-owned; reuse only after real completion or proven
ordered reuse, including on partial failure. Raster sites and passes
are separately bounded from the capture/resolve/composite compute
budget. These limits are not measurements of GPU time or triangle cost.

The generic replay endpoint now creates real MRT passes, but the
production Renderer3D selected-command replay and its PBR metadata
permutations are **not yet attached**. No automatically enabled
scene producer, mixed-owner edge or silhouette change, depth replacement,
STRATA parity or temporal performance claim. Do not supply approximate
geometry or omit an occluder to enable this path. See Stage 15C3b handoff.

### Stage 15C3c1 — exact selected opaque geometry replay

Renderer3D now arms a bounded `SelectedOpaqueCommands` inventory only
for a registered MACRO callback with the actual negotiated HDR target.
The ledger captures the encoded main-opaque mesh/model commands, including
ordinary occluders, direct and instanced members, the original CPU MDI
command ranges and firstInstance, GPU-authored single arguments and STRATA
packet buffers/count/stride. GPU ICB records its group token and member
identity but is not yet a replayable material path. A source slot is a
frame-local renderer item, not a draw ordinal; repeated CPU cluster ranges
retain the same owner. Model and mesh owner namespaces are disjoint.

The existing opaque boundary seals the ledger and passes the borrowed
command span plus actual scene-linear clear colour to the callback.
Custom opaque callbacks, mirror surfaces, legacy outlines, SSR scene
capture, surface MRT, invalid records or ledger truncation conservatively
suppress the callback rather than publishing an incomplete scene. This
does not change native rendering. The source ledger resets every view.

`replaySelectedMacroTile` performs the three existing local raster passes
using `replaySelectedOpaqueCommands`: a compatible material binder
provides per-source state and phase-specific shaders, and the helper
issues the actual indexed RHI calls without reselecting LOD. CPU
instanced/MDI members are replayed individually with their own uniform
state, preserving exact index/baseVertex addressing. GPU-selected packets
are reused as borrowed GPU arguments, never read back or reconstructed.
Unsupported ICB, missing GPU capabilities, invalid buffer ranges and
insufficient geometry budget fail preflight. Charge worst-case indirect
command count independently of raster sites and compute; all three
phases must fit before opening scratch passes.

This is geometry submission infrastructure, not an automatically enabled
production PBR/provenance binder. Actual phase shader permutations,
renderer-owned scratch allocation and retirement, and support for
custom occluders/ICB remain pending. A compatible binder must preserve
the complete selected material/deformation/alpha state; no scene parity
is claimed from the CPU recording test.

### Stage 15C3c2 — opt-in renderer-owned local PBR path

`Renderer3D::enableMacroLocalTiles(sampleBudget,maxJobs)` registers the
existing opaque callback for one view; call after beginScene. The
experimental environment flag `AIVERSE_MACRO_LOCAL_TILES=1` registers it
automatically before render when PRISMA is active. The renderer must
have a live RenderDeviceLifetime lease. Default rendering stays unchanged.

`MacroTileModelShaders.h` adds separate native-centre, base and candidate
model shader permutations, cached by phase and original MACRO mode.
U7 contains the vertex clip crop, original physical screen-site mapping
and exact owner words. Original full-view projection and shading inputs
remain intact. Native uses the recorded main-pass MACRO mode and outputs
metadata; base disables analytical depth while retaining eligible chart
appearance; candidate uses the recorded analytical mode and publishes
ready only on a complete hit. Non-MACRO candidate draws still participate
in depth tests but are not selected. Unsupported shader/state combinations
fail the scratch tile, never fall back to incomplete raster coverage.

The first automatic binder supports compatible built-in rigid model
materials, direct/instanced source members, CPU MDI, GPU single indirect
and STRATA packets. It reuses existing material/uniform binding and
requires checked graphics pipeline and indexed encode status. New
Metal/Vulkan RHI paths accept single-sample homogeneous RGBA32F scratch
attachments; Metal's mixed-MRT policy is not relaxed. Vulkan validates
the narrowly allowed RGBA16F render+storage target usage. All scratch
colour and metadata are FP32; the existing PRISMA scene is FP16.

The renderer-owned `TileScratchPool` has eight slots, each with seven
local textures and two record buffers; a maximum-size slot needs about
2.38 MiB logical storage, eight about 19.03 MiB, excluding driver padding
and depth-format differences. Every acquisition, including partial
allocation or encoding failure, is retained until its real completion
fence; no same-submission scratch reuse or runtime waits. Exhausted slots
or budgets retain the native pixel path. Resident-memory accounting
includes scratch handles. Shutdown requires confirmed GPU idle.

This is an experimental, source-integrated path, not acceptance on real
Metal/Vulkan. Ordinary Mesh/TerraWeave custom opaque, ICB, palette,
deformed/graph/VT/GI/SSR/MRT or other incompatible scenes must still
retain their native frame. The native-centre provenance is a same-view
replay, not an independently proven equality check against the actual
native depth attachment. Mixed-owner edges, silhouette expansion,
temporal stability, broad scene support and real-device validation are
remaining work. Inspect `macroLocalTileStats()` and
`macroOpaqueReplayBlockers()`; encoded means CPU-side submission, not
actual completed or visible output.

### Stage 15C3c3 — mixed Mesh/model occlusion and native depth gate

The experimental automatic local tile path now also accepts ordinary
opaque Renderer3D Mesh draws alongside the compatible model/PBR path.
`MacroTileMeshShaders.h` adds native, base and candidate permutations of
the existing lit Mesh shader, with the original vertex/index layout,
fixed-function depth, lighting, tint and geometry. Only clip xy is
cropped; the original camera projection stays in U1. Native/base
publish a non-MACRO owner (state 1); candidate writes depth and missing
state (0) so a Mesh can occlude the microgeometry but never become a
MACRO candidate. Ordinary Mesh shading is not a new authored MACRO
material route. The renderer shares `bindMeshDrawState` with the native
pass rather than maintaining a second uniform packing path. Three
optional FP32 scratch pipelines are initialized lazily and retired at
the renderer's confirmed-idle shutdown. Water-flow/marked water and
unrepresented custom opaque geometry remain explicit fallbacks.

`GpuNativeTileTarget::sceneDepth` is now mandatory. Composition samples
the actual original full-view depth attachment at the destination
pixel, not the scratch tile depth. Replay native-centre depth must
match within four adjacent float32 representable values (signed zero
canonicalized; nonfinite/out-of-range and clear depth 1 are rejected).
This is an additional conservative guard alongside the existing owner,
sample-site and coverage admission; it is not a proof of ownership for
coplanar draws. No depth write or CPU readback is introduced. On
mismatch the GPU leaves the native HDR pixel untouched. The borrowed
native scene depth shares the physical orientation of the scene colour;
cropped metadata keeps its independently declared orientation.

TerraWeave/heightfield terrain still enters through a custom opaque
callback. Its existing immutable selected LOD/morph/texture snapshot
is the next integration point: provide a genre-neutral exact replay
contract and compatible metadata shaders, not a second terrain LOD
selector or an approximate depth proxy. MACRO material authoring for
terrain, arbitrary custom passes and GPU ICB remain pending. Full
engine shader/RHI compilation and hardware visual acceptance have not
been performed at this stage.

### Stage 15C3d — ordinary GPU ICB sources and deterministic focus

TerraWeave integration is delegated to the separate terrain agent; this
stage does not change terrain files or enable an approximate custom
opaque replay. The remaining MACRO work proceeds independently.

Ordinary homogeneous Metal GPU ICB groups can now retain their actual
GPU-authored source argument buffer and source-slot offset in the
selected command inventory. The original ICB token remains provenance;
never execute that token against a different tile PSO. Before authorizing
source replay, verify the original ordinary material equivalence, no
per-command PBR/VT, no graph, no alpha coverage, no MACRO fused
material, current submission and valid GPU source slot. Validate all
possible authored near/far command ranges, single instance, zero
firstInstance and a valid base vertex. Then use the original GPU
generated argument via drawIndexedGpuIndirect in the scratch pass:
no CPU readback, repeat LOD decision or geometry reconstruction.
Token-only, incompatible, invalid or unsupported ICB retains the
native frame. Actual hardware ICB/PBR parity remains unverified.

ScreenTileOrder::CentreFirst preserves the original descending material
priority and chooses equal-priority tiles by exact integer squared
distance from the viewport centre (including clipped edge tiles), then
tile ID. The automatic local path uses this policy, while existing
explicit callbacks and diagnostic planners default to Scanline.
This avoids scanline starvation of the central close-up area and
is deterministic for identical demand sets regardless of insertion
order. It does not provide temporal reprojection, remove every possible
budget-induced transition, increase the scratch slot cap or claim
full-screen MACRO coverage. Actual motion/zoom image acceptance and
scratch throughput remain subsequent gates.

### Stage 15D1 — temporal scheduling and bounded submission pressure

The automatic local tile path now borrows a sparse CPU scheduling history
from the current PRISMA view. Explicit third-party callbacks remain
stateless by default. PRISMA owns up to 16 independent view histories,
forwards them through the existing post wrappers and erases them on
camera cuts, global motion/profile reset, view retirement and shutdown.
A changed size, missing/repeated frame serial or unfinished transaction
drops the previous preference set. Only successfully encoded tiles
enter the next preference set; planned/failed tiles do not. This is
CPU submission history, not GPU completion, visibility or colour history.

Current material priority remains the primary ordering. At equal tier,
previously encoded tiles receive a bounded squared-distance preference
(4096 in doubled native-pixel coordinates) before the existing tile-ID
tie break. A tile that dropped to 2x2 retains that rate until it has two
consecutive encoded low-rate frames; then it may promote to a requested
4x4 if the current budget permits. Disappeared demands are never replayed
from history; all owner, depth and coverage guards remain per-frame.
No temporal reuse of colour, depth, resource handles or geometry.

The eight-slot scratch pool still requires actual completion fences
before reuse. The automatic route now admits at most two scratch
acquisitions per renderer per GPU submission, shared by its views, and
never more than currently free/completed slots. This conservative policy
reserves capacity for existing Metal (three in-flight frames) and Vulkan
(two) without extending memory or waiting for the GPU. It trades
coverage for steadier submissions: at most two 32x32 native tiles per
submission, not full-screen detail. Explicit external replay remains
under its original budget and fence contract. Multi-view fairness,
higher throughput and GPU timing-based adaptation are pending.
Inspect retainedTiles, deferredPromotions and submissionJobLimit in
the existing per-view local tile statistics.

This stage reduces scheduling churn; it is not temporal reprojection,
a guarantee against visible seams/flicker, or real motion/zoom image
acceptance. Native shader/RHI/full engine validation remains pending.
TerraWeave integration remains delegated.

### Stage 15D2 — spatial feathering of local tile boundaries

The automatic local tile route fades its refinement contribution to
zero on each internal tile border, with a four-native-pixel
smoothstep ramp. A true viewport edge does not fade. Clipped tiles
remain bounded; a one-pixel internal edge may deliberately retain
only the native colour. Radius 0 preserves the original exact
composition contract; explicit callers may opt into radius 1..8.

The feather compute pass reads the CURRENT native HDR colour as a
sampled texture before the storage-image composition pass. It copies
raw resolved records into a distinct local buffer, blends the two
scene-linear colours where appropriate, and suppresses composition at
zero weight or invalid border colour. All existing owner, sample-site,
coverage and actual native-depth guards still apply to the final write.
No previous-frame colour, same-dispatch read/write alias, raw-resolve
mutation, extra mesh, or depth write. Feathering is a separate fourth
compute dispatch (one extra native pixel visit); there are still three
raster passes. Failed feather encoding prevents composition.

The fence-owned scratch pool allocates one additional 48-byte record
per native pixel, at most 48 KiB per slot and 384 KiB for eight slots.
All three buffers must be distinct and survive the real GPU fence,
including partial failures. The conservative two-tile automatic
submission cap is unchanged.

This is spatial blending, not temporal image accumulation. Even
adjacent refined tiles fade along their shared internal border;
image-quality testing may justify a more selective transition policy.
Actual motion/zoom image acceptance, broader scene compatibility,
adaptive throughput and full Metal/Vulkan RHI validation remain
pending. TerraWeave remains delegated.

### Stage 16A — shared MACRO material authoring and Studio controls

The project material library accepts the version-1 `aiverseMacro` block
through existing `material_set`, `material_apply` and the genre-neutral
`AppearanceAuthoringService`. This is the same physical profile as imported
glTF extras, except that authored heightTexture is a project-relative image
path, not a glTF textureInfo or runtime image index. Missing block retains
the existing material; explicit off disables MACRO. Validate unknown fields,
version, metric repeat, coupled grain diameters/scales and uint64 seed before
resolving height data through the existing asset loader. Dormant off settings
are validated too. A successful override invalidates the previously derived
height binding. There is no runtime readback or automatic GPU-resident normal
rebake in this adapter.

Studio's existing Materials inspector has a collapsible MACRO group with
20 typed fields, including modes off/normal/normalHeight/granular,
maximum MACRO1–3, physical dimensions, height image, grain and procedural
appearance. Mode-dependent controls reuse the existing PropertyField and
asset picker. Apply & save submits one flat typed patch through the existing
studio.materialPatch bridge; native code merges the nearest resolved profile,
validates the final block and saves through material_set. It resolves a newly
selected height image from an asset GUID, not an arbitrary browser path.
Seeds are transported to the browser as decimal strings to preserve uint64.
The inherited block is replaced as a whole; no nested inheritance ambiguity.
The feature remains opt-in; settings do not prove a supported raster path.

Full Studio compilation, GPU material preview, normal-derived relief for
already-uploaded library material overrides, source/format admission, asset
dependency lifecycle and native visual acceptance remain separate gates.
TerraWeave integration remains delegated. See the Stage 16A handoff for
isolated checks and exact source commits.

### Stage 16B — material preview and height-map asset lifecycle

The Stage 16A authoring block is now connected to the native material
preview. In Materials > Properties > MACRO, edit the existing material
draft and Apply & save, then open Preview material. Normal/height
references resolve through the ordinary project asset loader. The
enabled MACRO preview uses a calibrated planar PBR sample, rather than
the ordinary sphere's distorted UV chart. Its physical X/-Z axes map
one UV repeat to the exact authored metres; the preview uses canonical
transformed UV and does not apply the original mesh's UV transform
again. Only the original two-triangle sample is created. The existing
normal integration runs before GPU upload on that unpublished preview
model. Explicit height is checked against the normal chart. Supported
local HDR preview uses its own PRISMA post owner and the existing
Renderer3D opt-in; actual local tile encoding is not guaranteed.

The preview camera allows a distance down to 10 micrometres with a
preview-specific near-plane policy. This is a camera control limit,
not a demonstrated rendering resolution or visual acceptance. Returning
to ordinary material preview reconstructs the original sphere.
Preview failures retain diagnostics/native fallback as appropriate;
the scene's camera settings and terrain implementation are unchanged.

Height-map references (including dormant disabled profiles) participate
in existing material dependency discovery and legacy/indexed material
asset path repair. The dependency graph exposes the height input.
A mode switch away from normalHeight removes a hidden pending height
draft; native validation rejects incompatible explicitly submitted
bindings. Library inheritance follows the existing base chain. Native
material patches admit up to 64 existing typed fields, including all
20 MACRO fields in a single transaction. Seed is kept lossless.

A compatible existing imported derived height index may survive a
nonphysical profile edit; renderer generation/metric/normalScale
validation remains mandatory before use. Explicit invalid library
profiles disable MACRO rather than retaining stale active settings.

### Stage 16B2 — resident authored normal relief

A library layer that explicitly supplies both a compatible MACRO
normal/granular profile and normalMap can prepare derived relief during
appearance asset publication even after the base Model has uploaded.
The shared MacroResidentNormalBake adapter requires the original full-size
periodic uncompressed linear RGBA8 upload and its exact retained decoded
pixel generation. Check native texture metadata; reject unleased borrowed,
procedural, VT, compressed or HDR sources. Never reread a filename to
guess which pixels are currently on the GPU. Upload provenance is now
certified only by the actual uncompressed full-size RGBA8 upload path.

Reuse the exact existing or pending chart for the same source generation,
normal scale and physical metric, even when the CPU bytes have since
expired. Otherwise solve with the existing normal-to-height integrator
and encode the same signed RG16-in-RGBA8 format. Keep the existing
32-image / 1 Mi-texel per-Model cap across resident and pending charts.

The existing ModelImageUploadTransaction owns the exclusive derived
image, reserves its internal slot, and keeps abort/commit lifetime
semantics. No file-cache identity, GPU readback, draw-time solve, or
immediate destruction of published images. A healthy-device optional
allocation failure or evicted source generation retains native fallback.
The GameView appearance boundary invokes this genre-neutral adapter;
ordinary non-MACRO texture loading is unchanged. For new eligible normal
sources it uses the existing bounded CPU decode cache, not unbounded
per-material pixel retention. Later separate layer edits and other hosts
without this preparation hook may still fall back. The renderer must
recheck generation, dimensions, format and metric before using the chart,
including after shared-cache promotion.

Studio preview and runtime source integration are not full Studio/engine
build, real Metal/Vulkan visual validation or release readiness.
TerraWeave remains delegated.

## Verification

Focused CPU/recording-RHI/source and shader compiler fixtures:
```sh
cmake --build /Volumes/KINGSTON/AIVERSE-builds/macro --config Release --target aiverse_macro_tests aiverse_macro_material_tests aiverse_macro_scene_tests aiverse_macro_virtual_points_tests aiverse_macro_screen_tests aiverse_macro_appearance_tests aiverse_macro_appearance_shaders_tests aiverse_macro_analytic_tests aiverse_macro_gpu_screen_tests
ctest --test-dir /Volumes/KINGSTON/AIVERSE-builds/macro -C Release -R '^macro_(reference|material|scene|virtual_points|screen|appearance|appearance_shaders|analytic|gpu_screen)$' --output-on-failure
python3 tools/skills/catalog.py check
```

With a Vulkan-enabled configuration the appearance and analytic shader fixtures additionally
compiles GLSL ES 3.00, GL 3.30 and Vulkan SPIR-V (regular and MRT permutations).
Without glslang it checks source injection and CPU ABI only. MSL is checked
as source text, not native shader execution. The optional Stage 07B fixture
checks actual compute parity on Metal/Vulkan:

```sh
cmake -S . -B /Volumes/KINGSTON/AIVERSE-builds/macro -DAIVERSE_BUILD_TESTS=ON -DAIVERSE_MACRO_GPU_TESTS=ON
cmake --build /Volumes/KINGSTON/AIVERSE-builds/macro --config Release --target aiverse_macro_gpu_screen_metal
ctest --test-dir /Volumes/KINGSTON/AIVERSE-builds/macro -C Release -R '^macro_gpu_screen_metal$' --output-on-failure
```

On Vulkan use aiverse_macro_gpu_screen_vulkan / macro_gpu_screen_vulkan.
Tests have not run in this stage. No full repository build, hardware
execution, real visual capture, measured performance or main merge acceptance
is claimed. See docs/features/macro-microgeometry.json.

## TerraWeave integration: selected clipmap occluders (6c1)

On integration/terraweave-macro-20261130, the selected opaque ledger
supports explicitly replayable custom CPU indexed draws with a disjoint
custom owner namespace. Renderer3D dispatches bind-only callbacks from
the sealed current view. Unknown custom draws still block composition.
GeometryClipmapMacroReplayCapture records the actual regular/masked/seam
ranges and original U0/U1 plus exact PBR/VT/material resource leases.
Native/base passes output ordinary owner/depth; candidate retains
occluding depth with missing candidate state. No terrain analytic
eligibility or candidate hit is fabricated, no native depth change,
no second mesh or visibility selection. The tile callback must be armed
before terrain registration; unsupported state keeps ordinary rendering.
Native terrain relief/point variants and hardware raster acceptance
remain pending. See docs/terrain/geometry-clipmap.md and stage 6c1 handoff.

### TerraWeave integration stage 6c2a — native grain source contract

Use TerrainControlMacroGrains.h and GeometryClipmapMacroGrainShaders.h
on the isolated integration branch. The new 32-slot U6 ABI reuses
AnalyticGpuParams and the U5 fixed metric chart. Main, native-centre
and candidate share the canonical grain trace; base has no depth
displacement. Eligibility is per fragment from the actual near terrain
control and a certified single flat, non-detiled neutral chart. Only
complete grain hits produce candidate state 1. No duplicated geometry,
solver or color refinement. Baked substrate, mixed materials and
displaced base deliberately remain ordinary until composite/continuous
relief is supported. These permutations are NOT connected to the
production renderer yet. Existing ordinary occluder replay is unchanged.
See the 6c2a handoff for verification and remaining native gates.

### TerraWeave integration stage 6c2b — exact native grain routing

The optional HDR clipmap replay adapter now prewarms the four canonical
grain phase pipelines and holds a frame-local U6 publication. Main and
scratch bind the same view/material/fence/projection and actual selected
direct/VT and regular/seam routes. Capture actual main grain mode and
refuse mismatched replay rather than manufacture eligibility. Existing
Renderer3D selected-command ledger, shared tile demand planner and
composition guards remain authoritative. Demand is one conservative
near-control region after actual grain draws, not visible sample proof.
Unarmed or refused routes remain ordinary; incompatible known receiver/
MRT/debug paths are excluded. No default scratch owner, new mesh or
point cloud. Grain-only flat single near charts with U5 are supported
in source; mixed/continuous/composite substrate relief remains pending.
Native compilation and hardware validation NOT RUN.

### TerraWeave stage 6c3a — shared continuous-height ray and array publication

Reuse the canonical NormalHeightTile, signed RG16 encoder, packHeightReliefGpu
and continuous bilinear cell/root traversal. The external terrain asset
owner publishes a bounded padded array (max 4 MiB), exact logical
dimensions retained; no new material database/solver/mesh. Slot 14,
15 texture slots, original PBR phase UV/gradients; U6 keys.w is
one-based layer for relief, zero for grain-only. Main/native/candidate
trace the same canonical field, base keeps original depth; preserve
authored normal-map shading on height hits. Original PBR/appearance
is evaluated at the actual hit. Optional HDR routing keeps exact
texture/material/U6/projection/fence and actual main pipeline; no
analytic upgrade during scratch replay. Pure continuous demand 2x2,
grain-capable up to 4x4. Geometric chart availability no longer requires
nonzero procedural colour. Single near non-detiled neutral-scale charts
and supported metric slopes only; baked granular slot uses substrate
alone. Mixed/detiled fields require a complete combined-field solver,
not averaged separate depths. Importer/host scratch registration and
real native GPU acceptance remain open. See stage 6c3a handoff.

### TerraWeave stage 6c3b — certified combined height ray

Combined detile and height-contrast fields are not bilinear charts.
Reuse canonical signed RG16 relief, terrainVirtualTap and
terrainControlHeightBlend; actual combined height is evaluated along
the ray, never average two independently intersected depths. Retain
asset-time periodic derivative bounds in existing U6 relief grain.yz;
shape.w certifies normalized height extent. Both mixed slots require
published relief. Height contrast requires certified normalized direct
sampling; VT contrast remains excluded. Paint-only VT blend, detiling,
rotation and scale are supported when the near/metric/boundary guards
and monotonicity certificate hold. Bracket unique positive root and
refine in 18 iterations, retain farther endpoint; preserve ordinary
surface if nonmonotone/incomplete. Same field and gradients for
main/native/candidate; base remains original. No new resource or mesh.
MacroCombinedReliefRay.h is the reusable standalone CPU oracle.
Nonmonotone and VT height continuity, composite and residual relief,
native pass parity and real GPU acceptance remain open. See 6c3b handoff.

### TerraWeave stage 6c4b — selected-triangle displaced residual

MACRO 16B2 pinned at a09fd260 merged into the joint branch. Terrain
adapter now certifies identical explicit signed height/actual
displacement level-zero source and amplitude at asset publication,
retains optional finest original height slice in the existing atlas,
and traces only fade*(strength*H-D) relative to actual displaced
triangle. Reuse shared canonical array anchor and combined root oracle.
No full-height addition, extra mesh or new texture binding. Distinct
residual U6 tag and exact reference/lease/pipeline provenance across
main/native/base/candidate. Single effective explicit-height chart,
finest regular fully pinned same-word cell, no detile, rotation/scale
and moderate slopes subject to strict monotonicity and clearance
guards. Negative/incomplete stays ordinary. No default host proof
publication or arbitrary mixed/grain/normal-derived residual claim.
Native Metal/Vulkan/receiver parity NOT RUN. See 6c4b handoff.

### TerraWeave stage 6c5a — split grain chart and grain-local colour

Terrain-only U6 appends 32 exact per-slot origin-cell/phase records
(4096 bytes total, unchanged 3584-byte prefix). Portable integer
division of centimetre delta by represented binary32 cell size,
floor modulo 2^32 and local fraction. Final terrain detail source
uses local cell lattice for canonical intersection, unsigned global
cell identity for the same hash, including height-anchored grains.
Do not use the global float chart offset for grain identity.
Preserve existing shader bounds, source geometry and replay lease.
Main/Candidate pigment reuses the canonical grain-local kernel,
existing chart-colour and raw PBR albedo, U5 appearance parameters
and the actual grain hit/seed. No double chart refinement; no
general model ABI change. Local raster/depth precision and coarse
appearance chart still limit extremely close views. Real native
and visual acceptance pending. See stage 6c5a handoff.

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
