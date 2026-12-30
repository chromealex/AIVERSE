# Select standalone headless for local Fledge views
Apps, claude/project-thread-85kgdi.
Implementation 93b110ad2c.


Compared engine/game/Script.cpp scriptFiles and game/battle_project.fdg.
Select by referenced files instead of four repository paths. Only game
projects with a local scripts/view directory of declared Fledge files qualify.
Reject extra sources, links, Lua dependencies, native inputs and simulation
hooks, including on secondary and unlisted maps. Keep the build-time guard.

tests/tools/fledge_headless_data.py passed with the pinned checkout including
external views, cache changes, four demos and rejection cases. Copied the
voce-speech project outside the repository and added a second view in the
map plus a repeated rules view. fledge_headless_examples.check verified
byte-identical saves and AI data, restore and loading in both directions
against C++ 257968fad3. At 15 seconds seed 7, fixed edd0daa6ab829bcc,
float 69a7165d589fffa1. Release headless_speed.py, six alternating pairs,
2400 ticks, seed 1. Median loop 3 ms C++ and 2 ms Fledge in each mode,
p95 1 us for both. No rendering tested.

Progress 31.3% switched, 58.1% written. Next raise the pinned compiler
for Box3D after the checks on Fledge PR 149. All 36 active checks passed,
10 skipped, merged at 82c0dd9f.
