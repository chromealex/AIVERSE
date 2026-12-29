# fledge-view, stage 61: the owner of the effects of particles

Owner: view, fx, ui. Branch `claude/project-thread-fwc56w`, into the port branch, target `6.0.0`.

- `engine/fledge/effects.fdg`: the effects of a view as `ParticleSystem` has them, for a view in Fledge: names, files, pictures, meshes, qualities, plays, a frame.
- `engine/fledge/fx_files.fdg`: a file of an effect with its programs, graphs of shaders and volumes of distances, back to JSON, and how long an effect lasts.
- `engine/fledge/rooms.fdg` with `gpu.c`: an object with a memory of its own that belongs to code in Fledge; docs/fledge-in-engine.md, "Objects with state".
- Nothing calls them yet. `ParticleSystem.*`, `EffectFile.*`, `FxEffect.cpp` go with `GameView`, Studio and the tests; they stand in `docs/fledge/view.md`
  under "Ready, waits for its callers". The numbers of `FxEffect.h` (`sampleKeys`, colours) are in `fx_table.fdg` and `fx_read.fdg`.

Checked here: 1.8 million random steps and 6,000 random files against the C++, no difference but the two that docs/fledge/view.md names; memory; own tests.
Not run at this commit: the full build and its tests, real graphics cards, `retire` of what a device still uses, drawing for the display in the comparison.

Next: the common world of graphs (`SpectraBatchWorld.cpp`), then the scene (`SpectraFxSceneHost.h`) with its emitters and volumes.
