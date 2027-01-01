# Replay desync reports · 2026-12-29

Implementation 309e6b48cc.

Started after `fff5612212`. Tracker at this stage was 31.3% switched, 55.4% written.
`engine/fledge/game/headless_replay.fdg` shares file, data and build validation with
`engine/fledge/game/headless_desync.fdg`. The latter follows `apps/headless/main.cpp`,
`engine/net/lockstep/Desync.cpp`, `Simulation::checksumSections` and `engine/core/Hash.h`.
It replays commands up to the smaller of the requested tick and end tick. Section boundaries
come from the existing match hash stream. The existing `desync.fdg` codec handles both the
CLI section reports and incoming reports with debugger values.

## Native comparison

Recorded sample.rpl with the existing Mac C++ nemi_headless executable using the script-free
rules and map in `tests/fledge/modules/headless_desync_test.fdg`, seed 7, zero workers and
a one-second limit. The only scout won at tick 1. Captured four reports in fixed mode.
For reproducible whole-file FNV-1a checks, replaced just the length-prefixed native build
identifier in each reference with `fixture`, also used as the test's build identifier.
The production encoder keeps the actual host build.

| Capture | Tick | Sections | Bytes | FNV-1a 64 |
| --- | ---: | ---: | ---: | ---: |
| detail 1, at 0 | 0 | 43 | 1504 | 17910538248105626041 |
| detail 2, at 0 | 0 | 44 | 1534 | 3056889337123802235 |
| detail 2, at 50 | 1 | 44 | 1534 | 3591972324698970148 |
| default with state | 1 | 44 | 4951 | 6581717532197494531 |

All four matched. Native tick checksums were `fdb76ae91d029c24` and `4b6c7f2205ff9914`.
Compared the native diff text for detail changes (game.units and game.unit #2),
different ticks (sim.tick and sim.players), and two synthetic value-bearing reports
(time value 0, 1 vs 2). Tested identical reports, changed headers, missing files,
truncation, data changes and failed writes.

## Checks and next step

Linked the module tests temporarily into `engine/fledge` and used pinned `fledge test --in`.
Desync passed 4/4 default and 4/4 float. Existing headless replay tests passed 2/2 default.
Native binary comparisons apply to fixed mode. The first fixture used a leading dot
in its in-memory rules key, fixed to match the composed source reader. Direct checks must
use the linked entry for engine imports. Formatter and linked check passed.
CLI integration and the complete module run remain with the integration owner.
