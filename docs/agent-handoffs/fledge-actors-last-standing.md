# fledge-actors — stage 27: the last one standing in the match of people

Owner: engine. Branch `claude/project-thread-otji7q`, goes into `claude/project-thread-85kgdi`, target `6.0.0`.

- `engine/fledge/game/actor_standing.fdg`: rules of the match or of the map, the circle, places under fire, crates, the flight in, places of the teams,
  what one of them sees and the bytes of all of it, on `last_field.fdg` and `last_table.fdg`. No C++ calls it: it waits with the rest of the match.
- `tools/fledge/run.py` and `module_tests.py` also take the C files that modules link.

Checked on Linux, fixed point: 72 matches of three kinds, 16634 ticks, checksum and events after each tick equal those of the C++ before.
`module_tests.py actor_match` passes; its record has two of these matches.

NOT RUN: numbers with a floating point against the C++ before, what one sees (`view`) and reading the bytes back, a full configuration and build and the
tests of the merged tree (main port thread), Studio, WebAssembly, MSVC, macOS, iOS, Android, `check_feature.py`.

Next: vehicles with a type and races.
