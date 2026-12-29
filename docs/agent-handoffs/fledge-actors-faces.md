# fledge-actors — stage 2: faces on the graphics card, idle of a bust, checks of a sculpted view

Owner: engine. Branch `claude/project-thread-otji7q`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. Times: docs/fledge/world.md.

- `morph_bounds.fdg`: packing of the changes of a face, the box that a moved and skinned face can reach, vertices without the card
  (`GpuMorph.cpp`, `GpuMorphSharedAsset.cpp`, `GpuActorStream.cpp`, new `CpuActorStream.cpp`).
- `face_routes.fdg`: which channel moves which shape and how far (`FaceShapeBinding.cpp`, `MorphBinding.cpp`), idle of a bust (new `HumanIdleFace.cpp`).
- `sculpt_sent.fdg`: what a view has sent to the card and whether triangle numbers may be asked of it, pixels, questions (new `SculptSent.cpp`). The one
  function that asks `Renderer3D` is in `SculptSentRenderer.cpp`, so that programs without the renderer link.
- C++ keeps the buffers and programs of the card, the headers and the errors that are thrown.

Checked on Linux, gcc, Release, tree b799ed0eb: `fledge_face_stream`, `fledge_sculpt_sent`, `fledge_people_faces` and `fledge_face_shapes` pass; the digests are those of the C++.

NOT RUN: Metal, WebAssembly, MSVC, macOS, iOS, Android, a real graphics card, `renderbench`, Studio, `check_feature.py`.

Next: the workbench of people and its settings (after readers of JSON are on the shared branch), then `engine/actor`.
