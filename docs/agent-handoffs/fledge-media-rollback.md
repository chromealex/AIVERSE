# fledge-media: matches that go back

Owner: engine. Branch `claude/project-thread-d9hega`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. After fledge-media-clips.md.

- `engine/fledge/net_rollback.fdg`: the course of `RollbackSession`: confirmed ticks, when to step, stall, catch up or go back, checksums, the result.
  `engine/net/Rollback.cpp` has the simulation, its saved states, the commands and the callbacks; numbers that others read stand in `Facts`.
- What the simulation or a callback throws does not go through Fledge: it is kept and thrown again after the call.
- Test with the sum of the C++ of before: `tests/fledge/net_rollback.cpp`, a small game with late commands, pauses, speeds and new connections.

Checks on Linux, old against new: 60,300 random matches, all states, frames, checksums and results the same; 0.25 us more for an update.

Not run: the engine as a whole after the merge, `nemi_net_tests` with this part, a match over a real network.

Next: the client of a match (`NetClient.cpp`), small files of the network that have no Fledge yet, what is left of the sound, the web files.
