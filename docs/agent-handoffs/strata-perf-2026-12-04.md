# STRATA performance investigation, December 4

Baseline 4607f88121c9100068592da44ac1061ac02adfdd. Reuse the 960 by 540 Metal scene with 1728 relief tiles and seven occluders. Measure total frame time against both control legs, CPU encode and GPU timestamps. Require exact captures, physical mesh dispatch, active LOD transitions, and current-depth retest. Check odd dimensions and single-pixel disocclusion. Investigate Metal max-only reduction, grouped indirect replay, paired LOD binding and mesh stage throughput separately.

## Tiled depth history

7e151a396dba51c72cb3e687e3eb97b23473b931 changes engine/render/{GpuTwoPassOcclusion,LumaWeaveHybridDepthResources,GpuOwnedMemory}.h and engine/gfx/metal/GfxMetal.mm. tests/render/metal_two_pass_hiz.mm passed with Metal validation, including odd dimensions, a one-pixel hole and partial replay. tests/render/metal_hiz_scene.mm reported 3,780,052 GPU command and history bytes against 9,172,120 previously. At 960x540 the four R32F levels use 138,348 bytes. Single run wall A/B/A 1.4905 / 1.6368 / 1.1327 ms still loses to both controls. Logs in $BUILD_VOLUME/AIVERSE-builds/strata-metal-mesh/perf/{tile-check,tiled-hiz}.log. Next combine with grouped replay and repeat against both controls.

## Ordered opaque submissions and mesh integration

2e516a61effd2ee5d33567d76bf2a8ef174daced reuses sorted ranges in engine/render/Renderer3DModels.cpp, tests/render/metal_hiz_scene.mm and tools/strata/metal-hiz-scene.py support a second control with conventional instancing. The default scene passed routing and exact comparison ($BUILD_VOLUME/AIVERSE-builds/strata-metal-mesh/perf/sort.log). Sort time on the Hi-Z leg fell from 0.1001 to 0.0202 ms, before grouping. e854d937f integrated Metal mesh state and payload changes from 071b19b63. Next check the final renderer with instancing both off and on.

## Integrated replay

23430f9c5 combines 0cba67cb7f6a7dc804e91539ee5715abc9e2017b with ordered ranges. d2b83ed762cdce4065d6daf01e64708562d41742 integrates 09cf92e4179f0a4684440165aa611d3f5ef6e14f in engine/render/Renderer3D.cpp, Renderer3DModels.cpp and GpuTwoPassOcclusion.h. The merged shader carries packed count and original extent together. First validation in $BUILD_VOLUME/AIVERSE-builds/strata-metal-mesh/perf/merged.log passed. 122 Metal commands in both passes, 1735 logical slots, wall A/B/A 1.4610 / 1.0688 / 1.1352 ms. Separate Adreno chain executable passed single and grouped input in both compact modes. a71017803aca39d30d76bba84a82f35dca06dc33 adds timing cycles in tests/render/metal_hiz_scene.mm and tools/strata/metal-hiz-scene.py. Next run from a full linked build and compare regular instancing. No public mesh instance payload was added.

## Grouped Metal LOD and recovery

8a8a0966e3d450f1cc571e424dce3067997323a4 includes 0a67a6d6a23c7c4b59cdaaab473b216915c30c80. engine/gfx/metal/{GfxMetal.mm,MetalIndirectSlots.h} resolves the ordered list once. engine/render/GpuSceneDrawCommands.h invalidates cached ranges on replacement. tests/render/metal_two_pass_hiz.mm passed MTL_DEBUG_LAYER=1 with both merged recovery fixtures in $BUILD_VOLUME/AIVERSE-builds/strata-metal-mesh/perf/merged-unit.log. See docs/strata.md for the timing procedure. Next run linked hardware verification and complete A/B/A matrix.

## Linked performance checks on Apple M3 Ultra

Integrated code 9bc016c4eb82ae4d7f7211a571a5de96788367f2. See docs/evidence/strata-perf-*.json for the tested trees and full commands. Eight focused CTests passed. The validated Metal fixtures submitted 35 cooked mesh draws, 35 raw and zero in the indexed control. Fine and coarse captures matched byte for byte. Editor cook, MCP roundtrip and registry passed. On Adreno 610 the LOD rows, compact toggles, two-pass depth and four indexed frames passed. The first SPIR-V count included 12 cached modules from an earlier run. Validation in a fresh directory passed all 12 current modules. Adreno lacks MeshEXT. Hardware Vulkan mesh timing remains open.

Every timing row reports medians across three repetitions of control / enabled / control in milliseconds. The change compares enabled wall time with the mean of the two control medians. Negative is faster. CPU and isolated GPU times overlap in queued rendering. They cannot be added. Each leg starts with 64 warm-up frames, then repeats the same camera sequence four times. Sixteen further captures per leg are compared exactly. All routes and pixel comparisons passed. The 32 and 64 grids have 3,538,958 and 14,155,790 source triangles at 960×540.

| Route | Grid | Regular instancing | CPU encode | Isolated GPU | Frame time | Change |
|---|---|---|---|---|---|---|
| hiz | 32 | 0 | 1.045 / 0.679 / 1.039 | 2.062 / 1.484 / 2.048 | 1.683 / 1.441 / 1.611 | -12.5% |
| lod | 32 | 0 | 1.497 / 1.246 / 1.425 | 1.801 / 1.796 / 1.224 | 2.237 / 1.944 / 1.888 | -5.7% |
| lod-hiz | 32 | 0 | 1.469 / 1.463 / 1.431 | 1.704 / 1.244 / 1.156 | 2.179 / 1.934 / 1.977 | -6.9% |
| mesh | 32 | 0 | 0.810 / 1.091 / 0.805 | 1.572 / 1.617 / 1.556 | 1.373 / 1.505 / 1.442 | 6.9% |
| hiz | 64 | 0 | 1.023 / 0.644 / 1.033 | 5.046 / 2.682 / 4.302 | 3.870 / 2.749 / 3.370 | -24.1% |
| lod | 64 | 0 | 1.506 / 1.198 / 1.472 | 3.488 / 2.429 / 2.773 | 3.289 / 2.202 / 2.417 | -22.8% |
| lod-hiz | 64 | 0 | 1.494 / 1.505 / 1.481 | 3.250 / 2.014 / 3.056 | 2.780 / 2.149 / 2.560 | -19.5% |
| mesh | 64 | 0 | 0.796 / 1.097 / 0.793 | 4.386 / 4.274 / 5.428 | 3.497 / 3.366 / 4.304 | -13.7% |
| hiz | 32 | 1 | 1.001 / 0.634 / 0.988 | 1.544 / 1.500 / 1.527 | 1.316 / 1.308 / 1.137 | 6.6% |
| lod | 32 | 1 | 0.901 / 1.204 / 0.879 | 1.908 / 1.906 / 1.398 | 1.681 / 1.643 / 1.200 | 14.1% |
| lod-hiz | 32 | 1 | 0.895 / 1.448 / 0.858 | 1.799 / 1.517 / 1.142 | 1.765 / 1.640 / 1.027 | 17.5% |
| mesh | 32 | 1 | 0.456 / 1.076 / 0.456 | 1.790 / 1.632 / 1.783 | 1.356 / 1.311 / 1.365 | -3.6% |
| hiz | 64 | 1 | 1.019 / 0.665 / 1.037 | 4.993 / 2.558 / 5.002 | 3.704 / 2.459 / 3.958 | -35.8% |
| lod | 64 | 1 | 0.922 / 1.262 / 0.912 | 2.749 / 2.964 / 2.563 | 2.543 / 2.630 / 2.434 | 5.7% |
| lod-hiz | 64 | 1 | 0.934 / 1.575 / 0.914 | 2.896 / 2.217 / 2.056 | 2.658 / 2.330 / 1.777 | 5.1% |
| mesh | 64 | 1 | 0.485 / 1.122 / 0.472 | 4.035 / 4.785 / 3.134 | 3.694 / 3.901 / 2.835 | 19.5% |

Regular instancing enables conventional batching where the control supports it. Mesh uses a single-instance dispatch per eligible range. Hi-Z compares to the same GPU frustum submission path. LOD and LOD with Hi-Z compare to CPU selection. The replay counter includes zero-instance commands. A reduction in CPU encoding or memory alone does not establish a frame-time win.

### Same 96-frame window as the previous branch

The original run from docs/evidence/strata-four-level-quiet.log.txt and the new run from docs/evidence/strata-perf-same-window.log.txt were recorded at different times. These comparisons show the change to the enabled path. Concurrent controls above show its cost against the alternatives.

| Route | Prior enabled | Optimized enabled | Change |
|---|---|---|---|
| hiz | 1.653 | 1.084 | -34.4% |
| lod | 2.192 | 1.254 | -42.8% |
| lod-hiz | 3.186 | 1.486 | -53.4% |
| mesh | 2.748 | 1.229 | -55.3% |

Next validate on a MeshEXT device and profile workloads with many repeated objects before changing the default batching preference.

### Interpretation

The 64-segment isolated runs beat both controls for all four modes. The same test with regular instancing enabled gave a clear win only for Hi-Z at that density. Its two passes issue 122 draws for 1,735 logical slots. The LOD pair still submits a median 3,463 draw commands or 6,926 with replay. The conventional instanced CPU LOD control used just 17 on the 32 grid. Uniform reuse lowers the per-draw CPU cost but leaves this difference in command count. Mesh still dispatches 1,728 times. Mixed results and control drift preclude a universal speedup claim. No automatic threshold was derived from this single machine.

## Static client linkage

The quick build at de16680acb5ba494352b1a92a7e0ae7fae6cae05 stopped before CTest with undefined aiverseMain in aiverse_terraweave_native_micro_compile_test. Full build log under all-tests/test-reports/20261204-115126-4259. Direct references to Metal helpers pulled platform startup into CPU-only clients. cc5dd41d9a3d22277f29175facd9102fd9bed8c5 uses an internal optional interface in engine/gfx/metal/{MetalIndirectSlots.h,MetalIndirectInstances.h,GfxMetal.mm}. No change to gfx::Device. The affected target linked and exited 0 ($BUILD_VOLUME/AIVERSE-builds/strata-metal-mesh/perf/link-test.log). Next repeat the entire suite and the device matrix.

## Shared fragment entry

The suite on 0675d9e4ae27de089d6320df23a12ddd72bd837d exposed duplicate fragment entry anchors in engine/render/ModelShaders.h. The optional signature broke the material source transformations. db378af794b7e7500cc391430017a386f810a533 puts only the parameter selection under the preprocessor condition. The original tests macro_material, macro_analytic, macro_appearance_shaders, vivid_human_hair_fringe and terraweave_mixed_luma_scene_metal all passed after rebuilding. See $BUILD_VOLUME/AIVERSE-builds/strata-metal-mesh/perf/anchor-{test,vivid}.log. Earlier intermediate timings under docs/evidence/strata-linked-* reflect the broken material permutations and are superseded below. Next repeat the full suite and linked measurements.

## Final checks after shader and static linkage repairs

Integrated code db378af794b7e7500cc391430017a386f810a533. See docs/evidence/strata-release-*.json for the tested trees and full commands. Eight focused CTests passed. The validated Metal fixtures submitted 35 cooked mesh draws, 35 raw and zero in the indexed control. Fine and coarse captures matched byte for byte. Editor cook, MCP roundtrip and registry passed. On Adreno 610 the LOD rows, compact toggles, two-pass depth and four indexed frames passed. Validation in a fresh directory passed all 12 current modules. Adreno lacks MeshEXT. Hardware Vulkan mesh timing remains open.

Every timing row reports medians across three repetitions of control / enabled / control in milliseconds. The change compares enabled wall time with the mean of the two control medians. Negative is faster. CPU and isolated GPU times overlap in queued rendering. They cannot be added. Each leg starts with 64 warm-up frames, then repeats the same camera sequence four times. Sixteen further captures per leg are compared exactly. All routes and pixel comparisons passed. The 32 and 64 grids have 3,538,958 and 14,155,790 source triangles at 960×540.

| Route | Grid | Regular instancing | CPU encode | Isolated GPU | Frame time | Change |
|---|---|---|---|---|---|---|
| hiz | 32 | 0 | 1.030 / 0.663 / 1.003 | 2.016 / 1.258 / 1.558 | 1.462 / 1.077 / 1.162 | -17.9% |
| lod | 32 | 0 | 1.491 / 1.231 / 1.421 | 1.835 / 1.752 / 1.205 | 1.886 / 1.563 / 1.577 | -9.8% |
| lod-hiz | 32 | 0 | 1.491 / 1.478 / 1.420 | 2.023 / 1.383 / 1.190 | 1.860 / 1.618 / 1.500 | -3.7% |
| mesh | 32 | 0 | 0.787 / 1.073 / 0.785 | 1.568 / 1.687 / 1.585 | 1.139 / 1.273 / 1.096 | 14.0% |
| hiz | 64 | 0 | 1.023 / 0.658 / 1.020 | 4.300 / 3.073 / 5.077 | 3.197 / 2.823 / 3.921 | -20.7% |
| lod | 64 | 0 | 1.491 / 1.227 / 1.507 | 2.836 / 2.877 / 3.418 | 2.745 / 2.601 / 2.804 | -6.2% |
| lod-hiz | 64 | 0 | 1.476 / 1.495 / 1.425 | 3.203 / 2.287 / 2.584 | 2.892 / 2.416 / 2.203 | -5.2% |
| mesh | 64 | 0 | 0.806 / 1.070 / 0.787 | 5.293 / 4.276 / 5.268 | 4.135 / 3.259 / 4.138 | -21.2% |
| hiz | 32 | 1 | 1.018 / 0.661 / 0.977 | 1.991 / 1.555 / 1.551 | 1.469 / 1.363 / 1.159 | 3.7% |
| lod | 32 | 1 | 0.897 / 1.200 / 0.884 | 2.233 / 1.982 / 1.508 | 1.986 / 1.763 / 1.371 | 5.1% |
| lod-hiz | 32 | 1 | 0.868 / 1.469 / 0.868 | 1.681 / 2.031 / 1.862 | 1.688 / 1.909 / 1.820 | 8.8% |
| mesh | 32 | 1 | 0.445 / 1.072 / 0.441 | 1.761 / 1.621 / 1.207 | 1.352 / 1.319 / 0.946 | 14.7% |
| hiz | 64 | 1 | 1.037 / 0.664 / 1.001 | 5.090 / 2.678 / 4.316 | 4.036 / 2.895 / 3.606 | -24.2% |
| lod | 64 | 1 | 0.893 / 1.202 / 0.901 | 2.911 / 3.274 / 2.557 | 2.678 / 2.635 / 2.635 | -0.8% |
| lod-hiz | 64 | 1 | 0.907 / 1.536 / 0.901 | 2.980 / 2.315 / 1.966 | 2.752 / 2.427 / 1.735 | 8.2% |
| mesh | 64 | 1 | 0.474 / 1.113 / 0.473 | 3.166 / 4.349 / 3.221 | 3.237 / 3.867 / 3.010 | 23.8% |

Regular instancing enables conventional batching where the control supports it. Mesh uses a single-instance dispatch per eligible range. Hi-Z compares to the same GPU frustum submission path. LOD and LOD with Hi-Z compare to CPU selection. The replay counter includes zero-instance commands. A reduction in CPU encoding or memory alone does not establish a frame-time win.

### Same 96-frame window as the previous branch

The original run from docs/evidence/strata-four-level-quiet.log.txt and the new run from docs/evidence/strata-release-same-window.log.txt were recorded at different times. These comparisons show the change to the enabled path. Concurrent controls above show its cost against the alternatives.

| Route | Prior enabled | Optimized enabled | Change |
|---|---|---|---|
| hiz | 1.653 | 1.543 | -6.7% |
| lod | 2.192 | 1.579 | -28.0% |
| lod-hiz | 3.186 | 1.703 | -46.6% |
| mesh | 2.748 | 1.483 | -46.0% |

Next validate on a MeshEXT device and profile workloads with many repeated objects before changing the default batching preference.

### Final branch validation

Mac quick passed on 5d0db285c7bf1edebe2c74315f8c1b02b5ef8457 with 623 passes, six skips and no failures in 1047.76 seconds of CTest. The skipped tests were museum_range_assets, material_technique_frame, model_triplanar_frame, prisma_compositor_metal, quake3_bsp_frame and lens_metal_frame. Full logs in $BUILD_VOLUME/AIVERSE-builds/strata-metal-mesh/all-tests/test-reports/20261204-124149-27542. Invocation from the worktree was `./run-tests.sh --quick --build-dir $BUILD_VOLUME/AIVERSE-builds/strata-metal-mesh/all-tests --jobs 14 --ctest-jobs 5`. This validates the feature branch on base 66e9ad6f9. The branch has not been squashed into main.

The final 384-frame comparisons show a substantial win for Hi-Z on the heavy scene. Mesh shading beats individual indexed draws on that scene but loses to ordinary instancing. LOD alone beats both unbatched controls on both grids. The combined path still has 6,926 physical commands per median frame and shows no consistent advantage over conventional batching. Preserve conventional instancing for repeated objects. More work is needed on reducing submitted LOD pair counts and proving MeshEXT on hardware.
