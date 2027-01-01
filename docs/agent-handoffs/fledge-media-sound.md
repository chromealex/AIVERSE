# fledge-media — stage 1: generated sounds, music and the microphone

Owner: engine. Branch `claude/project-thread-d9hega`, goes into `claude/project-thread-85kgdi`, target `6.0.0`.

- In Fledge: `engine/fledge/sound.fdg` (effects from layers, notes, WAV, loops), `sound_words.fdg` and `music.fdg` (words in English and
  Russian to effects and music), `voice_sound.fdg` (high-pass, noise, speech, loudness of a microphone).
- Gone: `engine/audio/gen/NoteRender.cpp`, `NoteRenderMath.h`, `MusicCompose.cpp`, `DescribeWords.cpp`, the words of `SoundDescribe.cpp`,
  `renderSynth` of `Synth.cpp`, `engine/voice/VoiceDsp.cpp`.
- C++ around it: `engine/fledge/Sound.cpp`, `SoundWords.cpp`, `VoiceSound.cpp`. JSON of a sound (`parseSynth`, `synthToJson`) stays C++ until
  the engine's JSON is in Fledge.
- `SynthLayer` has its `wave` last. `MusicPlan::summary` is a field, `scale` and `progression` are gone: the names say them.

Results (Linux container, x64):

- Old and new code in one program: 4500 effects, 4500 scores of notes, 180 recordings and 150000 random descriptions with a sound and a piece
  of music each. All the same to the bit. For descriptions the old code was built with clang: see docs/fledge/media.md, order of numbers.
- Time against the C++: effects 1.2, notes 1.1, a frame of the microphone 0.9.
- `tests/fledge/sound.cpp` records digests of the old C++. Its part without words gave the same in WebAssembly (node).
- CTest: `voice_core`, `voice_net`, `voice_chat`, `audio_sound_gen_core`, `livepatch_sound_gen`, `compute_gpu_vulkan` (lavapipe: notes, noise of a microphone
  and the other twins) and 29 of the 30 `fledge_` tests pass; `fledge_shaders_gles` was not built.

NOT RUN: `audio_sound_gen_mcp`, `voice_mcp` and the other tests that need `nemimcp`, GLES and Metal twins, web with WebGPU, MSVC, macOS, iOS, Android, the whole suite.

Next: packets of voice, the buffer against jitter and the relay (`voice_net.fdg`), then `engine/video/Mp4.cpp` and `CodecConfig.cpp`, `engine/net`.
