# Handoff: figures of `nemilib/animation` in Fledge

2026-12-29, branch `claude/project-thread-5t7520`, landed in `claude/project-thread-85kgdi`.

## Done

- `figure_roles.fdg`: the path of a bone, finding it, which bone is which part of a person, profiles as documents, checked figures, height of a figure, pairs of bones
  of two figures. `figure_fall.fdg`: the scene of bodies of a figure that falls and its pose from these bodies. `root_track.fdg`: the steps of a root from a clip, their document.
- `engine/animation/fledge/Figures.h` calls them. `HumanoidProfile.h`, `HumanoidRetarget.h`, `GenericRetarget.h`, `RagdollAsset.h` and `RootMotionBaker.h` keep their types and names
  and only call. The list `kHumanoidRoleNames` is now the function `humanoidRoleNames()`; `AnimationOps.cpp` of the editor was its only other user.

## Checked

- `tests/fledge/figure_bones.cpp`, built against the old C++ and the new: 6378 cases (3000 skeletons with names and profiles, 3000 pairs of figures with falls, about 380 clips) are the
  same bit by bit, errors included. Time in ms, old and new: names 241 and 154, figures 723 and 322, tracks 36 and 42.
- Linux, linked by hand with the libraries of the build: `ragdoll`, `humanoid_profile`, `humanoid_retarget`, `root_motion_bake` and `generic_retarget` of `tests/animation` pass.

## Not run

The editor operations that use these headers were only checked for syntax. Full build, macOS, MSVC, WebAssembly, iOS, Android.

## Next

`LocomotionPresentation.h`, `StubMotionProvider.h`, `AnimationAssetLoader.h` and what is left of `engine/animation` and `engine/physics`.
