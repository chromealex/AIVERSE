# fledge-clients, stages 46-48: the pack of a build, its sounds, copies out of one mesh

Owner: tools and demos. Branch `claude/project-thread-y0t1j4`, goes into `claude/project-thread-85kgdi`, target `6.0.0`.

- 46: `tools/nemibuild/fledge/content_pack.fdg` makes the pack of a game. `Packing` in `tools/nemibuild/main.cpp` answers its questions ("pack ...")
  about the pack writer, the atlas, sounds and models. `build_files.fdg` and `build_report.fdg` there are links to the modules of the editor.
- 47: `apps/editor/fledge/audio_files.fdg` does what `convert` of `tools/audiopack/AudioPack.cpp` did; C++ keeps decoding, Vorbis and `stageGame`.
- 48: `tools/renderbench/reinstance.fdg` instead of the C++ program `nemi_reinstance`, whose target is gone.

Results (Linux container, x64), old against new: 740 random games built with `--estimate`, 8,200 random games through `convert`, 900 random glTF files, no
differences, see `docs/fledge/clients.md`. `tests/build/content_pack_wgslpack_test.py`, `tests/fledge/build_platforms.cpp` and
`tests/fledge/editor_audio_bank.cpp` pass.

NOT RUN: `nemi_tests`, a whole build of a game for a platform, the candles of Sponza, Windows, macOS.

Next: other programs of `tools/`.
