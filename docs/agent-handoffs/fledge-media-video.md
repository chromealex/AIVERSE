# fledge-media — stage 3: movies and codec records

Owner: engine. Branch `claude/project-thread-d9hega`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. After fledge-media-voice-net.md.

- `engine/fledge/movie_file.fdg`: reading and writing the tables of MP4 and MOV. `engine/fledge/MovieFile.cpp` wraps it for
  `engine/video/Mp4.h`: it finds the parts of a file through `ByteSource` and keeps the samples until `finish`.
- `engine/fledge/video_codec.fdg`: `avcC`, `hvcC`, SPS, AAC settings, start codes and lengths. `VideoCodecConfig.cpp` wraps it for `CodecConfig.h`.
- Gone: `engine/video/CodecConfig.cpp`, all but files and memory of `Mp4.cpp`. The members of `Sample` are in another order.
- A result of Fledge lives only during the next call of the thread. A second call after it needs a copy; one bug of this kind showed up in
  the comparison and is fixed.

Results (Linux container, x64):

- Old and new code in one program: 250 000 movies written, read and damaged, 0 differ; 189 others have a 64-bit number cut in half, where
  the old code took half of it. 400 000 codec records, 0 differ; 5866 others are the refusals in docs/fledge/media.md.
- `tests/fledge/video_file.cpp` records a digest that the old C++ gives too, with gcc and clang.
- CTest: `video_core`, `video_codec_config`, `video_clip`, `video_camera`, `video_player` and the `fledge_` tests pass, without
  `fledge_shaders_gles` (not built).
- WebAssembly in headless Chromium: `tests/video/web/camera_probe.sh`, `encode_probe.sh` and `decode_probe.sh` pass. The last did not link
  before: it lacked `VideoEncoderWeb.cpp`.

- With `nemimcp`: `audio_sound_space_mcp`, `audio_contact_sound_mcp`, `audio_sound_gen_mcp`, `voice_mcp` and `video_ops` pass.

NOT RUN: `video_clip_ops` and `video_demo_frames` (skipped here), MSVC, macOS, iOS, Android, the system codecs there, the whole suite.

Next: `engine/net` — reliable delivery, WebSocket frames, then messages and rollback.
