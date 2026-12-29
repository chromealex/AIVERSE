# Handoff: figures of `nemilib/animation` in Fledge

2026-12-29, branch `claude/project-thread-5t7520`, landed in `claude/project-thread-85kgdi`.

## Done

- `figure_roles.fdg`: the path of a bone, finding it, which bone is which part of a person, profiles as documents, checked figures, height of a figure, pairs of bones
  of two figures. `figure_fall.fdg`: the scene of bodies of a figure that falls and its pose from these bodies. `root_track.fdg`: the steps of a root from a clip, their document.
- `engine/animation/fledge/Figures.h` calls them. `HumanoidProfile.h`, `HumanoidRetarget.h`, `GenericRetarget.h`, `RagdollAsset.h` and `RootMotionBaker.h` keep their types and names
  and only call. The list `kHumanoidRoleNames` is now the function `humanoidRoleNames()`; `AnimationOps.cpp` of the editor was its only other user.

Second part, the same day:

- `clip_rules.fdg` (ways by steps in clips, phases, processor or graphics card, work of graphs, new counters and flags), `montage_file.fdg` (montages as documents) and `root_motor.fdg`
  (steps of a clip as wishes to a motor of the simulation, for both kinds of numbers), called through `ClipRules.h` and `Sections.h`. `figure_roles.meant` finds the bone that
  `StubMotionProvider.h` is told of. Two roles that name each other now find no bone; before the search never ended.
- An `id` of the next section that does not fit in 64 bits is now "invalid montage next section" and not an error of the JSON reader.

## Checked

- `tests/fledge/figure_bones.cpp`, built against the old C++ and the new: 6378 cases (3000 skeletons with names and profiles, 3000 pairs of figures with falls, about 380 clips) are the
  same bit by bit, errors included. Time in ms, old and new: names 241 and 154, figures 723 and 322, tracks 36 and 42.
- The second part: 3000 documents of montages and 3000 turns of all the other rules, good and spoiled, are the same bit by bit, errors included; `consumeRootMotion` also with both
  kinds of numbers, 20000 tracks each. Time in ms, old and new: montages 28 and 31, rules 201 and 241 (small calls, each with its names).
- Its tests, also linked by hand: `root_motor`, `action_edges`, `motionweave_{backend,phase,cost,core,hybrid}`, `backend_phase_transfer`, `asset_loader`, `montage`, `cues`, `hot_reload`,
  `jobs`, `locomotion_presentation`, `motion_director_{core,stub}` and `notifies_root_motion` pass.
- Linux, linked by hand with the libraries of the build: `ragdoll`, `humanoid_profile`, `humanoid_retarget`, `root_motion_bake` and `generic_retarget` of `tests/animation` pass.

## Not run

The editor operations that use these headers were only checked for syntax. Full build, macOS, MSVC, WebAssembly, iOS, Android.

## Next

What is left of `engine/animation` and `nemilib/animation` holds systems of the ECS, threads, files and models and calls Fledge. Next is `engine/physics`.
