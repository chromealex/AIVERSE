# Faults of the systems of a match in Fledge, found by the tests of games

Branch `claude/project-thread-1rl4ex`, into `claude/project-thread-85kgdi`.

How they were found: every test of `nemi_tests` in a process of its own (940), and each test that steps a match once with the C++ of before the move
and once with the Fledge of now, with the checksum printed after each step (the linker wraps `Simulation::step`).

Mended:

- adding to a key that is not in a map yet (shops, tolls, settled units, damage on its way, time of a game, recruits, corners of a sea);
- `std::swap` with a random place: the place was drawn twice (effects, jobs of people);
- a `break` inside of an `if` of a `case` left the loop around the `switch` (robbers and the police that guards them);
- a bound of a loop that changes in its body (events of a projectile that bounces);
- a function that gives a reference gave a copy (custody cars);
- 16 bits that wrap (blocks of a map), numbers of weapons in a hit from C++, a loop that took a boss out of a cast by the number of a dead unit;
- `UnitTests.h` takes the match back after a step, so a `World&` kept by a test is not old.

Results (Linux container, x64, GCC): of 940 tests 30 failed before; 27 of these pass now. `grid_fields_perf_256` asks for the speed of C++, and
`navmesh_rts_matches_deterministic`, `sample_games_bot_matches_deterministic` need more than 100 s; speed is tuned after the move.
Checksums after each step: the same in all compared tests, up to where the time limit of 100 s cut the slower one off.

NOT RUN: float mode, exported games, Metal, WebAssembly, MSVC, macOS, iOS, Android, GPU, Studio tests.

Next: saves and checksums in Fledge, outcome and statistics, setup of a match, then the world and the simulation.
