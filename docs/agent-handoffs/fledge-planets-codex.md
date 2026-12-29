# Handoff to Codex: planets, land, shores, liquids, sprites and planet caves of the view in Fledge

Written 2026-12-29. For whoever goes on with this part of the port to Fledge. The rules of the port are in `docs/fledge-in-engine.md`, the parts of the view
in `docs/fledge/view.md`.

## State

Nothing of this part has landed on the shared branch `claude/project-thread-85kgdi`, except this file. The unfinished code is on branch
`claude/project-thread-fwo2q4` (based on 961c51faf of the shared branch), all of it in `engine/fledge/`:

| File | Port of | State |
|---|---|---|
| `planet_shown.fdg` | `engine/view/game/GamePlanet.{h,cpp}`, `GamePlanetCamera.h`, the frame of `engine/render/CameraSphereOrbit.h` | written, own test passes |
| `surface_horizon.fdg` | `engine/view/Horizon.h` | written, own test passes |
| `view_host.fdg` | nothing: what these parts need from the renderer (camera, light, quality, lists of draws as closures, `bind_lit`, baked light, shadows in corners) | written, own test passes |
| `planet_draw.fdg` | `engine/view/game/GamePlanetRender.{h,cpp}` | half done, see below |
| `tests/fledge/modules/planet_draw_test.fdg` | | passes on `pretended_gpu.fdg`: one planet is set, drawn, changed and stopped |

**None of it was compared with the old C++ yet.** It is therefore in no list of `docs/fledge/view.md`, and `tools/fledge/progress.py` does not count it. The
engine was not built with it, and generated files were not made again.

The branch also renames `drawn_model.times` to `drawn_model.joined` (12 files). `game/num.fdg` calls `real.times`, and the compiler took the function of
`drawn_model.fdg` for it as soon as one module used both. Without the rename `planet_draw.fdg` does not compile.

## Missing in `planet_draw.fdg`

- `bindFineSnowMesh`: exact ground under snow. `Leaf`, `Planets.snowy` and `snow_waits` and the draws are there, but nothing makes leaves. It needs
  `PlanetSnowFineMeshSet.h` and `PlanetSnowRegionMesh.h` of `engine/world`, for which no Fledge was found (`planet_snow*.fdg` is the simulation).
- Holes for caves: `selectCaveSurfaceSlots`, `caveSurfaceLeafKeys`, `captureCaveSurfaceSlots`, `installCaveSurfaceCut`, `installCaveBodyCut`,
  `clearCave*`. The fields (`cut*`, `above_cut`, `region`, `cut_epoch`, `cut_mark`) and the draws are there. Start from `cave_planet.fdg` and `cave_body.fdg`.
- The line about counts every 60 pictures with `NEMI_TERRAIN_STATS`, and the counting of memory (only the lists `buffers` and `textures` exist).
- Different from the old code on purpose: balls for stars and far planets go to `host.meshes` before the ground is queued. The old code queued them after
  the sky. Compare the order when the lists are joined to the renderer. Points go to the card through `point_words`, a copy that can be made faster later.

## How to compare with the old code

1. `tools/fledge/object.sh OUT.o engine` compiles the generated C for the old C++ side (`NEMI_FLEDGE_OPT=-O1` is enough).
2. Old side: `GamePlanet.cpp`, `engine/view/fledge/ViewPlanet.cpp`, `GamePlanetRender.cpp` with a small stand-in for `Renderer3D` and `TextureCache` that keeps the
   queued functions and makes one marked call for `bindLitFrame`.
3. New side: a trial module with an exported function, built with `fledge build --release --lib static trial.fdg -o libtrial.a --emit-c trial.c`, whose `Host` does
   the same marked calls.
4. Both play the same random worlds and steps on `tests/fledge/trace_device.h`, the new one through `engine/compute/fledge/DeviceDoor.h`. Compare hash and number of calls;
   `NEMI_TRACE=1` prints every call. For `planet_shown.fdg` compare heights, normals, hits, centres, the camera and the blur of fog as numbers.
5. Module tests: `FLEDGE=... python3 tools/fledge/module_tests.py planet_draw`, and `fledge test planet_shown.fdg` in `engine/fledge`.

## Left, in this order

1. Compare the files above, finish `planet_draw.fdg`, add them to `docs/fledge/view.md` under "Ready, waits for its callers", land with `tools/fledge/land.sh`.
2. `GamePlanetView.cpp` (808 lines), `GamePlanetFlora`, `GamePlanetGroundFx`. `GameView` itself is not in this part. `planet_plants.fdg`, `view_marks.fdg`,
   `view_orb_marks.fdg` and `view_ways.fdg` have much of it.
3. Land: `GameTerrainRender` (2384), `GameTerrain`, `GameTerrainDetail`, `GameTerrainDetailMesh`, `GameTerrainSurface.h`, `GameTerrainProgram.h`,
   `GameTerrainSamplerBudget.h`, `DeformationMesh`, `GamePaintLayers`. On `terrain_look.fdg`, `view_ground*.fdg`, `view_cells.fdg`, `paint_field.fdg`.
4. `GameShoreView`, `GameLiquids`, `GameSprites`, `Game2DView.h`. On `view_shores.fdg`, `view_shore_mesh.fdg`, `liquid*.fdg`, `sprite_*.fdg`.
5. `engine/view/game/caverns/*` (13 headers, about 3300 lines), last: it needs the renderer of planets, solid bodies and light from walls.

Nobody has begun 2 to 5.
