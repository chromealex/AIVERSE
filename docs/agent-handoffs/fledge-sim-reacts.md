# Fledge: what people do with news, flames and layers of gas, shots without physics, marks on the ground, bodies on snow

Area sim of the move to Fledge, 2026-12-29.

## Done

- `society.fdg`: triggers of SOCIETY. `aether.fdg`: flames of PHYSIS take oxygen and give smoke; gases rise and sink by gravity and warmth.
- `local_pull.fdg`: the pull of a place for grains and soft bodies. `homing_shots.fdg`: shots without physics, bounces of things that roll.
- `area_marks.fdg`: triangles of a telegraph on the ground. `snow_loads.fdg`: loads of bodies on snow out of the points of the solver.
- C++ sides: `engine/world/ProcessReactions.h`, `engine/world/SnowBoxLoads.h`, `engine/mechanics/fledge/KinematicShots.cpp`.
- Mended: a magnet whose reach or force is not a number was taken as sound in float mode (`tests/physics/polaris.cpp` found it).
- Mended: the tests `planet_pieces`, `crowd_sites` and `trails` did not link, they need the planets of `nemi_game`.

## Checked

- Old and new C++ side by side, 8 groups: 9200 random cases of each in fixed point and in float, equal bit for bit.
- Bodies on snow also with the solver itself: 40 scenes of 12 bodies, 2400 steps, 58227 loads, equal in both modes; `tests/physis_snow_box3d_test.cpp` passes.
- `tests/physics/polaris.cpp` passes. `tests/fledge/reacts.cpp` keeps digests of the old code. Times: `docs/fledge/sim.md`.

## Not run

The whole engine, the whole test suite, macOS, iOS, Android, Windows, WebAssembly.

## Next

- The same check for all parts of this area: what is not a number has to be refused where the old code refused it.
- The parts of PHYSIS and of forests of planets that still call no Fledge.
