# fledge-media — speech of characters and sounds of physics in Fledge (2026-12-29)

Owner: engine. Branch `claude/project-thread-d9hega`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. After fledge-media-sound-engine.md.

- `speech.fdg`: a line of text becomes sounds, melody, samples and shapes of the mouth.
- `speaker.fdg`: who speaks when, lines of a bank, rendered lines that are kept, captions, voices of neural networks when there are some.
- `neural_voice.fdg`: a Piper or Kokoro model with its settings: text to letters, letters to samples. `neural_voices.fdg`: several of them with a
  thread that renders lines. `speaker.fdg` knows only `speech_line.LineMaker`, so a game without such voices does not take in the neural part.
- `body_sounds.fdg`: a scene of rigid bodies that sounds: blows, scraping, rolling. The scene is behind `BodyDoor`; it can be Box3D in C or in Fledge.
- `sound_emitters.fdg`: sounds that stay with things while they are asked for (`AudioEmitter.h`).

Not wired to the C++: its callers move too. The list is in docs/fledge/media.md, "Ready, waits for its callers".

Checks that ran, on Linux x64 (`tests/fledge/system/*_test.fdg` and tests inside the modules):
- Speech: 500 random calls, 461 answers and hashes of samples are the same as in the C++ (`speech_script.txt`, `speech_lines.txt`).
- Neural voices: 10 lines of two toy models (`tests/speech/fixtures`) are the same as in the C++ to the last bit.
- Physics: 300 steps of eight bodies that move, meet and rub at random, on the whole sound engine: samples, played blows and counts are the same as
  in the C++ (`body_lines.txt`). The C++ side had a scene that gave the same answers in place of Box3D.
- `speech_desk.fdg` and `speech_line.fdg` keep their functions for the C++.

Other than before: `render` of the neural voices waits for all lines in the queue, not only for the one in work.

NOT RUN: real Piper and Kokoro models, a real loudspeaker, a real Box3D scene with `body_sounds.fdg`, Windows, macOS, phones, a browser, times
against the C++, the old C++ tests after the changes in `speech_desk.fdg`, `speech_line.fdg`, `neural_lines.fdg` and `contact_body.fdg`.

Stay in C++ until their callers move: `AudioScriptSound.*`, `ScriptSound.h` (the Lua table `sound`), `GameAudio.h` of the view, `GpuNoteRender.h`,
`GpuSpeechRender.h`.

Next: network, input, recording of video, windows of the platforms.
