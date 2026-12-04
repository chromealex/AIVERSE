# Instanced Metal mesh dispatch

Start from a6a406bb3. Use the existing private MetalIndirectEncoder interface for cooked full-range static rigid draws. Preserve gfx::Device, Vulkan, the single-draw layout and editor archive. Compare both modes with the same indexed instancing groups on the M3 Ultra, including different colors, partial final batches and the 32 and 64 segment fixtures. A rejected batch must reach the original indexed draw before any mesh command is encoded.

## Hardware results

20343de1c46cb4535368748a1251fd7c8b124f12 changes engine/gfx/metal/{GfxMetal.mm,MetalIndirectSlots.h}, engine/render/{ModelShaders.h,Renderer3DModels.cpp} and tests/render/metal_hiz_scene.mm. Private drawCookedMeshInstances maps grid X to meshlets and Y to live instances. The 368-byte single-draw block and the public gfx::Device stay unchanged. The shader uses one flat instance ID to resolve tint, team and other flat data from the same block as the indexed draw. Large blocks reuse the frame's Metal buffer and offset. Batches without a complete validated cooked range retain indexed submission.

Source tree on external drive. Run /opt/homebrew/bin/python3.11 $BUILD_VOLUME/AIVERSE-builds/strata-metal-mesh/perf/variant.py build engine/gfx/metal/GfxMetal.mm engine/render/Renderer3DModels.cpp. D=$BUILD_VOLUME/AIVERSE-builds/strata-metal-mesh/perf/strata-vk-table. With the shared metal.lock held, run /opt/homebrew/bin/python3.11 tools/strata/metal-hiz-scene.py "$D" --out "$D/final-$N" --segments "$N" --rounds 3 --cycles 4 --mode mesh --instancing for N=32 and 64. See docs/evidence/strata-metal-grouped.log.txt. 384 frames per leg, 16 poses with varying instance tints. All 18 legs matched exactly. All controls had 9 indexed draws. All hardware legs had 8 cooked mesh draws for 1728 tiles, plus one indexed wall batch. Capacity 227, tail 139.

| Segments | Isolated GPU A/B/A ms | Wall A/B/A ms | CPU encode A/B/A ms |
| --- | --- | --- | --- |
| 32 | 1.267 / 1.571 / 1.278 | 1.212 / 1.451 / 1.179 | 0.843 / 0.925 / 0.873 |
| 64 | 4.220 / 2.303 / 3.181 | 3.683 / 2.068 / 2.876 | 0.920 / 0.934 / 0.584 |

The larger case beat both indexed controls. The smaller case regressed here. Its earlier run before the final guards measured 1.774 / 1.023 / 1.184 GPU and 1.405 / 0.842 / 0.905 wall. Repeat on the integration tree in a quiet window before generalizing the timings.

Metal API validation at 32 segments, --cycles 1 --rounds 1. BENCH_MESH_BATCH=11 exercised setMeshBytes and a one-item tail with 158 table draws. BENCH_MESH_BAD_RANGE=1 forced out-of-range mesh headers and preserved 9 indexed draws with zero mesh submissions. Both A/B/A series had zero changed pixels. Relinked aiverse_strata_metal_portable_parity passed 44 frames each with AIVERSE_REQUIRE_MESH=1, that flag plus AIVERSE_TEST_RAW_INDICES=1, and AIVERSE_METAL_MESH=off. Fine and coarse PPMs matched byte-for-byte. Structural manifest check passed. Integrator owns final quick gate.
