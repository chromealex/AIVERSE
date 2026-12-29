# fledge-clients, stages 49 and 50: plants, rocks, simpler meshes and scans

Owner: tools and demos. Branch `claude/project-thread-y0t1j4`, goes into `claude/project-thread-85kgdi`, target `6.0.0`.

- 49: `tools/terrain/plant_files.fdg` and `rock_files.fdg` instead of the C++ programs `nemi_terraweave_plants` and `nemi_terraweave_rocks`, whose targets
  are gone; both start with `tools/fledge/run.py`. `engine/fledge/draft_glb.fdg` writes a still `model_draft` as .glb, `gltf_folder.fdg` splits it.
- 50: `tools/programs/fledge` (library `nemi_tools_fdg`) has `lod_simplify` and `splatconv`. Their CMake targets keep their names, because engine packages and
  tests use them. `nemi_fledge_program(target name)` in `platform/cmake/Fledge.cmake` makes such a target.

Results (Linux container, x64), old against new, see `docs/fledge/clients.md`: 120 random calls for plants, 50 packs of rocks, 5,800 meshes and 5,800
scans. The comparison found one fault of the port, wrong rows in an atlas whose size is no multiple of the threads; it is mended.

NOT RUN: the common build and tests, `asset_license_import`, SPZ scans, Windows (also `nemi_tools_fdg.dll`), macOS.

Next: other programs of `tools/`. `vegetation.cpp` and `landscape.cpp` wait for forests, land and water.
