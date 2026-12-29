# fledge-clients, stages 36 to 38: progression, dead ends, campaigns

Owner: engine. Branch `claude/project-thread-y0t1j4`, goes into `claude/project-thread-85kgdi`, target `6.0.0`.

- 36: `progression_rules.fdg`, called by `engine/game/ProgressionData.cpp`.
- 37: `softlock_map.fdg`, called by `engine/game/SoftlockMap.cpp`; the host answers about the grid and solves puzzles.
- 38: `campaign.fdg`, called by `engine/game/Strategic.cpp`. C++ keeps the World with provinces, armies and factions and plays battles as matches.

Results (Linux container, x64): old and new agree on 122 000 documents of progression, 13 500 maps and 72 000 campaigns, 2 300 battles as matches among
them; numbers and known differences are in `docs/fledge/clients.md`. `fledge_campaign_treaties` (digests), `strategic_ai_diplomacy` and `softlock_map`
pass, linked by hand against the libraries of the merge before.

NOT RUN: `nemi_tests` with these stages, a run with `Real` = `FloatReal` (it compiles), web, macOS, Windows, Studio.

Next: how a map of planets is read (`engine/game/Planets.cpp`), then what is left of the small tools.
