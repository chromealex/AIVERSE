# fledge-media — input

Owner: engine. Branch `claude/project-thread-d9hega`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. After fledge-media-haptics.md.

- `input_flow.fdg`: actions, contexts, modifiers, triggers, chords, which binding uses up a control, conflicts and rebinding. A frame is one call.
- `input_file.fdg`: the files of actions and of what a player bound elsewhere, read with the same messages and written. `input_presets.fdg`: the
  three ready layouts as short lines; their numbers of bindings must not change, saved profiles use them.
- `touch_motion.fdg`, `voice_command.fdg`, `xr_hands.fdg`: fingers with pinch and turn, sentences with gaps, gestures of hands.
- `json_part.fdg` reads JSON part by part with the place of the first fault; haptics use it too. `engine/fledge/ReflectBytes.h` is the C++ side of
  the package `reflect`.
- New in C++: `InputFlow::setControls` and `addDeltas` for many controls at once, `readAssetText` and `readProfileText`, which save parsing twice.
- C++ that stays until its callers are Fledge: names and rows in `InputFlow.cpp`, `InputFile.cpp`, `InputDevices.cpp`; owners of devices
  (`EnhancedInputUsers.h`), files on disk (`EnhancedInputFileIO.h`, `ProfileIO.h`, `UserProfiles.h`), events of the system (`EnhancedInputAdapter.h`).
- `NEMI::InputFlow` has sources now. With the engine it links `nemi_engine`; standalone hosts get the static library `nemi_input_flow`.

Checks: old and new code give the same for 20 000 random schemes, 150 000 random files and random fingers, sentences and hands, with gcc 13 and
clang. `tests/fledge/input_flow.cpp`, `input_file.cpp` and `input_devices.cpp` have the digests of the old C++. Broken UTF-8 in a spoken sentence is
the one known difference: the old code took the space after it for a part of the letter.

The integrated build compiled 298 steps with gcc 13: 23 of 23 related ctests pass, and 6 of 6 of the standalone libraries. The host for headsets on
the web, built with Emscripten, passed in headless Chromium. On the way: a limit of 2^63 did not fit a 32-bit size (fixed in `InputFlow.cpp`), and the
input tests of Studio and the web test needed the new sources. Studio, its tests and the demos only passed a syntax check.

NOT RUN: MSVC, macOS, iOS, Android, WebAssembly, the whole suite, real pads, phones and headsets.

Next: `AudioEngine.cpp` (audio.json, which sound for what, pauses, variants) and `SpeechPlayer`, then `engine/xr`.
