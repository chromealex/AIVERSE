# Fledge port, area sim: scenes of bodies, sweeps of meshes, montages, faces, walking networks

Date: 2026-12-29. Branch: `claude/project-thread-5t7520`, stages go into `claude/project-thread-85kgdi`.

## Done

- `body_scene_file.fdg`: the JSON of a scene of rigid bodies with its joints, and the checks before Box3D gets them. The C++ side is `engine/physics/SceneFile.{h,cpp}`,
  which hands the values to Box3D; `JointJson.h` is gone. Box3D itself stays a library.
- `montage.fdg`, `face_rig.fdg`, `capture_net.fdg`, `neural_walk.fdg`: the rules of overlays, face controls, the network that finds people and the walking network.
  The C++ side is `engine/animation/fledge/Sections`, `FaceControls`, `CaptureNet`.
- `mesh_sweep.fdg`: the end of a tick for meshes with `meshCCD`, with guards against simple bodies. It asks Box3D through `ask` and a row of numbers, as `capsule_walk.fdg`
  does; `engine/physics/SceneSweep.cpp` answers. `SceneMeshSweep.inl`, `MeshSweep.inl` and `MeshImpact.inl` are gone, the GPU has its own in `triangle_pairs.fdg`.
- `FileBytes.h` moved to `engine/data/fledge`, as physics uses it too.

## Checked

- `tests/fledge/body_scenes.cpp` and `figure_controls.cpp` run random and spoiled input; built against the old C++ they give the digests that the new code must meet, with two
  exceptions that were looked at one by one: ten scenes with two faults tell the other one, and among triangles that meet at the same moment the lowest numbers win. With the
  same rule put into the old code all 3200 ticks (1399 impacts) are the same, bit by bit.
- Linux, Release with physics: all 55 tests of physics, animation and neural networks that need no GPU and no editor pass (`ctest -R` over `fledge_body_scenes`,
  `fledge_figure_controls`, `neural_*`, `animation_*`, `physics_scene`, `*nexus*`, `*polaris*`, `static_box*`, `deformation_mesh`, `object_deformation`).
- Times and differences: `docs/fledge/sim.md`.

## Not run

Metal, GPU tests, WebAssembly, MSVC, macOS, iOS, Android, and the tests through the modeling program (`*_ops`).

## Next

What is left in these three folders mostly ties the ECS, `render::Model`, GPU devices and Box3D together: the source bridge and schedulers of MotionWeave, `ModelPoseRetarget.h`, `NeuralSession.cpp`,
the headers over Box3D (`NexusImpulse.h`, `PhysisBox3D.h`, `PolarisBox3D.h`, `StaticBox*.h`).
