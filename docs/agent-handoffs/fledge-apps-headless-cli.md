# Headless game loop, 2026-12-29

Port `b241baf42e`, Fledge `daf7494932`. The branch measurement from
`python3 tools/fledge/progress.py` was 31.3% moved and 55.4% written.

Compared the normal game route in `apps/headless/main.cpp` with
`engine/fledge/game/headless_cli.fdg`. The loop calls the existing computer
player for each slot before advancing the simulation. It captures timings
only around the step, records absolute checkpoints and saves after the
step. Reuse `headless_report.player` for the grid status at one-minute
intervals and at the end. Count per-seat commands from the executed stream.
Quiet runs still report the result, player activity, events and checksum.

`tests/fledge/modules/headless_cli_test.fdg` uses an in-memory project and
byte store. Setup with a zero limit creates no replay. At 20 Hz the match
saves on tick 40 and stops at 60. The recording plays back with all three
checkpoints and the same checksum as the resumed match. The text log repeats
the last sample. The test also checks 60 timing records, the final building
counts and rejection of changed game files and missing replays.

The first version used an unavailable round function. The final code uses
the existing places formatter. A boolean structure field in the fixture
produced a mobile unit instead of a building. The test now uses the structure
object with its footprint as read by rules_game. The pinned formatter passed.
Direct module testing passed 214/214 in the default configuration, 212/214
in float. Only the two existing game/match_setup checks at 361 and 381 failed.

This stage did not run the old headless binary. CMake continues to select
it. Still missing are scripted games, actor and voxel routes, generated maps,
worker scheduling, verification of restore, desync diagnostics, profiling,
playtest and softlock modes, raid and progression detail. The standalone
host buffers stdout until completion. Keep the native route until these
modes are ported and the old and new programs agree on real projects.
