# fledge-view, stage 5: 2D skeletons

Owner: view, fx, ui. Branch `claude/project-thread-fwc56w`, into the port branch, target `6.0.0`.

- `engine/fledge/spine_rig.fdg` reads, `spine_pose.fdg` poses, cuts and draws, `spine_play.fdg` plays; exports `nemi_fdg_spine_*`.
- `engine/spine/SpineData.*` are gone, `SpineSkeleton.*` hands rows over; `SpineRender.*` and `apps/client/ClientSpine.*` use the new names.
- Test `tests/fledge/skeletons.cpp` with `tests/data/spine/rig_*.json` (made by a random generator) and `*.want` from the old C++.

Differences and measurements: docs/fledge/view.md. Slower are only skeletons of a few bones, by 0.1 to 0.2 us a step. The numbers there
need a Fledge with chromealex/fledge PR 89; with the pinned one each call is about 60 ns dearer.

Next: `Spectra*`, the rest of `engine/fx`, the keyboard, fonts and `UiRender`.
