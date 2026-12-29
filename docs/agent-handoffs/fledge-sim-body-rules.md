# Handoff: what the scene of rigid bodies lets in, in Fledge

2026-12-29, branch `claude/project-thread-5t7520`, landed in `claude/project-thread-85kgdi`.

## Done

- `body_rules.fdg`: which bodies and meshes Box3D may get, turns with the length 1, pushes of characters, the first hit of each body on a ray, the force of the weather on a body
  (for both kinds of numbers), how hard a magnet may pull, which boxes of a level that never move are new or gone. `engine/physics/fledge/BodyRules.h` calls it, without Box3D.
- `magnets.fdg` took a magnet whose force or reach is no number; the old code refused it and `tests/physics/polaris.cpp` asks for that. It refuses it again.

## Checked

- `tests/fledge/body_scenes.cpp`, built against the old C++ and the new, both with the same Box3D: the new parts `limits` (28000 bodies and meshes, turns, rays, pushes), `magnets`
  (1500 scenes) and `still boxes` (24000 changes) are the same bit by bit, and the older parts keep their digests. Times are the same, 0.8 s for all.
- The force of the weather: 300000 random cases against the old formula, for both kinds of numbers.
- Linux, linked by hand: all tests in `tests/physics` but `deformation_mesh` (it needs the library of the game view), `physis_box3d_test`, `physis_integration_test`, `ragdoll` pass.

## Not run

Full build, macOS, MSVC, WebAssembly, iOS, Android.

## Next

What is left of `engine/physics` calls Box3D and keeps the entities of its scene.
