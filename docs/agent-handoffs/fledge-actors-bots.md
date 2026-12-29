# fledge-actors — stage 29: players of the computer in the match of people

Owner: engine. Branch `claude/project-thread-otji7q`, goes into `claude/project-thread-85kgdi`, target `6.0.0`.

- `engine/fledge/game/actor_bots.fdg`: see docs/fledge/actors.md, "Players of the computer that think". `actor_host.fdg` has the fields `minds`, `pace`.

Checked on Linux, fixed point: about 400 matches of twelve kinds with thinking bots, random settings, houses with stairs, buildings of the grid
beside them and bots far from all players, about 97000 ticks: checksum (with the memory of every bot) and events after each tick equal those of the
C++ before. Matches without them (kinds 0 to 3) still equal. `module_tests.py actor_match` has 18 matches.
`fledge test game/actor.fdg`: 104 passed with fixed and with floating point.

NOT RUN: numbers with a floating point against the C++ before, reading the bytes of a memory back, a failed making of the rooms, a full configuration
and build and the tests of the merged tree (main port thread), Studio, WebAssembly, MSVC, macOS, iOS, Android, `check_feature.py`.

Next: ways of moving, regions, streaming and saves of the match.
