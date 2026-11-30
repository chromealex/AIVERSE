# MACRO — Virtual Microgeometry

Status: Stage 1 CPU reference source, in progress. This is not a production renderer.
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
-> instanced or analytic microgeometry. Per-pass LOD, hysteresis and a stable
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
or Mesh. Aggregate retains the source material. Defaults .5, 2, 8 pixels are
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
representations for resolvable grains, and analytic volumes or instanced shared
micro-meshes for close-up grains. Use projected physical diameter, per-view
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
Stage 3: depth-correct analytic surfels, micro-mesh instancing, point splats,
material shading, shadows, transition/coverage conservation and anti-aliasing.
Stage 4: surface binding (mesh/terrain/planet), asset persistence and ECS-derived
revision/dirty regions, GRANULAR/TerraWeave/PHYSIS/NEREID/SpectraFX adapters.
Stage 5: Studio, Inspector, MCP, skill and shader graph/material integration,
mobile/web fallback, examples, real device captures and performance evidence.

## Verification

Focused CTest: `macro_reference`. On macOS reuse a compatible build directory
on KINGSTON; configure the branch with tests enabled, then:
```sh
cmake --build /Volumes/KINGSTON/AIVERSE-builds/macro --target aiverse_macro_tests --config Release
ctest --test-dir /Volumes/KINGSTON/AIVERSE-builds/macro -C Release -R '^macro_reference$' --output-on-failure
python3 tools/skills/catalog.py check
```
The branch is not ready for main; no GPU/backend/frame or merged-tree gate has run.
See docs/features/macro-microgeometry.json for evidence status.
