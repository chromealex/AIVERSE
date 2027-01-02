# Handoff: scenes of rigid bodies, in Fledge

2026-12-29, branch `claude/project-thread-5t7520`, **not in the shared branch**: it needs a Fledge with the package `box3d`. Follows fledge-sim-level-boxes.md; how to land it stands in
fledge-motion-codex.md.

## Done

- `rigid_scene.fdg` (bodies, joints, sensors, handles that stay dead), `rigid_step.fdg` (a tick, meshes that move fast), `rigid_rays.fdg` (rays, balls, shapes that ask), `rigid_files.fdg`
  (scenes from files), `rigid_world.fdg` (a world from a file, its save), `rigid_forces.fdg` (magnets, wind, a shared hit, wrecks of SHATTER, boxes of a level).
- `rigid_trial.fdg`: the tests of them, scenes by chance with their sums.
- `box3d` in `engine/fledge/fledge.toml`, pinned to 1fc1e03962 of `claude/box3d-package`. The lines in docs/fledge/sim.md. No functions for C++.

## Checked

Old C++ over the scalar C library of Box3D (`BOX3D_DISABLE_SIMD`, `-ffp-contract=off`) and this, to the bit:

- 6,200 scenes with about 14,000 hits of meshes, sensors, joints, rays, walkers and pushes.
- 4,000 files and worlds with saves, restores and error texts. 3,000 runs of magnets, wind, shared hits, wrecks and boxes of a level.
- Once more from `tests/fledge/compare/by_script`: 150 of each, no difference.
- Tests, with the compiler of `claude/engine-next` merged with `claude/box3d-package`: 81 passed, none failed; the same sums with JIT and as a release build.

## Differences

- The bytes of a saved world are not those of C: old saves of worlds cannot be read. A save is trusted, never take one from the network.
- One thread; the C++ gave tasks of Box3D to workers. The check of access to parts of the ECS (`accessAudit`) is not there.

## Not checked

- `take_wrecks`, `lead_wrecks` (the way from SHATTER to the scene) were compared by reading only. Speed was not measured. Nothing was built for the web, a phone or macOS.
