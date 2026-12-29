# fledge-world — stage 11: people as files, joints, clothes

Owner: engine. Branch `claude/project-thread-1rl4ex`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. Parts and times: docs/fledge/world.md.

- `people_dna.fdg`, `people_files.fdg`: `HumanDNA.cpp` and `HumanImport.cpp` only pass text.
- `lod_map.fdg`: `MorphLodMapping`, `SkinLodSeamRemap`, `SkinSeamSplit`; their C++ side is `LodMapping.cpp`, the headers only declare.
- `people_rig.fdg`: `HumanRig.cpp`; `RigEdits.cpp` holds `RigAuthoring::apply` and `BindPoseRebind::apply`.
- `wardrobe.fdg`: the check of a recipe, masks and the build of a body. What joins two models (nodes, meshes, images) is still C++ in `HumanWardrobe.cpp`,
  because `render::Model` is C++.
- `people_doll.fdg`: parts, joints and shapes of the face of `generateHumanPreview` and `generateHumanFigure`.
- Digests of old and new are equal on random input: `tests/fledge/{people_dna,people_files,people_rig,people_doll,lod_map,wardrobe}.cpp`.

After the merge with the shared branch everything that depends on these files was built on Linux with gcc (127 test programs, `nemi_tests`,
the editor core and the client). 124 programs pass, and `building_authored_world` passes through ctest, which gives it its arguments. Two were
skipped because the machine has no GPU (`nemi_nereid_sea_renderer_test`, `nemi_compute_gpu_gles`). `nemi_tests`: 280962 checks, 0 failed.
Not run: Metal, WebAssembly, MSVC, macOS, iOS, Android, a real GPU, `check_feature.py`, the tests of Studio.

NOT RUN: the whole suite, Metal, WebAssembly, MSVC, macOS, iOS, Android, a real graphics card, `renderbench`, `check_feature.py`.

Next: what edits models by hand (`HumanCreatorWorkbench.h`, `SkinWeightAuthoring.h`, `MorphAuthoring.h`), then the logic of games.
