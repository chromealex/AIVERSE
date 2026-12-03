# TerraWeave Geometry Clipmap — stage 6c7k12h2

Parent: `dadb2f70ab5361aedffe903507ccb78bf4ddee42`. Branch: `integration/terraweave-macro-20261130`.

## Implementation

Stage 6c7k12h2: staged ALR3 terrain MACRO2/MACRO3 wire packet preserving ALPH/ALR2 ModelDraw rows, exact selected terrain source order, control/phase tables, logical RG16, normalized contrast mips and split grain keys; sorted/fixed candidate only, no native terrain upload or shader admission yet.

- `LumaGpuTerrainReliefPacket` is a distinct move-only staged type; ALR3 magic 0x414c5233, terrain tag 0xfffffffc. Existing 48-byte node, 64-byte triangle, 12-word coverage row, 4-word alpha image directory and ALR2 model relief descriptors are unchanged. Terrain rows have zero UV/reserved lanes and a shared relative terrain header word offset at coverage word 7. No ordinary GPU uploader or refit encoder accepts the staged type.
- The 24-word terrain header references a logical near control window, exact rebase cells/phases, control spacing, used slot mask, height contrast strength, detail cap, 32 x 28-word slot table and 4096 x 8-word phase table. Each phase record retains the existing binary32 UV rows/phase plus exact signed patch keys. Slot flags distinguish continuous height, standalone grain, anchored composite, authored height and normalized contrast. Signed RG16 logical payload is copied from retained native upload bytes, not re-encoded solver floats. Direct contrast uses bounded red UNORM8 mip tables, explicit byte counts and little-endian lanes. MACRO3 retains canonical seed, physical grain radii/density, split modulo-2^32 origin cell and local phase.
- Existing CPU diagnostic retains its original collector permutation instead of a separate terrain bit vector. The packet reconstructs fixed collector order or preserves sorted BVH order, compares exact surviving scene prefix bytes and marks only the selected terrain suffix. Caller-supplied terrain tags are rejected; GPU-only fixed suffix remains opaque. Legacy model alpha/grain and relief rows reuse the existing validators/serializers. The packet stores no live Model, map, device or terrain pointers; a later native owner must rebuild in its actual checked synchronous barrier.
- Shared raw alpha/model-height/terrain-height/contrast budget 16 MiB; shared decoded relief cap 32 MiB; existing 8192 model procedural rows, 65536 total triangles, 32 terrain slots, 1024-square near control limit and existing physical-node ceiling (including metadata). Fixed preflight reserves worst-case logical refit topology and one Vulkan service node. No new GPU allocations, bindings, mesh, point cloud or readback. The candidate may refuse before raw budget exhaustion due to physical node space.
- Regression fixture authors exact packed header/byte lanes/phase, Macro2/Macro3 flags and split chart, sorted/fixed ordering, legacy alpha/grain/Model ALR2 coexistence in a single packet (mock Model receipt), wrong prefix/count/tag/device refusal and stale map/material refusal. Source and Model receipts are rechecked synchronously. All resource and shader execution acceptance remains pending.

## Verification

Source-level review and branch publication only. Rechecked git access in the container: GitHub host resolution failed. No full repository clone, GLSL compiler or Metal device available. C++ build, CTest, catalog generation/check, Metal/Vulkan shader compile/dispatch, visual/performance acceptance NOT RUN. The staged ALR3 wire format is NOT yet consumed by native Luma passes. Direct near undisplaced terrain only; VT/far/residual and specialized fallback MACRO material owners are not certified.

## Next

Implement the bounded ALR3 terrain ray consumer for both MACRO2 and MACRO3 on Metal and Vulkan, with existing status-gated fixed refit. Then wire the actual masked material owner, fallback provenance and displaced receiver parity; run native/consolidated QA before enabling production.
