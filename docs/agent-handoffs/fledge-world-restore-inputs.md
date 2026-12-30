# Fresh restore verification from the original project

Branch `codex/nemi-planet-headless-physics`, base `e4c58bf278`, implementation
`2940e53b35`. Last shared progress.py reading was 31.3% switched and 58.3% written.

## Native contract

`apps/headless/main.cpp` verifyRestore builds its third world from the map
and composed rules used at the start of the match. The Fledge CLI previously
reopened game.json, rules and the map. A new export during a run could invalidate
the check even though the simulation and its save still agreed.

`game/headless_cli.fdg` now passes the prepared wish to `game/headless_project.fdg`
restart. Fresh setup uses the original documents, including embedded script
sources. Script registration creates independent state. Runtime asset requests
still use the supplied reader. Snapshot, archive, CLI and COW formats are unchanged.

## Checks on macOS ARM64

- Compared a C++ reference from `257968fad3` and the standalone Fledge CLI
  on a disposable two-hall fixture, 3 seconds, --verify-restore-ticks 30.
  A save at second 1 replaced one of three disposable project files.
  Ordinary and COW runs both used to fail fresh setup in all three cases.
  After the change all 16 cases matched on exit, output and errors, excluding
  elapsed time. Controls included a regular save, no save, zero checks,
  an out-of-bounds interval and a check ending at the last tick.
  Successful checksums were `af6e29cea09f6b99`.
- Tests staged together for headless_restore, headless_lab, headless_project
  and headless_cli passed 354 cases. Three restore-filtered float cases passed.
  The lab test also verifies separate script logs and no source reread.
  A test callback using fail as an expression initially failed type checking.
  A named throwing function fixed the test.
- Release wall time in ms, median of seven warm launches with rotating order,
  seed 1 and one worker. Skirmish ran ten seconds with 50 checks from second 2.
  Lua Lab ran three seconds with 20 checks from second 1.

| Project | Snapshot | C++ | Fledge | Checksum |
| --- | --- | ---: | ---: | --- |
| Skirmish | eager | 55.9 | 48.0 | b0c51ced12013791 |
| Skirmish | COW | 54.9 | 45.5 | b0c51ced12013791 |
| Lua Lab | eager | 42.8 | 34.6 | 9d04f38e0e5c886a |
| Lua Lab | COW | 43.0 | 34.7 | 9d04f38e0e5c886a |

An older Fledge Release candidate measured 49.2 and 48.7 ms on Skirmish.
It was excluded on Lua Lab because its checksum differed. The current build
matched C++ there. The in-game timer excludes startup. On Skirmish at
0, 1, 50 and 150 checks the C++ medians were 14, 18, 35, 77 ms and Fledge
14, 20, 37, 81 ms. The total wall time advantage includes faster startup.

Next check the duplicate parsing of prepared grid maps in match setup.
