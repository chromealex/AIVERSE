# fledge-apps, stage 17: sounds and textures of a built game

Owner: apps. Branch `claude/project-thread-cysi54`, after docs/agent-handoffs/fledge-apps-icon-art.md, target `6.0.0`.

- `apps/editor/fledge/game_files.fdg` behind `apps/editor/fledge/GameFiles.h`: WAV files of IMA ADPCM, and what is around the ASTC
  encoder: its TGA input, its output, smaller levels, the KTX 2.0 file. The copy of the WAV writer in `tools/audiopack` is gone, it
  uses the one of `engine/fledge/sound.fdg`.
- C++ keeps the profiles in JSON, Ogg Vorbis (a library), and running of the encoder programs.

Results (Linux container, GCC, -O2), the C++ before against Fledge: 3000 sounds (2.7 MB) and 6000 rounds of pictures, levels and ASTC
files, half of them broken: the same bytes. 20 s of stereo take 0.50 s, before 0.40 s; a smaller level of 2048 x 2048 38 ms, before
30 ms. `tests/fledge/game_files.cpp` has the numbers of the C++ and passes, linked by hand. `fledge test` 3 of 3.

NOT RUN: a package of a game with ASTC textures (no encoder here), MSVC, macOS.
