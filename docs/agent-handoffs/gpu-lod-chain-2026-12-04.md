# GPU LOD chains on Metal and Vulkan, 2026-12-04

Code e02abfd311d7e7636613ed5fcaaa82087582b5e6 on codex/strata-gpu-fades follows integration 1d7c5affb.

- engine/render/Renderer3D.h and Renderer3DModels.cpp validate the complete authored rigid chain and share its indexed ranges per base mesh per submission. Existing CPU choices remain available for fallback and shadows. Rebuild consumers of the private ModelItem layout.
- engine/render/GpuSceneDrawCommands.h and GpuSceneDrawCommandsVulkan.h retain 176-byte records. Binding 3 holds a counter then 12 bytes per coarser level. Per-view frame slots protect in-flight ranges. Invalid spans and rejected uploads fail preparation. Adjacent thresholds divide the search at their midpoints. Two fade slots or one hard selection suffice at any chain length.
- tests/render/metal_lod_fade.mm on M3 Ultra with Metal API validation passed all 15 variants of 16 pixels including four levels, overlapping bands, scale and shadow floor. tests/render/metal_two_pass_hiz.mm passed 11 frames with a middle pair, hard final level, truncated table rejection and partial early/late failures. Renderer3DModels.cpp passed arm64 syntax checking. See docs/evidence/gpu-lod-chain-m3-20261204.json and the accompanying log.
- The integrator reports tests/render/vulkan_lod_fade.cpp passed on Adreno 610 with 16 variants of 16 pixels in each compaction mode. This separate device run is outside the Metal evidence file.
- docs/strata.md and docs/metal-batching-agent-handoff.md describe eligibility. GPU-encoded ICB continues to use CPU fallback for longer chains. Next run the integrated Mac quick gate and full-scene performance checks. No main merge or publication in this branch.
