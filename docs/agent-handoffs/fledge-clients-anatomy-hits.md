# fledge-clients, stage 29: what a hit does, rules and the screen of the demo anatomy-fps-spas

Owner: engine. Branch `claude/project-thread-y0t1j4`, goes into `claude/project-thread-85kgdi`, target `6.0.0`.

- New in the library `nemi_anatomy_fdg`: `hurt` (limping, falling, how much comes off and how fast, words for how it goes), `rules` (presets,
  free places, sounds of a knock, how things break, names of zones that were hit), `frames` (matrices of drops, sparks and marks, the plane of
  the cutter), `screen` (all lists of names, lines of the panel, marks in the middle). `spatter` has scraps and stains on walls, `cuts` the zones of
  joints by their names.
- The headers of the demo hand over numbers and draw what comes back. `armoryWeaponLabel` is gone, names are asked with `called::nameOf`.

Results (Linux container, x64):

- Old code against new with the same chance input: 12 291 449 numbers and 403 905 texts, lists and marks of the screen, no difference, the state of
  the random stream included.
- `fledge_anatomy` passes, with sums and texts over the new parts; the tests in Fledge pass (30).
- 480 drops and sparks of a frame: 8.3 microseconds, before 10.1.
- Six scripted scenarios (`--smoke-scenario`) of the old and the new program, linked with the same engine: the same results,
  frames equal to the pixel in two, 1, 3 and 24 pixels differ in three. In `spider-locomotion` 77 pixels at the edges of the falling legs differ
  by more than 4 of 255. The camera looks at a place of the moving body there, so the last digits of the body move edges that lie on each other.

Seen, not changed: "body.forearm.L" and "body.forearm.R" of the body without a model file belong to the head, as "forearm" has "ear" in it.

NOT RUN: `nemi_tests` as a whole, a real GPU, VIVID actors in the demo (their files are not in the repository), the web build (no Emscripten in the
container), MSVC and MinGW, macOS.

Next: `examples/spectrafx`.
