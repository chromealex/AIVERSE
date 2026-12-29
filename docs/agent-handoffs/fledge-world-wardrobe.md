# fledge-world — stage 11: people as files, joints, clothes

Owner: engine. Branch `claude/project-thread-1rl4ex`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. Parts and times: docs/fledge/world.md.

- `people_dna.fdg`, `people_files.fdg`: `HumanDNA.cpp` and `HumanImport.cpp` only pass text.
- `lod_map.fdg`: `MorphLodMapping`, `SkinLodSeamRemap`, `SkinSeamSplit`; their C++ side is `LodMapping.cpp`, the headers only declare.
- `people_rig.fdg`: `HumanRig.cpp`; `RigEdits.cpp` holds `RigAuthoring::apply` and `BindPoseRebind::apply`.
- `wardrobe.fdg`: the check of a recipe, masks and the build of a body. What joins two models (nodes, meshes, images) is still C++ in `HumanWardrobe.cpp`,
  because `render::Model` is C++.
- `people_doll.fdg`: parts, joints and shapes of the face of `generateHumanPreview` and `generateHumanFigure`.
- Digests of old and new are equal on random input: `tests/fledge/{people_dna,people_files,people_rig,people_doll,lod_map,wardrobe}.cpp`.

RESULTS

NOT RUN: the whole suite, Metal, WebAssembly, MSVC, macOS, iOS, Android, a real graphics card, `renderbench`, `check_feature.py`.

Next: what edits models by hand (`HumanCreatorWorkbench.h`, `SkinWeightAuthoring.h`, `MorphAuthoring.h`), then the logic of games.
