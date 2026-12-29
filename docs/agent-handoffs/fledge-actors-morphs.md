# fledge-actors — stage 2: shapes of a face on the graphics card, checks of a sculpted view

Owner: engine. Branch `claude/project-thread-otji7q`, landed in `claude/project-thread-85kgdi`, target `6.0.0`. Commit f1d8e34c1. Written afterwards, from that
commit: this stage had no handoff of its own.

- `morph_bounds.fdg`: shapes that a graphics card moves: bounds, tiles and lists (`GpuMorph*.cpp`, `MorphBinding.cpp`, `GpuActorStream.cpp`).
- `face_routes.fdg`: which movement of a face drives which shape (`FaceShapeBinding.cpp`, `HumanIdleFace`).
- `sculpt_sent.fdg`: what was sent to the graphics card for sculpting and whether an answer still belongs to the view (`SculptGpu*.h`, `DeformedSculptPick.h`);
  the C++ sides are `SculptSent.cpp` and `SculptSentRenderer.cpp`.

The checks of the merged tree for stages 1 to 3 are in the handoffs of stages 1 and 3.

NOT RUN then: a real graphics card, Metal, WebAssembly, MSVC, macOS, iOS, Android, Studio, `check_feature.py`.
