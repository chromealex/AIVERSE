# Handoff: what stands around SHATTER in Fledge

2026-12-29, branch `claude/project-thread-5t7520`, lands in `claude/project-thread-85kgdi`. The systems (`shatter_world.fdg`, `fracture.fdg`) and the rules were Fledge before.

## Done

- `wreck.fdg`: files of things that break, read and written; put into a world all or not at all; the settings of a world; a look at a file and a trial with shots for tools.
- `wreck_shards.fdg`: the pieces of a split as solids for the eye, and where a falling body has brought them. Solids of a model come through `authored`.
- `wreck_view.fdg`: hits as the numbers of a command, and what a server shows its clients, whole or only what is new, as bytes.
- `wreck_links.fdg`: news of PHYSIS become hits, a building of boxes (`structures.fdg`) becomes a thing that breaks, its harm becomes a blast.
- `wreck_gpu.fdg`: rubble, blasts, loads, bending and splits by the kernels of `engine/compute/shaders`.
- `wreck_trial.fdg`: runs by chance for the tests.
- No new functions for C++. The files of `engine/destruction` wait for their callers. A command keeps its kind, target and point; `wreck_view.obey` takes them as they are, so a game
  registers its own handler (there is no `registerDamageCommands`: it was one line over `Simulation`).

## Checked

- Against the old C++, 1,600 runs in whole numbers and 1,200 in floating point numbers, all with the same sums: 400 files each (half of them damaged by one letter, with the text of the
  fault, settings and trials of up to 40 ticks), 400 worlds under commands for 25 ticks with views, differences, bytes, damaged and cut bytes and solids, 400 buildings with
  harm and news of nature for 8 ticks; and 400 runs on a device that writes down every call and refuses some.
- `wreck_trial.fdg` keeps the sums of the old code for 60 runs in both kinds of numbers. `fledge fmt` ran.
- Not compared: the checksum of a trial (see docs/fledge/sim.md, known differences).

## Not run

A real GPU, `nemi_tests`, `examples/destruction`, speed, wasm, macOS and Windows.

## Next

`engine/destruction/DestructionDebris.h` is the bridge to Box3D. It waits for the package `box3d` of Fledge in the compiler version of `engine/fledge/generated/VERSION`; the new names of its calls
are settled.
