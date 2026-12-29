# fledge-actors — stage 28: cars with a type and races in the match of people

Owner: engine. Branch `claude/project-thread-otji7q`, goes into `claude/project-thread-85kgdi`, target `6.0.0`.

- `engine/fledge/game/actor_vehicles.fdg`, `vehicle_files.fdg`, `race_files.fdg`, `vehicle_host.fdg`: see docs/fledge/actors.md, "Cars and races".
- Found: `game/vehicle_systems.fdg` lets a parked car sleep when the square of its speed is nothing, the C++ before only when the speed is. A car that is
  pushed very slowly stays where it is. `vehicle_host.fdg` has it right; the grid is to change over to it (game logic thread).

Checked on Linux, fixed point: 88 matches with cars, all kinds of vehicles, surfaces and races, 23711 ticks, and 104 matches of the thirteen kinds before,
25073 ticks: checksum and events after each tick equal those of the C++ before (with the steering of 6.0.0). `module_tests.py actor_match` has 14 matches.

NOT RUN: numbers with a floating point against the C++ before, faults in the files of cars and races, reading the bytes back, the view of a race, a full
configuration and build and the tests of the merged tree (main port thread), Studio, WebAssembly, MSVC, macOS, iOS, Android, `check_feature.py`.

Next: bots, ways of moving, regions and saves of the match.
