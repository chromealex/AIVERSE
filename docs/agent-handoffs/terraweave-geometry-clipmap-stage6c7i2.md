# TerraWeave Geometry Clipmap — stage 6c7i2

Branch: `integration/terraweave-macro-20261130`. Parent: `2cb01d0e2ec59fd2cb3df30f15947d6461f7b750`. Keep isolated from main.

## Implementation
- Refactors the existing rigid visibility-only caster collector into a generic retained-vertex / selected-index resolver. The ordinary Model wrapper keeps its existing behavior. PortableSource exposes borrowed exact CPU vertex and alias-relative index ranges, checks actual GPU bindings/base offsets and immutable source revisions, resolves the combined sidecar through primitiveOffsets_ and original staged indices. Merged contiguous ranges work; no second STRATA selection.
- LumaStrataCasterSource consumes the exact prepared alias, not the original LOD0 index buffer. Fully resident, non-compacted, non-partial, retained CPU sources only. GPU/disk/streaming or stale bindings and invalid ranges refuse. No new mesh, GPU data or persistent owner.
- GeometryScene explicit manifest retainLumaCasterGeometry retains existing CPU geometry and disables compacted submission for this route (adjacent cluster merge stays available). Existing defaults unchanged. drawWithLumaRigidCasters uses the actual final ModelDraw inside drawInstance, including reused shared aliases; normal draws occur once even if collection refuses. Requires HLOD, ordinary model LOD, GeometryPolicy clustering and surface substitution off; rejects unsupported GPU or partial STRATA routes. The host supplies/certifies other owners and passes the result to the same masked Luma publication barrier before rendering.
- Existing direct visibility caps, material refusal, exact node/instance transforms, atomic append and no duplicate fallback policy remain. This is diagnostic CPU-selected STRATA, not native GPU-only frontier readback or production activation.

## Verification
Added existing strata_portable test cases for actual fine/coarse sidecar offsets, transform and budget, wrong GPU binding, malformed selected range and merged alias. Repository CTest, catalog, native Metal/Vulkan visual and performance acceptance NOT RUN.

## Remaining
Streamed/compacted and GPU-authored STRATA selections, automatic ordinary LOD, dynamic ECS/vegetation/building owners, large-world residency, indirect GI/material albedo, hardware RT and analytical MACRO parity, native acceptance. Do not merge main.
