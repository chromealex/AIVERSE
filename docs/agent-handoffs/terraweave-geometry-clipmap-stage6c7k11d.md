# TerraWeave Geometry Clipmap — stage 6c7k11d

Parent: `294a629258feac6914cf448dd26166fc6a0e134a`. Branch: `integration/terraweave-macro-20261130`.

## Implementation

Stage 6c7k11d: explicit selected-mask host bake budget, same upgraded atlas lease through real mixed Luma publication and masked raster/receiver registration; zero/no-parent fast path, strict fallback and native fixture authored.

- `TerraWeaveClipmapDiagnosticScope::bakedMorphMaxTexels` is a trailing opt-in (nullopt = legacy). Zero permits reuse of a matching baked publication or no active selected morph. It is an additional per-view full-atlas transfer cap, separate from the initial canonical prepare.
- `GeometryClipmapGpuRenderer::prepareSelectedBakedMorph` accepts only an owned current view and the actual selected mask at the owner-thread prepass; derives the exact width/tile span from that mask. No active parent-bearing block or zero mask morph keeps the input view. Active morph cannot combine with displacement; incompatible pre-baked masks and stale sources refuse. The original view remains pinned.
- The ordinary sparse, explicit roster, imported material and mixed-Luma routes all pass through the same masked hybrid barrier. Bake happens after coverage and suppression eligibility and before checked receiver preparation/BVH publication. A successful bake is the *same* lease captured by all subsequent raster/receiver/shadow/feedback/MACRO callbacks. No second coverage planner; material assets and canonical simulation heights are unchanged.
- Whole-rectangle routes and host-driven rebakes with a pre-published external Luma BVH are excluded. Explicit budget/atlas/fence/resource refusal retains the entire ordinary terrain; checked mixed-scene demand prevents old Luma composition. Recheck terrain suppression eligibility after the optional upload.
- GPU stats count successful baked uploads and encoded baked draws separately. Existing leases, atlas capacity and fences are reused; a bake can occupy an additional slot of the existing bounded atlas pool (no new shader binding).

## Verification

Authored mock RHI regression uses the selected-mask helper, checks budget, no-active-pass, no-parent/zero-morph, exact cache-only reuse and stale refusal, in addition to prior upload-byte and visitor/caster checks. Extended the real mixed Vulkan fixture to a two-level nonconstant source and authored three frames (budget refusal, bake success, zero-budget reuse) in both portable and GPU STRATA routes. The fixture checks actual receiver completion, upload/draw counters, and no stale composite on refusal. Source review only: full repository clone unavailable here (GitHub DNS failure). C++ build, CTest, native Metal/Vulkan, visual/performance and skill catalog generation/check NOT RUN. The imported material forwarding path is wired, not separately executed. No automatic production activation.

## Next

Run native and recording acceptance and resolve any compile/runtime/parity failures. Then continue continuous/composite MACRO relief ray visibility, exact terrain palette provenance and displaced receiver parity; optimize baked CPU sampling/culling only after acceptance.
