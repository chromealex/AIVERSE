# fledge-actors — stage 30: ways of moving in the match of people

Owner: engine. Branch `claude/project-thread-otji7q`, goes into `claude/project-thread-85kgdi`, target `6.0.0`.

- `engine/fledge/game/actor_modes.fdg`: see docs/fledge/actors.md, "Ways of moving in a match of people". `actor_host.fdg` has the field `modes`.

Checked on Linux, fixed point: about 160 matches of thirteen kinds with random settings of `locomotion`, ledges, lakes, rivers with a slope, seas and
waters of entities, about 39000 ticks: checksum (with the state of every body) and events after each tick equal those of the C++ before. Ledges,
swimming, mantling, dashes, sliding and running on walls, ropes and gliding all came up. `module_tests.py actor_match` has 20 matches.

NOT RUN: numbers with a floating point against the C++ before, reading the bytes back, a full configuration and build and the tests of the merged
tree (main port thread), Studio, WebAssembly, MSVC, macOS, iOS, Android, `check_feature.py`.

Next: saves, regions and streaming of the match.
