# fledge-clients, stage 22: the last web demos with pictures of their own

Owner: engine. Branch `claude/project-thread-y0t1j4`, goes into `claude/project-thread-85kgdi`, target `6.0.0`.

- `nemi_demos_fdg` got `plate.fdg` (sprite-grid: painted picture, recipe, sheet, rim, mesh of lines), `plants.fdg` (ecology, grown-trees) and
  `xr_room.fdg` (xr-room: scripted hands, rays, camera and depth pictures, panel texts); `meshes.fdg` got a flat ring.
- `demos/anatomy-fps-spas/EmbeddedAnatomyPresets.h`: 650 lines of copied JSON are gone. `Presets.cmake` embeds the files of
  `examples/libraries/mechanics/anatomy` and the style `industrial-steel` when CMake runs. The embedded style was an older, smaller copy, so the
  arena without files beside the program now looks as the one with files.

Results (Linux container, x64), old and new programs side by side with the same engine: see "The small web demos" in `docs/fledge/clients.md`.
`fledge_small_demos` passes with GCC and Clang, `library_anatomy_damage` passes, `nemi_demo_anatomy_fps_spas` builds and draws frames.

Found by comparing: the lines on the plate took normals of length one instead of the sums of the triangles, so they were up to 11 mm off, and
the sheet was made 1.7 times slower than before. Both are fixed.

NOT RUN: the web builds of the demos (no Emscripten in the container), `nemi_tests` as a whole, MSVC and MinGW, macOS.

Next: `apps/city` (bots and reports of the server), reports of `apps/headless` and `apps/place`.
