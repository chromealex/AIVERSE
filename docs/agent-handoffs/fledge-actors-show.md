# fledge-actors — stage 12: how a digital person is shown

Owner: engine. Branch `claude/project-thread-otji7q`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. Times: docs/fledge/actors.md.

- `people_show.fdg` with `engine/character/vivid/HumanShow.cpp`: `HumanPreviewAnimation`, `HumanExpressionTransition`, `VividPresentationSettings`,
  `HumanHairFringe`, and how much memory of whole people may wait for the GPU (`HumanResidency.h`).
- `generateHumanCharacterLods` calls it once for a whole model; the package `decimate` prepares each part once for its three levels.
- Still C++: files on disk, the copies of materials and parts, the queue of the GPU fences.

Checked on Linux, gcc: `tests/fledge/people_show.cpp` gives the digests of the C++; `vivid_human_{lod,hair_fringe,appearance,figure,creator,retirement}` and
`fledge_people_faces` pass. `StudioHumanCreator.cpp`, `StudioFacialGpuPreview.cpp`, `tools/vivid-creator/main.cpp`, `tests/vivid/human_wardrobe.cpp` pass a
syntax check, also with the stage before.

NOT RUN: a full build and the tests of the merged tree (main port thread), `vivid_human_wardrobe`, Metal, WebAssembly, MSVC, macOS, iOS, Android,
`check_feature.py`.

Next: the GPU passes of `engine/character/vivid`, then the map of a match.
