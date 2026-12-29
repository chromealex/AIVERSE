# Handoff: figures on a stage and clips made for wishes, in Fledge

2026-12-29, branch `claude/project-thread-5t7520`, lands in `claude/project-thread-85kgdi`. Follows fledge-sim-poses.md. With this all of `engine/animation` is written in Fledge; its
C++ stays until its callers move.

## Done

- `anim_world.fdg`: the systems of figures on `ecs_world.fdg`: players of graphs, slots of montages, faces, physical poses, recoveries, budgets, paces, the scheduler, another graph for a figure.
- `anim_sources.fdg`: figures of a game that come and go or whose model is read anew, and what is told about them.
- `anim_montage.fdg`, `anim_face.fdg`, `anim_other.fdg` (a pose on another skeleton), `anim_ways.fdg` (rounds of steps, walls, news of actions).
- `motion_maker.fdg`: sequences of wishes, makers of clips, the built-in one, one that is a program outside, the audit of what was met. `motion_net.fdg`: the maker that is a network, and its
  examples to learn from. `motion_gpu.fdg`: the plan as numbers and its work for a graphics card.
- `skeleton.fdg` knows the shapes of meshes; `clip_rules.is_more` is open to others.
- No new functions for C++. All files are listed in docs/fledge/sim.md, "Ready, waits for its callers".

## Checked

Against the old C++, with the same bits:

- 3,000 sequences through the built-in maker, the network, a program outside with its audit, and the pack for the graphics card; 6 sets of examples;
- 1,500 stages, about 355,000 states of figures: graphs, montages, faces with rigs, physical poses, recoveries, budgets, paces, counts of the scheduler, sources, telemetry as JSON;
- 2,000 cases of ways, feet on the ground, walls, news of actions and poses on another skeleton.

`anim_stage_trial.fdg` and `motion_trial.fdg` keep sums that are rounded, because sines differ between platforms. They were made by the modules after the comparison, not by the old code.
One by one, in shares and in lanes give the same sum.

One thing differs: a channel of a clip that has fewer values than keys was an error in the pack for the graphics card; now the keys without values do not count, as on the CPU.

## Not run

A real GPU and the calls of `motion_gpu.work` against a recorder (it was only type checked), figures on several threads, `nemi_tests`, speed, wasm, macOS and Windows.

## Next

`engine/physics`: first what needs no Box3D, the rest when the package `box3d` is in `generated/VERSION`; also `engine/destruction/DestructionDebris.h`.
