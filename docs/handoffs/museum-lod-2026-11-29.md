# Museum LOD gallery (hall 5) — handoff 2026-11-29

Branch `museum/lod` (worktree `/home/claude/wt-lod`), based on `feature/material-showcase-20261129`,
with `origin/museum/geometry` 7a73ba8ec (room hook) and `origin/feature/material-showcase-20261129`
4076e7345 (content streaming, includes museum/geometry 803218358) merged in.

Owner request: «Сделай ещё комнату, где будет видно как работают лоды, автолоды (можно увеличить комнату
со STRATA для этого)». Hall 5 (38 m deep after museum/geometry) is now the LOD gallery.

## What the visitor sees

Behind the three STRATA sculptures (u 5..8) a yellow observation line crosses the floor (u 9.2).
Rows of identical objects on stone plinths stand 2, 5, 10, 20 and 27.8 m beyond it (35 m does not
fit the 38 m hall; `plan_distances` moves the last row to the back wall and the sign shows the real
number). Each row, left of the central aisle: statue without LOD · statue with autoLOD chain ·
statue through STRATA; right: vehicle, foliage clump, architectural capital (autoLOD). Distance
plates at the left wall, a light row line per row, a Russian sign at the left wall, a legend sign at
the right wall. Key **L** in `--walk` toggles the LOD-levels view with an on-screen swatch legend
(lower left): every model is drawn in the colour of the level the renderer selected
(0 green, 1 yellow, 2 orange, 3 red, 4+ magenta, grey = model has no LOD chain), the dither band
shows both colours; STRATA
statues are tinted by the mean coarseness of their selected clusters (0 = finest).

Assets (procedural, closed welded meshes): statue 164,864 triangles, vehicle 93,440, foliage
104,280, capital 171,520. Offline autoLOD with the engine tool (`tools/models/autolod.py` +
`aiverse_lod_simplify`, meshoptimizer), measured on Linux on the generated assets:

| Asset | LOD0 | LOD1 | LOD2 | LOD3 | maxPixels |
|---|---:|---:|---:|---:|---|
| statue | 164,864 | 82,432 | 41,216 | 20,608 | 256 / 128 / 64 |
| vehicle | 93,440 | 46,720 | 23,360 | 11,680 | 256 / 128 / 64 |
| foliage | 104,280 | 52,140 | 26,070 | 13,520 | 162 / 64 / 25 |
| capital | 171,520 | 85,760 | 42,880 | 21,440 | 256 / 128 / 64 |

Without the worker the renderer's runtime autoLOD (same meshoptimizer, `AIVERSE_RUNTIME_AUTOLOD`)
builds chains at load; `statue_nolod.gltf.batching.json {"autoLod": false}` keeps the comparison
statue without LOD. The other assets carry `{"independentShadowLod": true}`: without it the
museum-wide 4096 sun shadow map (`pixels = max(camera, shadow)`) held the 10/20/27.8 m rows at the
same level (measured: statue LOD2 at all three). strata.json now has `"reflections": "main"`:
with the default the frontier was the finest for every copy (164,864 triangles at 2 m and at
27.8 m), because the renderer reports reflections as wanted; hall 5 has no planar water.

Measured (Linux, llvmpipe, 960x540, camera `Hall5-LOD`, triangles of the main camera pass per
object; level = selected LOD, STRATA = mean cluster coarseness):

| Row | no LOD | statue autoLOD | statue STRATA | vehicle | foliage | capital |
|---|---|---|---|---|---|---|
| 2 m | off-screen | 0 / 164,864 | 1.20 / 64,650 | 0 / 93,440 | 0 / 104,280 | off-screen |
| 5 m | 0 / 164,864 | 0 / 164,864 | 2.03 / 41,360 | 0 / 93,440 | 0 / 104,280 | 0->1 fading / 257,280 |
| 10 m | 0 / 164,864 | 1 / 82,432 | 2.88 / 24,812 | 1 / 70,080 (fading) | 1 / 52,140 | 2 / 42,880 |
| 20 m | 0 / 164,864 | 2 / 61,824 (fading) | 3.53 / 17,318 | 2 / 35,040 (fading) | 2 / 26,070 | 3 / 21,440 |
| 27.8 m | 0 / 164,864 | 3 / 20,608 | 5 / 7,892 | 3 / 11,680 | 2 / 26,070 | 3 / 21,440 |

At the Mac's full resolution every row is about one level finer (sizes are in pixels).

## Changes

Engine (generic, shared renderer debug views — no museum code):
- `engine/render/LodDebugPalette.h` (new), `Renderer3D.h/.cpp`: studio debug mode 10
  `kStudioDebugLodLevels`, `Renderer3D::lodDebugColor`; `ModelDraw::debugLodLevel` (external level,
  e.g. STRATA); opt-in per-draw report `setModelLodReportEnabled` / `modelLodReport()`
  (persistentId: visible nodes per level, transitions, chain length, main-camera triangles).
- `Renderer3DModels.cpp`: report accumulation, `ModelItem::lodTintLevel` (outgoing / incoming
  level), tint in `packModelInstance` for mode 10 main view; packets declined while reporting.
- `ModelShaders.h`: GLSL + MSL `STUDIO_DEBUG_VIEW == 10` (after the LOD dither, camera-lit tint).
- `StaticModelCachePolicy.h`: packet equivalence includes `debugLodLevel`.
- `GeometryScene.h/.cpp`: instance `id`; opt-in `setInstanceFrameReportEnabled` /
  `instanceFrames()`; STRATA alias draws get `debugLodLevel = meanCoarseness` in mode 10;
  summaries kept across plan reuse. `StrataDebugView.h/.cpp`: `summarizeSelectionDepth`.
- Editor `SceneWindow.cpp`, Studio native `StudioNatureLayers.h` (modelDebugMode 0..10), Studio web
  `SceneToolbar.tsx`: «LOD levels» model view (Studio/MCP reach it through `modelDebugMode: 10`).

renderbench / museum:
- `apps/renderbench/ModelInstances.h` (new): recipe model `"instances"` (translation, yawDegrees,
  persistentId) for `SceneAssets.h` (eager) and `BenchStreaming.h` (streamed); BenchStreaming
  exposes `residentGeometryScene()` and applies the instance report on publish.
- `apps/renderbench/LodExhibit.h` (new): exhibit data, L toggle, per-camera levels view
  (`levelsCameras`), swatch legend, per-frame `frames[].lodExhibit` rows (stills) and a
  `lodExhibit.timeline` (every 30th frame in walk/tour), report `lodExhibit` (assets, autoLOD reports).
- `Bench.h`: small integration; `WalkHost.h`: one `onKeyDown` hook (2 lines).
- `tools/renderbench/museum_rooms/lod_gallery.py`: the hall content (`build(hall, ctx)`), assets,
  signs, one light (scene total 31/32), cameras `Hall5-LOD` and `Hall5-LOD-levels`, offline step
  `lod_gallery.py autolod <scene> --worker <aiverse_lod_simplify>`.
- `museum_showcase.py`: STRATA copies from room data (`strataInstances`) into strata.json; room
  `streamModelIds` join their hall's streaming cell; `hall_bounds` uses the real hall depth
  (hall 5 cell now 11.05..49.4 m, so the gallery streams with hall 5 instead of loading eagerly).
- `demos/museum/run.command`: configure `-DAIVERSE_BUILD_AUTOLOD=ON`, build `aiverse_lod_simplify`,
  run the autoLOD step; top-up STRATA cook for the gallery statue when an older cook exists
  (`strata/cooked/.lod-gallery` stamp).
- Docs/skill: `docs/autolod.md`, `docs/strata.md`, `skills/visuals/aiverse-autolod/SKILL.md`;
  manifest `docs/features/lod-levels-debug-view.json`.
- Tests: `tests/render/ModelLodTransition.cpp` (palette), `tests/render/strata_debug_view.cpp`
  (`summarizeSelectionDepth`), `tools/renderbench/test_lod_gallery.py`.

## Commits

- fc3d49664 — LOD-levels view, per-draw report, exhibit (stage 1)
- f4933f1f8 — merge material-showcase (streaming); gallery as streamed instanced models
- b47deb482 — shadow-independent camera LOD, STRATA main-camera frontier, grey = no LOD chain,
  Russian decimal comma, Linux evidence
- (this handoff commit follows)

## Tests really run (Linux x86_64, GCC, Release, build tree /home/claude/build-lod,
`-DAIVERSE_BUILD_RENDERBENCH=ON -DAIVERSE_ENABLE_PHYSICS=ON -DAIVERSE_BUILD_AUTOLOD=ON`)

- `ctest -R '^(model_lod_transition|strata_debug_view|auto_lod_runtime)$'`: 3/3 passed (at fc3d49664).
- `aiverse_model_visibility_test`: exit 0.
- `AUTOLOD_WORKER=… python3 tools/models/test_autolod.py`: 17 tests OK.
- `AUTOLOD_WORKER=… python3 -m unittest test_lod_gallery`: 3 tests OK (incl. the real worker).
- Generator: full museum generated (31 lights, 17 cameras, 8 STRATA instances), autoLOD step on it;
  scene.json hall-strata cell lists the five `lod-*` models.
- `-fsyntax-only` of Renderer3D.cpp, Renderer3DModels.cpp, GeometryScene.cpp, StrataDebugView.cpp
  and renderbench main.cpp: no errors.
- `aiverse_renderbench` built at f4933f1f8 + the b47deb482 changes (binary's configure-time label
  says v3.1.0-32-gf4933f1f8), `ctest` of the three tests rebuilt and passed again (3/3).
- `xvfb-run aiverse_renderbench --scene scene-lodtest.json --profile baseline --camera 0|1 --warmup 30
  --samples 2 --capture …` on a reduced copy of the generated museum (960x540; only the two gallery
  cameras; no dynamic GI, volumetrics or point-shadow bake; strata.json with the five gallery
  statues, uncooked): both `complete: true`, device `GLES3 llvmpipe (Mesa 25.2.8)`; hall 5 cell
  streamed in (`hall-strata resident in 9348.9 ms … 70.03 MB`, first run). Captures and trimmed
  JSON: `docs/evidence/museum-lod-20261129/linux-llvmpipe-camera{0,1}.{png,json}` — looked at:
  rows, plinths, signs, row lines; levels view green/yellow/orange/red/magenta by distance, the
  no-LOD statue and architecture grey, swatch legend lower left.

## Not run

- Merged-tree Mac quick gate, Metal shaders of mode 10 (MSL compiled only on Mac), Vulkan/GLES
  shader compile (`tests/render/check_model_lod_shaders.py` needs glslangValidator; not installed).
- Editor (`AIVERSE_BUILD_EDITOR` OFF here) and Studio web build/type check.
- Interactive walk with key L (the key path is code-reviewed only), full-profile/Metal look,
  STRATA cook of the gallery statue, the full museum with all STRATA sculptures on this machine.

## What to check on Mac

1. `./run.command` (regenerates: museum_rooms changed). Log shows `lod_gallery: autoLOD chains ->
   lod/statue.lod.gltf, …` and, with an existing cook, `adding the LOD gallery statue to the cook`.
2. Stills `Hall5-LOD` and `Hall5-LOD-levels` (the second in LOD colours). Check: rows readable,
   statues stand on plinths, signs face the visitor (left wall sign, right wall legend, distance
   plates facing the entrance), the far row is lit by the gallery light.
3. Run JSON `frames[].lodExhibit`: per object `level`, `levels`, `transition`, `triangles`; STRATA
   rows `level` (mean coarseness), `clusters`, `triangles`. `statue-nolod-*` must stay level 0 at
   164,864 triangles; autoLOD objects must coarsen with distance.
4. `--walk`: enter hall 5, press L (levels view + swatch legend lower left), walk towards a row and
   watch the colour change through the dither band (both colours mixed), press L again to return.
   Streaming: the gallery must not load until hall 5's cell is near (G beacons).
5. Studio/editor: Scene view «LOD levels» on any map with LOD chains.

## Limits

- Exhibit objects are not in the static point-shadow bake or walk collision (plinths are).
- The levels view tints only the model shader; terrain/foliage/water shaders keep shading.
- STRATA tint is per instance (mean cluster coarseness); per-cluster colours stay in StrataDebugView.
- 35 m row: the hall allows 27.8 m from the observation line (37 m from the door).
