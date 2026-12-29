# Fledge port, area sim: capture of motion from video

Date: 2026-12-29. Branch: `claude/project-thread-gwrynk`, stages go into `claude/project-thread-85kgdi`. After fledge-sim-harm.md.

## Done

- `engine/fledge/capture_track.fdg` (cleaning, filter for a live camera, bones), `capture_lift.fdg`, `capture_feet.fdg`, `capture_pose.fdg`
  (body and fingers), `capture_face.fdg`, `capture_picture.fdg`: the steps of `engine/animation/capture/`. The kernels for the GPU are as before.
- `smoothTrack(track, settings)` takes the place of `smoothJoint` for each joint.

## Checked

- Old and new code with the same random tracks, 300 runs: cleaning, lifting, feet, faces and pictures have the same bits, poses differ by at
  most 5.3e-7. Digests of the old code are in `tests/fledge/capture.cpp`.

Microseconds for a random track of up to 90 frames, before and now: cleaning 159 and 127, lifting 266 and 136, feet 14.1 and 14.9,
poses with fingers 504 and 187, faces 30 and 18, pictures 93 and 83.

## Not run

The kernels on a GPU against the new code (`nemi_video_mocap_gpu_*`), Metal, WebAssembly, MSVC, macOS, iOS, Android and the whole suite.

## Next

The rest of the animation: the director, retargeting, motion weave.
