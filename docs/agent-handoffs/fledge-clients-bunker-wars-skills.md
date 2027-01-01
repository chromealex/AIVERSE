# fledge-clients, stage 4: the skills of the computer players of Bunker Wars

Owner: engine. Branch `claude/project-thread-y0t1j4`, goes into `claude/project-thread-85kgdi`, target `6.0.0`.

- `games/bunker-wars/fledge/skills.fdg`: where and when each of the skills is cast, the heat map of units, the group that a skill helps, when the
  big gun is worth it, where hypnotised units go. `BwAISkills.cpp` reads from the rules what an ability does and casts.
- `BwRows` is built once a tick, its points again only after an own command, and its lists are used again by the next tick.
- Old faults that were kept, as they change matches: see "Bunker Wars" in `docs/fledge/clients.md` (Panic, IgnoreDefence, BreakAllMagic).

Results (Linux container, x64, GCC, Release):

- 301 matches with random skills, effects, points and players against the C++ before: commands with their places and targets, saved states every
  20 ticks and final checksums are the same.
- Skills of one player take 1.6 and 1.9 microseconds a tick in two sets of matches, before 1.5 and 2.1 (best of five runs).
- `bunker_wars_ai`, `bunker_wars_mind` (recorded casts, exact and float library) pass.

NOT RUN: WebAssembly, MSVC and MinGW, macOS, iOS, Android, the whole CTest suite, the game on a screen.

Next: openings and triggers (`BwAIScript.cpp`), the data of the module (`BwAIData.cpp`).
