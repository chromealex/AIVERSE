# TerraWeave Geometry Clipmap × MACRO — stage 6c4a

Branch: integration/terraweave-macro-20261130
Previous terrain HEAD: ec10d386160b37da0a7cddecc89ed8dd701b09e7.
Requested MACRO locator: 0010a146c28dd63013151f961ba5511281093b78.
Source branch: feature/macro-microgeometry-20261130.
Pinned source at integration: 4fa5bd81639b5edb87329bdb7ac364eb867ec403
(the live source advanced from 2f10b207 during review). The other agent
can continue that branch independently; no changes to it or main.

## Dependency merge

Two-parent merge 3d5c8081953e13937d78184c4971ded2da4fc2b0 has the previous
terrain HEAD and pinned MACRO HEAD as parents. Common ancestor bba31435.
Compared 49 source-changed paths against both parents, reused 41 exact
source tree blobs/modes and reconciled eight common paths. Source includes
automatic scratch pool, exact PBR/mesh/ICB replay, checked RHI, scheduling
history, spatial feather and Studio material authoring. Preserve terrain
custom command namespace, exact recorded U0/U1, bind-only dispatch and
all earlier combined relief work. GitHub compare confirms both parents
are ancestors. No force push or source branch modification.

## Terrain-specific continuation

7142a1bdd2d4580dba2cfcf4f39298ac48409f89: adapt custom replay to upstream
automatic scratch pool's homogeneous FP32 MRT. Existing explicit FP16
sample path remains selectable; native-centre always FP32, main HDR FP16.
TileReplayContext carries actual base/candidate sample color format;
reject inconsistent attachments. setMacroOpaqueTilePass accepts optional
sample format, defaults FP16 for previous terrain API. Automatic MACRO
passes FP32. Capture prewarms actual format before main draw, retains
the format in the frame-local lease, checks it against replay context.
Main/native shader cache keys shared; FP32 sample phases distinct.
Custom replay sources participate in automatic complete-scene preflight
and retain disjoint owners alongside certified ICB members. If
AIVERSE_MACRO_LOCAL_TILES=1, arm the existing opt-in earlier during
terrain registration so the exact custom callback is registered before
render. No new scratch owner. Default remains opt-out. Explicit host
callbacks can override it; format mismatch refuses replay.
eaa815c9, 467fb974, e8c551ca: refuse known GI/environment/RT receiver
incompatible native depth, checked terrain pipeline/draw encoding before
ledger recording. Optional grain binding refusal falls back to actual
ordinary PBR before submission; failed actual draws invalidate replay.

875433bb, 84558725, f3c51b06, 40f2b3cf, 07aed3e2, bf99d64a:
canonical height-plus-grain composite on flat neutral single near
terrain charts. Reuse macro::packCompositeReliefGpu and exact anchored
grain union function from existing MACRO source; adapt texture array
fetch, logical dimensions and independent stable grain chart. No fork
of ellipsoid/root solver. Preserve actual terrain height UV/gradient
and sample canonical substrate at grain centre; grain lattice remains
fixed world X/Z across rebases (not wrapped height UV). Height and
grain use the same authored displacement cap and original projection.
Trace substrate first, then bounded canonical anchored candidates;
keep complete substrate on unsupported grain/budget cases. No depth
sum, point cloud, extra texture or new mesh.

U6 remains 32 x 112 bytes. For composite relief slots keys.w remains
one-based signed array layer; pigment.z=1 tags the union, pigment.w
retains normalized height extent, detail.xy original logical height
dimensions and detail.zw certified UV slopes. Canonical grain/shape
parameters retained. U5 remains the separate terrain appearance
publication. Shader terrainMacroSubstrateSlot reconstructs continuous
record for mixed/detiled/scale/rotation and other unsupported composite
charts. Only actual grain hits rotate the mapped normal; continuous
height hits keep authored shading. Composite Macro3 requests 4x4
subject to existing scheduler and scratch limits. No extra resource.

## Verification actually executed here

- GitHub compare pinned source and destination against merge and
  continued commits: both are ancestors, behind_by=0. Merge changed
  exactly the 49 source paths; source changes integrated without
  modifying feature/macro-microgeometry-20261130.
- 24 exact literal splice checks against fetched canonical GLSL/MSL
  grain and composite anchor sources: array adaptation, original
  bounded 64-cell envelope, retained substrate, independent chart
  identity. Source checks, NOT native shader compilation.
- Independent source/algorithm check: 128 phase/format/route combinations
  give 96 distinct grain pipeline keys (main/native shared). Checked
  native recording sites and merged custom/ICB command guards present.
- Independent double-precision flat-chart rebase oracle: 252 combinations,
  stable grain-cell identity and periodic height anchor, maximum periodic
  UV delta 5.69e-14 in this fixture. NOT hardware precision evidence.
- Extended existing geometry_clipmap_gpu_contract with composite ABI,
  canonical shader anchors for 32 source variants, FP32 scratch format
  compatibility and mismatched lease refusal, checked mock RHI recording.
  Repository C++/CTest, real GLSL/MSL compiler, Metal/Vulkan, GPU
  captures, performance, catalog/feature gates NOT RUN in this turn.

## Remaining

Composite on mixed/detiled/scaled or steeper charts retains continuous
substrate. Nonmonotone mixed nearest-root search and VT height contrast
continuity remain pending. A previously displaced Clipmap view still
refuses microgeometry: implement a residual-frequency contract tied to
the exact vertex displacement publication, never add the full height
twice. Next terrain stage 6c4b is this displaced-base residual and
expanded valid slope domain. Default terrain asset importer, production
host/receiver parity, large-world/submicron and native QA remain open.
General MACRO development and Studio material authoring remain delegated.
No main merge.
