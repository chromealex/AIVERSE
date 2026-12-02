# MACRO Stage 20H — homogeneous instanced / MDI / Metal GPU ICB graph PSOs

Parent: `9630e1493bcc627955ad27dca7ed7a7c33dab911`. Branch: `feature/macro-surface-graph-20261201`.

### Stage 20H — homogeneous instancing, CPU MDI and Metal GPU ICB

The optional source-specialized graph PSO can now use the existing ordinary instanced model variant, CPU-packed MDI and homogeneous Metal GPU-encoded ICB PBR argument variant. Shared U6/tex13 and existing physical mode 3 remain unchanged; no new material or ICB GPU ABI. Restrict the first batch route to the same Model, exact shared PBR state, immutable resident graph pins with the same specialization key, compatible rigid full selected ranges, opaque single-sided materials and existing native main-view restrictions. The original baked grouping remains valid even when two materials have different graph bindings; such a mixed group is NOT eligible for one graph specialization. No per-command graph, arbitrary material palettes, per-command PBR/VT, GPU LOD alternatives or new visibility sorting.

For CPU MDI use the actual packed or cached ordered command vector, validate contiguous firstInstance coverage and each member's exact index range, and sum indexCount * instanceCount in checked uint64 arithmetic. Conventional instancing charges all members as well. GPU ICB uses the existing homogeneous same-model fixed-range GPU command contract, actual source records and frozen leader graph binding. Charge every potentially emitted member, independent of GPU culling. View-local raster-site limits remain 8 Mi default / 32 Mi hard cap; the 64-attempt cap now also charges the member count of a shared graph batch. No GPU time measurement or claimed throughput improvement; counters distinguish instanced/MDI/ICB submissions, batch members, incompatible batches and indirect fallback.

A checked bind returns a short-lived source receipt with each exact material pin. Publish only after the actual selected command submission; CPU MDI records its actual firstInstance/member ordinal, and GPU ICB must attach the certified original single GPU argument with no LOD alternative before pinning the graph. The native-centre/candidate tile replay uses the same canonical source variant for each member (base remains ordinary) and checks current group/token/argument or CPU range provenance, charging that member rather than an entire instanced draw. No GPU command readback or new geometry selection. If the optional indirect PSO is rejected before encoding, retry the same existing baked MDI/ICB once, then retain the preexisting fallback policy; no duplicate submitted commands. Failed/stale/unbounded replay prevents scratch composition. The prior default-off and temporal/alpha/Luma restrictions remain.

Authored CPU checks for exact MDI coverage, all-member cost, overflow/cap rejection and valid/invalid selected receipts; matched native fixture cases for direct vs instanced/MDI/Metal GPU ICB HDR and D32, exact replay, baked-equivalent missing graph and insufficient budget. Native build, shader compilation, physical GPU, CTest, Studio and catalog NOT RUN. The existing native test fixture invokes the new cases in CPU-only/pooled and separate Metal ICB modes.

## Native API

- `surfaceRayMdiIndexCount(commands,members,out)` validates the exact packed instance coverage and checked aggregate index count. No command allocation or readback.
- `SurfaceRayRasterBudget::charge(width,height,indices,members=1)` charges all potential triangles and member attempts atomically; failure preserves remaining work. `SurfaceRayRasterStats` adds instancedDraws, cpuMdiDraws, gpuIcbDraws, batchMembers, incompatibleBatches, indirectFallbacks.
- `SurfaceRayBatchReceipt` is an internal transient request/bind receipt. It is not a GPU execution receipt before the original draw succeeds.
- `SelectedOpaqueCommand::surfaceRayIndexBound` may now also represent one certified, fixed-range GPU ICB source argument. Instanced CPU and MDI use their actual CPU command and member ordinal.

## Changed paths

- `engine/render/Renderer3D.h`
- `engine/render/Renderer3DModels.cpp`
- `engine/render/MacroSelectedCommands.h`
- `engine/render/MacroSurfaceRayRasterBudget.h`
- `tests/render/macro_material.cpp`
- `tests/render/macro_renderer_materials_metal.cpp`
- `docs/features/macro-microgeometry.json`
- `docs/devlog/systems.json`
- `docs/macro.md`
- `skills/visuals/aiverse-macro/SKILL.md`
- `docs/handoffs/macro-stage20h-homogeneous-graph-batches-2026-12-01.md`

## Verification

Authored CPU and native tests; no actual native compilation, shader compiler, CTest, physical GPU, Studio or catalog run from the connector. Focused existing targets/tests: `aiverse_macro_material_tests` / `macro_material`, `aiverse_macro_renderer_materials_metal` / `macro_renderer_materials_metal`, `macro_renderer_materials_pooled_metal`, `macro_renderer_icb_metal`, Vulkan material fixture. Require the physical PASS homogeneous surface graph instancing and batch fallback; pooled CPU MDI; Metal GPU ICB in ICB mode. No main merge.

## Next

Real-device acceptance/fixes and GPU timing-based tuning, stable physical LOD transitions across nonidentical simplified geometry, temporal receiver/multiview certification and then thin/masked/transmitting and LumaWeave support. Mixed graph batches need explicit source partitioning or a separate validated per-command program contract; keep them baked until then.
