# fledge-view, stage 9: fields of fire and smoke

Owner: view, fx, ui. Branch `claude/project-thread-fwc56w`, into the port branch, target `6.0.0`.

- Shared with the shaders: `engine/compute/shaders/flames.fdg`, `flame_rays.fdg` (links in `engine/fledge/`). `volume_view.fdg` uses `flame_rays`.
- `engine/fledge/`: `flame_rows.fdg` packs a definition, `flame_field.fdg` samples and marches, `flame_batch.fdg` has cells, batches and tiles,
  `ray_plans.fdg`, `flame_quality.fdg`, `flame_scene.fdg`. The rows are the same that the GPU gets.
- C++ shell: `engine/fx/EffectFlames.cpp`; 13 headers `SpectraFunctional*.h` are gone, the other four hold only structs and declarations.
- A `Field` keeps the rows of the last time it was asked for. Threads may share it if one call for that time came first.
- `records.fdg`: limits of a table are whole numbers now, so all kinds of words are compared alike and the compiler takes several at once.
- Checks of single shapes went from `tests/spectrafx_functional_volume_test.cpp` into `flame_field.fdg` and `ray_plans.fdg`.

Differences and measurements: docs/fledge/view.md. Not run: Metal, a phone.

Next: fields of distances (`SpectraSdf*`, `SpectraStaticSdfVolume.h`, `SpectraParticleVolumeTexture.h`).
