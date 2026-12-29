# fledge-view, stage 5: 2D skeletons

Owner: view, fx, ui. Branch `claude/project-thread-fwc56w`, into the port branch, target `6.0.0`.

- `engine/fledge/spine_rig.fdg` reads, `spine_pose.fdg` poses, cuts and draws, `spine_play.fdg` plays; exports `nemi_fdg_spine_*`.
- `engine/spine/SpineData.*` are gone, `SpineSkeleton.*` hands rows over; `SpineRender.*` and `apps/client/ClientSpine.*` use the new names.
- Test `tests/fledge/skeletons.cpp` with `tests/data/spine/rig_*.json` (made by a random generator) and `*.want` from the old C++.

Differences and measurements: docs/fledge/view.md. Slower are only skeletons of a few bones, by 0.1 to 0.2 us a step. The numbers there
need a Fledge with chromealex/fledge PR 89; with the pinned one each call is about 60 ns dearer.

Run on Linux: `nemi_tests` 280962 checks, 0 failed, and those of the CTests `fledge_|vfx|spectra|effect|spine` that were built (113 of 143,
the others belong to other areas), all on the tree before the last merge. After the merge with the port branch, with the faster small calls:
`spine_components`, `fledge_skeletons`, `fledge_particles`, `fledge_particle_drawing`, `fledge_interface`, `fledge_effect_file`,
`nemi_ui_viewport_tests`, all pass. Not run: WebAssembly, macOS, MSVC, phones.

Next: `Spectra*`, the rest of `engine/fx`, the keyboard, fonts and `UiRender`.
