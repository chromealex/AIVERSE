# Metal GPU LOD ordered runs, 4 December 2026

Branch codex/strata-gpu-fades, base a6a406bb3. Tested SHA 98c6320e4bc7dde624ddf5167274c5909277f715 on Apple M3 Ultra.

- 1cf44718dcee7e1e72fcfbbbcd1ae2eefe2c4c94 added engine/render/GpuLodRuns.h and delivery records. The compute pass retains sparse fallbacks, orders live slots, decodes dither masks into 144-byte instance rows and merges adjacent identical geometry. No runtime readback.
- 6d1d243779171e78bcefe80ff8c783d17b406491 integrated early and replay pages in engine/render/Renderer3D.cpp, Renderer3DModels.cpp, Renderer3D.h, GpuSceneDrawCommands.h and GpuTwoPassOcclusion.h. tests/render/metal_hiz_scene.mm checks routing. Initial validation exposed missing sampler argument support fixed in 59c40bed1. Material interleaving required page splits and a final order check. Internal MetalOrderedRuns.h and GfxMetal.mm support GPU-dense ICB ranges from a4c627140. Storage uploads reuse fenced pages from 5e0e2be5e.
- 5724fc63c46f9a6f9b58bdda0debbdb17e190aab reused eligibility and unchanged command tables. 98c6320e4bc7dde624ddf5167274c5909277f715 added four rows per lane when scratch permits, keeping single-row scans and tests for both widths. See docs/strata.md.

[Recorded commands](../evidence/gpu-lod-ordered-m3-20261204.json) and [raw output](../evidence/gpu-lod-ordered-m3-20261204.log.txt). With MTL_DEBUG_LAYER=1 tests/render/metal_lod_fade.mm passed grouped 0 and 1. tests/render/metal_two_pass_hiz.mm read back rows and actual nonempty commands for 138 and 538 slots including partial 10 and 26 slot groups. The short stream yielded 33 instances in 22 commands early and 67 in 30 on replay. The long stream yielded 132 in 91 and 264 in 113. Occluded replay produced zero. Failed depth, disocclusion, storage patches and overflow passed.

The local orderedbench.py wrapper serializes access to Metal with flock and invokes tools/strata/metal-hiz-scene.py on the incremental arm64-agent link tree with --mode lod-hiz --instancing --segments 32 or 64 --rounds 3. Overrides include Renderer3D.cpp, Renderer3DModels.cpp and GfxMetal.mm. All 18 legs of 96 frames had zero different pixels. Each entry below is the median of three per-leg results in ms, in conventional instancing / GPU LOD + Hi-Z / conventional instancing order.

| Segments | CPU encode p50 | Isolated GPU p50 | Wall |
| --- | --- | --- | --- |
| 32 | 1.1190 / 1.0564 / 1.0380 | 1.7698 / 1.3370 / 1.5563 | 1.7382 / 1.4732 / 1.4506 |
| 64 | 1.0822 / 1.1995 / 1.1580 | 2.7852 / 1.9192 / 2.0229 | 2.4905 / 1.8596 / 1.9024 |

Median submissions were 17 / 16 / 17 with 3463 logical replay slots in GPU mode. These are API submissions. Physical command reduction is measured separately by the compute readback test. GPU times improved in this series. An earlier two-round run under concurrent build load lost on 32. CPU encode on 64 and wall time on 32 did not consistently beat both controls. Repeat on the quiet integrated tree before making throughput claims.

Scope is one compatible opaque Metal model/material set with up to 32 pages, enough Hi-Z scratch and no competing static packing, graph, GI atlas or VT. Overflow, unsupported combinations, ordering conflicts and failed tickets retain sparse or CPU fallback. Public Gfx ABI unchanged. No new Vulkan path in this stage. Integration owner to rerun merged-tree Mac quick gate and performance checks before main.
