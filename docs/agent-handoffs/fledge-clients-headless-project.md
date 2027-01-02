# Headless initial match · 2026-12-29

Port `2861353a7d` based on `d26d9a593b`. Compared `play`, `loadMap`, `loadRules` and
`replaySimulation` in `apps/headless/main.cpp`, and the SimConfig defaults.
`engine/fledge/game/headless_project.fdg` opens an ordinary grid game with
the manifest's first map or the explicit map, prepared tiles and composed
rules. It carries the selected paths forward for recording. Restore reads
the recorded files without consulting game.json and resolves dependencies
relative to the rules directory. Playback checks belong to headless_replay.
The offline defaults are 20 Hz and two ticks of delay. Both routes stop at
tick zero. The normal route also applies flow and planet HPA overrides.

From the engine package, direct `fledge test` with `--filter "headless project"`
on `tests/fledge/modules/headless_project_test.fdg` passed 3/3 in fixed and
3/3 in float. Tests cover a rules include, one unit, input overrides, a
replay without a manifest, changed seed/rate/delay and explicit refusals.

A temporary fourth test put the heat/ground/physis fixture from
`game/match_setup.fdg` through the same file reader. In fixed mode its
tick-zero checksum matched the recorded GameCore.cpp value
433308118526272052. The initial float comparison against this fixed value
failed. Both direct match_setup.begin and the new route produced
16137395712086727853 in float, the pre-existing result documented in
`fledge-clients-battle-bot.md`. No original assertion was modified.
No new native build, full suite or simulation steps in this stage.

The standalone host lacks compiled gameplay scripts and a voxel host.
These and CLI-generated map files are refused explicitly. Next wire
the generated map output and the project-specific script factory. Worker
scheduling and COW snapshot storage remain host concerns.
