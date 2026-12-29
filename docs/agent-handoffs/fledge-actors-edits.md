# fledge-actors — stage 11: changes that somebody makes on a digital person

Owner: engine. Branch `claude/project-thread-otji7q`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. Times: docs/fledge/actors.md.

- `people_edits.fdg` holds the description of the Human Creator window, the checks, the files of weights, joints, shapes and ways, and the order of a
  list of changes. `engine/character/vivid/HumanEdits.cpp` gives it the documents and does what it asks.
- The steps back and forth of the four editors are one `EditHistory.h`. They keep whole C++ states and go when the editors do.
- Still C++ in `HumanCreatorWorkbench.h`: building the preview, saved files.

Checked on Linux, gcc, with a freshly generated library: `tests/fledge/people_edits.cpp` gives the digests of the C++; `vivid_human_rig`,
`vivid_human_creator`, `vivid_human_figure`, `fledge_{face_shapes,skin_weights,people_rig,people_dna,lod_map}` pass.

NOT RUN: a full build and the tests of the merged tree (main port thread), Studio (`StudioHumanCreator.cpp`, `StudioFacialGpuPreview.cpp` were not
compiled), Metal, WebAssembly, MSVC, macOS, iOS, Android, `check_feature.py`.

Next: hair fringe, preview animation, levels of detail and the GPU passes of `engine/character/vivid`, then the map of a match.
