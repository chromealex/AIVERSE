# Ordered Metal Hi-Z instance batches

Branch `codex/strata-hiz` from `4607f88121c9100068592da44ac1061ac02adfdd`, code and tests at `09cf92e4179f0a4684440165aa611d3f5ef6e14f`.

## Scope

- `engine/render/GpuTwoPassOcclusion.h` compacts stable 32-row runs in the same compute dispatch that partitions indirect arguments. Keep the low bit of Params.late as the pass selector and upper bits as the packed row count. The early dispatch also prepares a valid deferred fallback for failed depth refresh. The Metal queue orders uploads and draws. The tail of the existing allocations bounds packing, retaining sparse fallback for overflow.
- `engine/render/Renderer3D.cpp` packs existing frame instance data once and replays one indirect call per matched batch. `engine/render/Renderer3DModels.cpp` checks sorted order, exact slot continuity, mesh, material, state and eligibility. LOD owners, graphs, MACRO, incomplete or mixed groups keep independent commands. A failed grouped draw retains conservative coverage. No geometry is built at runtime.
- `engine/gfx/metal/MetalIndirectInstances.h` and `engine/gfx/metal/GfxMetal.mm` bind a checked storage range to the existing GPU_INSTANCE_BUFFER vertex path. No Gfx virtual interface changes. No Vulkan path change.
- Delivery tracking uses `docs/devlog/systems.json`, `docs/features/strata-two-pass-hiz.json` and `docs/agent-handoffs/strata-two-pass-hiz-initial.md`.

## Evidence

Clean checkout evidence is in `docs/evidence/strata-hiz-packed-metal.json` and `docs/evidence/strata-hiz-packed-metal.log.txt`. On an M3 Ultra, `tests/render/metal_two_pass_hiz.mm` passed Metal API validation including the 11 existing frames and six additional frames (99 slots, three blocks, disabled last lanes, stable payload bytes, failed depth refresh, disocclusion and rejection by current depth). `tests/render/metal_hiz_scene.mm` now counts encoded commands separately from retested source slots. Every 960×540 A/B/A capture was pixel-identical and all 1,735 logical slots were retested in B. Median command count fell from 1,735 to 122 total across both passes.

For reproduction, use a matching arm64 build with the parity target linked and run `tools/strata/metal-hiz-scene.py BUILD --mode hiz --segments 32 --rounds 3` and repeat with 64 segments. The recorded incremental build uses B=$BUILD_VOLUME/AIVERSE-builds/strata-hiz and PERF=$BUILD_VOLUME/AIVERSE-builds/strata-metal-mesh/perf. Its link file overrides Renderer3D.cpp, Renderer3DModels.cpp and GfxMetal.mm on top of the shared arm64 base. Each leg has 64 warmup frames, 96 timed, 24 isolated and 16 captures. A is GPU indirect with Hi-Z off, B is GPU indirect with Hi-Z on. The table uses medians across six A and three B leg values, in milliseconds.

| Source triangles | CPU A / B | Isolated GPU A / B | Queued GPU A / B | Wall A / B |
|---|---|---|---|---|
| 3,538,958 | 1.040 / 0.663 | 1.794 / 1.661 | 2.276 / 3.472 | 1.293 / 1.500 |
| 14,155,790 | 1.123 / 0.706 | 4.294 / 3.513 | 8.134 / 8.412 | 3.222 / 3.166 |

Known GPU command plus Hi-Z memory was 1,020,264 / 9,172,120 bytes. Both argument buffers already existed. The 1,728-row upload consumes 248,832 transient bytes and corresponding CPU scratch. An exploratory three-round 64-segment series gave 4.148 / 2.927 ms wall. The recorded run showed much smaller gains. CPU encoding fell 36–37%, but the lighter scene still regressed in wall time. The performance gate stays open.

## Next

Integrate the separate depth-pyramid and LOD work. Preserve the packed pass bits, skip batchMask in LOD replay, then repeat both scene sizes and the merged-tree Mac quick gate. No full suite or publication was run on this branch.
