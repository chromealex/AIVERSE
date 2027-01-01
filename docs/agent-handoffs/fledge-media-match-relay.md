# fledge-media — a running match on the server, pictures of decoders, the mix of music

Owner: engine. Branch `claude/project-thread-d9hega`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. After fledge-media-field-edits.md.

- `match_relay.fdg`: one step of a match (common speed, stop of a pause, final ticks, who is sent what, the result), order of the commands of a
  tick, which commands count, votes of checksums, who moves the computer players, who left, pauses and edits during one.
- `video_planes.fdg`: pictures of decoders and cameras in the planes of a frame.
- `music.fdg`: parts of a piece summed up and made louder together.

Checks: `tests/fledge/server_relay.cpp` plays 120 matches with random clients (late input, lost lines, foreign commands, pauses, other speeds,
hosted battles) and holds the sum of every message of the C++ code; 400 more were compared by hand. `tests/fledge/video_planes.cpp` holds the
sums of random pictures and of four pieces of music. Times: docs/fledge/media.md.

NOT RUN: MSVC, MinGW, macOS, iOS, Android, a browser, Studio, a real camera.

Left in C++: rooms, connections, seats before a match, reports for the back end, files of replays and ratings.

Next: what waits for the next compiler, `Online.cpp` with `Json`, state of clients and servers when their callers are Fledge.
