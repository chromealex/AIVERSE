# Playtest reports from parsed runs

Base 5c68625bb9. Registration d752c506c0. Implementation d93f4c7099.
Shared measurement 31.4% switched, 59.3% written.

## Scope

Compared engine/playtest/PlaytestReport.cpp with playtest_report.fdg and
game/offline_reports.fdg. The Fledge caller now packs parsed runs once
using game_access. It obtains the summary as a document, appends that
summary to the row store after any edits and builds one set of named runs
for both pages. Rendering each page uses independent output so either
can be requested again. This removes two run-list JSON scans and the
summary text round trip from the offline CLI path. The row inputs to the
existing native entry points are unchanged. Classification of an individual
document uses the original typed integer conversion.

## Validation

- Built only tests/fledge/playtest_report.cpp and the original
  PlaytestReport.cpp, Json.cpp and Fixed.cpp with the existing Fledge
  archive. In fixed and float the C++ matrix passed the historical digest
  8c6537d1c2564a17 for 50 successive prefixes.
- tests/fledge/modules/playtest_report_test.fdg matched that same digest
  in both modes. The pinned interpreter passed 20/20 per mode, including
  empty inputs, optional softlock, failure precedence, UTF-8, escaped
  text, the original row API, repeated rendering and an invalid result.
- headless_playtest_files_test passed four playtest files cases per mode.
  headless_playtest_test passed observed headless files, playback and report
  in both modes. No broad build or native timing comparison was run.

PlaytestReport.cpp is Ready for the switch of remaining native callers.
Playtest.h also describes the observer and is a separate ownership unit.
Keep the original adapters until their callers switch.
