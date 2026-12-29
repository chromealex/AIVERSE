# Fledge port, area sim: files of motion, pictures and examples of networks

Date: 2026-12-29. Branch: `claude/project-thread-5t7520`, stages go into `claude/project-thread-85kgdi`. First stage of the thread that moves the rest of
`engine/physics`, `engine/animation` and `engine/neural`.

## Done

- `motion_file.fdg`: a guided motion read with its warnings, checked, written. `motion_clip_file.fdg`: clips as the modeling tools take them, the manifest of a
  tool outside of the engine that makes motion, what is asked of it and its answer. `capture_file.fdg`: tables of the usual networks, points as joints and hands,
  files of points, tracks, hands and faces.
- `neural_picture.fdg`: resizing, closeness, tiles, PPM. `neural_examples.fdg`: files of training examples.
- The C++ side is `engine/animation/fledge/MotionFiles.cpp`, `CaptureFiles.cpp`, `CapturePoints.cpp`, `FileBytes.h`; the headers in `director/` and `capture/` only declare.
  `CapturePoints.cpp` stays apart from the files: programs that link it need no `Json`.

## Checked

- `tests/fledge/motion_files.cpp` and `neural_files.cpp` run random and spoiled input; built against the old headers and against the new ones they give the same five digests.
- Linux, gcc, release: `neural_tests`, `neural_policy_test`, `neural_motion_test`, `neural_image_test`, `animation_motion_director_*` (core, stub, external) and all seven
  `animation_video_mocap_*` of C++ passed. `tools/layers/check_layers.py` is clean.
- Times and differences: `docs/fledge/sim.md`.

## Not run

Metal, GPU tests, WebAssembly, MSVC, macOS, iOS, Android, and the tests through the modeling program (`*_ops`).

## Next

Scenes of rigid bodies (`body_scene_file.fdg`), sweeps of moving meshes, montages, control rig of a face, the pose network, the walking network.
