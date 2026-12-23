# Client: relief picking, camera drag, GL detail terrain, first paint of a canvas, bodies of the last match, camera permission (2026-12-22)

Six faults found while a data project (flat map with relief, sprites, `view.paint_layer`) ran on 5.0.0. Bug fixes only: no new API,
data key, tool or panel. Manifest: `docs/features/client-relief-and-gl-fixes.json`. Base: `5.1.0`.

| Fault | Cause | Fix |
|---|---|---|
| A tap on a plateau picks a point behind the tapped one | `groundAt` meets the plane y = 0 | the ray is marched to the drawn ground (`GameView::heightAt`), at most about 2,050 steps, 16 bisections; flat maps return early |
| The view rises and falls while a drag crosses cliffs | the drag used the picked ground for both of its ends | `panPointAt`: the plane at the height of the camera target. Planets unchanged |
| A map with a detail surface is drawn grey on GL33 / GLES3 / WebGL2 | the detail maps are bound to units 16 and 17, the backends bind 0..15 | on GL they take units 14 and 4 (cliff normal map and cell splat map); the terrain then stays below the normal-map tier |
| The first brush strokes of a canvas can be missing for good in a browser | with KHR_parallel_shader_compile the bind is skipped while the program links, and strokes are dropped after one flush | `requireLinkedPrograms` on the passes of `RenderTexture::flushChecked` and `blit` |
| Death clips and corpses of the last match play at the start of the next one | the 2D view keeps its list of seen objects across matches | `GameView::forgetSprites()` when a local or a network match starts |
| An Android / iOS / macOS build asks for the phone's camera | `game.json` `camera` is both the view block and the capture switch; any object counted as "on" | an object is "on" with `"enabled": true` or with a `cameraReason`; test in `tests/tests_services_build.inc` |

The shader's `main` is split into a second string literal: the fragment source passed MSVC's 16,380 byte limit.

GPU twin: exempt. Picking is one ray per input event, the rest is rendering.

## Verification

Cloud container, Linux x86_64, gcc 13, Ninja, Release, GLES3 on llvmpipe. Base 9c56b836b5 (`5.1.0`).

- Built: `aiverse_client`, `aiverse_headless`, `aiverse_tests` and the test programs below.
- PASSED, 14 of 14 `ctest` tests: `aiverse_tests` (with the new check of the camera permission), `aiverse_deferred_loading_tests`,
  `camera_client_adapter`, `camera_terrain_prepared_api`, `camera_sprite_vfx_prepared_api`, `view_genre_independent`, `terrain_vulkan_glsl`,
  `terrain_webgl_glsl_reserved`, `engine_layers`, `genre_free_engine`, `genre_registry`, `ecs_strict_gate`, `ecs_only_engine`,
  `msvc_string_limits`.
- Detail terrain, before and after on this base: the same frame of a data project with `terrain.style: "smooth"` is grey without the three
  terrain files of this change and textured with them.
- Picking, drag, the bodies of the last match: the same code has run in a fork on 4.0.0 and 5.0.0 with that project; not measured again
  on this base.
- Lost brush strokes: found by reading the code, NOT reproduced on a GPU with parallel shader compilation.
- NOT RUN: `./run-tests.sh`, the Mac quick gate, Metal, D3D, Vulkan on screen, Android, iOS, a web build of this base.

## Next step

Run the Mac quick gate on the merged tree, then integrate into the version branch. A regression test for picking on relief is still missing.
