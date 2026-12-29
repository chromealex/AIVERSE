# fledge-media — showing and recording a video

Owner: engine. Branch `claude/project-thread-d9hega`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. After fledge-media-platform.md.

- `video_colour.fdg`: YUV to RGBA and back, half size, nearest size. The GPU version was Fledge already.
- `video_play.fdg`: the clock, the due picture, the mixer's voice as the clock, plain sound, cameras and the tables their JPEG pictures lack.
- `clip.fdg`: recording: size, which pictures are taken, what an instant replay keeps, the entries of its file.
- `engine/video/*.cpp` keep encoders, decoders, files, threads and locks. `VoiceClock` in `VideoClock.h` was code inside `VideoSystem.cpp`.

Checks: one program, built with the old and the new files, gives the same sums with gcc 13 and clang 18, also for the files of 60 recordings.
`tests/fledge/video_show.cpp` is that program with the sums of the old C++.

Times and what is slower: docs/fledge/media.md.

NOT RUN: MSVC, MinGW, macOS, iOS, Android, a browser, a real camera, a platform encoder, the GPU comparison of the colours.

Left in `engine/video`: `VideoSourceDocument.h` (waits for `Json`), `VideoOverlay.h`, `VideoScreen.h`, `VideoFrameReader.cpp`, JPEG.

Next: voice chat, then the server of a match.
