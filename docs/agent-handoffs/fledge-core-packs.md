# Fledge, core: content packs

`engine/fledge/pack_file.fdg` has the format of `.rpak`: the header, the table of contents and the chunk table read and written, patterns and ignore
rules, equal files, levels of compression, what goes to which chunk, the report of sizes. `engine/pack/Pack.cpp` and `PackWriter.cpp` keep files,
threads, sealing and what is open between calls; the API did not change.

- Still C++ in `engine/pack`: sealing and keys (monocypher), chunk downloads, unpackers (they need `engine/data/Json.h`), volumes.
- A `*` in a pattern is always "any text". Before, it was taken as a plain character where the path had a `*` too.
- Damaged files: a few give another reason than before, and negative sizes in a chunk table are refused when the pack is opened.

Checks on Linux x64, old C++ against Fledge: 30000 random packs, split and sealed ones too, have the same bytes, chunks, statistics and warnings;
one percentage of a report was rounded the other way (exactly in the middle). 63186 damaged packs: refused in the same cases, but for the negative sizes.
The digest in `tests/fledge/pack_file.cpp` was taken from the old C++.

NOT RUN: Windows, macOS, phones, web; protected builds end to end.

Later on the same day, Linux x64, tree with packs and baked light: `ctest -R '^(fledge_|nav_|spatium_)' -E gpu` 127 of 127 that were built pass;
`nemi_library_policy_mechanics_tests` passes, `nemi_game_orca_gpu_vulkan` (lavapipe) passes, `nemi_nav_gpu_vulkan` and
`nemi_spatium_gpu_vulkan` pass. NOT RUN: `nemi_nav_gpu_gles`, WebAssembly, Metal, MSVC, macOS, iOS, Android, the whole CTest.
