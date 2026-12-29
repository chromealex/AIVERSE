# Box3D in Fledge: everything for whoever goes on

State 2026-12-29, 18:35 UTC. Box3D (C, MIT, Erin Catto) is rewritten in Fledge as the package `packages/box3d` of `chromealex/fledge`. It gives the same bits as
the C library. The engine does not call it yet; `third_party/box3d` is untouched and stays until its last caller has moved. Stages before this one:
`fledge-box3d-translation.md`, `-scenes.md`, `-recordings.md`, `-package.md`.

## The three pull requests of chromealex/fledge

| | Branch | What |
| --- | --- | --- |
| 145 | `claude/reflect-vectors` | `reflect`, JSON and drawn test values of structs with vectors and matrices |
| 148 | `claude/generic-vector-copies` | the interpreter shared vectors in generic functions in place of copying them |
| 149 | `claude/box3d-package` (`2ea4be42`) | the package; holds the commits of 145 and 148; `tests/algorithms.sh` checks files on all cores |

All three are open against `main`. At this moment their checks wait for machines: 145 has one done, one running and 13 queued; 148 and 149 have not begun.

When the checks end:

1. Green: merge by squash, 145, 148, then 149. The owner allowed merging our own pull requests there without asking. After the first two, 149 may
   conflict with `main`: merge `main` into its branch, keep the side of 149, wait for the checks again. No force push.
2. Red: look for the cause and mend it; never skip or weaken a test. Known from here: without `libgmp` `tests/public.sh` fails (pidigits), without the address
   sanitizer `fuzz.sh`, `image_fuzz.sh` and `memory.sh` fail: this is the machine, not the change.
3. Then raise the Fledge commit of the engine (`engine/fledge/generated/VERSION`, the locks in `engine/fledge`, see `docs/fledge-in-engine.md`) to one with all three.
   The engine uses `daf7494932` of `claude/engine-next` now, so these three have to get into that branch or into what replaces it.

Checked here on Linux: the tests of the package (15) with the JIT, `--interpret` and `--release`; `fmt --check` and `lint`; `tests/algorithms.sh` before the last
small commit. Of the suite of Fledge on the branch of 149, part `language` was still running and had failed only for `libgmp`; part `graphics` was not run.
macOS and Windows were never run: the checks of the pull request do that.

## Compare with the C version

`tools/fledge/box3d`, its README has the commands: `build.sh`, `fuzz.sh`, `seeds.sh`; `trace.sh` finds the first different value inside a step. Run last at `2ea4be42`: 24
kinds of functions with 2000 cases, 29 scenes with random calls for 120 steps, 29 recordings, 29 against SSE, all equal. The scenes can be edited in one file and
the C program is made from it.

## What is left

1. Join the engine to it. `names.txt` there gives the Fledge call for every C function that the engine calls, `engine-calls.txt` the files that call.
   The thread of physics and animation has written Scene, World and what stands on them over the package (branch `claude/project-thread-5t7520`); it waits for
   `generated/VERSION`. See its own handoff. Without callers in Fledge remain `PolarisBox3D.h`, `PhysisBox3D.h`, `PhysisSnowBox3D.h`, `LiquaBox3D.h`,
   `DestructionDebris.h`, unless a newer handoff says that they have moved.
2. Remove `third_party/box3d` and its CMake when nothing calls it. Keep the licence and the author: they are in the package.
3. Speed, at the end of the port: 6.0.0 must not be slower than with the C library. 600 steps, seconds, C scalar / C with SSE / Fledge:
   0.027 / 0.013 / 0.069; 0.037 / 0.019 / 0.104; 0.304 / 0.176 / 0.417. Not tried yet: four contacts at once as the C code does with SSE (module `lanes` has the
   types), several threads (the graph colours are there, the step runs them one after another), fewer bound checks and copies. Memory was not measured.
   After every change the comparison above must stay equal.

## Traps

- `f32` sums stay `f32` only when every part is; annotate `let` of a `? :`. Never let the C side be built with joined multiply and add.
- Always run tests with `--interpret` too: that is how the fault of 148 was found.
- A world is an object that its owner holds, there is no list of worlds: every call takes it first. A null pointer check of C has no counterpart. One such check
  had become "count is not 0" in `shape_get_mesh_guard_proxy`; mended, with a test.
- The C library does not record `b3Shape_EnableMeshPairs`, so its own replays drift; ours has one more operation, `ShapeEnableMeshPairs`.
- `snapshots.save_world` and `load_world` do what `World.cpp` did with a recording. The bytes are other ones: old saves with a Box3D world inside cannot be read.
- Scene 24 (wheels) with some seeds becomes "not a number" in the C library itself; it is compared up to there.

The program that made the first translation (Python, reads the syntax tree of clang) is finished with and not part of the shared branch. It lies, for
the record, in `tools/fledge/box3d/translator` of the branch `claude/project-thread-qehr4v`; the package is edited by hand now.
