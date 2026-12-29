# fledge-media: the online service and the video player

Owner: engine. Branch `claude/project-thread-d9hega`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. After fledge-media-links.md.

- `engine/fledge/online.fdg`: the requests of the online client, what the answers mean, the test of a save's numeric mode, the measuring of servers.
  `engine/net/online/Online.cpp` sends, keeps the state and calls back. `OnlineLua.cpp` goes with the rest of the Lua.
- `engine/fledge/video_player.fdg`: which picture is decoded and shown. `engine/video/VideoPlayer.cpp` has the reader, the thread and the pictures.
- Tests with the sums of the C++ of before: `tests/fledge/online.cpp`, `tests/fledge/video_player.cpp`.

Checks on Linux, old against new, same results: online 3200 random scenes, and a probe of two servers on this computer; video 1800 random scenes
without a thread, the same speed, memory constant over 600,000 steps; with a thread every picture was that of its time.

Not run: the engine as a whole after the merge, a real online server (`online_backend`), a browser, a phone.

Next: the client of a match and what is left of the sound; the match server waits for Fledge PR 124 in the compiler.
