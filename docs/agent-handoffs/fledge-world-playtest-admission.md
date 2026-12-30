# Headless playtest admission

Implementation 9af6df39d1.

Base `bd2d0c4e1e`. Shared progress 31.3% switched and 57.5% written.

## Native comparison

In `apps/headless/main.cpp`, play first sets up the game and reports
generation. Softlock and zero duration take precedence over benchmark
checks. With any benchmark requested, a voxel host without a grid exits
2 before runPlaytest creates output directories. A grid host can proceed
with observation even if a benchmark flag is also present.

`engine/fledge/game/headless_playtest.fdg` checks the actual launched
GameCore through headless_options.validate_grid. The manifest module alone
cannot identify a voxel world. The observer now receives the same run and
scripts through playtest.observe_started. Replay verification still opens
a fresh host. The playtest generation report comes from the current host,
so headless_cli no longer starts another match for that report.

## Checks

Both original regression cases failed because the output directory was
accessed first. The pinned interpreter passed 3/3 fixed and 3/3 float for
the playtest admission filter in
`tests/fledge/modules/headless_playtest_admission_test.fdg`. The output
location deliberately has a regular file as a parent. The tests cover all
three benchmark flags, quiet and setup output, zero seconds and a grid
match with one observed second and one independent verification run.
The initial grid fixture ended early. A timed score victory keeps the match
active through tick 20.

No native rebuild or filesystem report suite ran here. Next run the
compiled playtest driver with generated maps and verify its output files.
