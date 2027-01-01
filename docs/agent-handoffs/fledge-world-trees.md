# fledge-world — stage 1: trees

Owner: engine. Branch `claude/project-thread-1rl4ex`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. Parts and times: docs/fledge/world.md.

- In Fledge now: growth and skeletons (`trees.fdg`, `tree_species.fdg`), meshes of grown trees (`tree_foliage.fdg`), the older trees with bark, roots,
  needles and capsules of limbs (`tree_curves.fdg`, `tree_mesh.fdg`), shoots, leaves and cones (`tree_shoots.fdg`), the life of a tree (`tree_life.fdg`).
  The C++ of these is deleted; `TerraWeaveArbor*.h` hold the types, check the input and call `engine/fledge/Tree*.h`.
- `appendGrownWood` is now `buildGrownWood`. `ArborVertex::material` and `ArborGrowthNode::load` are 32 bits, so that arrays cross without a copy.

Results (Linux container, x64, GCC):

- Old against new side by side, equal to the bit: skeletons of random forms and recipes and all species; meshes of 16 grown species at four levels; the ten
  older species with 400 random settings of a mesh, ages and capsules; shoots, copies of sprigs, cones, plans and 3200 views of a life.
- CTest `fledge_*`, `terraweave*`, `*terraweave*`, `wind_rig`: 154 tests, all that can run here pass. Not run: `terraweave_photo_mcp` and
  `terraweave_meadow_mcp` (they need the `nemimcp` program, not built), `terraweave_vulkan_forest`, `terraweave_gles3_forest` and
  `terraweave_mixed_luma_scene_vulkan` (no GPU in the container).

NOT RUN: the whole suite, Metal, WebAssembly, MSVC, macOS, iOS, Android.

Next: leaves, sprigs, pictures of them, grass and rocks (`TerraWeaveLeafForm.h`, `TerraWeaveLeafSprig.h`, `TerraWeaveSprigAtlas.h`, `TerraWeaveGrassTuft.h`,
`TerraWeaveRocks.h`), then water, forests and soil, caverns, maps, buildings, characters, the logic of games.
