# fledge-view, stage 8: volumes of effects

Owner: view, fx, ui. Branch `claude/project-thread-fwc56w`, into the port branch, target `6.0.0`.

- `engine/fledge/records.fdg` reads, writes and checks rows of C++ by tables of text; `volume_records.fdg` has the tables of gas, fields, particles
  with a volume. `effect_branches.fdg` takes the branches out of a graph, `field_presets.fdg` makes the presets.
- `engine/fledge/gas_box.fdg` is the gas on the processor. `GasGrid` only holds its arrays.
- C++ side: `engine/fx/EffectVolumes.cpp`, `engine/fx/GasGrid.cpp`. Structs that Fledge reads in place have only fields of 4 bytes.
- `fx_graph_edit`: newFunctional, addFunctional, addParticleBranch and replaceFunctionalProperties are actions of `fledge::editGraph`.
- `engine/fledge/flames.fdg` is a symbolic link to the shader module. Its shaders did not change but for `float(1.0)` in place of `1.0`.

Differences and measurements: docs/fledge/view.md.

Next: the fields themselves (`SpectraFunctionalVolume.h` and what packs, batches and schedules them) over the same `flames.fdg`; then fields of
distances (`SpectraSdf*`, `SpectraStaticSdfVolume.h`, `SpectraParticleVolumeTexture.h`).
