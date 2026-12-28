# fledge-media — control of sounds and lines of speech

Owner: engine. Branch `claude/project-thread-d9hega`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. After fledge-media-input.md.

- `sound_bank.fdg` reads audio.json with its faults and warnings: sounds, groups, distances, music, distant sounds.
- `sound_choice.fdg`: which variant plays, how loud it is far away, the loudness of a clip, the file with the settings of a player.
- `speech_line.fdg`: the "speech" part of audio.json, the key of a baked line, and mouth shapes laid along a clip.
- C++ that stays until its callers are Fledge: `AudioEngine.cpp` and `SpeechPlayer.cpp` load files, keep handles and talk to the mixer.

Checks: old and new code give the same texts, warnings and samples for random banks and lines, with gcc 13 and clang. `tests/fledge/sound_bank.cpp`
and `speech_line.cpp` have the digests of the old C++. Numbers like 0.4 are no longer rounded to 1/65536, so the sum of the samples differs by 1e-7.

Built with gcc 13 together with the shared branch: 58 of 58 related ctests pass (sound, speech, voice chat, haptics, headsets, live patches).

NOT RUN: MSVC, macOS, iOS, Android, WebAssembly, the whole suite, real sound devices.

Slower than the C++: reading a bank (0.10 against 0.06 ms), once at the start.

Next: `engine/xr`. `xr_pose.fdg`, `xr_rig.fdg`, `xr_panel.fdg` and `xr_sim.fdg` are here already, their C++ is not switched over.
