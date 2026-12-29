# fledge-clients, stage 30: pictures and measurements of fire and smoke

Owner: engine. Branch `claude/project-thread-y0t1j4`, goes into `claude/project-thread-85kgdi`, target `6.0.0`.

- `examples/spectrafx/flame_pictures.fdg` takes the place of thirteen programs `functional_*.cpp`. It calls `flame_rows`, `flame_field`,
  `flame_batch`, `flame_scene`, `flame_quality`, `ray_plans` and the presets of the engine directly, without C++ between them.
- `tools/fledge/run.py` starts such a program with the modules of `engine/fledge` beside it, or builds it with `--release`.
- `functional_fire.h` is used by tests only and lies in `tests/spectrafx_functional_fire.h` now. `native_ecs_attachments.h` is still C++.

Results (Linux container, x64), old programs against the new one:

- 22 pictures (four settings of the preview, three ways of the batch, tiles, cells, two cameras of the scene, six presets, a graph): every byte the same.
- 12 documents of the presets, as asset and as graph: the same bytes. The table of the scene has the same fires, written "12.0" instead of "12".
- The errors of all ways to take steps, the sums of the noise and the trace of times are the same numbers.
- `nemi_spectrafx_functional_volume_test` passes with the moved header.

NOT RUN: macOS, Windows.

Next: `examples/world`.
