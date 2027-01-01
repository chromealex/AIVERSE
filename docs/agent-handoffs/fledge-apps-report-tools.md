# Shared offline headless reports

Implementation 06231143f4, base 198fb1a974. The C++ runner now delegates
--desync-diff and --playtest-report to the same Fledge handlers as the
standalone executable. The native runner still captures replays and runs
custom C++ projects. The first static library build imported simulation
globals that cannot live in a library. Splitting lockstep_capture from the
codec and offline_reports fixed generation. The first hash_sections test
still called the old private helper. It now tests the shared function.

Tests on Apple arm64 Release

- Rebuilt both standalone variants. Headless CTest passed 23/23 fixed,
  13/13 float. The native OFF build passed with a linker alignment warning.
- tests/tools/fledge_headless_report_tools.py compared the preserved native
  executable with both rebuilt native and standalone fixed binaries on
  skirmish. Exit status, stdout, stderr, run sorting, precedence, corrupt
  input and the three report files agreed. Replay reports included a
  saved state and four equal, different, incompatible and truncated cases.
- module_tests.py passed headless_desync, headless_playtest_files,
  time_travel, desync_shared, headless_cli, hash_sections and map_hosts.
- Rotating 45 measured processes each after warmup, old C++ / new native
  host / standalone Fledge median wall ms were 16.68 / 16.63 / 4.68 for
  comparing identical reports and 20.49 / 20.55 / 9.22 for 300 JSON runs.
  The native host was 0.06 ms slower on the latter, so only standalone
  has a clear speedup on both tasks. An earlier 15-sample run also showed
  a small native report regression (20.08 to 20.31 ms).
- The old report writer ignored output stream failures. Both runners now
  diagnose failed writes using the standalone error path. Recheck on
  Windows and sandboxed platforms before removing remaining native hosts.

Progress at 06231143f4 was 31.4% switched and 58.6% written, with 21 fewer
legacy lines counted by progress.py.
