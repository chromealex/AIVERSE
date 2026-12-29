# fledge-world — stage 12: traffic, the step of a body and bots that fight

Owner: engine. Branch `claude/project-thread-1rl4ex`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. Parts and times: docs/fledge/world.md.

- `traffic_map.fdg` (streets as rows), `traffic_walks.fdg` (crossings, connected pavements, rings), `traffic_turns.fdg` (axles, radius, wide turns),
  `traffic_routes.fdg` (how a car goes on), `traffic_stops.fdg` (doors, stops, lines). C++ side: `engine/game/fledge/TrafficWays.h`.
- `body_walk.fdg`: one list of numbers holds the body, its rules, a question to the world and the answer, so a step crosses the border once and each
  question needs no copies. The policy of the modes (`stepLocomotion`) is one of the questions.
- `bot_mind.fdg`, `bot_ways.fdg`: `combatantCommand` puts everybody into rows, and Fledge asks for sweeps, places of the patrol and the next step.
- Digests of old and new are equal on random input: `tests/fledge/{traffic_ways,actor_motor,actor_bots}.cpp`.

The files of the bots are written and equal to the old code, but they come with stage 13: the build of this stage has only traffic and the body.

Results on Linux x86-64, fixed mode: `nemi_tests` 280,962 checks, 0 failed; the traffic and body tests and `nemi_actor_tests` pass; of 127 programs of
this area 124 pass, `nemi_compute_gpu_gles` and `nemi_nereid_sea_renderer_test` are skipped (no graphics card), and `nemi_building_authored_world_test`
needs arguments and passes from ctest. The editor core and the client build. A step of a body is 9 to 21 % slower than in C++ (the entry from C++ and the
questions about boxes, see docs/fledge/world.md).

NOT RUN: Metal, WebAssembly, MSVC, macOS, iOS, Android, a real graphics card, `renderbench`, `check_feature.py`. The float mode of these parts is generic code
of the same files, but its test programs did not run: the libraries of this build have the fixed mode.

Next: `SpatialWorld` as an object with state (needs Fledge 103), then the motor and bots ask it without C++; `voxelnav/VoxelNav.h` after the world of
voxels; the logic of games on the ECS.
