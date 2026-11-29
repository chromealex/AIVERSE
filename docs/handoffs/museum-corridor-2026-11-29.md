# Museum light corridor + Luma Exact — handoff 2026-11-29

Branch `museum/corridor` (from `origin/feature/material-showcase-20261129` 1096032ea; that branch merged in
again before this handoff). Feature manifest `docs/features/luma-exact-moving-lights.json`.
Stage commits: bb556be72 (implementation), 94237fe47 (Exact candidate cap = producer limit 1e9, corridor
levels), 9a16d85e1 (allocation-free cluster rebuild, late compute settle, renderLighting "exact", evidence
images); evidence commits after it. Exact SHAs of the test runs are in `docs/evidence/museum-corridor-*.json`.

## What the user asked and what was built

A long corridor with 1000 moving coloured point lights lighting walls, floor and ceiling, using Luma, coexisting
with the museum's 32-light baked static grid, with no flicker/noise, reproducible in the offline video.

Engine (generic, any game; Luma is the only owner touched):
- `LumaWeaveQuality::Exact` (`"quality":"exact"`): full view resolution (no 1/8–1/16 light buffer, no upsampling),
  every candidate light of the receiver's cluster evaluated (dispatch `samples = 0`, no light importance sampling),
  one shadow ray per `castsShadows` candidate, denoiser passthrough (no spatial blur, no temporal history, so no
  ghosting behind moving lights). Admission: `pixels x worstCandidates <= 1e9`, rejected (never downsampled) above.
  Kernels kept in step: `LumaWeaveVulkanShaders.h` (GLSL direct+GGX share one body, denoise),
  `LumaWeaveFullscreenMetalShader.h`, `LumaWeavePbrMetalShader.h`, `LumaWeaveDenoiseMetalShader.h`.
- Bounded cluster grid: `LumaClusterConfig::bounded` + `lumaFitClusterConfig(registry, cell)` (grid encloses every
  source; packet `cellSize.w = 1`; receivers outside get no light instead of a full-registry scan). Default
  (unbounded) behaviour unchanged. `rebuild()` is now allocation-free (flat counters + stable counting sort):
  3.2 ms -> 0.7 ms for the corridor's 1000 lights on this VM, same lists and order.
- Static-grid composition: `LumaWeavePostProcess::setStaticGridComposition` / LumaHost `"compose":"staticGrid"`:
  the baked grid keeps the scene's point lights, Luma adds only its dynamic sources (disjoint by host contract;
  legacy dynamic lights still conflict). No published source = idle frame (no receiver passes, compute, composite).
- LumaHost: `"region"` (only triangles overlapping the AABB are Luma shadow casters, 8192 cap; animated geometry
  replacement filtered the same way), `"cellSize"`, clusters always fitted; `update(d, settle=false)` lets a host
  defer the wait for the previous Luma compute until it publishes (CPU work in between overlaps the GPU).
- `engine/render/LumaLightChoreography.h`: recipe `"movingLights"` — lanes (wrap with smooth fade at both ends),
  orbits, travelling-wave pulses; every light a pure function of time; keys `(namespace << 32) | index`.
- `LightSystem::addHalo`: glow sprite without light (visible emitters of Luma lights). `RenderLightingSettings`
  accepts quality `exact` (MCP `scene_render_lighting_set`, Studio Lighting panel option "Exact (no noise)").
- renderbench: `movingLights` evaluated at `sceneSeconds` (fixed 1/fps steps with `--video`), scaled by the switch
  `walk.switches[id == movingLights.switch]`, zero while its streaming cell is unloaded, faded 30–38 m away and
  skipped while the region is outside the view frustum (Luma idles). Without Luma (GL) only the glows are drawn.

Museum:
- Corridor behind hall 1 (theta 0, ground floor): doorway 2.4 x 3.0 m in hall 1's back wall (`hall_interior
  back_door`, `exterior_shell back_hole`, reveal + threshold), interior u 22.25..70.25 m (48 m), 4.8 m wide, 4 m
  high, under hall 5's overhanging gallery (its columns at |v| 4.6 stay outside). Landscape flattened under it.
- `museum_rooms/corridor.py`: 6 pairs of stone pillars, guide strips, camera `Corridor-Lights` (index 21, appended),
  `movingLights` (exactly 1000: 4 lanes x 150, 2 ceiling lanes x 80, floor pulse 80, 12 pillar orbits x 12,
  16 shadow-casting heroes) and `luma` (exact, staticGrid, region, cellSize 1).
- Sign "Коридор света · Luma" inside the entrance, switch `corridor` left of the doorway in hall 1,
  streaming cell `hall-corridor` (portal at the doorway), `TOUR_ORDER` has `Corridor-Lights` before `RoofStair`.
- No static light added: still 32 lights, grid 4,057,674 / 4,194,304 texels. `museum_check.py` gained the route
  atrium -> ramp foot -> hall 1 -> corridor end (max step 0.000 m, headroom 3.00 m): RESULT OK.

## Measurements (Linux VM, Vulkan lavapipe, 1920x1080, `--profile full`, 16 frames at fixed 1/30 s)

`tools/renderbench/flicker_d2.py` (d2 = |a-2b+c| per pixel, max over RGB; flicker pixel: d2 > 12 and
d2 > 1.5|c-a|; JSON in `docs/evidence/museum-corridor-20261129/*.flicker.json`):

| Run | flicker pixels (mean / max of 14 triples) | mean d2 |
|---|---|---|
| Corridor, Luma High (before: 120x68 stochastic buffer, 4 samples) | 13.78 % / 16.11 % | 9.97 |
| Corridor, Luma Exact (after) | 1.91 % / 2.28 % | 4.74 |
| Corridor, Luma Exact, glow sprites off | 0.80 % / 1.17 % | 2.83 |
| Static museum camera Hall1-Materials (baseline, same renderer) | 1.45 % / 1.58 % | 3.39 |

Masks (`flicker-mask-*.png`): before, blotches all over every lit surface; after, only the moving glow sprites,
their floor reflections, fast specular spots on the ceiling and pillar edges (motion, not noise). With the sprites
off the corridor flickers less than the static hall baseline.

Cost (no Metal here, so no M-series timing): per frame for 1000 lights CPU 0.06 ms evaluate + 0.04 ms registry
publish + 0.73 ms clusters + 0.09 ms pack (~0.5 MB GPU buffers). Cluster grid 58x14x14, max 43 lights per cell, no
overflow; per corridor receiver 21 candidates (p95 35) and 3.9 shadow-casting candidates on average. At 1080p:
~44 M GGX light evaluations + ~8 M shadow rays against a 356-triangle BVH per frame, plus Luma's two extra receiver
passes over the visible scene. Estimate (not measured): roughly 2–5 ms GPU on an M1-class GPU; must be measured.
Known risk for 60 fps: LumaHost still waits for the previous frame's Luma compute before publishing (now as late
as possible); if CPU + GPU exceed 16.6 ms on the Mac, the next step is fenced multi-buffered source buffers.

## Tests really run (gcc 13, Release, build /home/claude/build-corridor)
- `ctest -R "lumaweave|luma_mobile|lighting_luma_vulkan"`: 6/6 passed; lighting_luma_vulkan cases 0–14 PASS
  (12 Exact GGX, 13 Exact BVH shadow, 14 Exact over an active static grid).
- `tests/render/lighting_luma_host.py` with renderbench: Vulkan `gpu` PASS, GL `legacy` PASS.
- `museum_showcase.py --no-strata` + `museum_check.py`: RESULT OK.
- renderbench museum stills/sequences (Vulkan lavapipe): images in `docs/evidence/museum-corridor-20261129/`;
  GL llvmpipe still (fallback: glows only).
- After merging the base branch: ctest + Vulkan host test + generator/check re-run at f8a0638ca, all pass
  (`docs/evidence/museum-corridor-merged-tests-20261129.*`).
- The sequences were rendered at 94237fe47; the clusters rebuild change after it does not change lists/pixels.

## Not run
Metal / MSL compile (lighting_luma_gpu, renderbench on Mac), Mac quick gate, M-series frame timing, walk mode
(switch toggling, walking through the doorway with Box3D), strata cook (`--no-strata` here), VIVID (its actor
init fails in this VM independently of this branch: "invalid vertex stream"), Studio web build, MCP audit binary.

## Check on the Mac
1. `./run.command stills`: camera-21.png = corridor lit on walls/floor/ceiling, no MSL compile errors in the log,
   `camera-21.json` has `lumaBackend: gpu`, `lumaLastWidth: 1920`, `lumaLastSamples: 0`.
2. Walk: hall 1 -> back doorway -> corridor; switch left of the doorway turns the 1000 lights off/on (fade);
   look for strobing (there should be none) and frame time with the walk overlay.
3. `ctest -R lighting_luma_gpu` (cases 12–14 on Metal).
4. If too slow: lower counts in `museum_rooms/corridor.py`, or `cellSize` 0.75, or fewer shadow heroes.
