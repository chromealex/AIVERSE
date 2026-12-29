# fledge-actors — stage 26: a match of people as a whole in Fledge

Owner: engine. Branch `claude/project-thread-otji7q`, goes into `claude/project-thread-85kgdi`, target `6.0.0`.

- `engine/fledge/game/actor.fdg` begins a match, takes keys, does the tick and the checksum; `actor_host.fdg` holds it, the other `actor_*.fdg` are its
  parts. No C++ calls it: it waits for the setup of a match in Fledge (thread of the game logic).
- `tools/fledge/module_tests.py` also gives the tests the folder `game/` and text files.

Checked on Linux with the interpreter and the plain native build, fixed point: 216 matches of nine kinds, 51763 ticks, checksum and events after each
tick equal those of the C++ before (with the steering of cars that 6.0.0 turned to the right). `module_tests.py actor_match` passes.

NOT RUN: numbers with a floating point against the C++ before, the optimised build of the library, a full configuration and build and the tests of the
merged tree (main port thread), Studio, WebAssembly, MSVC, macOS, iOS, Android, `check_feature.py`. Not compared by matches: the three answers to a grid
(`grid_people`, `hurt`, `line_clear`).

Next: last standing, vehicles with a type and races, computer players, `locomotion`, regions and saves on the same `Host`.
