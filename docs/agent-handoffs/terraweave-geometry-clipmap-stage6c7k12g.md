# TerraWeave Geometry Clipmap — stage 6c7k12g

Parent: `1ce07502cc11dacf2c6bef70d71335f7fa815592`. Branch: `integration/terraweave-macro-20261130`.

## Implementation

Stage 6c7k12g: explicit retained ModelDraw ALR2 relief capture, shared current material receipts and automatic checked sorted/mixed-refit publication through the real TerraWeave mixed host; terrain palette and displaced receiver parity remain separate.

- Add explicit `enableMacroReliefVisibility` to CPU diagnostic capture and mixed roster (requires alpha opt-in for roster, enables standalone grain too). Existing legacy/standalone-only policy still refuses height/composite. Actual retained indexed ModelDraw selection yields post-transform normalized UV, metric rigid axes and matching planar vertex normals. Admit only opaque PBR base-mesh rigid charts without alpha, graph motion, skin, morph, lightmap, alternate LOD, fallback terrain, unlit draw, unsupported material/sampler or missing height generation. A refusal never retries as ordinary opaque geometry.
- Share decoded height sources per exact current model/material/chart receipt. Store selected material by value (including temporary instance overrides), retain immutable uploaded height generation, and check model geometry/material revisions, VB/IB, normal/height identity, device, renderer policy and host complete-roster proof before publication. No caller-owned material vector pointer survives the tap. Host remains responsible for freezing instance transforms/material overrides and all scene owners. Bound source scans/decodes by existing inspection budget, 128 sources, shared 8192 procedural triangles, 16 MiB alpha+raw height and 32 MiB decoded reference relief budgets.
- Existing mixed roster hides alpha-blind CPU spans. Actual mask collector preserves sidecar order and appends opaque terrain/other exact owners. Choose sorted ALR2 when no GPU-only casters, fixed status-gated ALR2 when override/STRATA/RtDeform are present, otherwise original ALPH. Existing checked-only demand, suppression and ordinary raster fallback unchanged.
- `TerraWeaveMixedLumaEmbeddedOwners::macroReliefVisibility` is trailing explicit opt-in requiring alpha visibility and renderer prepass policy; stats report relief triangles/sources/raw height bytes. This is ray-only relief visibility, not proof of actual selected displaced raster shader or receiver depth parity. No terrain palette inference or GPU-only relief chart.
- Authored recording cases cover disabled/missing upload refusal, repeated material source sharing, temporary override copy, stale image/geometry, metric/normal rejection, continuous/composite CPU hit. Extended actual mixed Vulkan scene fixture to activate retained ECS ModelDraw ALR2 and exercise both portable and GPU STRATA routes.

## Verification

Source-level review and branch publication only. Local clone unavailable in this environment (GitHub DNS failure). C++ build, CTest, catalog generation/check, Metal/Vulkan shader compile/dispatch, visual/performance acceptance NOT RUN. Native fixture authored, not executed. No automatic production activation. No displaced receiver parity claim.

## Next

Implement exact terrain palette/combined relief provenance, including selected clipmap versus fallback surfaces and their actual material chart. Then displaced receiver parity and native/consolidated QA before production.
