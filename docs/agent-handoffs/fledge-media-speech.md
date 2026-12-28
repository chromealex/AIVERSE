# fledge-media — stage 8: speech from text

Owner: engine. Branch `claude/project-thread-d9hega`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. After fledge-media-contact.md.

- `engine/fledge/speech_words.fdg`: characters, numbers as words, stress and the sounds of Russian and English words. The simple rules of
  English are one table of letters and sounds.
- `speech_plan.fdg`: marks and commands in a line, times, melody, pauses, shapes of the mouth. `speech_ipa.fdg`: letters for neural voices.
- `speech_voice.fdg`: presets, the table of frames and the samples. Its GPU twin (`engine/compute/shaders/speech.fdg`) stays as it was.
- `engine/fledge/Speech.cpp`: the functions of `engine/audio/speech/Speech.h`.
- Gone: `SpeechText.cpp`, `SpeechIpa.cpp`, `SpeechRender.cpp`. `nemi_speech` is only a name for `nemi_fledge` now.

Results (Linux container, x64), old and new code in one program:

- 116 000 lines with damaged bytes, commands, both languages and random voices: sounds, times, IPA, mouth, and for every sixth line the
  table and up to 20 000 samples: 0 differ, to the bit.
- Time: plan 1.1 times the C++, table 0.96, samples 1.02.
- CTest: `fledge_speech` (letters by a digest of the C++, times and loudness by its numbers), all other `fledge_` tests (without
  `fledge_shaders_gles`, not built), `speech`, `speech_audio` and `compute_twin_catalog` pass. Address and undefined sanitizers are clean.

NOT RUN: MSVC, macOS, iOS, Android, WebAssembly for this stage, the GPU twins, the whole suite.

Next: the secure transport (`SecureUdp.cpp`, `MatchTicket.cpp`), the simulated network, then the mixer and rollback. `NeuralVoice.cpp` waits
for the neural nets, which are in the area sim.
