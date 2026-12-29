# Box3D in Fledge, stage 4: the package is ready for the Fledge repository

`packages/box3d`, branch `claude/box3d-package`, commit `b5d5d0c8`, pull request 149 of chromealex/fledge. It holds the pull requests 145 and 148, which mend the
compiler and can go in before it. Their checks were still waiting for machines when this was written. Merge when they are green. Nothing in the engine calls
the package yet, `third_party/box3d` is untouched. Branch here: `claude/project-thread-qehr4v`, lands in `claude/project-thread-85kgdi`.

Done in this stage:

- Tests inside the package: a pile on a box, on a mesh, on a height field, a chain of eight kinds of joints (the hashes come from the C library, scalar and SSE
  give the same), a ray, saving and loading, a recording with its player, cut data, and small tests of the base modules. All files pass `fmt --check`, `lint` and
  `test` in three modes (JIT, `--interpret`, `--release`); the package installs from a folder of a git repository. Linux only.
- Debug drawing was compared with C for the first time: 29 scenes with other wishes at every step, 319 runs. Four faults mended: three texts printed their
  braces in place of the numbers, and the features of contacts were not in base 16. One run differs on purpose: where the C code turns a too large ratio
  into an int, the colour of a sleep speed is blue by accident; here it is red.
- Fledge fault 1, pull request 145: `reflect`, JSON and drawn test values of structs with vectors.
- Fledge fault 2, pull request 148: in generic functions vectors were shared in place of copied with `--interpret`; meshes came out empty. Compiled code was right.
- `tests/algorithms.sh` of Fledge checks the files of all packages on all cores: 100 seconds on four cores.
- Run again with the last sources: 24 kinds of functions with 2000 cases, 87 runs with random calls, 58 recordings, 29 runs of drawing against SSE, 29 runs without
  callbacks. All equal but one of the scene of wheels, where the positions stop being numbers.

For those who move the callers (`engine/physics/Scene`, `World`, `PolarisBox3D`, `PhysisBox3D`, `DestructionDebris.h`):

- Names and signatures: project file `fledge-box3d/names.txt`, the README of the package. `use box3d/worlds` and so on.
- The Fledge commit in `generated/VERSION` must have pull requests 145, 148 and 149.
- `World.cpp` saves through `b3World_StartRecording` and restores through `b3CreatePlayer`. In Fledge `snapshots.save_world` and `load_world` do this without a
  recording. The bytes are not those of the C library, so old saves of a game with a Box3D world inside cannot be read by the new code.

Not done: speed (1.4 to 3 times slower than scalar C, up to 5.5 times than SSE), more than one thread, memory was not measured, macOS and Windows wait for the checks of
the Fledge repository. `third_party/box3d` goes when its last caller has moved.
