# Handoff: boxes of a level and pairs of triangles on the GPU, in Fledge

2026-12-29, branch `claude/project-thread-5t7520`, lands in `claude/project-thread-85kgdi`. Follows fledge-sim-body-rules.md. First part of what is left of `engine/physics`.

## Done

- `rigid_boxes.fdg`: which entity has which boxes, their bodies (all or none), the sync before a tick, whose body it is, the way back after a restore, the save of the names
  (`StaticBox*.h`). The bodies are made by a `BoxHolder`, so that the module needs no Box3D.
- `mesh_pair_gpu.fdg`: the work of the kernels `triangle_pairs` (`MeshPairCompute.h`).
- No functions for C++. Listed in docs/fledge/sim.md, "Ready, waits for its callers".

## Checked

- 3,000 runs of a lab program against the old C++ over the scalar C library of Box3D: levels whose entities come, go and change their asset, assets that are missing or not sound, tokens that
  repeat, a full scene. The same counts, bodies, places, owners and bytes of the saves. In these runs the holder was a scene written in Fledge, which is not here yet.
- Tests in `rigid_boxes.fdg` (also the barrier after a restore and a host without the say, which were compared by reading only) and one for the sizes in `mesh_pair_gpu.fdg`.

## Not run

- `mesh_pair_gpu.fdg` on a real or a pretended GPU. The kernels are the same as before.
- The system in a `Simulation` (`insertStaticBoxPhysicsSystem`): `rigid_boxes.tick` is its body; its place in the order comes with `Simulation` in Fledge.

## Next

The scenes themselves (`Scene.h`, `SceneSweep.cpp`, `SceneFile.h`, `World.h`, `PolarisBox3D.h`, `PhysisBox3D.h`, `NexusImpulse.h`, `DestructionDebris.h`) are written over the Fledge package
`box3d` and equal the old code. They land when `engine/fledge/generated/VERSION` is a Fledge with that package.
