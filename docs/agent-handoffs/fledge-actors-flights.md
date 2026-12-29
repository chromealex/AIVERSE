# fledge-actors — stage 5: programmed shots

Owner: engine. Branch `claude/project-thread-otji7q`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. Times: docs/fledge/world.md.

- `flights.fdg`: one tick of a shot with a program: harm, speed and width that change, split at once or after a time, jump from one to the next,
  fly through, homing. It asks the world by callbacks (targets near, a wall, a hit) and once again only after a hit.
- `ActorProjectiles.cpp` fills the numbers and answers. `engine/sim/ProjectileProgram.h` stays for the shots of the grid
  (`engine/game/ProjectilePrograms.cpp`, game logic thread); it can call `flights.fdg` too, and then the header goes.
- `tests/fledge/match_people.cpp`, kind "programs": 11305 splits and 3691 jumps.

Checked on Linux, gcc, Release, before the merge with the shared branch: the digest of the C++ on 24 matches.
The merged tree was checked by syntax only; its full build and tests are run by the main port thread.

NOT RUN: numeric mode float of a whole match, Metal, WebAssembly, MSVC, macOS, iOS, Android, Studio, `check_feature.py`.
