# fledge-media — stage 2: voice through the network

Owner: engine. Branch `claude/project-thread-d9hega`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. After fledge-media-sound.md.

- `engine/fledge/voice_net.fdg`: packets of voice, the buffer that evens out arrival (delay, late and lost packets), the relay (channels,
  mutes, blocks, limits). `engine/fledge/VoiceNet.cpp` keeps their state and wraps them.
- Gone: `engine/voice/VoiceFormat.cpp`, `VoiceRelay.cpp`, the logic of `JitterBuffer.cpp`, the target `nemi_voice_relay`.
- `JitterQueue` is the buffer without a codec; `JitterBuffer` adds the Opus decoder.
- The relay finds the listeners first and then calls `deliver`, so `deliver` may change members.

Results (Linux container, x64):

- Old and new code in one program, 3000 random runs of 30 packets, 8 s of a bad network with real decoding, and 600 steps of a relay:
  the same to the bit, sound included. 1500 of them again after the split into queue and decoder.
- `tests/fledge/voice_net.cpp` records a digest that the old C++ gives too.
- CTest: `voice_core`, `voice_net`, `voice_chat` and 33 of the 34 `fledge_` tests pass; `fledge_shaders_gles` was not built.

NOT RUN: tests that need `nemimcp`, MSVC, macOS, iOS, Android, web, the whole suite.

Next: `engine/video/Mp4.cpp` and `CodecConfig.cpp`, then `engine/net`.
