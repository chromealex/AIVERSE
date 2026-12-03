# TerraWeave Geometry Clipmap — stage 6c7k12h5

Parent: `eb2f016496acd1a63bf4df1291e2cec8e895ef34`. Branch: `integration/terraweave-macro-20261130`.

## Implementation

Stage 6c7k12h5: explicit checked ALR3 terrain MACRO2/MACRO3 publication on Metal/Vulkan, same sorted/paged and status-gated mixed refit slots, exact masked terrain and retained ModelDraw sidecars, frame/fence/scene/revision and live source proof; ordinary receiver depth and fallback material owners remain separate.

- Lightweight move-only `LumaGpuTerrainReliefNativePacket` is separate from the inspectable ALR3 wire packet and cannot be constructed by a caller from raw bytes. `buildNative` rebuilds from the actual current selected terrain reference, exact surviving scene prefix, retained Model bindings and a complete-host proof, stamps device/frame/fence/scene/revision and retains the source only across the synchronous barrier. Current checks revalidate map, owner, mask and material receipt. The paged producer and encoder never retain the proof or borrow the source after publication.
- Existing two-slot transaction supports sorted ALR3 and fixed ALR3. The same inactive-slot sparse upload/refit machinery, bounded physical capacities, Vulkan status mirror and Metal atomic status are reused. The encoder rejects combinations of ALPH, ALR2, ALR3, incorrect prefix/count/stamp or stale owner; the sorted uploader checks proof before and after transfer, and a failed write/proof quarantines only the inactive slot. Existing native status kernels remain the only refit completion authority.
- Separate ALR3 PBR handles for sorted and status-gated dispatch, reusing existing checked alpha scene stamp and no-history behavior. Successful ordinary/ALPH/ALR2 replacement clears ALR3 mode; failed candidate never authorizes stale composition. No new GPU resources beyond existing paged storage capacity or shader permutation handles, no mesh, no new bindings, no hardware RT.
- `TerraWeaveMixedLumaEmbeddedOwners::terrainRelief` is an explicit trailing option independent of ModelDraw relief opt-in. The real masked barrier prewarms receivers and the exact material U6 after any baked morph upgrade, then uses the actual selected mask and canonical collector once. It filters surviving scene sidecars, packs the same ALR3 for sorted CPU or mixed GPU STRATA/override/RtDeform, keeps the GPU-only suffix opaque and reports successful checked ALR3 registration separately from GPU completion. Missing/stale receipt, unsupported direct material, incompatible cache or budget refuses the checked route; the lower-level masked/sparse bridge also declares checked demand before preflight. Ordinary terrain submission remains once-only. Do not select grain-only fallback for an active retained height chart.
- Ray-only terrain visibility: receiver colour/material/normal passes still use base depth. Native displaced receiver parity, residual/displaced-base relief, far/VT and specialized fallback MACRO material provenance are not enabled. The ordinary fallback geometry outside the selected mask stays opaque by existing host certification. Production opt-in remains off.
- Authored CPU recording regressions for typed native stamp, late proof invalidation, stale atlas/frame and sorted/fixed prefix. Extended actual mixed Vulkan scene fixture to use imported retained composite material and exercise MACRO2, MACRO3, Model ALR2 coexistence, terrain-only and ordinary recovery on portable and GPU STRATA, plus missing receipt refusal. Existing synthetic native ray fixtures cover traversal/status; actual Metal mixed host execution still needs acceptance.

## Verification

Source-level review and branch publication only. Rechecked git access: GitHub host resolution failed. No full repository clone, GLSL compiler or native Metal device available in this container. C++ build, CTest, catalog generation/check, Metal/Vulkan compile/dispatch, visual/performance acceptance NOT RUN. The native Vulkan integration fixture is authored, not executed. No displaced receiver parity or production activation.

## Next

Implement matching displaced receiver colour/material/normal/depth replay for admitted terrain and ModelDraw MACRO2/MACRO3, residual/fallback provenance as required, native Metal/Vulkan full checked integration and consolidated QA before production.
