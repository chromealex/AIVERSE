# VIVID Creator — Native digital human authoring

VIVID Creator is a standalone, genre-neutral C++20 tool built on Nemi
Renderer3D, its existing ShaderGraph PBR materials and MotionWeave node poses.
It does **not** bundle or decode Epic MetaHuman DNA or third-party scans.

## Visual acceptance correction — 2026-11-20

Use `--smoke --cpu-morph` to exercise the CPU facial stream on a compute-capable
host. Normal startup selects GPU compute before the first frame. CPU actors own
an immutable copy of their sparse morph library, so publishing a moved candidate
cannot leave a dangling library pointer. There is no per-frame library copy.

Smoke acceptance now requires successful head attachment and actual Renderer3D
head commands; floor/hair draw counts alone cannot pass. The log reports the
actor mode, head command count and measured shadow/colour draw counts. This is
submission/capture acceptance, not a complete pixel or artistic-quality oracle.
Inspect the image too: earlier Creator captures passed while the head was absent.

Procedural facial parts preserve their authored world transforms when parented
to the scaled head. The iris sits ahead of the opaque sclera; iris masks measure
XYZ radius rather than including the UV port's homogeneous W=1. The default
camera/floor now reveal the complete reference bust. This remains procedural
pipeline test art, not a production digital human.

## Build and open on macOS

```bash
cd ~/Projects/Nemi-vivid
git fetch origin feature/vivid-digital-humans
git switch --detach origin/feature/vivid-digital-humans
cmake -S . -B build/vivid-onepass -DNEMI_BUILD_TESTS=ON
cmake --build build/vivid-onepass --target nemi_vivid_creator -j 4
build/vivid-onepass/nemi_vivid_creator
```

The Creator opens a reference bust with layered sclera, iris, cornea and
eyelids, real ShaderGraph skin/eye/hair materials, corrective face morphs,
simple cloth-like hair-guide/card motion and MotionWeave motion.

Use the **Face and body**, **Rig**, **Skin**, **Eyes** and **Hair** sections
to edit DNA. Undo/redo and Save/Load JSON operate on a versioned DNA recipe.
Editing an external artist mesh does **not** silently deform its authored
topology; the numerical anatomy controls apply to the procedural reference.

## Open a user-authored glTF/FBX human

From Creator, enter a package manifest path and click **Import
glTF/FBX/OBJ + DNA + morphs**, or run:

```bash
build/vivid-onepass/nemi_vivid_creator \
  --asset /absolute/path/to/human-package/manifest.json
```

The package manifest is an open JSON file, for example:

```json
{
  "version": 1,
  "model": "my-character.glb",
  "dna": "my-character.vivid.json",
  "morphs": "my-facial-shapes.json",
  "materials": {
    "Face_Skin": "skin",
    "Eye_Iris": "iris",
    "Eye_Sclera": "sclera",
    "Eye_Cornea": "cornea",
    "Hair_Cards": "hair"
  },
  "routes": [
    {"channel": "jawOpen", "target": "jawOpen", "gain": 1.0},
    {"channel": "eyeBlinkLeft", "target": "eyeBlinkLeft", "gain": 1.0},
    {"channel": "eyeBlinkRight", "target": "eyeBlinkRight", "gain": 1.0}
  ]
}
```

The three referenced file paths must be **relative to the manifest's folder**
and cannot contain `..`. The loader uses the Nemi model import pipeline;
GLB/glTF can include PBR textures and skeletons, FBX needs the optional
`ufbx` build, OBJ supports a morph-only root/head reference without skinning.
Imported image/albedo, normal, metallic-roughness, AO and emissive texture
indices are preserved when installing VIVID skin/eye/hair BRDFs.

The optional `morphs` file is in source **model-relative vertex index order**.
VIVID validates that original vertex positions survive preparation and fails
rather than animating the wrong vertices:

```json
{
  "version": 1,
  "vertices": 12345,
  "targets": [
    {"name": "jawOpen", "deltas": [
      {"vertex": 120, "position": [0.0, -0.02, 0.004]},
      {"vertex": 121, "position": [0.0, -0.02, 0.004]}
    ]}
  ]
}
```

The `dna` file is optional. It uses `HumanDNA::toJson()`; user-facing
Creator Save DNA JSON produces one. The default DNA rig expects a `root`
node and a `head` descendant. Jaw/eye joint aliases are editable and
optional for morph-only assets. The rest of the skeleton belongs to
MotionWeave, which handles imported clips, retargeting and IK. Without a
usable rig hierarchy, the import fails explicitly.

For a runnable code-only example use
`tests/vivid/assets/import-head.manifest.json` together with its tiny
original OBJ and facial morph JSON. It is not a realistic human scan.

## One-pass acceptance

```bash
bash tools/vivid-validate.sh
```

This compiles VIVID and MotionWeave, runs CPU/native Metal CTests, verifies
a single and 12-actor facial GPU preview, and launches both procedural Creator
and imported-head GUI captures. All results and diagnostic PPMs are saved to
`build/vivid-onepass/vivid-validation`. Run on a Mac with an active GUI Metal
session. CTest results do not replace artist review of skin, hair, eyes or
shadows.

## Known production limits

- GPU facial deformation, per-character outputs, shared immutable GPU CSR
  data and token retirement are proven in the prior VIVID GPU stage.
- Skin scattering and hair strand reflection are practical **BRDF
  approximations**, not physically measured spectral multi-layer scattering.
- Procedural preview geometry is a bust/reference, not a photogrammetry scan.
- Card groom collision uses scalp proxies. It does not simulate strand-to-strand
  collisions, full-body clothing contacts or sophisticated cinematic grooming.
- A scanned human needs properly authored models, textures, eye meshes,
  blendshape deltas, motion clips and rig metadata. The open importer supports
  this, but no proprietary/labeled artist assets are distributed.
- The shader changes and full GUI import/smoke tests added in the new Human
  stage must still pass actual Apple Metal compilation and visual testing.
- High-count human skin/hair benchmarks, Vulkan GPU parity and the full engine
  regression are separate release gates.


## Controlled optical A/B capture cases (Stage 7AE, source only)

The Creator has an opt-in `--optical-case` capture mode. Each case starts
from exactly the same `HumanDNA::preset("neutral")`, uses the existing
static start camera/sun settings, and disables MotionWeave animation,
groom simulation and wind for the capture. Optical capture *requires*
`--smoke` and cannot be mixed with `--preset` or `--asset`.
Normal editing and existing Creator smoke captures are unchanged.

Available cases:

| Case | Only changed DNA scalar |
|---|---|
| `reference` | None |
| `skin-scatter-low` / `skin-scatter-high` | `skin.scatteringMm = 0.10 / 4.0` |
| `eye-ior-low` / `eye-ior-high` | `eyes.corneaIor = 1.25 / 1.45` |
| `hair-rough-low` / `hair-rough-high` | `groom.roughness = 0.08 / 0.90` |

Example (after building on a Mac with a working graphics session):

```bash
NEMI_VIVID_CREATOR_CAPTURE=/tmp/skin-low.ppm \
  build/vivid-onepass/nemi_vivid_creator --smoke \
  --optical-case skin-scatter-low
```

The final `bash tools/vivid-validate.sh --full` also runs the seven
fixed-camera captures and emits:

- `optical-skin-scattering.json`
- `optical-cornea-ior.json`
- `optical-hair-roughness.json`

under `build/vivid-onepass/vivid-validation/`. The RGB comparator
`tools/vivid-creator/optical_ab.py` accepts `--roi` as normalized
`left,top,right,bottom` **within the existing viewport-only crop**, plus
`--label`, `--parameter`, `--reference-value` and
`--candidate-value` metadata. Each case has a **provisional broad region**
that must be calibrated against native Creator screenshots; these are not
object-ID masks or rigorously isolated surface pixels. A difference above
the minimal threshold is a smoke diagnostic, not evidence of physically
accurate scattering/refraction/fiber optics. Verify real screenshot placement
and shader compiler/runtime parity before tightening thresholds.

**Actual verification has NOT RUN** for this stage (C++, Python fixtures,
CTest, Metal, Vulkan, GLES and screenshot pixel comparison). An agent should
check `docs/agent-handoffs/vivid.md` Stage 7AE, then run the deferred
single consolidated acceptance sweep and fix observed issues.


## Material quality profiles (Stage 7AF)

VIVID provides three explicit **presentation-only** material quality tiers.
They do not change versioned `HumanDNA`, MotionWeave, gameplay ECS state or
the imported mesh. The default is **High**, preserving existing source-level
appearance and C++ call signatures.

| Profile | Material graph | Lighting model | Target |
|---|---|---|---|
| Low | Constant pigment/iris-pupil/hair-color graphs; no procedural surface noise | Generic PBR for skin, eyes, cornea, hair and lashes | Mobile/low-end GPUs |
| Medium | Reduced skin Fresnel tint, a single iris grain and hair variation | Existing dedicated Skin/Eye/Hair BRDFs | Balanced desktop/mobile |
| High | Existing full pores/wrinkles, layered iris, dual-lobe hair graph | Existing dedicated Skin/Eye/Hair BRDFs | Desktop/high quality |

Native C++ APIs (old overloads remain High by default):

```cpp
auto skin = nemi::vivid::humanMaterial(
    nemi::vivid::HumanSurface::Skin, dna,
    nemi::vivid::HumanMaterialQuality::Low);
auto character = nemi::vivid::generateHumanPreview(
    dna, nemi::vivid::GroomQuality::Medium,
    nemi::vivid::HumanMaterialQuality::Low);
auto policy = nemi::vivid::humanMaterialBudget(
    nemi::vivid::HumanMaterialQuality::Low);
```

The `humanMaterialFromSource` overload retains the imported PBR texture
slots while selecting the quality tier. To preview tiers in Creator, use
the **Material Low / Medium / High** controls or run:

```bash
NEMI_VIVID_CREATOR_CAPTURE=/tmp/vivid-mobile.ppm \
  build/vivid-onepass/nemi_vivid_creator --smoke --material-quality low
```

The source enforces a per-graph budget (Low: at most 24 nodes; Medium:
48; High: 128; texture samples: 0 for current VIVID-authored graphs).
Those limits count the compiled ShaderGraph DAG, **not** the entire
fragment shader's GPU instructions, texture samplers from imported PBR
maps, or the true device cost. In particular the renderer's base PBR
path still runs. GPU cost and the correctness of compiled permutations
on Vulkan/GLES must be measured on real target devices.

The final one-pass macOS acceptance now includes Low and Medium Creator
GPU smoke captures; none has been executed for this source stage.
See `docs/agent-handoffs/vivid.md` Stage 7AF.


## Project presentation profile (Stage 7AG)

The reusable, genre-independent `VividPresentationSettings` type is declared
in `engine/character/vivid/VividPresentationSettings.h`. It is a versioned
**presentation policy**, distinct from `HumanDNA`: project and editor hosts
choose material quality and groom geometry quality without changing character
recipes, authoritative ECS checksums or network saves.

Schema v1 (strict; unknown fields/tiers are rejected):

```json
{
  "version": 1,
  "materialQuality": "medium",
  "groomQuality": "low"
}
```

Examples:
`tools/vivid-creator/vivid-presentation.example.json` (High/High) and
`tools/vivid-creator/vivid-presentation.mobile.json` (Low/Low).

C++ host:

```cpp
#include "engine/character/vivid/VividPresentationSettings.h"
#include "engine/character/vivid/HumanPreview.h"
auto visual = nemi::vivid::VividPresentationSettings::loadFile(
    "content/vivid-presentation.json");
auto head = nemi::vivid::generateHumanPreview(dna, visual);
```

Creator GUI now has a **Presentation config** filename and
**Save presentation config / Load presentation config** controls, plus
the existing Material Low/Medium/High and Hair High/Med/Low buttons.
The selected profile is used when rebuilding both procedural preview
and imported material/groom candidates. CLI flags:

```bash
build/vivid-onepass/nemi_vivid_creator --smoke \
  --presentation-config tools/vivid-creator/vivid-presentation.mobile.json
# Flags are applied in command-line order; later overrides take precedence:
build/vivid-onepass/nemi_vivid_creator --smoke \
  --presentation-config tools/vivid-creator/vivid-presentation.mobile.json \
  --material-quality high --groom-quality medium
```

Old two-/three-argument preview and material APIs are still available and
default to High. The profile is not automatically read by unrelated game
modules: each host opts in explicitly. Rendering receives the resulting
material and groom models; this is **not** a global GPU-wide
`Renderer3D::setQuality` change. No texture residency/mip settings are
persisted yet, because their canonical implementation is on the parallel,
currently unmerged `feature/texture-rhi-unification` branch. Read
`docs/agent-handoffs/vivid-texture-rhi-integration-2026-11-20.md` before
sharing texture policies or modifying GPU retirement.

The new profile JSON roundtrip/unknown-field tests and the final Mac
smoke capture using the mobile config have been **added but NOT RUN**.
The renderer/Creator and texture branch must undergo real CMake/CTest/
Metal/Vulkan/GLES checks before any tested-compatibility claim.


## Renderer3D / game-host material quality bridge (Stage 7AH)

The shared renderer already owns `render::MaterialQuality` and
`Renderer3D::setMaterialQuality`. VIVID does **not** add a second
renderer-wide quality switch. The header-only
`engine/character/vivid/VividRendererQuality.h` supplies a host adapter.
It never changes HumanDNA, gameplay ECS or texture residency budgets.

An ordinary project/game host can keep its own render quality policy and
resolve a *snapshot* for each generated human asset:

```cpp
#include "engine/character/vivid/VividRendererQuality.h"
#include "engine/character/vivid/HumanPreview.h"

// Call after initializing a Renderer3D and deciding its quality.
const auto rendererTier =
    nemi::render::Renderer3D::defaultMaterialQualityFor(device, mobile);
renderer.setMaterialQuality(rendererTier);
const auto projectVisuals =
    nemi::vivid::VividPresentationSettings::loadFile(
        "content/vivid-presentation.json");
const auto effective = nemi::vivid::resolveVividPresentation(
    projectVisuals,renderer.materialQuality());
auto character = nemi::vivid::generateHumanPreview(dna,effective);
```

`resolveVividPresentation` never increases `materialQuality` beyond the
current Renderer3D tier, preserving independent `groomQuality` so the host
can budget CPU guide simulation and hair geometry separately. A renderer
quality change requires the host to rebuild/rebind affected Material and
Model GPU state at a safe frame boundary; it cannot mutate existing in-flight
models. Normal gameplay ECS and MotionWeave animation remain untouched.

The standalone Creator intentionally keeps its material graph tier and
Renderer3D tier in sync via `applyVividMaterialQuality(renderer,presentation)`
on initialization and on a subsequent render-frame-boundary quality change.
The engine renderer already retires old pipelines through its normal path.
The VIVID model candidate still uses `HumanRetirementQueue` for GPU-safe
old-actor/resource retirement. Game hosts that do not use VIVID are unaffected.

This bridge is **not** Texture RHI integration. The texture agent still owns
compressed KTX2/DDS formats, samplers, mip residency, streaming, VT and GPU
material resource identity. Read
`docs/agent-handoffs/vivid-texture-rhi-integration-2026-11-20.md` before
merging. No Vulkan/GLES/Metal runtime validation or performance benchmarking
has been run on this stage's sources.


## Sculpt source IDs through palette seams and authored LODs (Stage 7AK)

An imported character's palette-seam repair may duplicate model-global
vertices. A visible triangle can therefore reference an **appended clone**,
even though the morph authoring sidecar still addresses the source vertex.
The Creator now publishes a per-model original-source-ID table alongside
its new model and morph CSR:

- Original `0 .. sourceVertexCount-1` IDs map to themselves.
- `SkinSeamSplit::Result::clones` map each actual appended seam clone to its
  original authorable ID.
- Authored/generated LOD vertices and seam clones **of those LOD vertices**
  map to the invalid `UINT32_MAX` sentinel; sculpting cannot accidentally
  overwrite them.
- Wrong source/target indices and repeated clone targets reject the new
  mapping transactionally. A rejected candidate cannot replace the previous
  active selection map.
- The raycast traverses real morphed+skinned triangles at their model IDs,
  then converts the chosen hit vertex to its source ID *after* intersection.
  Its world-space marker uses the actual chosen clone, not a bind-pose guess.

Core opt-in functions are `buildSculptSourceVertexMap` and
`pickDeformedSculptVertex(..., sourceVertexCount, authorIds)` from
`engine/character/vivid/DeformedSculptPick.h`.
The lower-level `pickSkinnedWeightVertex` accepts the same optional map;
existing skin-weight painting calls remain unchanged.

This is a bounded **on-click CPU reference**: above 1,000,000 model vertices,
Creator still loads/renders the character but disables this sculpt picker.
The old model-independent `pickSculptVertex` API remains available for
standalone tools; it does not model skinning or morphs. A full Vulkan/Metal/
GLES pixel-perfect ID/depth pass, inter-mesh occlusion, cloth-aware picking,
GPU readbacks and acceleration for million-triangle meshes remain unbuilt.
**Actual native C++ build, CTest, Creator GPU capture and performance tests
have NOT RUN for Stage 7AK.** See the chronological agent handoff.


## Reusable BVH sculpt selection (Stage 7AL)

The import sculpt picker now owns a persistent
`DeformedSculptWorkspace` (`engine/character/vivid/DeformedSculptWorkspace.h`).
It keeps reusable weights, morphed bind positions, a scratch CPU-skinned
world surface and a per-selected-mesh topology BVH. Unlike the original
brute-force `pickDeformedSculptVertex` reference, it:

- Builds a deterministic median-partitioned triangle BVH on the **first**
  click for an imported model/mesh. It does not build one each render frame.
- Refits all leaf/internal boxes to the **current** morph-first, skin-second
  world-space positions for every click; model topology stays immutable.
- Intersects only candidate triangles that survive ray/AABB pruning,
  retaining original primitive-triangle order as a tie-breaker.
- Keeps Stage 7AK author ID mapping: seam clones resolve to the source
  vertex ID, while LOD/generated vertices stay nonauthorable.
- Reuses buffers after warm-up. `SkinnedWeightScratch` also keeps a
  first-primitive index per model vertex instead of allocating a separate
  palette vector for each vertex.
- Stages morph and skin outputs transactionally: on an invalid weight,
  palette or pose, existing last-good buffers are untouched.
- Emits candidate/tested triangle counters in the Creator's pick status,
  which are diagnostics **not** equivalent to CPU/GPU timing benchmarks.

For a standalone tool:

```cpp
#include "engine/character/vivid/DeformedSculptWorkspace.h"
nemi::vivid::DeformedSculptWorkspace picker;
auto result = picker.pick(model,meshId,nodeWorld,publishedMorphs,
                          faceBinding,faceFrame,rayOrigin,rayDirection,
                          originalVertexCount,authorIds);
const auto stats = picker.stats(); // total and narrowphase triangle counts
// On new model publication or any in-place mesh topology edit:
picker.reset();
```

The full CPU morph and skin reconstruction and BVH box refit remain
**O(model vertices + mesh triangles) per click**; only ray narrowphase
is accelerated. BVH build is amortized across repeated clicks, not
eliminated. The CPU editor budget remains 1,000,000 vertices and
1,000,000 selected-mesh triangles. Visible-surface correspondence can
still differ from actual GPU depth due to inter-mesh occlusion, cloth,
GPU floating-point differences or unsupported deformers. We have **not**
implemented GPU ID/depth rendering here.

**Actual full C++ build / native CTest / Creator GPU screenshots /
Metal / Vulkan / GLES tests / performance benchmarks are NOT RUN on
this stage's new source.** The final macOS one-pass acceptance remains
`bash tools/vivid-validate.sh --full` after the remaining functions.


## Cached skinning and opt-in sculpt benchmark (Stage 7AM)

The persistent editor `DeformedSculptWorkspace` now also owns
`SculptSkinningPlan` (in
`engine/character/vivid/SculptSkinningPlan.h`). First use validates
model/mesh ownership, bone palettes, skin influence slots and inverse-bind
matrices, building one immutable per-vertex influence plan. Every
subsequent user click evaluates **one combined world × inverse-bind
matrix per skin joint** rather than rebuilding the triangle palette
lookup and each vertex's palette on every ray. The vertex positions
still follow VIVID's morph-before-skin pipeline and the same refitted
BVH from Stage 7AL. Both source-ID and seam-clone rules remain unchanged.

- `build(model,meshId)` is transactional; failures do not overwrite an
  existing plan. No GPU resources or ownership transfer is involved.
- `evaluate(model,nodeWorld,morphBind,output,staging)` preserves the
  last-good surface on an invalid pose, nonfinite morphed bind position,
  or missing skin joint. No special case allows picking against a
  stale model when the presented pose is invalid.
- `reset()` on the workspace invalidates both BVH topology and skinning
  plan after **every successfully published character candidate**. If an
  external host changes skin weights, bone palettes, inverse binds or
  Model topology *in place* it must call `reset()` before picking.
- The existing generic `prepareSkinnedWeightSurface` and
  `pickDeformedSculptVertex` remain the independent baseline used for
  parity checking. This cache does not become animation state.

### Reproducible CPU performance probe

A test-only, opt-in standalone benchmark is available; not part of CTest
and not run automatically by the Creator:

```bash
cmake -S . -B build/vivid-onepass -DNEMI_BUILD_TESTS=ON \
  -DNEMI_VIVID_SCULPT_BENCH=ON
cmake --build build/vivid-onepass --target nemi_vivid_sculpt_pick_bench -j 4
build/vivid-onepass/nemi_vivid_sculpt_pick_bench 3 \
  > build/vivid-onepass/sculpt-pick-benchmark.json
```

It creates synthetic imported-style meshes of 10,000, 100,489 and
1,000,000 model vertices. A checkerboard topology keeps the 1M-vertex
case below the 1M selected-mesh triangle cap. It records cold build +
first click, median warm clicks, one complete linear-reference
reconstruction/raycast, BVH visited nodes, tested triangles and
source-ID/ray-distance parity into JSON. This is a CPU performance
measurement on the **actual execution host** only. No claimed threshold
or fabricated GPU/FPS numbers are attached.

The benchmark is a synthetic rigid-mesh profile, not evidence of a real
skinned 1M-vertex character under full joint/morph load. Use the separate
`vivid_human_creator` regression fixtures for multiple skinned joints,
joint movement, invalid pose rollback, morph and seam-clone behavior.
Actual macOS build, CPU timing and Metal/Vulkan/GLES parity are **NOT RUN**
at this source stage. Continue with the deferred consolidated acceptance
before merging anything to main.


## GPU triangle-ID/depth selection contract (Stage 7AN)

The optional **GPU ID/depth selection format is now specified in code**,
but real per-pixel readback and integration into Creator's live offscreen
render pass remain separate work. The safe CPU BVH picker is still the
active, functional Creator path. Do **not** claim Metal/Vulkan/GLES GPU
picking is live merely because shader sources and a token codec exist.

`engine/character/vivid/SculptGpuPickContract.h` contains:

- `packSculptTriangleId(ordinal)` and `unpackSculptTriangleId(rgba)`:
  the *mesh-local* ordinal is encoded as `ordinal+1` little-endian into
  **linear RGBA8**; zero = no hit/occluder clear, max one million triangles.
  No sRGB conversion, tone mapping, blending, dithering or MSAA is allowed
  in an ID render target.
- `SculptGpuPickProtocol`: one pending click at a time with a full token
  `(generation, modelPublicationSerial, capturedFrameSerial, mesh,
  viewportWidth/Height, topLeftPixelX/Y)`. Another click/model
  publication invalidates all older callbacks. Exact token, actor
  publication, frame ordering, viewport and optional normalized depth
  are checked on readback.
- `resolveSculptGpuTriangle`: given that selected triangle and a CPU
  surface sampled from the **same exact morph/skin frame**, intersects
  only that triangle and maps an actual seam clone to its original
  source vertex; generated/LOD vertices and non-matching ray positions
  fail closed.

`SculptGpuPickShaders.h` provides paired GLSL ES 3.00 and MSL
`vs_main/fs_main` shader sources, 16-byte `SculptGpuIdVertex` and
standard `gfx::ShaderDesc`/`gfx::PipelineDesc` builders. This GPU
input is one expanded 3-vertex record per *rendered triangle*, all
three vertices carrying the exact same encoded ID, preventing
provoking-vertex ambiguity. The shader writes an RGBA8 ID color
with the ordinary hardware depth test; the host must render all
other relevant occluders into that depth target with zero ID.
`buildSculptGpuIdVertices` assembles that stream from *already
morphed and skinned* world coordinates and keeps inactive/LOD triangles
as zero-ID depth occluders. It never edits the source Model.

`DeformedSculptWorkspace::resolveGpuTriangle` is an opt-in bridge to
the existing CPU pose and source-ID mapping. For asynchronous GPU
results the workspace's matching `pick(...,sourceIds,frameSerial,
publicationSerial)` must have prepared the pose; a different frame,
different model publication or `reset()` rejects the result. Generic
CPU picks (without stamps) cannot be reinterpreted as GPU readbacks.

**RHI integration still missing:** the current VIVID branch has
`gfx::Device::captureNextFrame()` (presented screen) and
`readBufferAsync()` for GPU buffers, but no generally supported
asynchronous per-pixel offscreen texture readback used by this tool.
No ID pass resources are allocated, no draw command is recorded,
and no GPU callback is registered by VIVID yet. Building this
renderer-owned pipeline with proper occlusion, GPU morph/skin
vertex override, device-dependent depth, frame fencing, mobile
support and a real readback is the next integration step,
preferably alongside the stabilized shared Texture RHI work.
Do not use a screen screenshot workaround or stall each click.

CPU fixture assertions for ID encode/decode, stale queries,
invalid depth, seam-clone resolution, linear fragment layout and
source stream preparation are added in `vivid_human_creator`, but
**native build, CTest, GLSL/MSL compiler, Metal/Vulkan/GLES GPU
capture and real pixel parity have NOT RUN** on Stage 7AN.


## Stage 7AO — experimental Metal ID/depth renderer

Stage 7AN's GPU ID/depth format now has **an opt-in real Metal pass**.
It is not a complete all-backend or all-scene visibility solution.
By default Creator continues to pick using the CPU morph+skin BVH.

In imported sculpt authoring, enable **Experimental Metal GPU ID check**
before selecting a source vertex. After the CPU picker finds a vertex,
the Creator prepares the same-frame surface with a publication/frame
stamp. The optional `SculptGpuIdPass` (in
`engine/character/vivid/SculptGpuIdPass.h`) expands the **selected mesh**
into triangle-ID vertices, draws it using the canonical `gfx::Device`
offscreen `RGBA8` colour and `Depth` attachments, applies hardware
depth testing, and requests an asynchronous pixel readback. A later
frame correlates the returned RGBA bytes with the exact click,
published character, frame and viewport before resolving the source
ID via the original morph/skin CPU surface.

The new shared RHI method is:

```cpp
using PixelReadFn = std::function<void(std::vector<uint8_t>)>;
virtual bool gfx::Device::readTexturePixelAsync(
    gfx::TextureHandle texture,int topLeftX,int topLeftY,
    PixelReadFn callback);
```

It returns `false` on unsupported implementations. For now only
`engine/gfx/metal/GfxMetal.mm` overrides it, using a Metal
texture-to-shared-buffer blit with a 256-byte padded row, asynchronous
command-buffer completion, owner-thread callback on a later frame,
and explicit **BGRA8 → canonical RGBA8** channel conversion.
It rejects offscreen pixels outside the image, non-linear/non-RGBA8
textures, active encoders, missing command buffers and unbounded
callback queues. No synchronous pixel readback is performed on the
click path. GLES3, GL33 and Vulkan currently return unsupported;
CPU BVH remains the fallback for them.

The native platform CTest `vivid_metal_sculpt_id` is defined in
`tests/vivid/metal_sculpt_id.mm`. It creates two overlapping triangles
at different depths in an actual Metal offscreen pass, checks that the
nearest triangle's ID survives hardware depth test, checks a zero
background pixel, and verifies the owner-thread async readback
and Metal colour-channel conversion. The CTest and focused build target
`nemi_vivid_metal_sculpt_id_tests` are included in the final
`tools/vivid-validate.sh` flow.

### Important limits — this is not yet full GPU picking

- **Only the selected imported mesh** is currently written to the ID pass.
  Other geometry, floor, hair, transparent objects and masked
  material visibility are not represented as zero-ID occluders. The
  hardware depth test is valid within the selected mesh only.
- The GPU ID stream is generated from the CPU morph+skin reference
  positions, **not the actual Renderer3D vertex-override GPU stream**.
  Therefore a numerical CPU/GPU deform difference or another deformer
  can still make the selected surface disagree with the normal
  scene colour pass.
- The GPU check is optional and disabled by default. It corroborates
  the CPU selection; if its draw/readback/token/deformation comparison
  fails, the CPU BVH result is retained.
- Framebuffer dimensions for this experimental mode are capped at
  4096×4096. GPU ID vertices are expanded to three records per
  triangle (max one million triangles), which can be expensive.
  Program/target/buffer lifetimes are owned by `SculptGpuIdPass`;
  pending per-click vertex allocations are released after true GPU
  completion and unsupported/failing jobs retain their buffers
  until a verified idle barrier, with a small bounded queue.
- A fresh pixel response is validated by model publication, exact
  captured pose frame, viewport dimensions and click generation.
  A new click or character publication invalidates older readbacks.
  No gameplay ECS, DNA, animation scheduler or texture streaming
  semantics are changed.

**Real verification remains pending:** although the native Metal
test and the operational rendering code have been added, no macOS
compiler, CTest, Metal pipeline compilation, GPU readback, Vulkan
or GLES driver check has been executed on this new commit. The
actual hardware performance and correct pixels are unknown.
The next stage should add proper complete-scene occlusion,
GPU-vertex-override parity and async GLES/Vulkan implementations
on a separate, carefully reviewed shared-RHI integration path.


## Stage 7AP — conservative scene-wide GPU ID occlusion

The experimental Metal selection pass now covers the **geometry of the
entire current VIVID Creator preview**, rather than only the selected
imported mesh:

- The selected mesh produces the normal 1-based RGBA8 triangle IDs
  (only for fully opaque, selectable material primitives).
- Other imported head/body/eye/groom meshes attached to nodes use the
  exact current morph-before-skin CPU reference positions and write
  **zero ID plus depth**. This supports different rigid or skinned mesh
  owners and fails closed if a mesh/palette cannot be reconstructed.
- The Creator's procedural floor is retained as CPU source triangles
  when first built, then supplied to the depth pass in its existing world
  coordinates.
- Dynamic procedural hair cards are supplied from their current
  `HumanGroomRuntime`-updated vertex stream using the same rigid head
  transform as the normal Renderer3D hair draw.
- Other-mesh, floor and hair occluders are appended to the same
  `SculptGpuIdVertex` stream as the selectable mesh; each has all four
  ID bytes set to zero. Invalid indices/non-finite positions or a
  1-million-total-triangle overflow reject the GPU confirmation and
  retain CPU BVH selection. No new GPU draw/texture owner is introduced.

**Alpha/transparent policy is conservative, not pixel-exact:**
`AlphaMode::Mask`, `AlphaMode::Blend`, non-opaque baseColor alpha or
explicit `Material::transparent` cannot emit a selectable ID.
For all occluder meshes (including cards and cornea), *entire triangles*
write zero-ID depth, regardless of the source alpha map. A partially
transparent card can therefore suppress an otherwise valid GPU ID,
even though a source texture has a visible hole. This is a conservative
false-negative in the GPU *confirmation* and preserves the existing
CPU result; it never claims a hidden vertex was GPU-confirmed.
Actual shader-side alpha testing and transparency/depth-after ordering
must eventually be aligned to `Renderer3D`.

Other limits also remain: the pass is CPU-assembled from one frame's
morph/skin geometry instead of reusing the GPU vertex override; the
normal renderer's precise LOD/culling decisions and custom renderer
objects are not yet shared; Metal is the only implemented async pixel
readback backend. The current Creator preview consists of the model,
floor and optional generated hair, all now represented. A game with
arbitrary external scene geometry must pass those extra occluders to
the same depth stage before claiming scene-wide visibility.

The Stage 7AP source fixtures check selected opaque versus masked or
blended material IDs, another skinned/rigid mesh's world-space zero-ID
occluder, and floor/hair transformation. The real Metal
`vivid_metal_sculpt_id` test additionally records a closer independent
zero-ID triangle and a farther independent triangle, expecting the
closer one to block the ID and the farther one not to block it.
They are **added test cases, not recorded passing results**: native
compilation, CTest, real GPU pixels and timing remain NOT RUN.

The experimental option remains off by default. Ordinary picking
still uses the CPU BVH and can proceed if GPU readback is unsupported,
invalid, occluded or conservatively blocked.


## Stage 7AQ — GPU alpha-masked ID pass and native GLES3 pixel readback

The Stage 7AP conservative whole-polygon mask has been upgraded **only
for standard material cutouts** where the original GPU base-colour
texture is available and the material has no custom ShaderGraph or
team/vertex-occlusion semantics that would change alpha processing.
The new `SculptGpuAlphaMask.h` defines a 32-byte
`SculptGpuMaskVertex`, a 48-byte std140/Metal
`SculptGpuMaskUniform`, paired GLSL ES300/MSL shaders and a
standard `gfx::ShaderDesc`/`gfx::PipelineDesc` pair. Supported
`AlphaMode::Mask` primitives use a separate fragment shader with
the original `Image::tex` GPU sampler, interpolated vertex alpha,
the exact `Material::uvScale/uvOffset/uvRotation` transform convention
and `Material::baseColor.w * textureAlpha * vertexAlpha` versus
`Material::alphaCutoff`. Fragments below the cutoff are discarded;
they do not write zero-ID depth, allowing geometry behind true
holes to remain visible in the selection ID pass.

The same hardware depth target receives opaque triangles, scene
zero-ID blockers and standard sampled mask batches. Selectable
masked fragments produce the true mesh-local triangle ID; masks on
other meshes produce zero ID but only on non-discarded pixels.
The established `SculptGpuIdPass` GPU resource owner retains each
temporary vertex buffer until the corresponding async pixel callback
has completed (or a verified GPU-idle barrier in a failure/shutdown
path). A per-click source material batch is capped, and external
masked occluders must carry zero ID and finite UV/uniform inputs.

`SculptGpuPickEligibility.h` explicitly rejects optional GPU
confirmation if the selected or any node-attached scene mesh has an
authored LOD chain, if mesh ownership is ambiguous or if a referenced
mesh is invalid. The current ID pass does not consume Renderer3D's
exact authored/generated LOD selection and must **not** guess which
level was actually rendered. This check only affects experimental
GPU confirmation: the existing CPU BVH picker remains active.

### Renderer / texture compatibility

The mask shader matches the ordinary ModelShaders alpha test only
when the conventional base-colour sampling path is representable.
Custom ShaderGraph alpha, team blending, local AO/back-occlusion
vertex-color overrides and missing base texture references still
use conservative full-polygon zero-ID blockers. `AlphaMode::Blend`
and depth-after/transparent cornea are also conservatively blocked
because real colour-pass transparent ordering is not mirrored here.
The normal render stage may apply texture derivatives, mip-residency,
LOD fade, virtual-texture sampling or custom vertex modifiers that
this diagnostic ID pass has not yet reproduced. This is **not**
a general guarantee of pixel-exact Renderer3D parity.

### GLES3 progress

`gfx::Device::readTexturePixelAsync` now also has a native
OpenGL ES 3 / native GL3 implementation using a 4-byte PBO, a
`glFenceSync`, non-blocking owner-frame polling, `glMapBufferRange`
**after** GPU completion and top-left-to-bottom-left coordinate
conversion. It preserves previous draw/read FBO, pack buffer and
pixel alignment bindings. Failed/unsupported requests return false
instead of blocking on a synchronous full-screen readback.
**WebGL2/Emscripten and the Windows GL-loader return unsupported**,
as they require separately verified data access/lifetime paths.

The experimental VIVID GPU ID pass remains **Metal-only** for now:
native GLES3 readback being available does not by itself supply the
completed-slot-safe `gfx::Device::frameSerial()` contract used for
actor/frame publication validation. GL currently reports no such
serial. Do not enable GLES scene picking by inventing a frameSerial.
Vulkan offscreen single-pixel readback also remains to be implemented
in the shared RHI, not copied into VIVID.

### Source fixtures and actual verification

`tests/vivid/human_creator.cpp` now covers GPU mask batching,
material alpha cutoff, UV rotation/scale/offset fields, source image
binding, packed vertex/fragment shader contract, no-ID fallback for
missing or custom alpha, and fail-closed authored-LOD eligibility.
`tests/vivid/metal_sculpt_id.mm` extends the real hardware CTest to
render fully transparent vs opaque texels from a Metal source texture,
expecting a zero/background ID from the hole and the normal nearest
mesh-local triangle ID from a solid texel.

**All newly added C++ tests, GLSL/MSL shader compilations, Metal ID
pixels and native GLES3 PBO callbacks are NOT RUN.** Do not mark the
latest branch validated until a specific Mac/Linux/Android build and
GPU tests report exact outcomes. The still-missing production-level
steps are true Renderer3D GPU vertex-override parity, actual visible
LOD/culling selection, complete alpha/Blend ordering, Vulkan pixel
readback and tested GLES/WebGL2 capability.


## Stage 7AR — Vulkan and native GLES3 experimental GPU ID readback

The experimental ID/depth shader/pipeline now accepts **Metal, Vulkan
and native GLES3/GL33** backends with a valid owner-frame serial. Its
normal CPU morph+skin BVH result is still available immediately and
remains the selected source vertex; a completed GPU result only
corroborates the **CPU-fed experimental ID pass**. If the GPU resolves
a different source ID or a stale frame/model/viewport, CPU selection
is retained and the discrepancy is reported.

**Important:** an ID confirmation here does not certify parity with
Renderer3D's actual GPU `ModelDraw::vertexOverride` stream, authored
LOD choice, culling, custom ShaderGraph vertex offsets, translucent
depth-after, or every non-Creator scene object. Those require shared
renderer-owned visible-draw provenance and follow-up hardware tests.
The Stage 7AQ authored LOD and mesh-owner rejection gate remains
enabled. Normal Creator GPU ID checks remain OFF by default.

### Shared RHI changes

- `engine/gfx/vulkan/VkDevice.h` and
  `engine/gfx/vulkan/GfxVulkan.cpp` implement
  `Device::readTexturePixelAsync` for a single pixel from a linear
  RGBA8 offscreen render target, outside render passes. Vulkan
  validates the texture/coordinates, allocates a four-byte
  host-visible coherent transfer destination, inserts exact
  `vkCmdCopyImageToBuffer` and conservative image/host memory
  barriers, then returns without waiting. Its existing reusable
  two-slot frame fences determine completion. On a subsequent device
  owner `beginFrame`, completed bytes are delivered to the callback
  in RGBA order. The pixel origin is transformed from the public
  top-left convention to Vulkan's current GL-oriented render-target
  storage. A failed GPU completion cannot publish fake data.
- Vulkan's `frameSerial()` reports the monotonic active recording
  submission serial; it never implies that submission already
  completed. The callback is gated by the slot fence, not just a
  numerical frame delta. Pending staging is released at confirmed
  completion or Vulkan device-idle teardown.
- Native `engine/gfx/gl/GfxGL.cpp` now also exposes a monotonic
  `frameSerial()` when a native GLES3/GL3 render frame is active.
  Actual PBO readback remains gated by the real
  `glFenceSync`/nonblocking `glClientWaitSync` already added in
  Stage 7AQ. Emscripten/WebGL2 and the custom Windows GL loader
  still report zero (unsupported), and their CPU fallback remains.
- `SculptGpuIdPass::initialize` may compile shader/pipeline resources
  before `beginFrame`; the strict nonzero/matching submission serial
  is enforced only when actually recording a click. If readback fails
  AFTER encoding draw commands, the pass disables further GPU work
  until an idle-safe shutdown instead of repeatedly retaining large
  in-flight vertex buffers.
- The Creator's opt-in checkbox now reads **Experimental GPU ID check**
  rather than Metal-only. On Vulkan/native GLES it uses the same
  triangle/depth and alpha-mask pipeline, the same click request
  generation, one outstanding request and async owner callback. It
  does **not** silently change a previously chosen CPU vertex.

### New native tests, not yet executed

The branch contains two new independent GPU tests:

```bash
# Linux/Windows with NEMI_VULKAN=ON and available Vulkan driver.
cmake -S . -B build/vivid-vk -DNEMI_BUILD_TESTS=ON -DNEMI_VULKAN=ON
cmake --build build/vivid-vk --target nemi_vivid_vulkan_sculpt_id_tests -j 4
ctest --test-dir build/vivid-vk --output-on-failure -R '^vivid_vulkan_sculpt_id$'

# Linux with libEGL/libGLESv2 dev packages and a GLES3 pbuffer driver.
cmake -S . -B build/vivid-gles -DNEMI_BUILD_TESTS=ON
cmake --build build/vivid-gles --target nemi_vivid_gles_sculpt_id_tests -j 4
ctest --test-dir build/vivid-gles --output-on-failure -R '^vivid_gles_sculpt_id$'
```

`vivid_vulkan_sculpt_id` uses the production headless Vulkan
Device (Mesa lavapipe is acceptable), creates near/far face ID
triangles and a closer zero-ID blocker, reads the actual hardware
pixel asynchronously and checks clear/nearest/occluded values.
`vivid_gles_sculpt_id` creates a native EGL pbuffer + GLES3
context and checks the corresponding fenced-PBO path and depth.
They exit **77 (CTest SKIP)** if an appropriate driver or context
is absent; a mismatch on a working device is a FAIL, never a fake
PASS. Both were added as source tests only and have **NOT RUN**.

The user's one-pass macOS `bash tools/vivid-validate.sh --full`
continues to cover Metal and shared C++ tests. Vulkan and native
Linux GLES acceptance remain separate platform checks.
Never treat a macOS-only pass as Vulkan/GLES validation.

Stage 7AR does not modify `main` or merge Texture RHI. The
new Vulkan/GLES readback and frame-serial contracts affect
shared `gfx::Device` implementations: semantic reconciliation
with the texture agent's branch, GPU allocation lifetimes and
real driver verification are mandatory before main integration.


## Stage 7AS — Renderer3D per-frame geometry provenance

The experimental GPU sculpt pass no longer reinterprets
`Model::nodes` and `Model::lods` to guess the rendered mesh.
`Renderer3D::modelViewProvenance(model)` is a new opt-in,
frame-scoped, **read-only snapshot** taken from the renderer's own
`ModelItem` records *after* `drawModel()` has applied the actual
mesh/primitive/LOD selection, source culling, GPU stream selection
and material-batch policy.

The snapshot includes model/mesh/node/primitive IDs, source index
ranges, frame serial, a per-`drawModel()` invocation identity,
the current `ModelDraw::vertexOverride` handle + vertex count
when accepted by the renderer, current world transform and
flags for LOD fade, GPU-conditional LOD, alternate LOD mesh,
material batching, skinned/baked geometry and ShaderGraph vertex
deformation. It is **pre-render submission evidence**, not proof
the GPU pipeline actually drew the triangle or that any pixel is
visible after all passes.

`engine/character/vivid/SculptGpuRendererView.h` validates a
newly submitted view against the CPU source-picked mesh:

- Requires exact frame serial, source Model pointer, single
  `drawModel` invocation/selected node, and correct primitive
  index ranges matching the original author source mesh.
- Rejects a renderer-selected alternate authored LOD, partial LOD
  fades, GPU indirect LOD switches, colour/material batches,
  ShaderGraph vertex offsets, baked skin, missing selected mesh,
  duplicate/incomplete primitives and ambiguous instances.
- Permits an asset **with authored LODs** only when the renderer's
  *actual* decision is unchanged source LOD0 with all source
  primitive index ranges and no fade. The old static asset-only
  conservative eligibility function remains for hosts without
  renderer provenance.
- Returns only the *other* model meshes that Renderer3D actually
  marked visible in the main colour view, so the experimental
  zero-ID depth occluder pass no longer resubmits unrelated hidden
  source meshes on its own. Creator floor and procedural groom
  remain independently provided zero-ID occluders.
- Explicitly reports whether the renderer uses a 60-byte GPU
  vertex-override buffer. The current diagnostic ID pass still
  draws a **CPU morph+skin reconstruction**, not that actual
  GPU buffer. Even a matching GPU ID is labelled *CPU-snapshot
  corroboration, GPU vertexOverride unverified*, and must never
  replace the already selected CPU author vertex.

To obtain frame-local renderer provenance in a host:

```cpp
renderer.beginScene(camera,framebufferWidth,framebufferHeight);
renderer.drawModel(characterDraw);  // actor has attached vertexOverride
auto sourceView=renderer.modelViewProvenance(*characterDraw.model);
auto check=nemi::vivid::validateSculptGpuRendererView(
    sourceView,*characterDraw.model,pickedSourceMeshId,device.frameSerial());
if(check.canRenderDiagnostic) {
    // VIVID can draw its opt-in ID/depth diagnostic this frame, using
    // check.otherVisibleMeshes for exact Renderer3D source mesh scope.
}
// Renderer3D colour/shadow rendering is still owned by the host:
renderer.render(scenePass);
```

This contract does not clone or mutate any GPU data, does not capture
pointers for later frames, introduces no persistent ECS component and
requires no second Renderer3D. It is a query of current draw decisions,
not a new model visibility algorithm. A subsequent `beginScene()`,
asset republish or GPU retirement invalidates the borrowed handles
and model pointers. The ID pass's asynchronous reply is still
versioned by captured frame/viewport/model publication, and a
discarded/obsolete callback no longer overwrites the CPU picker
status.

### Remaining correctness and platform gates

1. **Actual GPU-deformed vertex equality is NOT implemented.**
   Renderer3D can identify that it uses a `vertexOverride` handle,
   but VIVID's GPU ID render still expands CPU morphed/skinned
   vertices. A true GPU-geometry picking pass must borrow the same
   GPU vertex stream with its original primitive index buffer and
   palette transforms, or read back a verified immutable GPU
   snapshot with correct completion fences.
2. Renderer3D's pre-render candidate provenance is not guaranteed
   to equal final raster visibility after GPU command culling, dynamic
   material/shader compilation, shadow/transparent depth-after or
   screen-space overlays. The ID pass remains experimental.
3. Existing Vulkan, Metal and native GLES3 ID/readback fixtures and
   new pure C++ provenance fixtures are **added but NOT RUN**.
   The native Metal renderer preview now checks that a single
   GPU actor's current 60-byte vertex override appears in the
   actual Renderer3D selection. No performance or pixel parity
   values have been measured at these source SHAs.
4. Because the renderer's core `Renderer3D.h/.cpp/Models.cpp`
   are shared with other agents, resolve Texture RHI/renderer
   conflicts in a dedicated integration branch before merging
   to `main`. The default CPU BVH picker stays functional
   whether or not the provenance query passes.


## Stage 7AT — actual GPU ModelVertex source in Metal ID picking

The opt-in Metal ID/depth confirmation now has a genuine **GPU-source
vertex path** when the current Renderer3D view uses a VIVID-owned
60-byte `ModelDraw::vertexOverride` from the current animation frame.
This avoids re-uploading CPU-generated *selected face positions* and
instead borrows the SAME RHI buffer handle that the normal
`Renderer3D::drawModel` is scheduled to use in its colour pass.

`SculptGpuVertexSource.h` defines the portable, transactional
`prepareSculptGpuVertexSource` builder, source index+triangle ID
pairs (8B each), resolved per-vertex joint indices + normalized
four-way skin weights (32B each), exact current MotionWeave joint
matrices and a matching 80B compute-uniform layout. It does **not**
read CPU morph positions from `Model::vertices`. Only topology,
source IDs, immutable skin weight metadata, and current joint
transforms are prepared on CPU.

The new `kSculptGpuSourceExpandMSL` kernel reads the first three
IEEE754 float words from the **borrowed GPU ModelVertex[vertexID]**
at the same 15×uint (= 60-byte) stride used by
`GpuMorphMeshStream`. It applies the current source node world
transform for rigid meshes or the MotionWeave skin palette matrices
and normalized four influences for skinned meshes; writes a
16-byte `SculptGpuIdVertex` with encoded mesh-local Triangle ID.
An ordinary vertex pipeline subsequently draws this compute output
into the same scene-aware RGBA8 + depth ID target. The GPU compute
dispatch, ID draw and colour rendering are recorded in the same
ordered Metal frame. No blocking GPU→CPU vertex readback or second
copy of the actor's original GPU vertex buffer occurs.

The experimental path is guarded by:

- The actual frame-local Renderer3D provenance from Stage 7AS: it must
  identify exactly the same selected mesh, source triangle index
  ranges, actor draw invocation and original 60B vertexOverride
  handle/count. Unsupported LOD/ShaderGraph/ambiguous instancing
  continue to fail closed.
- A live Metal compute-capable device and a successfully initialized
  expansion shader. If the renderer uses a GPU override but the
  expansion is unavailable, the optional GPU confirmation is
  rejected. The immediate CPU BVH sculpt selection remains intact.
- Selected source primitives must use conventional fully opaque
  materials and unambiguous skin palettes. Texture alpha-cutout
  selections continue to use the earlier CPU-fed diagnostic path
  only when the renderer did **not** submit a GPU override; unknown
  custom material/skin inputs cannot be represented as if they were
  exact GPU source.
- The GPU expansion inputs are validated against the current
  Model's exact index ordering and encoded original-source IDs.
  Seam-split clones map back to their original authoring ID; generated
  LOD triangles carry zero selectable ID but remain depth blockers.
- Native GPU lifetime: the actor owns its source buffer; the GPU
  picking pass only borrows it during the same frame. Temporary
  index, influence, joint matrix, expanded result, mask and
  occluder buffers are released only after the true asynchronous
  GPU pixel callback completes. On a post-draw failure they stay
  retained until a verified device-idle retirement barrier;
  repeated failed jobs are disabled rather than unbounded.

`SculptGpuIdPass::record(..., optional const SculptGpuVertexSource*)`
keeps the previous CPU-fed source path for other supported RHI
backends and non-override models. `SculptGpuIdPass::Completed`
reports `actualOverride=true` for a validated Metal source
expansion; Creator labels such a confirmation as using the
actual actor 60B GPU source, but the already selected CPU author
vertex is **never overwritten**.

The existing `vivid_human_creator` source fixtures now validate
rigid transform inputs, clone source IDs, source index ordering,
two-joint skin palette weights and matrices, nonauthorable LOD
triangles and transactional rejection. The native
`vivid_metal_sculpt_id` GPU fixture additionally uploads an
explicit 60B actor stream whose vertex positions are deliberately
different from the unchanged CPU mesh; the hardware ID at the
centre must follow the GPU bytes. It also tests the original
in-view buffer and a GPU skinning transform that moves the
character outside the click pixel. **These are new test definitions;
no C++/MSL compilation or GPU tests have actually been run.**

### Remaining parity boundary

This is **real GPU source position reading on Metal**, not a
complete replacement for Renderer3D's actual vertex shader,
material fragment path or final colour-depth/culling result.
Joint palette matrices are prepared from the same MotionWeave
pose but evaluated in a separate compute kernel, not a captured
native Renderer3D vertex shader. Model-specific shader vertex
offsets, conditional GPU LOD selection/fade and nonstandard
alpha/Blend remain unsupported. Other occluders in Creator still
use the existing CPU world-geometry reconstruction. Metal is
the only platform implementing this compute path; Vulkan and
native GLES3 retain their Stage 7AR CPU-fed ID diagnostics and
CPU BVH selection. Neither Vulkan compute expansion nor full
WebGL2 support is claimed. Exact pixel/skinning parity and
performance require the deferred consolidated native acceptance.


### Stage 7AU — selected standard Mask reads real GPU actor positions

Stage 7AT's earlier fully-opaque restriction is extended for one safe
material case. If every selected primitive uses **the same supported
`AlphaMode::Mask` material**, the Metal source picker combines:

- The normal Renderer3D-selected, borrowed 60-byte GPU actor vertex
  override for morphed positions (no CPU position substitution).
- Immutable original per-source UV coordinates and vertex-colour alpha
  (`SculptGpuSourceMaskInput`, 16B). Rigid or MotionWeave-joint
  transforms are evaluated by the additional Metal compute kernel.
- A 32-byte compute output with the identical stride/attributes as
  `SculptGpuMaskVertex`, drawn using the existing sampled alpha
  ID/depth fragment pipeline and exact base texture/cutoff/UV uniform.
  The GPU output buffer and optional fifth mask-input buffer are
  retired after asynchronous readback or a verified GPU-idle barrier.

Implementation: `SculptGpuVertexSource::maskedSelection`,
`maskBaseTexture`, `maskUniform`, `maskInputs`;
`kSculptGpuSourceMaskExpandMSL`;
`SculptGpuIdPass::supportsActualGpuMaskedStream()`. The Creator checks
that the additional native compute pipeline is available before
recording; the CPU BVH authoring hit is not overwritten by the ID reply.

All selected primitives must share a valid GPU alpha-texture/material.
Mixed opaque/masked or distinct masked materials, Blend, ShaderGraph,
unavailable texture, nonfinite UV/alpha and unsupported render sources
are rejected without claiming exact GPU visibility. Unselected scene
occluders may still use CPU world positions and sampled GPU masks;
this does not guarantee whole-screen colour-pass parity.

The unexecuted `vivid_human_creator` tests check indexed triangle
IDs, mask UV and vertex alpha, mixed/custom material and invalid-UV
rollback, and the 32B MSL output contract. The unexecuted native
`vivid_metal_sculpt_id` fixture now checks actual displaced GPU
positions under a sampled Mask plus transparent and opaque texture
pixels. **No CMake/CTest/Metal hardware tests have been run for 7AU.**
Use the existing `bash tools/vivid-validate.sh --full` consolidated
host acceptance only when the branch is ready; Vulkan/GLES3 GPU source
expansion, late GPU culling, colour/material parity and custom
vertex displacement remain unfinished.


### Stage 7AV — source GPU skin parity against native Renderer3D row convention

Metal selected GPU triangle IDs now evaluate the same **three float4
matrix rows per skin palette entry** used in
`engine/render/ModelShaders.h` (`SKINNED` and non-baked path).
`sculptGpuRendererSkinRows` packs one model-space joint
`nodeWorld[joint] * inverseBind[joint]` into 48B
`SculptGpuSkinRows`. The GPU kernels for both opaque 16B and
sampled Mask 32B output blend the original four UNORM8 converted
weights, calculate three row–source-position dot products, and
multiply the finished skin position by the renderer's **single**
current `ModelViewPrimitive::world` transform. The actor's morphed
positions still come directly from its borrowed current-frame
60-byte GPU buffer. This matches the native vertex shader's
arithmetic ordering, rather than claiming that mathematically
equivalent matrix multiplication will necessarily round identically.

The Creator requires the renderer-selected primitive set to share
one actual world matrix and skinning mode. Source preparation rejects
a per-primitive palette exceeding `kMaxPaletteJoints=80` because
Renderer3D only uploads 80×3×float4 rows to U3. A stale/mismatched
original-source UV/alpha mapping in the selected GPU Mask path is
also rejected before recording the draw. Rejections preserve CPU
BVH authoring results.

The native C++ source-fixture now tests two unequal-weight joints,
source U8 weighting, matrix-row packing, nonidentity `I.model`
world application, Renderer3D shader string contracts, and oversized
skin-palette rollback. Metal fixture source tests weighted actor
skinning shifting a pixel off-screen and a compensating model world
transform restoring the same original triangle ID, plus rejecting
stale sampled-mask UV metadata.

**Actual tests: NOT RUN.** These are source-level changes and
unexecuted fixtures. Renderer3D's final-colour visibility, material
blend/depth order, ICB/MDI culling and hardware pixel results are
not claimed to match yet. Run the deferred one-pass macOS native
suite when implementation milestones are complete, then validate
native Vulkan/GLES3 on their own supported drivers. The next
stage is a renderer-owned submitted-command/final-depth parity
probe without duplicating a VIVID-specific renderer.


### Stage 7AW — inspect actual Renderer3D submissions before GPU ID readback

The GPU ID diagnostic must not equate a staged `ModelItem` with a
real colour-pass draw. Call `renderer.trackModelSubmissions(human.head.get())`
**immediately after** `renderer.beginScene`, and stage the regular
`renderer.drawModel(draw)`. The tracking API is intentionally opt-in
and only records its selected model; a late opt-in, wrong frame, or
over-limit scene is invalid rather than inferred.

After `renderer.render(screenPass)`, compare
`renderer.modelViewProvenance(*human.head)` with
`renderer.modelSubmissionProvenance(*human.head)` using
`validateSculptGpuSubmittedView`. The latter records actual encoded
direct/instanced/MDI/GPU ICB and GPU indirect commands together with
the pipeline handle, main pass, source primitive IDs and the same
borrowed 60-byte GPU override. The current strict GPU-ID
corroboration accepts **only** unique full-source main-colour
`Direct` indexed draws with a compiled pipeline and matching frame,
world transform and source IDs; indirect/instanced/LOD alternatives
and missing pipeline commands are explicitly unsupported. These
records are not proof of the final hardware fragment surviving.

Renderer3D intentionally leaves the main pass open for UI. For an
eligible pending GPU click, Creator now ends that pass, submits
its separate GPU compute and offscreen ID/depth pass, and **resumes
the screen pass without clearing colour or depth**. The scissor
is restored to the full framebuffer size after the ID pass's
one-pixel readback region. If preflight fails, the main pass is
left untouched and CPU BVH authoring selection stays authoritative.

New unit-fixture source: `tests/vivid/human_creator.cpp`
checks no submitted commands, stale main frame, missing compiled
pipeline, different source index/world, and GPU ICB rejection.
The existing Metal `tests/vivid/renderer_preview.cpp` now
checks actual accepted direct colour commands and staged
source equality once the model pipeline is ready.

**NOT RUN:** native build/CTest, Metal scene capture, actual
GPU final pixels and the full validation runner. The new
provenance distinguishes *GPU command encoding* from pre-submit
staging, but does **not** establish final screen-colour/ID/depth
parity, actual GPU completion or visibility behind postprocess,
translucent cornea, ICB/MDI, other GPU-deformed occluders or
ShaderGraph displacement. Preserve the CPU source picker and
defer native Metal/Vulkan/GLES acceptance until the project
performs its consolidated tests. See Stage 7AW handoff.


### Stage 7AX — actual Metal colour screenshot vs GPU ID coverage acceptance

The normal one-actor `nemi_vivid_renderer_preview` now verifies two
same-frame, actual-RHI pixel pairs: (1) GPU-morphed human and
(2) MotionWeave-animated human. For each pair the preview records the
current Renderer3D accepted direct main-colour command, samples the
projected centre of the visible human from the **presented
Renderer3D screen screenshot**, and records one GPU-generated,
source-60B-actor-vertex ID pixel at identical top-left coordinates.

`SculptGpuIdPass::record` is called **after** the regular colour pass
is closed. The two readbacks are asynchronous, correlated by frame
serial, stage, source model revision and pixel coordinates, and
cannot complete the GUI acceptance until both results arrive.
The original renderer screen colour screenshot remains a real
presented frame; the additional ID render does not substitute a
second colour renderer. Metal-owned buffers remain live through
asynchronous completion or a real owner-thread GPU idle barrier.

The pure helper `SculptGpuColorPixelOracle.h` reports
`Covered`, `Mismatch`, `ClearBackground` or
`Inconclusive` for **coverage**, not numerical colour/depth equality:
unrelated occluders can write colour while a selected ID stays zero.
The existing `vivid_metal_sculpt_id` Metal fixture adds a closer
sampled Mask zero-ID occluder; hole vs solid GPU texels must cause
different hardware depth/ID results. It is an isolated ID pass
negative oracle; that occluder's source positions are still
CPU-staged and are not yet proven identical to a separate, moving
Renderer3D colour draw.

The normal `bash tools/vivid-validate.sh` GUI run checks two
`GPU colour/ID coverage stage=...` log entries. The 12-actor crowd
run continues without a single-actor ID probe. Run on macOS with
Metal (GUI support) during the deferred consolidated acceptance.
**No native test has been run on this Stage 7AX source yet.**
Full renderer colour-depth numerical parity, final GPU-deformed
unrelated occluders, Blend/cornea/ShaderGraph, indirect/conditional
LOD and Vulkan/GLES actor-stream support remain separate work.


### Stage 7AY — native Metal depth sample and independently GPU-sourced Mask blocker

`gfx::Device::readTextureDepthPixelAsync(depth,x,y,callback)` is an
optional RHI diagnostic. A valid Depth handle reads an offscreen
Depth32Float attachment; an invalid handle explicitly reads the current
Metal screen depth buffer. Coordinates are top-left and the callback
is asynchronous on the device owner thread. `valid=false` means no
usable GPU sample. Vulkan/GLES/GL33 backends still return unsupported;
do not fabricate a CPU-projected depth fallback.

`SculptGpuIdPass::record` adds two trailing optional arguments:
`captureDepth=false`, and
`const SculptGpuVertexSource* gpuMaskOccluder=nullptr`. Existing
Creator callers remain source-compatible. With captureDepth, the
completed ID callback has `depthValid` and `depth01`, only after
both native RGBA8 and native Depth32Float readbacks finish. With an
independent GPU-sourced Mask blocker, the pass borrows a *second*
current-frame 60-byte actor vertex stream, runs the Mask compute
expansion and samples the object's original texture/UV/cutoff. It
forces every blocker triangle's ID to zero but uses the object's
true GPU positions to write hardware depth for opaque texels.
Malformed GPU input or a source handle identical to the selected
actor fails closed. The **host** must still verify the other
object's current Renderer3D submit/LOD/material provenance before
passing it to this API; this stage does not enable arbitrary
automatic GPU occluder harvesting in Creator.

The one-actor Metal renderer preview now verifies the native
Renderer3D screen depth against independent VIVID ID depth at a
matching GPU frame and pixel, with bounded numeric difference.
For exact-frame colour it requests `copyColor` from the readable
screen drawable and an asynchronous RGBA8 pixel readback, instead
of relying on delayed full-frame screenshot callbacks. The normal
PPM screenshots remain valid for visual A/B. The ID pass and the
colour snapshot retain all in-flight GPU resources until callback
completion or a genuine native idle barrier.

The Metal `vivid_metal_sculpt_id` CTest fixture additionally checks
actual GPU depth z values for near selected geometry, front opaque
and sampled-alpha blockers, plus a distinct occluder GPU vertex
buffer moved out of view while its CPU source is unchanged.
All cases are native test **definitions only**: CMake, CTest, Metal
shader compilation, device-side pixels, and the full validation
runner have **NOT RUN** in this development session. Renderer3D
colour-pass identity for the *other* GPU-deformed Mask actor remains
a next-stage integration task; GPU shader provenance and final
Blend/cornea/ShaderGraph/ICB/LOD parity remain unproven.


### Stage 7AZ — one true second GPU-produced alpha Mask actor in Renderer3D and ID

Use the existing `nemi_vivid_renderer_preview` with
`NEMI_VIVID_MASK_PARITY=1` to enable an **additional native
Metal two-model parity fixture**. It does not change Creator's
normal GPU sculpt algorithm, the 12-actor crowd preview or
the standalone human materials.

In that fixture:

- The original selected VIVID actor uses its existing live 60-byte
  morph GPU source. A second `render::Model` has an ordinary
  double-sided `AlphaMode::Mask` material, alpha cutoff 0.5 and
  two immutable identical-RGB/alpha-hole-or-solid 1×1 textures.
- A separate native Metal compute kernel copies the whole second
  actor's 15×uint32 (`ModelVertex` 60B) source vertex and **writes
  the actual GPU position delta** on every frame. Its CPU bind
  mesh is left unchanged. The normal Renderer3D colour pass
  receives this exact buffer in `ModelDraw::vertexOverride`.
- `Renderer3D::trackModelSubmissions(selected, occluder)` opts
  into tracking both normal main-camera draw sources. Each
  `modelSubmissionProvenance(model)` result is filtered to that
  source. VIVID's `sculptGpuPairedRendererViewsAccepted`
  enforces same-frame, distinct GPU buffers and successful,
  unbatched direct main-colour submission for both before
  passing the masked source to the ID pass.
- For alpha-hole the normal selected-human colour and nonzero
  VIVID GPU triangle ID must agree. For alpha-solid the
  second GPU-producer actor must cover the selected head
  pixel, which yields zero selected ID, visible normal colour
  and the **same true GPU depth** in normal Renderer3D and
  independent ID pass. Both probes use exact-frame RHI
  `copyColor` and async native Depth32Float, not a delayed
  screenshot or CPU-projected depth.
- The optional native GUI runner now checks the separate
  three-screenshot process and two matching alpha-hole/solid
  status lines. The normal single-human and crowd tests
  continue unchanged. All new GPU resources are freed
  only after a verified owner-thread Metal idle barrier.

**Execution status:** C++/Metal source and test definitions have
been committed; source-level checks completed. Native compilation,
GPU pixels, real depth, timing and CTest **NOT RUN** in this session.
Do not report true pixel PASS before a macOS Metal run logs the
exact frame, 60B handles, alpha case and depth difference.

The target remains **narrow**: one independent Mask model in
one camera, no conditional LOD, mixed alpha blend, ShaderGraph
vertex displacement, indirect draw, late Prisma/postfx or
fully animated cross-model visibility. Production Creator does
not automatically enumerate every other GPU object; extending
that requires renderer-owned provenance, backend fences,
and real hardware colour+ID acceptance.


### Stage 7BA — multiple renderer-verified GPU Mask occluders

The VIVID ID pass now accepts up to four distinct, independently
GPU-deformed sampled Mask blockers, all with zero selectable IDs
and true Metal hardware depth. Existing single-occluder calls to
`SculptGpuIdPass::record` continue working. New callers may
add a trailing `std::span<const SculptGpuVertexSource>`
of additional mask sources. The limit includes the legacy
single-source pointer. The ID pass checks each original
60-byte stream is independent, material/UV/skin inputs are
finite and triangle budgets are within bounds. It expands
each stream on Metal, binds the blocker's own original sampled
texture/cutoff, depth-tests all occluders and retains every
input/output buffer until actual asynchronous GPU completion
or confirmed device idle.

A new host-side `SculptGpuRendererMaskSources.h` collector
derives eligible GPU mask buffers from **normal Renderer3D's
actual current-frame main-colour staged/accepted commands**
instead of manually trusting pointer metadata.
Usage: register the selected human Model plus up to four
candidate scene Models with
`renderer.trackModelSubmissionsMany(models)` immediately
after `beginScene` and before any `drawModel`.
After `renderer.render`, give the collector the selected
GPU buffer, the same `frameSerial`, and each candidate
`{model,mesh,nodeWorld}`. A single missing, untracked,
batched, blended, unknown-LOD, stale or unsupported source
rejects the whole optional GPU pick; preserve CPU BVH
selection as the authoring truth. Normal Editor/Creator
cannot discover or authorize an arbitrary game object
without the host providing its known scene candidates.

Renderer3D provenance includes a snapshot of the source
Mask's actual base texture, alpha factor/cutoff,
UV offset/scale/rotation and vertex-colour option;
the collector requires exact equality with the independent
GPU-ID source. The new entry point does not copy Materials
across frames and never skips a visible unknown occluder.

Native Metal preview mode `NEMI_VIVID_MASK_PARITY=2`
adds a *third* Model with its own GPU-compute-written 60B
vertex stream. Together with the selected human and first
Mask actor, both sampled Mask models draw through
Renderer3D's normal colour/depth pass. The collector passes
both to the real independent GPU ID pass. Positive alpha-hole
and solid occlusion cases must agree in the current-frame
colour and true Depth32Float pixel, including the nearer
Mask's depth. `tools/vivid-validate.sh` now executes this
mode separately in addition to its original single human,
one Mask actor and 12-human crowd cases.

**No native Metal/CMake/CTest or real pixel tests were run
for Stage 7BA on this environment**; source inspection
only. Missing multi-occluder cases: unknown scene objects,
true GPU opaque streams, ShaderGraph vertex displacement,
Blend/cornea depth-after, conditional LOD, ICB/MDI and
Vulkan/GLES3 true GPU source readback. The API is a
bounded opt-in collection mechanism, not an automatic
all-scene GPU picking replacement.


MetaHuman binary DNA diagnostic import is available through the separate
[offline adapter](../vivid-dna-import/README.md). Use `--smoke --still` for a
frozen MotionWeave pose and snapped facial channels in reproducible captures.

### Studio lighting captures

The shared VIVID Appearance rigs can be captured without automating the locked
Studio UI. Use `--studio-lighting ID` with one of `neutral`, `portrait`, `warm`,
`cool`, `dramatic`, `rim`, `gel`, `catalog`. Combine with `--smoke --still` and
an external `--asset` manifest. Add `--portrait` for close-up framing. Set
`NEMI_VIVID_CREATOR_CAPTURE` to a PPM path on the designated build volume.
All eight use four sources and the same smooth cyclorama geometry; camera,
character pose and source materials remain unchanged between captures. These
images demonstrate the native renderer, not the new HTML5 controls. Without
`--studio-lighting`, existing optical capture baselines remain unchanged.

### Offline wardrobe regression

`--preview-fixed-pose` keeps the selected pose during a sequence; without it the
existing diagnostic visits relaxed/A/T/portrait/relaxed every72frames, using the
shared Animator crossfade. `--preview-light-sweep` requires studio lighting and a
sequence and cycles the eight existing light presets every48frames.384frames cover
all eight. These flags do not change saved project lighting or animation settings.
Offline sequences print `footEndpointMaxDrift` and sample count at completion:
this is displacement of ankle/ball bone origins in model units, not a physical
shoe-ground collision test. Diagnostic sampling does not run in interactive mode.

## Nobody shape comparison

Use an inspected local checkout of [Nobody](https://github.com/EddizEge/nobody/tree/285b40c7970913da2d9d978711de83ea645ffe45)
by Ediz Ege Mercan (MIT). The offline importer runs its TypeScript geometry
builder. Use Node 22.23 or later and a fresh output directory under build.

```sh
node --experimental-transform-types --permission \
  --allow-fs-read="$PWD/tools/vivid-creator/nobody.mjs" \
  --allow-fs-read="$PWD/tools/vivid-creator/eye-pigment.mjs" \
  --allow-fs-read="$NOBODY_SOURCE" --allow-fs-write="$PWD/build/nb-reference*" \
  tools/vivid-creator/nobody.mjs "$NOBODY_SOURCE" build/nb-reference
for age in 8 24 58 90; do
  "$BUILD_ROOT/nemi_vivid_creator" --portrait --camera-distance .52 \
    --asset "build/nb-reference/$age/asset.json"
done
```

Each folder contains the upstream license. The numbered folders are
static references. The live folder contains one VividHead with a neutral
58-year bind pose and three position and normal morphs. Use an age-enabled
Fledge build. Compare a preset against its static reference at the same
distance, then check intermediate ages.

```sh
base=build/nb-reference/live
"$BUILD_ROOT/nemi_vivid_creator" --portrait --camera-distance .52 \
  --asset "$base/asset.json" --appearance "$base/16.json"
```

Coordinates in metres are relative to the midpoint between the eyes at
each age. Keep sculpt controls neutral during comparison. The clay model
tests geometry only. Eyes, hair, clothing and skin shading require separate
passes. Keep generated assets local.

Use the optional eye export to inspect placement on the live mesh. For
Node 22.23 add `--js-float16array` before the script and `--eyes` after
the output folder. Use a fresh folder. On versions with native Float16Array
support omit the V8 flag. The numbered comparison heads remain plain clay.

With `--skin --eyes` each 1024² eye atlas contains four 512² tiles in
row-major order at ages 8, 24, 58 and 90. The exporter samples the
corresponding upstream eye profile in linear light. The glTF image
names `VIVID_AGE_LeftEye` and `VIVID_AGE_RightEye` select the layout.
Keep those names with the maps when repacking. Eyes-only exports
retain one untagged neutral map per eye at 58. Iris cavity occlusion
uses the direct-light weight in the
offline colour map. This approximates the separate ambient term.
The outer ring and canthus tint follow the profile. Each eye samples
its own seeded surface, middle and deep vessels and mottling on a
spherical arc. Fine-vessel contrast uses a mean noise factor. Pupil remapping,
eyelid shadow and corneal reflection remain live. Skin and eyes share
Fledge age weights. Transferred heads still use the recipient's iris
colour. Export new maps and glTF together to update older packages.

This samples Nobody's cornea and sclera surface, eye centres and corner
meshes. Each eye uses its own seeded polar iris map baked into a glTF
base colour texture. With eyes alone the pupil stays at its rest radius.
With `--skin --eyes` the VIVID eye material adjusts the pupil with light.
For tagged eyes with fitted lids, the renderer uses each upper lid
clearance in millimetres for two scales of coloured contact shadow.
Their widths and strengths follow the age blend. The reflected ray
also samples aggregate lash coverage and two bands of variation in
the studio window, filtered by the projected normal footprint. This
approximates fine reflected lashes without tracing individual fibres.
Untagged eyes keep the previous symmetric edge shading.
Tagged eyes use the posed rim midpoint to approximate the vertical
socket coordinate for the iris shadow. This affects the diffuse pigment
independently of the tear reflection.

On unrigged measured and fitted portraits the static preview uses
Nobody's PORTRE_BAKIS from goz/portre.ts in eye-centred coordinates.
At each anchor subtract the mean of the two yasGozler centres, then
blend with the same weights used for the lids. Studio aims the fresh
model on initial load and after shape changes. In HTML5 the gaze
slider adds a yaw offset. Turn on «Живой взгляд» for viewer tracking
and idle movement. Turning it off restores the portrait target.

The runtime projects the reflected view ray onto an approximation of
the Nobody studio key. It uses the original half-width and range,
a narrower bright core and a tilt of 0.24 radians. Roughness and the
pixel footprint soften its edges. The window follows the viewer partway
so a highlight can remain visible when the eyelid shades the centre
of the light. The two measured eye materials opt in during appearance
binding. The exported glTF itself contains no light, animated gaze or
iris relief. Without `--skin` the skin stays neutral.

Add `--skin` after the output directory to attach the measured pigment
atlas to the live head. Creator uses the 58-year bind pose by default.
Studio discovers `live/appearance.json` beside `head.gltf`. This is the
34-year look used by HTML5. Keep all referenced buffers, images and the
license alongside the model. Each age preset binds
the skin role. The exporter uses upstream melanin, blood, oxygenation,
lip contours and spectral reflectance. The freckles use simplified spot
falloff. Add `--relief` to include measured short grooves, ridges and
pigment marks from the four age layers. The bridge calls the source CPU
decoder with a scoped Node hook for its raw WGSL text import. The
decoder produces oriented records in a 400 mm UV square. The exporter
samples relief at 1024² and pigment marks at 512² per anchor.

The live head uses a temporary raised copy to compute the normal deltas.
Tilt is limited to 22° relative to the original surface. The original
positions and the hair roots remain in place. These normals interpolate
with the same age weights as the geometry. The portable approximation
does not reproduce subpixel pores or the full optical lighting passes.
At 58 the exporter applies the source nose mask and colour compression,
with a 0.55 contrast gain for overlapping marks at preview resolution.

Add `--complexion` with `--skin` for a 2048² atlas with 1024² per age.
The offline bake runs Nobody's progressive `yasBoyaKur` with the head's
surface metric. It samples melanin and blood deviations for freckles and
small vessels at 8, 24 and 90. The 58 anchor uses the adult fields with
local detail gain 0.65 and measured mark gain 0.8. Relief resolution
and the groom shadow grid stay fixed. RGB8 texture storage before mipmaps
increases from 3 to 12 MiB. Compare two otherwise identical full exports
using `node tests/vivid/nobody_complexion.mjs build/compact build/full`.

For an offline regression, export the same head twice with `--skin`,
adding `--relief` only to the second run. Keep all other options equal.
Run `node tests/vivid/nobody_relief.mjs build/plain build/raised` with
those output directories to compare geometry, shading, and clay heads.

### Full portrait preview

For skin, eyes, a reduced groom and the fitted shirt, use a fresh output
directory. Node 22.23's experimental Float16Array optimiser crashed while
reading the large hair tables. The command keeps that optimisation off.

```sh
node --no-opt --js-float16array --experimental-transform-types --permission \
  --allow-fs-read="$PWD/tools/vivid-creator/nobody.mjs" \
  --allow-fs-read="$PWD/tools/vivid-creator/eye-pigment.mjs" \
  --allow-fs-read="$NOBODY_SOURCE" --allow-fs-write="$PWD/build/nb-portrait*" \
  tools/vivid-creator/nobody.mjs "$NOBODY_SOURCE" build/nb-portrait --eyes --skin --groom --shirt --relief --blink --complexion --strand-light --pores
base=build/nb-portrait/live
"$BUILD_ROOT/nemi_vivid_creator" --portrait --camera-distance .52 \
  --asset "$base/asset.json" --appearance "$base/24.json"
```

For measured hair flow, run the following additional conversion from
the same pinned source checkout. It requires a local Playwright Node
module, Chrome and WebGPU at export time only. The browser receives
the compute shader, triangles and packed strand tables through an
intercepted local route. Use a fresh directory for each conversion.

```sh
node --no-opt --js-float16array --experimental-transform-types --permission \
  --allow-fs-read="$PWD/tools/vivid-creator/nobody.mjs" \
  --allow-fs-read="$PWD/tools/vivid-creator/eye-pigment.mjs" \
  --allow-fs-read="$NOBODY_SOURCE" --allow-fs-write="$PWD/build/nb-flow*" \
  tools/vivid-creator/nobody.mjs "$NOBODY_SOURCE" build/nb-flow --groom --groom-inputs
node tools/vivid-creator/age-groom.cjs build/nb-flow
node --no-opt --js-float16array --experimental-transform-types --permission \
  --allow-fs-read="$PWD/tools/vivid-creator/nobody.mjs" \
  --allow-fs-read="$PWD/tools/vivid-creator/eye-pigment.mjs" \
  --allow-fs-read="$NOBODY_SOURCE" --allow-fs-read="$PWD/build/nb-flow" \
  --allow-fs-write="$PWD/build/nb-aged*" \
  tools/vivid-creator/nobody.mjs "$NOBODY_SOURCE" build/nb-aged --eyes --skin \
  --groom --shirt --relief --blink --complexion --strand-light --pores --age-groom build/nb-flow
node tests/vivid/nobody_age_groom.mjs build/nb-portrait build/nb-aged build/nb-flow
```

The optional conversion evaluates Nobody's `yasUygula` at 8, 24 and 90.
Age 58 uses the original tables. The union of sampled scalp, brow and beard
roots shares indices across ages. Each root follows the morphed face.
The VIVID_AGE_Chestnut and VIVID_AGE_Ash ribbons use all four COLOR_0
channels for optical transmission in chronological order. Live VIVID
selects them with the same weights as the geometry. A generic glTF
viewer cannot interpret these material attributes. This conversion
retains the lower strand budget and uses a green-band approximation
to source pigment. Keep the upstream license with generated assets.

Age-groom retains all 104,503 beard roots active in any sampled pose,
including fine cheek fuzz and late moustache curls. A dormant root
contracts to a thousandth of its width and length. Its transmission
lane is zero. At each active pose the packed row controls origin offset,
tangent, curvature, length, radius and pigment. A ribbon uses one
segment below 2.5 mm, two from 2.5 mm and seven from 6 mm, selected
by maximum active length across poses. The short ribbon is a chord.
The catalog scalp and brow passes exclude these segment counts.
This does not add facial hair to a catalog identity.

Run `python3 -B tests/vivid/portrait_beard.py build/nb-flow build/nb-aged build/nb-aged/live`
on the conversion above. For final budget checks replace the last
argument with the live directory after the scalp and eyelash passes.
Keep the four static age exports for their geometric surface normals.

For the home framing, add `--portrait-fibres` to an `--age-groom`
export. This samples Nobody's kil.wgsl at a visible height of at least
350 mm. The lifted vellus rows use the home-view radius reduction.
Brow fibres use the packed radius directly at every age. The mesh
flag `extras.vividPortraitFibres` tells transfer_strands.py --brows
to skip the earlier child width compensation and regenerate contact
shadows from the adjusted geometry. Use the same flag for both source
and catalog comparisons. The flag is baked into the measured export
and inherited by the catalog automatically.

This is a fixed optical footprint. Changing zoom in the demo does
not resample the source kernel. Preserve the unflagged conversion
to compare close-ups. The opaque material does not sample the skin
under translucent fibres. tests/vivid/portrait_coverage.py takes
the control and portrait pack directories. Add `--table build/nb-flow`
to compare each radius distribution against the upstream rows and
`--frames "$BEFORE" "$AFTER"` to check two matching portrait_bench.cjs
frame folders.

For close-ups, append `--fine-groom` to the `--age-groom` export
above and choose a fresh destination. The ordinary preview selects
one seed class out of five or twelve on the scalp. The fine setting
selects a second class from the same measured table and halves the
width per ribbon in front of the plane 140 mm behind the eyes.
The back retains the original density to keep all seven catalog
identity channels and four blink targets inside the GPU morph budget. Each added root retains its own trajectory and
four transmission samples. The fine switch leaves the elder curls, lashes,
beard and brows at the same density as the age-groom pass. This option needs more memory
and vertex bandwidth. The standard preview keeps its previous size.

Use the fine export as the live source for transfer_strands.py and
continue the catalog pipeline in the same order. Check older and
finer packs with tests/vivid/portrait_fine_groom.py. Its arguments
are the original and fine live directories followed by the matching
Chrome capture directories. Use DPR 2 for Nobody and DPR 1 for the
catalog packs. Run the same command with the two catalog pack roots
in place of the live directories for each transferred identity.

The optional `--blink` exports four sparse, relative eyelid targets
for the live head. The source solver supplies closed positions and
0.7 mm globe retraction. Lashes follow their roots on the closed surface.
Renderer3D interpolates the deltas by age and closure in the web demo.
Intermediate closures approximate the trajectory with a straight line.
Creator opens at rest. For regression, run the full export twice in fresh
directories, omitting `--blink` on the first run. Compare with
`node tests/vivid/nobody_blink.mjs build/open build/blinking`.

For the measured, unsplit, shirted live export with age groom and blink,
bake the pinned Nobody lid patch before Studio packing. Use a fresh folder.

```sh
node --js-float16array --experimental-transform-types --permission \
  --allow-fs-read="$PWD/tools/vivid-creator/eyelid-patch.mjs" \
  --allow-fs-read="$NOBODY_SOURCE" --allow-fs-read="$PWD/build/nb-portrait/live" \
  --allow-fs-write="$PWD/build/nb-patch*" tools/vivid-creator/eyelid-patch.mjs \
  "$NOBODY_SOURCE" build/nb-portrait/live build/nb-patch
```

This replaces covered skin triangles with the upstream adaptive patch.
The cubic position and quadratic normal surfaces are baked at open and
closed age anchors. Upper lid normals relax along the closed surface.
Intermediate blinks interpolate those deltas. Dynamic crease textures
and per-frame arc length reconstruction remain open. The rigid Groom
child shares the Head bind transform and age channels. Removing four
empty blink layers from its fibres keeps the atlas below 2^24 texels.
Catalog heads retain their own topology. Run
`python3 tests/vivid/portrait_lid_mesh.py build/nb-patch "$BASE_FRAMES" "$PATCH_FRAMES"`
on matched DPR2 portrait benchmarks.
Run the separate relief comparison without eyelid targets.

Add `--pores` with `--skin` to sample the source UV metric, groove
orientation, regional pore density, diameter, depth and elongation.
The offline bridge generates one deterministic 2048² tangent normal
texture and one 256² roughness texture from regional oiliness. The
same UVs follow the moving face. This approximates the resting skin
surface and does not simulate strain-dependent pore deformation.
VIVID uses the normal strength and pore controls on the live material.

Add `--strand-light` with `--groom --skin` to export glTF tangent frames
for Chestnut and Ash. In these two materials U follows the strand and
V encodes the root seed with a small edge offset. The measured portrait
uses VIVID's existing Hair shading model for directional reflection.
The appearance preserves the two authored colours. Density and grey
coverage come from the shape targets. Dye, root darkening, variation,
roughness and shine remain editable. Age morphs recover the hair and
beard axis from the paired edge normals. Flat brow ribbons project the
bind tangent onto the new surface. Lashes keep their own material.
Use `node tests/vivid/nobody_strand_light.mjs build/plain build/lit`
on two full exports differing only in this flag.

Without `--age-groom`, the optional groom samples scalp roots by their packed seed. It takes
roughly one in five in front and one in twelve behind, all valid beard roots,
the base brows and lashes and the elder scalp curls, white brow hairs and moustache.
The 24-year stubble comes from its own source roots. The 8-year face
has no visible beard. Each ribbon follows the source triangle, root
coordinates, direction, length, radius and curvature through age morphs.
The preview integrates the scalp and beard arcs from the two measured
curvature components. For brows with positive bend, curvature reverses
after 45% of the length and increases by a factor of 1.25. Lashes
retain their discrete path for the closed-lid register. Compare the
previous sampled beard with this export using
`node tests/vivid/nobody_strands.mjs build/sampled build/nb-portrait`.

The preview keeps the scalp width along the fibre, tapers beard tips
and approximates rounded strands with two edge normals. The young
hairline casts a diffuse shadow into the atlas using the full set of
roots before sampling. Use only with the matching topology. The export
takes several minutes and the ribbons have no runtime strand simulation.

Run `node tests/vivid/nobody_groom.mjs build/nb-portrait` to check the
four anchor meshes. An optional second directory selects an earlier
full export from before the hairline pass. The test compares geometry
outside the groom, both eye textures and the older pigment tiles byte
for byte, and checks shadow coverage on the young tiles.

The optional `--shirt` runs the source CPU fitting pass for TISORT.
It culls covered torso triangles and samples the original spline rows
around the collar. The preview adds one collar thickness of clearance at
the neckline, fading over eight grid rows. It exports the fitted surface
with the body scale and translation at each anchor,
including the child pattern correction. The shirt follows age morphs in
the same eye-centred coordinates as the head. It uses a plain dark knit
material without the original yarn shader, wind or cloth simulation.

### Compare authored face shapes

Pass a version 1 HumanFaceShape document with a single VividHead
selection. Its normalized landmarks and proportions are applied with
the selected appearance age. Supply any named morph weights inside the
document when using this mode. The separate `--identity` flag selects
one catalog morph and cannot be combined with `--face-shape`.

```sh
base=build/nb-aged/live
"$BUILD_ROOT/nemi_vivid_creator" --portrait --camera-distance .52 \
  --asset "$base/asset.json" --appearance "$base/24.json" \
  --face-shape demos/vivid-portrait/roman.json
```

Repeat with `miron.json` or omit the option for the original face.
These two sculpts share the same source identity and textures.

### Scalp transmission

After the measured export with age-dependent scalp ribbons and skin,
or after the complete catalog transfer, run one of these commands.

```sh
python3 -B tools/vivid-creator/transfer_scalp.py build/nb-fine2/live build/nb-shade/live
python3 -B tools/vivid-creator/transfer_scalp.py build/fine2-iris build/shade-iris
```

Use a new output directory. NumPy, Pillow and SciPy are required.
The pass estimates normal-incidence transmission from ribbon area
and pigment near each scalp UV. Opaque age atlases carry this value
in alpha. Keep the texture in straight RGBA. RGB-only atlases have
unit transmission. Each of the four age tiles keeps its pigment.
The live material applies the additional optical path through the
fibres when the sun moves off axis. This approximates the directional
component of Nobody's hair lighting. It retains the ambient bake and
does not simulate multiple scattering or separate local lights.

### Fit individual lashes

After the scalp pass, run `python3 -B tools/vivid-creator/transfer_lashes.py "$NOBODY" "$SCALP_PACK" "$OUTPUT"`
with the pinned Nobody checkout, Node 22.23, NumPy and SciPy. Supply the live
folder containing head.gltf or a single short-haired Iris or Omar pack with
the transferred lid margins and blink channels. Use a fresh output directory.
Keep fibres.bin beside the resulting glTF.

The offline helper samples upstream kirpikKur and kirpikYari at ages 8, 24,
58 and 90 in both lid poses. Each tapered strand follows a quadratic curve
with ten segments and triangular cross sections. The Lashes primitive retains
its slot. Every other primitive keeps its original buffer references.
Dry fibres interpolate with age and blink.

For wet clumping, run a second pass after the dry fibre fit and optional
dense lid bake, before Studio packing. Use the same pinned checkout.

```sh
python3 -B tools/vivid-creator/transfer_lashes.py --wet "$NOBODY" "$DRY_PACK" "$WET_PACK"
python3 -B tests/vivid/portrait_wet_lashes.py "$NOBODY" "$WET_PACK"
```

This moves Lashes into a rigid child of Head. Only that mesh carries
eight additional GPU targets. They store the difference from dry to
saturated kirpikKur curves with open and shut eyes at each age. The
preview blends the endpoints by the liquid fraction of the existing
surface film. This approximates intermediate curl and clumping. It
keeps root centres fixed and preserves the dry taper. The catalog
fit uses its own lid arcs. No new texture or runtime script is needed.
Keep the updated fibres.bin and glTF together.

### Large measured heads in native Studio

Run `python3 -B tools/vivid-creator/pack_studio.py "$LIVE" "$STUDIO_LIVE"`
after all measured geometry and appearance passes. Supply a flat Nobody
live folder with appearance.json and a fresh destination. Import the
resulting head.gltf and keep its neighbours together. Keep the original
export for conversion tools. Iris and Omar use their own pack layout.

StudioFacialGpuPreview reads at most 128 MiB per file. A larger buffer
can appear missing in the importer. The packer slices contiguous
geometry at glTF view boundaries. It retains accessor numbers, sparse
blink data and image references. An individual view larger than the
limit needs a new export. The packer rejects it. For oversized inputs
verify with `python3 -B tests/vivid/portrait_pack.py "$LIVE" "$STUDIO_LIVE"`.

### Filter subpixel lashes

Run the coverage pass on the wet pack before packing Studio or building
the portrait demo. The checkout argument keeps the same CLI as the fit pass.
The radii come from the fitted mesh.

```sh
python3 -B tools/vivid-creator/transfer_lashes.py --coverage "$NOBODY" "$WET_PACK" "$COVERAGE_PACK"
```

The generated Lashes material uses single-sided alpha blending. Its
`extras.aiverseFibreRadius` version 1 requests a 0.72 pixel minimum radius.
UV0 stores the rest radius in millimetres and the root-to-tip fraction.
Renderer3D expands projected tubes after deformation and scales opacity
by the radius ratio. Other glTF viewers may ignore this metadata. Check
shadow casting separately when switching opaque materials to blend.

For paired Chrome captures serve each actor's wet and filtered demo at
`<actor>-wetlash/` and `<actor>-fibreaa/` under the same URL. Keep the packs
under the corresponding reversed names, e.g. `wetlash-iris` and `fibreaa-iris`.

```sh
node tests/vivid/portrait_lash_coverage.cjs "$URL" "$FRAMES" nobody iris omar
python3 -B tests/vivid/portrait_lash_coverage.py "$FRAMES" "$PACKS"
```

The comparison measures local luminance variation on changed pixels.
Inspect the pairs for contrast loss and missing strands as well.

### Oral geometry for a full portrait

Use the same pinned Nobody checkout and Node version as the portrait
export above. The first step runs the upstream CPU geometry builders
under Node permissions. The intermediate file contains generated model
data and belongs in the build tree. The second step needs NumPy.

```sh
node --experimental-transform-types --permission \
  --allow-fs-read="$PWD/tools/vivid-creator/nobody_oral.mjs" \
  --allow-fs-read="$NOBODY_SOURCE/src" \
  tools/vivid-creator/nobody_oral.mjs "$NOBODY_SOURCE" > build/nb-oral-source.json
python3 tools/vivid-creator/transfer_oral.py build/nb-oral-source.json "$PORTRAIT_PACK" "$ORAL_PACK"
```

Choose a fresh output directory outside the input. Supply a complete
self-contained pack after the eyelid and strand stages. For Nobody use
the directory containing head.gltf and LICENSE. For Iris or Omar use
a single-actor pack containing VividHeads and looks. For Studio, split
the large measured buffer before this step and repeat the same conversion
on that pack. The converter keeps the Nobody license, adds oral.bin
and updates the glTF and look profiles in the copy. Older packs continue
to load without these materials.

The exporter selects the sparse upstream grids for 28 teeth, gingiva,
palate, throat, mouth floor and resting tongue. The closed internal proxy
is excluded from the skin index stream after checking the UV island and
its triangle count. An unfamiliar topology fails the conversion.
The upper lip anchors the arch in each identity. Four age shapes include
width, wear, tooth emergence and gum recession from agizYas. The tongue
and floor share the source jaw influences via TEXCOORD_0.x. COLOR_0
holds a local visibility approximation for the opening. A dark inner
lining extends the rear curtain to the inner cheeks to cover side views.
The deep cavity excludes direct studio lighting. The enamel
and wetness controls use existing VIVID material roles. Per-tooth
microchips, speech-driven tongue motion and lip collision are still
outside this transfer.
