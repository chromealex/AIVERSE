# Museum content streaming — handoff 2026-11-29

Branch `museum/streaming` (worktree `/home/claude/wt-streaming`), base `feature/material-showcase-20261129`
at 37ca4e6d0. Commits: 4dc25833b (streaming policy, renderbench host, generator), cd9a5ac10
(STRATA sources prepared off-thread), plus this handoff commit.

Request: halls were all loaded at start; make them stream in when the visitor approaches (invisible
while walking, visible in fly mode), with a debug key and streaming events in the run JSON.

## Reused (no new loader, cache or solver)

- `scene::SceneResourceBackend` (engine/scene): async prepare on workers, publication budget at the
  owner barrier, pin/lease refcounts, retire on the last unpin, staging/resident budgets.
- `render::loadModel` (thread_local texture context, worker-safe) + `prepareModelUpload` on the worker,
  `uploadModel` / `releaseModel` / `estimateModelResident` on the render thread.
- `render::GeometryScene` (STRATA): `loadPrepared` with worker-decoded sources; cooked STRATA read at
  publish; nonblocking `beginDeferredShutdownAfterFence` + `pollDeferredShutdown` for retirement (the
  pattern of `TerraWeaveCavernsGpuSwap`).
- GPU lifetime: `Device::gpuSubmissionFence` at retirement, release when `gpuCompletedFence` passes it;
  `waitForResourceIdle` only as fallback (no fences) — per docs/agents/render-resources.md Stage 100.
- `Renderer3D::invalidateModelCachesFor` before a Model is released.
- Looked at and not used: `world::ChunkStreamer` (grid cells, synchronous load),
  `TerraWeaveStreamingPlanner` (terrain tiles), `ModelResourceCache`/`ModelAssetProvider`
  (View/animation-oriented owner with thread binding; the backend + loadModel path is smaller here).

## Changes

- New `engine/scene/SceneStreamingCells.h` (generic, no ECS): cells = AABB + backend keys;
  `prefetchDistance < unloadDistance` hysteresis band; `minResidentSeconds` dwell; velocity
  lookahead; optional portal plane (door) with enter/exit margins — behind the door plane and outside
  the box a cell is invisible; failure + `retrySeconds`; events Requested/Resident(loadSeconds)/
  Released/Failed; `settled()`. Documented in docs/scene-worlds.md.
- `engine/render/GeometryScene.{h,cpp}`: `loadPrepared(..., vertexBudget, reader)` overload,
  `detachRenderer(Renderer3D&)`, `prepareStrataSourceOffThread(json, file, model)` (static, CPU only).
- New `apps/renderbench/BenchStreaming.h`: recipe `"streaming"` → cells; streamed models are removed
  from the eager `SceneAssets::load`; streamed `geometryScene` is not loaded at init. Draw, exposure
  check (frustum, ignores occlusion: over-counts), G overlay (beacons above doors: grey unloaded,
  amber loading, green resident, red failed; window title with per-hall state and MB; stderr table),
  `report()` → run JSON `streaming`. `AIVERSE_STREAMING=off` = old eager behaviour.
- `apps/renderbench/Bench.h` (hooks only): configure before `additions.load`, update/settle at the
  frame start (inside the GPU frame, before encoding; frame 0 of every view and the walk spawn
  `settle()` = block until resident, so stills/tours/spawn never pop), draw next to the
  geometryScene, shutdown + report. `main.cpp`: forwards events to `streaming.event` (G). WalkHost.h
  is **not** changed.
- `tools/renderbench/museum_showcase.py` (additive, for the coordinator to merge with museum/geometry):
  two hook lines — `split_detail_by_hall(detail)` before `detail.write(...)` in `build()`, and
  `add_streaming(r, with_strata)` before `return r` in `recipe()` — plus a new section
  `# --- streaming` (`STREAM_CELLS`, `hall_bounds`, `_copy_object`, `split_detail_by_hall`,
  `add_streaming`) placed before `tour()`. It moves every `detail` object whose translation lies in a
  hall's box (from `HALLS`, `to_world`, `ROOM_*`) into `detail_<hall>.gltf` (only the materials and
  textures it uses), compacts `detail.gltf` to the atrium leftovers (ramp glass, handrail LED), and
  emits one cell per hall: bounds, portal at the door face (u = ROOM_U0 − 0.35, normal to the atrium),
  prefetch 26 m / unload 34 m / dwell 3 s; the STRATA hall additionally streams the GeometryScene with
  30 / 38 m. If museum/geometry moves props from `arch` to `detail` they stream automatically.
- `demos/museum/run.command`: regenerates a scene.json without a `"streaming"` block (terra/ and
  strata/cooked stay). `demos/museum/README.md`: streaming section, G key.
- Test `tests/ecs_scene_streaming_cells_test.cpp` (CMake list next to the pipeline test).
  Feature manifest `docs/features/scene-streaming-cells.json` (structural gate passes; not ready).

Not streamed: architecture `museum.gltf` including hall props in it (plinths, cubes, pillars, Cornell
box, mirror wall) — it is the collision mesh and the input of baked point shadows, the static light
grid and dynamic GI, all built at start. Point lights: baked into one global grid/atlas at start, so
"hall lights" are not streamed (not applicable without rebuilding the grid).

## Tests really run (Linux VM, g++ 13, Release, `/home/claude/build-streaming`)

- `aiverse_ecs_scene_streaming_cells_test` PASS (validation, prefetch/band/unload with memory freed,
  no thrash at either threshold over 200 frames, dwell, lookahead, portal plane hysteresis, shared
  keys across cells, failure + retry, cancel while preparing).
- Regression: `ecs_scene_resource_pipeline_test`, `ecs_scene_load_coordinator_test`,
  `ecs_scene_runtime_test` PASS.
- `GeometryScene.cpp` object compiled (aiverse_runtime flags, STRATA staging on); `apps/renderbench/main.cpp`
  passes `-fsyntax-only` with the renderbench flags (+ -Wall -Wextra -Wpedantic, no warnings). The -O3
  object was OOM-killed twice (8 parallel agent builds on 2 cores / 8 GB); **aiverse_renderbench was not
  linked or run on Linux** — no captures, no run JSON from this branch yet.
- Generator ran (`python3 tools/renderbench/museum_showcase.py <dir>`): detail_materials (7 objects,
  4 textures), detail_light (5 bulbs), detail_gi (1), detail_glass (6, 2 textures); detail.gltf keeps
  RampGlass + HandrailLed, no textures. `tools/agents/check_feature.py` on the manifest: 0 errors.

## Measured (CPU prepare = what runs on the worker; out-of-tree probe linking libaiverse_models,
Linux VM under load average ~13, 3 runs each)

| Cell | Files | loadModel | prepareModelUpload | est. resident |
|---|---|---|---|---|
| hall-materials | detail_materials.gltf | 72–100 ms | 40–59 ms | ~5.6 MB (4 MB textures) |
| hall-light | detail_light.gltf | 0.2–2.6 ms | 1 ms | ~0.03 MB |
| hall-gi | detail_gi.gltf | 0.3–16 ms | 4–22 ms | ~0.05 MB |
| hall-glass | detail_glass.gltf | 14–28 ms | 14–19 ms | ~2.8 MB |
| hall-strata | strata/{idol,knot,shell}.gltf | 200–435 ms each (~0.8–1.0 s total) | 14–42 ms each (autoLod off) | ~32 MB sources + STRATA sidecars |

Not measured: render-thread publish (GPU upload; for STRATA the cooked hierarchy read + upload inside
`loadPrepared`; Mac earlier measured whole cooked loads at 0.37–0.40 s, part of that now on the
worker) and GPU-fence release latency. The run JSON reports them per event (`prepareMs`, `publishMs`,
`loadMs`) and `maxPublishMs`.

Expected behaviour (policy model on the autopilot route, not a measurement): at the spawn all five
halls are within prefetch → resident after the start `settle()`; in the atrium nothing unloads
(every door is visible from it); entering hall 2 releases hall 4 (above it, behind its door plane);
in hall 1 halls 3 and 5 release; in fly mode, flying out of the oculus above ~40–50 m or behind a
hall releases halls, flying back (or through a wall) loads them.

## Check on Mac (coordinator)

1. Merge the generator section with museum/geometry, regenerate (`run.command` does it when the
   scene has no `"streaming"`), build `aiverse_renderbench`.
2. `./run.command walktest`: run JSON `streaming` — all cells `failures` 0, `exposedFramesWalking`
   0 (or explain each), events: hall-glass `released` on entering hall 2; `loadMs`/`publishMs` of
   every `resident`; `freedBytes` > 0 after a release; `pendingRetired` 0 at exit.
3. `./run.command walk`: walk the whole ramp into every hall — no pop-in at any door, no hitch when
   hall-strata publishes (watch the stderr line `hall-strata resident in … publish … ms`; if publish
   is > ~30 ms it is a visible hitch: raise prefetch for that cell or split the STRATA load).
4. F + G: fly up out of the oculus / behind a hall: beacons go grey, halls' spheres, bulbs and
   sculptures disappear; fly back: amber then green, content appears. Title shows MB per hall.
5. `AIVERSE_STREAMING=off ./run.command stills` vs default stills: identical images (stills settle).
6. Merged-tree Mac quick gate (`run-tests.sh --quick`) incl. the new `ecs_scene_streaming_cells_test`.

## Next steps

- Run the Mac checks above; record captures (fly mode before/after) and the walktest JSON under
  docs/evidence, then set the manifest checks.
- If the STRATA publish hitches: split `GeometryScene` publication over frames (STRATA cooked read
  is already worker-capable via `strata::CookIo`), or prefetch hall-strata earlier.
- Streaming the architecture props would need baked shadows / light grid / dynamic GI that accept
  streamed casters; a skill entry for streaming cells once verified.
