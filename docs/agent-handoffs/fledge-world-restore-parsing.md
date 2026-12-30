# Prepared grid setup for ordinary and fresh matches

Branch `codex/nemi-planet-headless-physics`, base `41d297b9cd`, implementation
`f1394fec91`. Last shared progress.py reading was 31.3% switched and 58.3% written.

## Scope

Native `apps/headless/main.cpp` uses parsed rules and map documents for
GameCore setup. Fledge parsed those documents to select the host and then
parsed both strings again on the grid path. `game/headless_project.fdg`
passes its nodes to `game/match_setup.fdg` begin_loaded. The common path
still resolves inheritance and map overrides before registering project
policies and systems. No mutable game state is cached across launches.

The added headless_project test poisons the source strings after parsing,
checks the next ten tick hashes and verifies rejection of forbidden per-map
type overrides. Staged headless_restore, headless_lab, headless_project,
headless_cli, headless_generate and headless_playtest tests passed 360 cases
together. The new focused case also passed in float mode.

## Release comparison

Same cases and CPU as [the restore input check](fledge-world-restore-inputs.md).
Each row shows native C++ `257968fad3`, Fledge `2940e53b35` and this change.
Medians of 15 warm launches in rotating order, in milliseconds. Wall time
includes startup. The runner reports sim time rounded to whole milliseconds.

| Scenario | Wall C++ / before / after | Sim C++ / before / after |
| --- | --- | --- |
| Skirmish, 50 checks | 53.0 / 44.5 / 44.1 | 35 / 37 / 36 |
| Skirmish, 50 checks, COW | 53.6 / 44.5 / 44.1 | 36 / 37 / 36 |
| Lua Lab, 20 checks | 42.8 / 34.1 / 34.0 | 23 / 25 / 25 |
| Lua Lab, 20 checks, COW | 42.5 / 34.1 / 33.1 | 24 / 25 / 24 |

All runs agreed on the results and output after normalizing timing.
Startup varied considerably. An initial nine-run Lua Lab eager median
was 129.9 ms with a 24 ms sim median. Repeated the entire four-case matrix
with 15 samples. Wall time for that scenario ranged from 41.8–419.4 ms
for native and 32.7–307.3 ms for the new runner. Small differences should
be interpreted cautiously. The new process was faster overall by median.
A 1–2 ms internal timing gap remains for eager checks.

Next run the full integration gate and repeat measurements on an idle host.
