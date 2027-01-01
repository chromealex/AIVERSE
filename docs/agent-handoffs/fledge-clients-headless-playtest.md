# Observed headless matches and reports · 2026-12-29

Port `40e8cb58ad` with project preparation in `494620130e`. Started at `3c1d2062f8`. Compared runPlaytest, playtestReport and runSoftlock
in `apps/headless/main.cpp` with `tests/playtest_headless.py` and the headless
cases of `tests/softlock_mcp.py`.

`engine/fledge/game/headless_project.fdg` exposes the same prepared match
to the normal host, playtest and softlock. `game/headless_playtest.fdg`
owns the file and console protocol for all three commands. The observer
and its twin use game/playtest. Every second the driver receives a flushed
progress line. Every 30 seconds it gets a partial replay. The final replay
replaces that checkpoint, and a successful run writes the metadata, PNGs
and driver output. Report generation sorts JSON runs before passing them
to playtest_report. The softlock solver lives in game/headless_softlock.
Its exit codes are 0 for safe, 1 for stuck or no goal, and 2 for undecided.

Direct filtered tests in `tests/fledge/modules/headless_playtest_test.fdg`
passed 2/2 each in fixed and float. A temporary directory held the real
project and outputs for two seeds. The observed checksum matched plain
play, the saved replay verified, PNG signatures and summary pages matched
the expected protocol, and the second run disabled pictures and the twin.
Also checked a stale partial file, empty reports and softlock status codes.
A temporary extra test using RULES and MAP from `tests/softlock_mcp.py`
passed 1/1 in each mode. The original vault returned stuck with a PNG and
the moved key made it safe.

No full build or installed skirmish-template driver run here. Verify the
standalone CLI with `tests/playtest_headless.py` once the host is linked.
The tests above do not simulate process termination. The host still needs
compiled scripts for scripted projects. Required final replay, picture
and report write failures return errors instead of advertising missing files.
