# TerraWeave Geometry Clipmap × MACRO — stage 6c4b

Branch: integration/terraweave-macro-20261130.
Previous terrain HEAD: fb98c1a55d46d65bf278baad5364066611010169 (6c4a).
Pinned MACRO dependency: a09fd2606f492bc00dd851ceb87d46ff33559e6d
(feature/macro-microgeometry-20261130, Stage 16B2 resident normal relief).
Merge commit 8de50f5738822f2b00043ed17726c04190c16dd8 has both parents.
26 incoming changed paths, 23 reused exact source blobs and three
append-only documentation/manifest reconciliations. Compare verified
both parents are ancestors (behind_by=0). Neither source branch nor
main modified. The source agent may advance after this pinned snapshot.

## Source commits

- 7f0d8e5ba73378f312b269405c574696a6f7028f — exact same-source
  displacement residual certificate.
- 7c0f9e656efb22d6fbc7968f6932db642a23148b — optional original finest
  reference slice in the existing R32F atlas.
- c4dd965041f6144ca61dbbd90bb9fb962cf08cf2,
  9ee4a7d01dd45b604793b3f790ef20142d88e978 — residual shader and
  exact native/replay pipeline admission.
- 2b3a3eebda1cd4db112804a41cf102bb27190928 — conservative demand
  envelope includes actual displacement.
- 918b2e1800475369a783c4f8fc2900bc542731b1,
  27600ed99e66a44d2b34045118501ff3e4a1bdd8 — share canonical
  array height anchor between composite and residual.
- c6264f702efe1966b2475e414bd531dc66c90bfc — reusable C++ residual
  equation reference on the existing combined solver.
- a300c77990cb644e9aac367773a5f397814880fb — regression fixtures.

## Ownership and asset proof

certifyTerrainDisplacementResidual(assets) is an asset-time API, not a
per-frame bake. It retains the exact immutable displacement asset and
MACRO relief publications. For each eligible slot require explicit
NormalHeight, identical logical dimensions and physical amplitude,
and match each canonical baked float against the exact normalized
level-zero red source formula. No inference that a derived normal
field is the same displacement source. Private certificate construction
and pointer identity prevent reuse with another asset publication.
Caller passes the optional proof to prepareGeometryClipmapDisplacement.
The snapshot retains the proof, seam width and applied strength.
Existing uncertified displacement callers are unchanged.

For an eligible displaced view the existing height owner optionally
allocates ONE extra R32F array slice at index plan.count, containing
the original finest lattice before the existing combined height upload.
No extra mesh, GPU texture handle/binding slot or new allocation owner.
The extra slice uses the same slot/fence/lease, existing allocation
ledger and upload texel budget. Max additional logical bytes per paired
atlas: 257*257*4 = 264196. Allocate replacement only for an unpinned
completed slot, preserve the old allocation until replacement succeeds.
Optional budget/storage/ref transfer refusal keeps ordinary displaced
geometry when the backend remains healthy. A failed extra transfer
never publishes residualReference=true. Existing geometry/shadow
height slices and selected ranges are unchanged. Extra layers may
remain resident in an idle reusable slot until explicit shutdown.
Actual host importer/automatic certificate creation is still pending.

## Residual math and routing

GeometryClipmapMacroResidualShaders.h uses the existing grain phase
wrapper and canonical signed periodic height anchor. Vertex position
and clip transform are unchanged. For finest level only, U0 mask.w
identifies the exact original slice; original relative Y and regular
grid coordinates are perspective-correct interpolants. Reconstruct
actual applied displacement D = displacedY - originalY and affine
triangle gradient from the current fragment derivatives.

World-Y residual field relative to the selected displaced triangle:
  R(t) = fade * (strength * H(p+t*d) - D(p+t*d))
  F(t) = fade*strength*H(p+t*d) - fade*D(p)
         - (riseBase + fade*gradD*d)*t.
Fully represented constant height adds zero relief; do not add full H
again. The target uses the same level-zero height source and strength.
Admit a bounded unique positive root only with a conservative slope
certificate, strictly decreasing F and a complete bracket. Up to 18
bisections, retain farther endpoint; misses, negative residual and
incomplete/clipped intervals preserve ordinary depth. CPU oracle uses
the same residual equation with slightly conservative clearance clipping.
No arbitrary multi-root solver or negative/recessed depth claim.

Initial scope: regular finest level, all four lattice cell corners
inside the full ring/tile/near-atlas pin envelope with the same
categorical control word; one effective explicit-height slot, no
detile, actual authored rotation/scale UV supported. Guard ray and
footprint inside the same source triangle and control cell; fade near
edges and limit travel to clearance. Reject collapsed/transition
triangles, coarse rings, uncertified source, imprecise coordinates,
grazing/nonmonotone rays and steep planes. Original and displaced
geometric normals both require y>0.6 (actual admitted ray also
front dot>=0.6 and monotonicity). On a residual hit blend the
material tangent frame toward the original plane rather than rotate
the mapped normal by an additional full displacement slope.
No claim of arbitrary slope/receiver/shadow parity or actual
hardware fragment correctness until native validation.

U6 ABI remains 3584 bytes; residual slot has pigment.z=2,
pigment.w=actual displacement strength, shape.w=seam fade cells,
shape.xy=logical tile size and grain.yz=certified UV slopes.
No composite or grain-only record is used on a displaced base.
Exact immutable residual proof, material, geometry, projection,
sample format, reference layer and fence are retained by the existing
grain view. Separate residual pipeline cache key; main/native/base/
candidate all prewarm for direct/VT and near/far PBR routes.
Native/main/candidate trace the same source; base keeps displaced
raster depth. Only complete hits publish candidate metadata.
Replay refuses a forged reference layer or mismatched actual pipeline.
No extra mesh or uploads in a draw/replay encoder. Automatic MACRO
scratch opt-in and HDR/receiver blockers from 6c4a are unchanged.

## Verification executed

- GitHub compare and two-parent merge verification: 26 incoming
  changed paths, both parents included, 23 exact source blobs.
- Independent source-splice checks: all 16 regular residual shader
  source variants (direct/VT, near/far, four phases), original clip
  position and tile crop, unique U0/texture binding, canonical
  anchor definition order, base vs trace depth ABI, transition refusal.
- Pipeline source keys: 160 phase/format/route combinations, 120
  distinct valid keys; exact original-layer budget and provenance
  source guards.
- Independent deterministic double-precision selected-triangle oracle:
  400000 residual-equation comparisons over 100000 rays; 48692
  bracketed positive hits, 50135 misses, 1173 clipped intervals.
  Max algebraic difference 4.17e-17 m; max farther bracket error
  6.70e-7 m in this fixture only. 48692 zero double-height checks.
- Exact standalone C++20 headers MacroCombinedReliefRay.h (3093 bytes,
  FNV-1a 4097872312) and MacroResidualReliefRay.h (2041 bytes,
  FNV-1a 686396238) verified byte hashes against connector, compiled
  clang++ -std=c++20 -Wall -Wextra -Werror -O2 and executed.
  100000 rays PASS: 40689 hits, 42524 misses, 15304 unsupported,
  1483 clipped; additional 10000 fully represented constant-height
  cases PASS (no positive duplicate relief).

Extended repository geometry_clipmap_gpu_contract with exact asset
proof and mismatched red/amplitude refusal, paired original/combined
atlas payload, zero-albedo admission, U6/U0 provenance, distinct
native/replay mode, forged reference index refusal, no draw-time
uploads and resource shutdown. Repository C++/CTest NOT RUN.
Container git ls-remote failed DNS: Could not resolve host github.com.
No glslangValidator available. No full C++ build, native GLSL/MSL
compilation, real Metal/Vulkan raster/visual, performance or skill
catalog/feature gate execution in this turn. No main merge.

## Next

Extend residuals to mixed/detiled/normal-derived and grain composite
only with a proven same-source/residual band contract. Improve
nonmonotone nearest-root search and VT height contrast continuity;
wider slope coverage, stable fine-scale world coordinates, native
pigment, actual asset importer/certificate publication and full
terrain host/pass integration. Keep general MACRO and Studio material
authoring delegated. Real GPU QA after features.
