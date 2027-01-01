# fledge-clients, stage 18: how the demo anatomy-fps-spas moves and shoots

Owner: engine. Branch `claude/project-thread-y0t1j4`, goes into `claude/project-thread-85kgdi`, target `6.0.0`.

- In the library `nemi_anatomy_fdg`: `poses` (limp, shake, fall, the machine), `doll` (bodies for the physics), `walking`, `yard` (boxes, rays,
  stains), `loose` (grenades, pieces, cases, sparks, blood), `spatter` (what comes off), `shots`, `armoury` (weapons in the hands), `dice`.
- `Called.h` has what calls need (texts, rows, random numbers), `JointMoves.h` puts moves on a pose. `VividEnemyPose.h` is gone, and with it
  about 1500 lines of the headers that call Fledge now.
- Sounds are made faster: fades and steady tones are moved on from sample to sample.

Results (Linux container, x64):

- The old headers and the new ones with the same chance input, about a million rows of numbers: poses, bodies, walks of three kinds, boxes, rays,
  stains, what flies, shots, joined hits, texts, 54 000 frames of the weapons. The largest difference is 4e-6. The old code was built with Clang
  for this: with GCC it draws two random numbers in another order for sparks, drops and pieces, so there they fly elsewhere.
- The last frames of the six scripted scenarios against the old headers, also built with Clang: `armory-weapons`, `humanoid-wounds-front-back`,
  `mech-dismember` and `prop-mesh-split` are the same to the pixel; in `humanoid-dismember-ragdoll` 8 pixels of 921 600 differ and in
  `spider-locomotion` 2 (rounding of bodies that fall). All six scenarios also run to their end and pass their own checks.
- `fledge_anatomy` passes, with sums over the new parts.
- Sounds 10.0 to 11.7 ms, before 12.8 to 14.1. Small calls are up to 0.2 us slower than the C++, see `docs/fledge/clients.md`: waits for
  light calls (Fledge PR 87).

NOT RUN: `nemi_tests` as a whole, the full build of the merged tree, a real GPU, VIVID actors in the demo (their files are not in the
repository, so the poses of people were compared on made up skeletons only), MSVC and MinGW, macOS.

Next in this demo: cuts and wounds in meshes (`VividMeshSlicer.h`, `VividWoundDeformer.h`, `VividWoundMeshBrush.h`), the light of the yard, the
panel. Then the other demos.
