# Shared GPU LOD uniform rows, 2026-12-04

Code 0cba67cb7f6a7dc804e91539ee5715abc9e2017b follows 4607f8812 on codex/strata-gpu-fades.

Renderer3DModels.cpp reuses rigid pair state, avoids redundant VT tables and sorts repeated keys through bounded stable buckets. Renderer3D.cpp and Renderer3D.h group early and late uniforms independently. ModelShaders.h and GpuSceneDrawCommands{,Vulkan}.h reserve indirect firstInstance values from 256 for rows, leaving the low six bits for coverage. Ordinary CPU indices stay below 256. Both slots keep independent submission and retry. The renderer layout and 176-byte records are unchanged. Per-view private slots cache uploaded ranges. Rebuild all consumers of the header in integration.

On Apple M3 Ultra, tests/render/metal_lod_fade.mm passed 15 × 16 complementary pixels each for single and shared U0. tests/render/metal_two_pass_hiz.mm passed with validation, including table-only updates and early/late failure. The integrator separately confirmed tests/render/vulkan_lod_fade.cpp on Adreno 610 with compaction off and on, single and grouped. See docs/evidence/gpu-lod-submission-m3-20261204.json and its log for Metal.

Three four-level A/B/A rounds per mode on the existing 32-segment scene produced zero differing pixels over every captured film. Times below are medians of three reported leg values in ms, ordered CPU / GPU / CPU. The incremental external drive runner replaced both renderer translation units against the integration arm64 base. The same test can be launched with tools/strata/metal-hiz-scene.py on a matching build, using --rounds 3 --segments 32 and --mode lod or lod-hiz.

| Mode | CPU encode p50 | Isolated GPU p50 | Wall per frame |
|---|---|---|---|
| GPU LOD | 1.4632 / 1.2068 / 1.4272 | 1.9278 / 1.6161 / 1.8730 | 1.8359 / 1.5090 / 1.6412 |
| GPU LOD and Hi-Z | 1.4358 / 1.6039 / 1.4454 | 1.8637 / 1.5154 / 1.6478 | 1.8077 / 1.9966 / 1.6688 |

GPU LOD alone reduced CPU time and median wall time against both controls. The combined Hi-Z mode still costs additional CPU work for 3,463 replay slots and lost on wall time against the controls. Next measure the 64-segment case and assess replay overhead. The merged quick gate and platform integration belong to the integrator.

## 64-segment follow-up on 74a394b37

Three rounds on the same build and 64-segment tiles had zero differing pixels. Median CPU/GPU/CPU wall times were 3.2537 / 2.5979 / 3.1607 ms, isolated GPU times 3.3603 / 2.4037 / 3.5254 ms, and CPU p50 1.6868 / 1.7784 / 1.6354 ms. See docs/evidence/gpu-lod-hiz64-m3-20261204.json. The more expensive scene benefits from occlusion. Next measure validating one Metal indirect argument buffer per run while preserving per-slot fallback.
