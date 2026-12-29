# fledge-media — descriptions of sounds, the sound of physics, neural voices

Owner: engine. Branch `claude/project-thread-d9hega`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. After fledge-media-city.md.

- `synth_file.fdg` and `contact_file.fdg`: "synth" and "contact" of audio.json with their faults. `Json` of C++ goes to them as text.
- `physics_sound.fdg`: which blows of a tick are heard, which of them sound the same, which bodies scrape or roll, how loud a stream is.
- `neural_lines.fdg`: the settings of Piper and Kokoro voices, the numbers of their symbols, pieces of a long line, the times of a plan.
- `speech_line.fdg` `spoken`: the voice of a character and the key of a line in one call.

Checks: `tests/fledge/sound_files.cpp` (random descriptions, voices, plans, six physics scenes) was built with the old C++ (clang 18) and with
Fledge (gcc 13, clang 18): the same sums, which the test holds. With gcc the C++ told another one of two faults in a broken contact, because
the order of arguments is free.

Times: docs/fledge/media.md.

NOT RUN: a real Piper or Kokoro model, MSVC, MinGW, macOS, iOS, Android, a browser.

Left in C++ of the sound: devices and decoders (miniaudio), the clips of a bank, streams and kept sounds of a scene, queues of speech
(entities), `kokoroAngleFix`.

Next: `net/shard` with the entities of the world, `Online.cpp` and the documents of the city with `Json`, what waits for the next compiler.
