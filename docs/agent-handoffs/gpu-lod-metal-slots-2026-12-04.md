# Ordered Metal LOD submissions, 2026-12-04

Code 0a67a6d6a23c7c4b59cdaaab473b216915c30c80 follows 689eb81f4 on codex/strata-gpu-fades. The earlier grouping change is 0cba67cb7.

- engine/gfx/metal/MetalIndirectSlots.h and GfxMetal.mm resolve the index buffer, pipeline and argument storage once per run. All offsets are checked before the first draw. Renderer3DModels.cpp keeps the original order, validates sparse masks, and falls back to the existing per-command retry on rejection. The public Device ABI and GPU slot count stay unchanged.
- engine/render/GpuSceneDrawCommands.h clears lastLevels before growth, even if allocation subsequently fails. A rejected upload also invalidates the cache. tests/render/metal_two_pass_hiz.mm on M3 Ultra with Metal API validation exercised an invalid second slot, a valid two-slot replay, growth followed by forced transfer-budget rejection, and same-slot recovery with the old table. A real out-of-memory allocation failure was not injected.
- docs/evidence/gpu-lod-slots-m3-20261204.json and the adjacent log cover the validation test and three A/B/A rounds for each four-level scene. The arm64 integration build was relinked with matching overrides for Renderer3DModels.cpp, Renderer3D.cpp and GfxMetal.mm. Reproduce with tools/strata/metal-hiz-scene.py on a matching build using --rounds 3, --segments 32 or 64, and --mode lod or lod-hiz. All 27 legs reported zero differing pixels. Each row below shows the median of three leg results in ms, ordered CPU control / GPU path / CPU control.

| Configuration | CPU encode p50 | Isolated GPU p50 | Wall per frame |
|---|---|---|---|
| LOD 32 | 1.3733 / 1.1848 / 1.4347 | 1.5152 / 1.6889 / 1.4916 | 1.4775 / 1.7686 / 1.5912 |
| LOD and Hi-Z 32 | 1.4804 / 1.5220 / 1.4969 | 1.8201 / 1.4678 / 1.7558 | 1.8955 / 1.5978 / 1.8065 |
| LOD and Hi-Z 64 | 1.7017 / 1.7748 / 1.6566 | 3.5081 / 2.3059 / 2.6800 | 3.1966 / 2.4657 / 2.5316 |

GPU LOD alone reduced CPU encoding time. Its wall time ranged from 1.2519 to 1.8860 ms and regressed against both controls in this series, unlike the prior series. Combined Hi-Z reduced median wall time on both workloads here, with a small CPU encoding cost against CPU controls. Treat these as scene-specific results. Earlier implementation timings and Adreno confirmation are recorded in gpu-lod-submission-2026-12-04.md. Recheck on the integrated build with other agents' changes and run the merged Mac quick gate before release.
