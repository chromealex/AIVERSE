# fledge-media: the recording of clips

Owner: engine. Branch `claude/project-thread-d9hega`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. After fledge-media-online.md.

- `engine/fledge/clip_recorder.fdg`: the course of a recording: when an encoder begins, how a picture gets its size, times and lengths of samples,
  the built-in encoders when one of the system refuses, instant replays, the end. `engine/video/ClipRecorder.cpp` has the encoders, the files, the
  bytes of the samples and the threads.
- The exports `nemi_fdg_clip_ticks`, `_trim` and `_plan` are gone: only the recorder used them.
- Test with the sum of the C++ of before: `tests/fledge/clip_recorder.cpp` with played encoders that are late, refuse or fail.
- One difference: when an encoder for sound fails and has given samples in the same call, they are left out. The C++ put them into the plain sound.

Checks on Linux, old against new: 20,300 random recordings, the same files, replays and states, the same time (11 s each, encoders played);
500 of them with the sanitizers of GCC, no fault; 1.5 million pictures without growing memory of Fledge. `tests/video/video_clip_test.cpp`: all checks passed.

Not run: the engine as a whole after the merge, encoders of a real system (macOS, Windows, Android, browser).

Next: the client of a match, what is left of the sound, the web files.
