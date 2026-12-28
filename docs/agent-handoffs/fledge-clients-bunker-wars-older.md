# fledge-clients, stage 3: Bishop and Ashley, the older computer players of Bunker Wars

Owner: engine. Branch `claude/project-thread-y0t1j4`, goes into `claude/project-thread-85kgdi`, target `6.0.0`.

- `games/bunker-wars/fledge/bishop.fdg` (the look at the map, clusters, groups for defence, support and attack, what to build) and
  `ashley.fdg`. `BwAIBots.cpp` keeps the clocks, the tasks and the commands.
- `native/bw-ai/BwAIFledge.h`: the rows of the battle and `bwAsk`, one way to call every function of the library.
- Bishop's danger of towers, attack value and time to defence were counted at every look and read by nothing: not moved.

Results (Linux container, x64, GCC, Release):

- 48 matches of all players and 160 of Bishop and Ashley (random points, profiles, triggers) against the C++ before: commands, saved states
  every 20 ticks and final checksums are the same.
- 39 microseconds a tick for both players, before 404; 48 with the C++ and the table of routes kept.
- `bunker_wars_ai`, `bunker_wars_mind` (recorded groups of Bishop and steps of Ashley, exact and float library), `fledge_planet_map` and `fledge_view_scripts` pass. `BwAIBots.cpp` and `BwAIWorld.cpp` also pass a syntax check in float mode.

NOT RUN: WebAssembly, MSVC and MinGW, macOS, iOS, Android, the whole CTest suite.

Next: the casters of skills (`BwAISkills.cpp`), openings and triggers (`BwAIScript.cpp`), the data of the module (`BwAIData.cpp`).
