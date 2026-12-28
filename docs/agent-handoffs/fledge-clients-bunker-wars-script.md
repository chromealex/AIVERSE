# fledge-clients, stage 5: openings, triggers and giving up of the computer players of Bunker Wars

Owner: engine. Branch `claude/project-thread-y0t1j4`, goes into `claude/project-thread-85kgdi`, target `6.0.0`.

- `games/bunker-wars/fledge/script.fdg`: conditions and deeds of the triggers of a map, how a recorded opening goes on, the conditions for
  giving up, the test attack of map 11001, the mode of a map.
- `BwTrigger::flatten` makes rows of the triggers once, when a map is loaded. The saved state is as before.

Results (Linux container, x64, GCC, Release):

- 300 matches with random triggers, openings and conditions against the C++ before: commands, saved states every 20 ticks and final checksums
  are the same.
- Triggers take 0.66 microseconds a tick, before 0.50, only on maps that have them. A whole tick of both players takes 49, before about 400.
- `bunker_wars_ai` and `bunker_wars_mind` (recorded triggers, exact and float library) pass.

NOT RUN: WebAssembly, MSVC and MinGW, macOS, iOS, Android, the whole CTest suite, the game on a screen.

Next: `apps/client`, the largest part of the area. Of Bunker Wars the state of the players and the reader of the settings stay C++ until
the ECS and the data of the engine are in Fledge.
