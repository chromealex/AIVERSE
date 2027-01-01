# fledge-world — stage 2: leaves, grass, plants from near and far, rocks

Owner: engine. Branch `claude/project-thread-1rl4ex`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. Parts and times: docs/fledge/world.md.

- In Fledge now: forms and skins of leaves (`leaf.fdg`), sprigs and their pictures (`sprig.fdg`, `sprig_picture.fdg`), grass (`grass_strip.fdg`,
  `grass_tuft.fdg`, `grass_picture.fdg`), plants close to the camera (`plant_macro.fdg`), their pictures for far away (`plant_far.fdg`) and where rocks
  lie (`rocks.fdg`). The C++ of these is deleted; the headers in `engine/world` hold the types and call `engine/fledge/Plants.h` and `Rocks.h`.
- `kGrassTufts` is now `grassTufts()`. A `LeafSprig` is only its species, seed, form and size; Fledge makes its leaves where it is drawn.

Results (Linux container, x64, GCC):

- Old against new, the old C++ built by Clang: 123492 rocks and all plants of 21 species are the same to the bit, except pictures of the acacia, where an
  error of the C++ is corrected, and last bits in 14 of 135 meshes of grass. docs/fledge/world.md says why.
- ctest `terraweave|wind_rig|spatium_terraweave|^fledge_` on the merge with b453e3a9: 147 passed, 1 skipped. Not built here: `terraweave_photo_mcp`,
  `terraweave_meadow_mcp` (no MCP host in this build) and six core tests of meshes and fonts. `terraweave_vulkan_forest` and
  `terraweave_gles3_forest` fail because the container has no Vulkan and no EGL.

NOT RUN: the whole suite, Metal, WebAssembly, MSVC, macOS, iOS, Android.

Next: water (`engine/world/nereid`), then forests and soil, caverns, maps, buildings, characters, the logic of games.
