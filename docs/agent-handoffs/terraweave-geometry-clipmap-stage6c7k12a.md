# TerraWeave Geometry Clipmap — stage 6c7k12a

Parent: `a2b6db6cae98f07629d561d97f7f4769ec4cd30a`. Branch: `integration/terraweave-macro-20261130`.

## Implementation

Stage 6c7k12a: bounded continuous/composite MACRO ray CPU visibility adapter through the existing BVH sidecar and immutable authored height tiles; native packet admission deliberately refused pending uploaded-byte proof and shaders.

- `macro::RayReliefSource` is an explicit CPU-only continuous or anchored composite material/height-tile generation. It uses existing `intersectContinuousRelief` and `intersectCompositeRelief`; no solver, tessellation, extra mesh, ray-time allocation or readback. Validate all source height/normal bytes and physical parameters once.
- `GiCpuAlphaTriangle::Relief` uses normalized post-transform UV and an index into immutable shared tiles (standalone grain UV remains metric). `GiCpuAlphaVisibility::build/buildShared` accept trailing relief sources. Reuse the same source-order BVH, base footprint, closest-hit traversal and ray-cone policy. Calibrated rigid planar charts only; front-facing N dot ray >= .6, 1 mm hit cutoff, 64-cell continuous and existing 64-candidate composite limits. Negative/unresolved/unsupported/incomplete relief preserves base; incomplete composite grain search keeps its complete substrate.
- Positive distance is capped by the original material displacement envelope, not substrate + grain. Extend traversal by the maximum of standalone grain and continuous/composite padding so a base triangle behind an earlier opaque hit remains eligible.
- Shared 8192 procedural triangle cap, 128 source indices, 32 MiB relief tile payload, 64 MiB combined retained alpha/relief bytes; count shared tiles per source conservatively. No native packet/triangle/node ABI change. Both sorted and fixed GPU packet builders refuse the CPU-only tag instead of silently publishing alpha-blind base geometry.
- Authored regression cases exercise authored height, periodic UV, positive hits outside the base segment, occluder ordering, footprint/backface/negative and budget fallbacks, invalid source/chart and composite cap. Explicit native refusal regression included.

## Verification

Source-level review only. Local clone unavailable (GitHub DNS failure). C++ build, CTest, skill catalog generate/check, native Metal/Vulkan, visual/performance acceptance NOT RUN. No live ModelDraw/terrain relief provenance or native Luma activation is claimed. This is the CPU reference for the next native stage, not a production-ready relief visibility route.

## Next

Retain exact successfully uploaded height generations and decode the native authored UNORM8/derived RG16 bytes, then add a bounded native relief packet + Metal/Vulkan traversal using the same continuous/composite math and strict ModelDraw capture. Terrain palette/combined relief and displaced receiver parity remain pending.
