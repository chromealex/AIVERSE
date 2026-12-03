# TerraWeave Geometry Clipmap — stage 6c7k11b

Parent: `fc3b0c47ec15dc6fa973cdbdcd507c3e64da1810`. Branch: `integration/terraweave-macro-20261130`.

## Implementation

Stage 6c7k11b: shared selected-surface spatial morph CPU reference and strict invariant-height Luma extraction. Nonconstant, rounding-dependent morph remains excluded from checked Luma until native parity is proved; explicit CPU MACRO reference opt-in only.

- `vertexMorphHeight`: common CPU reference for fine/parent atlas samples,
  triangular interpolation, edge fade, and optional tile-border pin.
- `maskedVertexHeight`: existing public planner API remains intact and
  delegates to the common reference.
- `GeometryClipmapSurfaceTriangleBudget::allowReferenceMorph`: explicit
  opt-in; `heightReferenceOnly` reports rounding-dependent results.
- `extractGeometryClipmapMaskedOccluders`: admits invariant selected
  morph heights, otherwise fails closed before checked publication.
- Displacement, protected tile ownership, canonical heights and original
  GPU lifetime contracts unchanged. Nonzero morph and CPU seam mesh remain
  incompatible. No new simulation state, mesh or native backend dependency.

## Verification

Updated `tests/geometry_clipmap_masked_test.cpp` for selected flat morph,
parent-layer spacing, tile pin, full ring, nonconstant refusal and seam
conflict. Source edits only. Full repository clone unavailable in this
container (GitHub DNS failure). C++ build, CTest, catalog, native Metal/Vulkan,
visual and performance acceptance NOT RUN. Do not mark the feature complete.

## Next

General numerical native morph parity, continuous/composite MACRO relief
ray visibility, terrain palette provenance and displaced receiver parity,
production activation and consolidated acceptance remain pending.
