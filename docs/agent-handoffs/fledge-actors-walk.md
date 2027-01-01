# fledge-actors — stage 1: walks of people, light of a studio, lists for sculpting on the graphics card

Owner: engine. Branch `claude/project-thread-otji7q`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. Times: docs/fledge/world.md.
This branch has the rest of `engine/character` and `engine/actor`; exports in `engine/fledge/exports/actors.fdg`, tests in `platform/cmake/fledge/actors.cmake`.

- `people_walk.fdg`: the made walk of a preview, captured walks, walkers of a skeleton (`HumanWalkPreview.cpp`).
- `people_studio.fdg`: eight rigs of lamps, the lamps in a hall, the wall behind a person, kinds of card pictures (`HumanStudioLighting.cpp`). The one
  function that fills `Renderer3D` is in `HumanStudioRenderer.cpp`, so that programs without the renderer link.
- `sculpt_draw.fdg`: corners, masks, skins and things in front for the pass of triangle numbers (`SculptDraw.cpp`). The checks of a view of
  `Renderer3D` ask Fledge for the answer.
- `tests/fledge/People.h` holds the skeletons that `people_motion.cpp` and `people_walk.cpp` share.

Checked on Linux, gcc, Release, tree b799ed0eb: `fledge_people_walk`, `fledge_people_studio`, `fledge_sculpt_draw`, `fledge_skin_*` and `fledge_people_motion` pass; the digests are those of the C++.

NOT RUN: Metal, WebAssembly, MSVC, macOS, iOS, Android, a real graphics card, `renderbench`, Studio, `check_feature.py`.

Next: the other `SculptGpu*` checks, bounds of shadows in `GpuActorStream.cpp`, the workbench of people and its settings, then `engine/actor`.
