# fledge-world — stage 17: the systems of a match

Owner: engine. Branch `claude/project-thread-1rl4ex`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. How it works: docs/fledge/world.md, "The systems of
a match".

- In Fledge now: 38 systems of a match on a grid, the commands of players, the computer player, damage, abilities, effects (`engine/fledge/game`, 228 modules).
- C++ of them is gone (21,000 lines). Left in `engine/game`: readers of rules, setup, saves, checksums, statistics, shared matches, the script API, answers for views.
- `tools/fledge/generate.py` makes a library in both number modes into one C file (`BY_NUMBERS`).

Results (Linux container, x64, GCC, Release, fixed point): `nemi_headless` with this code against checksums of the old C++ every 20 ticks: all 31 template
games with a grid match are the same (up to 6000 ticks). Saves at 20 s, loaded and played to 60 s, are the same in skirmish, extraction, lastcolony and
scripted.

NOT RUN: Metal, WebAssembly, MSVC, macOS, iOS, Android, a real GPU, renderbench, the float mode in play, `nemi_tests` at the time of landing, `check_feature.py`.

Next: setup, saves, checksums and statistics of a match, then the world and the simulation; then the match need not cross the border.
