# fledge-apps, stage 44: the report of a playtest

Owner: apps. Branch `claude/project-thread-cysi54`, after docs/agent-handoffs/fledge-apps-faster.md, target `6.0.0`.

`engine/fledge/playtest_report.fdg` makes all of the report of agents that play (docs/playtest.md): the class of a run, the summary with the
balance of slots, the Markdown and the web page. `engine/playtest/PlaytestReport.cpp` only passes the runs.

New for all parts that take a `Json` of C++: `JsonRows` (engine/data/Json.h) gives Fledge the values and texts of a tree in one list, the
`Doc` of `game_rows.fdg`, without writing and reading JSON in between. `game_rows.fdg` moved from the editor to engine/fledge (the editor
has a link) and reads numbers without a text of their own.

Old and new code (Linux container, GCC, -O3): 4 seeds with 6000 random reports each, 204 602 checks: 5 differ, all from one report whose
crashed run has `"result": 1e1`: the C++ did not read the result of a run that crashed, now it is refused as in other runs. Numbers from
2^63 on are shown as 2^63. Best of 200 for 40 runs, before and now: summary 63 and 71 us, Markdown 57 and 45 us, web page 83 and 71 us,
class of a run 0.08 and 0.07 us; the three are always made together: 203 and 187 us.

Checks: `tests/fledge/playtest_report.cpp` has the digest of the C++ before and passes, built by hand. Not run on this commit: the full
build, `playtest_test`, `playtest_headless`, WebAssembly, MSVC, macOS, iOS, Android.

Next step: the summary as rows instead of JSON, then `MechanicComposer`.
