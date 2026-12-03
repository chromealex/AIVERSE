# TerraWeave Geometry Clipmap — stage 6c7k12e

Parent: `4e6547516308e51747f0c18f8c054121ecbd80e1`. Branch: `integration/terraweave-macro-20261130`.

## Implementation

Stage 6c7k12e: sorted ALR2 checked PBR publication and bounded continuous/composite ray visibility on Vulkan, sharing existing four SSBO bindings and native Metal/Vulkan fixture; fixed GPU-refit and automatic ModelDraw remain pending.

- Ported Metal ALR2 descriptor validation, R8/RG16 decoding, periodic bilinear cell traversal (64 cells), stable quadratic root policy and capped anchored grain union (64 candidates) to GLSL 450. Finite tests, vector comparisons and output parameters use GLSL syntax; original alpha/grain rows and ray-cone/footprint rules remain. The GLSL ray-query macro is shared verbatim by the native diagnostic fixture and production shader source. ALR2 header also checks physical SSBO extent and descriptor/triangle counts before ray access.
- `luma_vk::kDirectPbrRelief` is an explicit distinct checked PBR permutation. ALPH still requires ALPH magic; no extra texture, storage binding, node or triangle ABI, hardware RT dependency or new scene owner.
- Existing `setReliefGeometry` and checked post publication now accept either Metal or Vulkan. They rebuild from current device-specific receipts, compile the corresponding native variant, publish transactionally in the existing inactive paged slot and retain same-view stamp/history/refusal rules. The fixed GPU-refit ALR2 route is still refused.
- Recording tests now author Vulkan-native receipt publication, cross-device refusal, upload rollback, frame expiry and ALPH transition. Native MACRO GPU fixture runs identical R8/RG16, continuous/composite, mixed BVH and cone/backface cases on both backends; Vulkan uses four buffer bindings and one small push block for the isolated ray query, then compiles the actual PBR permutation. No full post-render pixel parity proof.

## Verification

Source-level review and branch publication only. Local GitHub DNS lookup returned no address; no repository clone. No GLSL compiler is installed in this container. Full build, CTest, catalog generation/check, Metal/Vulkan shader compile/dispatch, visual/performance acceptance NOT RUN. The native fixtures are authored, not executed. No automatic ModelDraw/terrain integration, fixed refit or production activation.

## Next

Add checked status-gated ALR2 fixed GPU-refit on Metal and Vulkan (including the Vulkan service-node offset), then exact ModelDraw/terrain provenance and displaced receiver parity. Run native and consolidated acceptance before enabling production.
