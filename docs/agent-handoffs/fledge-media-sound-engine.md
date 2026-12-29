# fledge-media — the whole sound engine in Fledge (2026-12-29)

Owner: engine. Branch `claude/project-thread-d9hega`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. After fledge-media-grpc.md.

- `sound_engine.fdg`: voices, sounds of a bank, music, settings, the ear, live streams, a recording. The main thread sends orders, the thread of the
  loudspeaker mixes them with `sound_mixer.fdg`. The computer is behind `SoundDoor`, a struct of functions.
- `sound_feed.fdg`: samples from one thread to another. `mixer_clip.fdg`: samples of a sound.
- `sound_field.fdg`: a level for its sounds and the search for ways in slices. `contact_body.fdg`: sounds of bodies that hit and rub.
- `sound_maker.fdg`: sounds and music from a description, the list of those who make them.
- `engine/system/fledge/sound_device.fdg` with `SoundDevice.c`: miniaudio. The loudspeaker, the microphone, decoders, music from a file.

Not wired to the C++: its callers (view, client, Studio) move too. The list is in docs/fledge/media.md, "Ready, waits for its callers".

Checks that ran, on Linux x64, `python3 tools/fledge/module_tests.py sound`:
- 1400 random calls (`tests/fledge/system/sound_script.txt`) with the bank `sound_bank.json`: 350 blocks of samples, states of voices, music, fields,
  warnings and settings are the same, to the last bit, as the lines that the C++ engine gave (`sound_lines.txt`).
- A real thread of miniaudio without hardware: it plays, waits, stops and writes a WAV file. A microphone without hardware, and a source of samples.
- 9000 frames with sounds, a moving ear and a search of ways: no memory stays but about 20 bytes for each sound that is played.

Other than before:
- After a pause the field of the level is sent again. The C++ played without it until the next one.
- A recording is taken from the thread every frame, from a ring of 8 seconds. The C++ grew a list in the thread of the loudspeaker.

A search of ways keeps its lists from slice to slice now (`SoundSearch` in `sound_space.fdg`): before, each slice left 12 KB with an owner in Fledge.
The exported function for the C++ is the same.

`module_tests.py` copies all files of `tests/fledge/system` and gives C files the headers of the repository.

NOT RUN: a real loudspeaker or microphone, Windows, macOS, phones, a browser, times against the C++, a build of the engine with `SoundDevice.c`.

`GpuNoteRender.h` (sounds of notes on the GPU) stays until its callers move.

Next: speech, sounds of physics, then network, input, recording of video, windows of the platforms.
