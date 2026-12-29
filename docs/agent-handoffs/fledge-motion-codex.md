# Physics, animation, networks: handoff to Codex, 29 December 2026

Begin with `fledge-port-for-codex-2026-12-29.md` (rules of the owner, how to build and land). This file is about one area: `engine/physics`, `engine/animation`, CPU animation of `engine/render`,
`engine/neural`, `engine/roads`, `engine/spatial`, `engine/cloth`, `engine/destruction`, `libraries/modeling`, and the fields and the journal of `engine/physis`.

## Done, in the shared branch

`engine/animation`, `neural`, `roads`, `cloth`, `spatial` (but the sphere files of the world area) and the animation of `engine/render` are written whole; `engine/destruction` but for one header.
Most of it waits for its callers: docs/fledge/sim.md, "Ready, waits for its callers". Handoffs: `fledge-sim-` with motion-files, body-scenes, body-rules, model-shapes, figures, neural-sessions,
capture-takes, cloth, wrecks, poses, stage, level-boxes.

## Half done, on branch `claude/project-thread-5t7520`

It is the shared branch and two commits more. Neither is in the shared branch.

1. **Rigid bodies, whole, waits only for the compiler.** `rigid_scene`, `rigid_step`, `rigid_rays`, `rigid_files`, `rigid_world`, `rigid_forces`, `rigid_trial.fdg`, the line `box3d` in
   `engine/fledge/fledge.toml` and the lock, the lines in docs/fledge/sim.md, the handoff `fledge-sim-rigid-scenes.md` there. Equal to the old C++ to the bit in 13,200 random cases.
2. **Fields of PHYSIS that change while a game runs, begun.** `field_changes.fdg`: written and accepted by the compiler, **never run**. No test, not compared, in no list.

## Left, in this order

1. Land the rigid bodies. It needs a Fledge with the package `box3d` (branch `claude/box3d-package` of chromealex/fledge, pull requests 145, 148, 149) as `engine/fledge/generated/VERSION`. Then
   merge the first commit, set `rev` of `box3d` to the new version, `fledge fetch`, `rigid_trial.fdg` (81 tests), one run of `by_script/run.sh rigid`, land.
   Until then the same compiler can be made by hand: `claude/engine-next` merged with `claude/box3d-package`.
2. `field_changes.fdg` against `PhysisFieldRuntime.h`, `PhysisRuntimeFields.h`, `PhysisFieldCommands.h`, `PhysisFieldJournal.h`, `PhysisFieldCommandHost.h`, `PhysisFieldRuntimeState.h`,
   `PhysisFieldInstallMode.h`, `PhysisFieldChangePlan.h`. To compare: words of a command, bytes of both saves (`physis.field_runtime`, `physis.authored_field_registry`), entities and their order
   after edits, error texts and which comes first, a refused edit that must change nothing. The old tests `tests/physis_field_runtime_test.cpp`, `physis_live_edit_test.cpp`,
   `physis_remote_edit_test.cpp` say what is expected. Not written: installing the tracked way from a map (`installTrackedFromMap` in `PhysisProjectConfig.h`, with its tornadoes and fires).
3. The journal on disk: `PhysisJournalPosixIO.h`, `PhysisJournalProcessLock.h`. Nothing is written. The bytes of the journal are in `field_edits.fdg`. std `fs` has `link`, `sync`, `real`, `info` and
   `rename`, but no lock of a file, no opening relative to a folder and no owner or mode of a file. Look into `std/fs` first; what is missing is a pull request to Fledge, not a weaker check here.
   Tests: `physis_journal_locked_io_test.cpp`, `physis_journal_posix_io_test.cpp`, `physis_journal_crash_recovery_test.cpp`.
4. `libraries/modeling`: `Script.cpp` is the bridge to Lua and goes with Lua. The other files there are glue for C++ callers.
5. When the callers have moved: delete the old C++ of the list, `third_party/box3d` last. `engine/physics/Character.*` is `capsule_walk.fdg` and goes with the simulation area.
6. Speed, before 6.0.0. Not measured: `rigid_*.fdg`, sessions of networks on one thread, figures of a stage without a pool ("Slow places left for the end of the move" in docs/fledge/sim.md).

## How to compare

`tests/fledge/compare/by_script/run.sh`: animation and rigid bodies with one command. The other programs are named in `tests/fledge/compare/README.md`. Outside of the repository there are none.

## Traps

- Box3D: the old side has to be the scalar C build (`BOX3D_DISABLE_SIMD`, `-ffp-contract=off`, `-DNDEBUG`); the package equals that one, not SSE. Saves of a world have other bytes than those of C.
- All generated C must come from the same run of `generate.py`: mixed areas link and give wrong results. `nemi_fdg_error()` is null without an error.
- `struct` is a reference, `value struct` is copied. A component that is kept in a pool has to be a `value struct`, or a change is not noticed.
- `for i in 0..len(x)` fixes its end at the start: a `while` when the list shrinks. `x[a..b]` is a copy. `none` only in functions `-> T?`, which cannot `fail`.
- A `let` of f32 maths or of `a ? b : c` can become f64: annotate it. `vec3(...)` with such arguments: use a small helper that takes f64.
- `<` "does not compare vectors" on a plain call means that two files have a function of that short name.
- `image` of std is refused for the web: writing PNG and JPEG stays in C++ until a package without C exists.
- Random draws never inside the arguments of a call: GCC and Clang order them differently.
- A module that nothing calls can break by a merge without a word from `generate.py`: run `module_tests.py`.
