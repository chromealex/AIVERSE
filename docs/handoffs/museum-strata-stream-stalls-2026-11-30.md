# Museum walk freezes — stall profiler, owner-thread budget, warm-up — handoff 2026-11-30

Branch `museum/strata-stream` (worktree `/home/claude/wt-strata-stream`), continues 7dac7f367 (per-source
geometry publish, strata.streaming paging, WIP) after merging `origin/museum/windows-main` (4d2e20f1a).
Stage commit: see `git log` (the SHA of the commit that adds this file is in the follow-up handoff line
at the end). Windows CI mirror: `museum/windows-strata-stream`.

User report: «Когда ходишь и двигаешь камерой дикие фризы очень часто» (Windows RTX 5080 / Vulkan, Mac M3),
«Страта должна стримиться с диска», «почему в главном потоке».

## Causes found in the code (before this stage)

| # | Where | What ran on the owner thread | Effect |
|---|---|---|---|
| 1 | `SceneStreamingCells` + museum cells | release as soon as the eye was 1.5 m behind a door plane (`released at -1.0 m` = behind portal), re-request when back; lookahead from the raw eye velocity | publish / release churn near door planes, every re-publish = GPU upload (+ STRATA) on the owner |
| 2 | `BenchStreaming::publish` | whole `uploadModel` of a hall (all textures + buffers) in one frame | one long frame per hall |
| 3 | `VividHumans::publish` | every human at once; MetaHuman packages `uploadModel` in one frame; hair cards / procedural heads `prepareModelUpload` (LOD chain, batches) on the owner | large one-frame hitch when hall 6 publishes |
| 4 | `WalkRange::stream` | every weapon `uploadModel` in one frame, including `prepareModelUpload` (not done on the worker) | hitch when hall 6 becomes wanted |
| 5 | Vulkan backend | `createShader` = glslang on the device thread; pipeline variants (and the HDR SPIR-V) built at the first `setPipeline` inside the frame; `warmPipelineColor*` a no-op; no SPIR-V cache dir and no persistent `VkPipelineCache` on desktop | every new material / pass combination on a camera turn compiled inside the frame, on every run |
| 6 | `BenchStreaming::collect`, `VividHumans::collect` | `waitForResourceIdle` / blocking `GeometryScene::shutdown` after 600 polls even with working fences | a full GPU wait on the owner |
| 7 | STRATA (earlier, 38.9 s / 447 s "publish") | the cook build ran in publish when the cook was missing/stale — fixed on main by d6f04399b (cook read/build on the worker), merged here | — |

Not causes (checked): baked point shadows, static light grid, dynamic GI geometry are built at start only
(`Bench.h` init); streamed models are `"bake": false` and never enter them. At runtime only a light switch
toggle (`updateStaticLightGrid`, records of that switch) and `dynamicGi.update` (budgeted) run; both are
now profiled (`walk.switches`, `gi.update`).

## What changed

| Work | Before | After (thread) |
|---|---|---|
| glTF read, decode, `prepareModelUpload` (halls) | worker | worker (unchanged) |
| STRATA cooked read / cluster build | worker since d6f04399b | worker |
| STRATA source + cluster GPU upload | owner, one source per frame (7dac7f367) | owner, one source per frame, skipped in a frame whose sliced uploads used the budget |
| Hall textures + buffers | owner, all in one frame | owner, `ModelUploadSlices` ≤ 8 MB textures / ≤ 2 ms per frame, then buffers |
| Pipeline warm-up of a streamed model | none (first draw) | owner, `warmModelPipelinesChecked` before the hall is drawn; Vulkan GLSL on a worker (`createShaderAsync`), Metal async (existing) |
| Vulkan pipeline variants | first draw, every run | warm-up (`warmPipelineColorStatus`) + persistent `VkPipelineCache` + SPIR-V disk cache |
| VIVID hair / procedural head `prepareModelUpload` | owner | worker (head stays on the owner only with `AIVERSE_VIVID_FACE_STREAM=1`) |
| VIVID publish | all humans, whole packages in one frame | one human per frame, package textures sliced |
| Range weapons | owner prepare + upload, all at once | worker prepare; owner one weapon per frame, sliced |
| Release | fence; idle barrier after 600 polls | fence only (kept and logged after 600 frames); idle only without fences / at shutdown |
| Release decision | instant at threshold / portal | `releaseDelaySeconds` (bench default 4, museum 6), museum `portal.releaseBehind = false`, lookahead velocity clamped (9 m/s walk, 40 m/s fly, teleports ignored) |
| Workers | `maxConcurrent` 2 | hardware threads / 2 (2..8), recipe `streaming.workers` |

Files: `apps/renderbench/FrameStalls.h` (new), `apps/renderbench/{Bench,BenchStreaming,VividHumans,WalkRange}.h`,
`engine/render/ModelUploadSlices.h` (new), `engine/scene/{SceneStreamingCells,SceneResourceBackend}.h`,
`engine/gfx/Gfx.h` (`pipelineBuildStats`), `engine/gfx/vulkan/{VkDevice.h,VkDraw.cpp,GfxVulkan.cpp,VkApi.h,VkShaderCompiler.*}`,
`tools/renderbench/museum_showcase.py`, `tests/ecs_scene_streaming_cells_test.cpp`, docs `scene-worlds.md`,
`agents/render-resources.md`, manifest `docs/features/strata-museum-stream.json`.

### Frame-stall profiler (`--walk`, or `AIVERSE_FRAME_STALLS=1`; threshold `AIVERSE_STALL_MS`, default 25)

stderr per frame over the threshold:
`stall: frame N t=… s 41.2 ms (body …, outside draw …, unattributed …, owner streaming …): stream.publish 30.1 [geometry/hall-strata/strata/shell.gltf: … (staging …, source upload …, STRATA GPU upload …)] | render 6.0 | …`
plus `stall:   worker stream.prepare: <key> prepared in … ms on a worker (STRATA cooked read / build … ms)`.
Scopes: `stream.collect / decide / publish / upload / warm / release`, `vivid.sync / upload / publish`,
`range.stream / upload / update`, `luma.update`, `gi.animatedGeometry`, `gi.update`, `walk.timeOfDay / update / switches`,
`scene.submit`, `render` (encode incl. RT/post), nested `gpu/pipelineBuild` (device-thread shader / pipeline
builds of that frame, from `Device::pipelineBuildStats`). "outside draw" = the platform's endFrame / present /
acquire / events. Run JSON `frameStalls`: histogram (<8.3, 8.3–16.7, 16.7–25, 25–33.4, 33.4–50, 50–100, 100–250,
250–1000, ≥1000 ms) for walking frames and separately for startup / settle frames, p50/p95/p99/p99.9, per-scope
totals / maxima / stall-frame counts, `maxOwnerStreamMs`, the 256 worst frames with breakdown. `streaming` gains
`items[]` (prepare / publish / upload / warm ms and frames), `releasesAvoided` per cell, `workers`, `warmFallbacks`,
`releasesHeldByGpu`.

## Evidence (what really ran)

- Linux VM, g++ 13: `tests/ecs_scene_streaming_cells_test.cpp` built standalone (`g++ -std=c++20 -O1 -I. … -pthread`)
  and run: `PASS scene streaming cells: prefetch, hysteresis, dwell, lookahead, portal, portal hold, dwell from
  resident, release delay, shared keys, failure, cancel`.
- Single-TU `-fsyntax-only` (renderbench / Vulkan flags, `-Wall -Wextra -Wpedantic`): `apps/renderbench/main.cpp`
  with `AIVERSE_BENCH_VIVID/RANGE/WALK` (only the pre-existing `Source::geometryJson` missing-initializer warning),
  `engine/gfx/vulkan/VkDraw.cpp`, `GfxVulkan.cpp`, `VkShaderCompiler.cpp`, `engine/render/ModelUploadSlices.h`: clean.
- NOT RUN: any renderbench build or run, Metal, Vulkan on a GPU, the Mac autopilot, the before/after timing table
  (cloud build rule: no full builds here; the Mac was not connected). Windows CI: see the follow-up line below.

## Mac check (queue job, when the Mac is connected)

`museum/strata-stream`, targets `aiverse_renderbench aiverse_ecs_scene_streaming_cells_test`; post: generate the
museum, `AIVERSE_WALK_AUTOPILOT=1 AIVERSE_STRATA_COOK_REFRESH=1 aiverse_renderbench --scene … --walk --profile full`
twice (first run cooks / fills caches), collect `frameStalls` + `streaming` from the report and the `stall:` lines.
Acceptance: walking histogram has no frame ≥ 33.4 ms, `maxOwnerStreamMs` < 16, `releases` stay 0 while the route
only turns, `releasesAvoided` shows the dips. Before/after table: the same job on `origin/museum/windows-main`
(no profiler there: use `walk.framePacing` and the `streaming:` stderr lines for "before").

## Risks / open

- Warm-up builds Vulkan variants only for pass configurations already drawn (after the first frame) — a material in
  a pass type never drawn before still builds at its first draw (counted in `gpu/pipelineBuild`).
- Vulkan HDR SPIR-V for a warmed variant is still compiled on the device thread at warm time (cached on disk
  afterwards); moving `pipelineFor`'s HDR compile and `vkCreateGraphicsPipelines` to a worker is the next step if
  the profiler shows `stream.warm` above budget on the first run.
- `GeometryScene` publish of one STRATA source (source VB/IB + cluster indices) is still one owner frame; if
  `stream.publish` for `strata/shell.gltf` exceeds the budget, split `loadPrepared` (pre-upload the source buffers
  in an earlier frame) or enable `strata.streaming` index paging.
- An eager model that needs a shader key a streamed model is compiling asynchronously skips its draw until the
  job completes (a short pop instead of a stall); not observed, not tested.
