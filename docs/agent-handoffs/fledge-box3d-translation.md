# Box3D in Fledge, stage 1: translation of the modules

The user decided on 2026-12-29 that Box3D is rewritten in Fledge. Branch `claude/project-thread-qehr4v`, lands in `claude/project-thread-85kgdi`.

- The code is a package of the Fledge repository: `packages/box3d`, branch `claude/box3d-package`, commit `365a20923e`. No pull request yet.
  Nothing in the engine calls it, and `third_party/box3d` stays as it is: it is the reference, with the additions of the engine.
- Written: shapes, hulls, meshes, height fields, compounds, trees, distances, casts, pairs, contacts, mesh pairs, all joints, solver, islands, sleep,
  sensors, events, queries, the mover. The program compiles (`fledge check worlds.fdg`, `build --release`).
- Missing: recordings, the player of recordings, snapshots, the hash of the world. Threads: everything runs on one, the count of workers is ignored.
- Names: `b3World_Step(worldId, ..)` is `worlds.world_step(world, ..)`, `b3Body_GetPosition` is `bodies.body_get_position(world, id)`. There is no list of all
  worlds: a world is an object that its owner keeps. Names can still change.
- Compared with the C library, both scalar, without FMA (`BOX3D_DISABLE_SIMD`, `-ffp-contract=off`), bit by bit, 2000 random cases of each kind:
  - equal: sphere-sphere, capsule-sphere, capsule-capsule, triangle-sphere, distance, shape cast, time of impact, rays against sphere, capsule, mesh,
    height field, casts against mesh and height field, overlap with mesh and height field;
  - differ: building of hulls 797, hull-sphere 28, hull-capsule 95, hull-hull 871, triangle-hull at least 1213, ray against hull 12;
  - stop with an error: triangle-capsule, triangle-hull in part, mesh-hull, mesh-sphere.
- One whole scene was run: a box falls on the ground. The first 49 steps are equal, step 50 differs.
- Not run: the other 24 scenes (piles, pyramid, meshes, bullets, joints), speed, the SIMD build of the C library against the package, memory.
- Next: mend the differences above, run the scenes, then recordings.
