# Handoff: capture of motion from video (MIMIC) as a whole in Fledge

2026-12-29, branch `claude/project-thread-5t7520`, lands in `claude/project-thread-85kgdi`. Follows `fledge-sim-capture.md`, which has the calculations.

## Done

- `capture_take.fdg`: a take with its frames, hands and origin; cleaning, feet and ground, lifting from the picture to space, faces, files; the usual settings of each step.
- `capture_rig.fdg`: a take as poses and a clip for any rig with two legs, fingers included. `motion_director.clip_of` makes clips out of poses.
- `capture_eye.fdg`: what finds a person in a picture, by name. `capture_net_eye.fdg`: the one with a network, on top of `neural_session.fdg`.
- `capture_live.fdg`: live places from a camera with a recording, and a video as a take. The host gives pictures as functions (`Camera`, `Movie`).
- `capture_gpu.fdg`: all eleven kernels of `motion_capture.fdg` and `pose_image.fdg`, and the rows that they read and write.
- `capture_trial.fdg`: takes, rigs, networks and pictures by chance for the tests.
- `LEFT_HAND` and `RIGHT_HAND` of `capture_pose.fdg` had wrong numbers (13 and 17, now 9 and 13). Nothing used them before.
- No new functions for C++. All 17 headers of `engine/animation/capture` wait for their callers: `apps/editor/core/MocapOps.cpp` and the tests.

## Checked

- Against the old C++, the same bits (the sums are in the tests of the modules): 24 takes through cleaning, lifting, feet and files; 40 frames of faces; 42 rigs of seven kinds, faults
  included; 14 times all rows for the GPU; 12 networks with 6 pictures each and 11 wrong settings; 8 live streams of 22 pictures with cuts, bad pictures and recordings;
  16 videos.
- Calls of the GPU: 300 runs of 40 calls against a device that writes them down and refuses some; every call is the same.
- `fledge test` of the six modules passes, `fledge fmt --check` too.

## Not run

A real GPU, a real camera or video file (the test gives the pictures), a real network of people, `nemi_tests`, speed, wasm, macOS and Windows.

## Next

`engine/destruction` with `engine/cloth`. When `MocapOps.cpp` moves, the headers and `engine/animation/fledge/Capture*.cpp` can go.
