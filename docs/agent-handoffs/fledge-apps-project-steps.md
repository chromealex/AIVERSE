# fledge-apps, stage 49: steps of the project migration

Owner: apps. Branch `claude/project-thread-cysi54`, after docs/agent-handoffs/fledge-apps-atlas-rules.md, target `6.0.0`.

- `apps/editor/fledge/project_steps.fdg` says what a file of a project is, changes the old names in it (code, CMake targets, maps, rules,
  actors, direct control, contexts of input), writes the project file and the report. The reader of files about input is that of the engine:
  `input_file.fdg` and what it uses are links, as `game_data.fdg` is.
- `tools/migrate/ProjectMigrate.cpp` (541 lines before, 280 now) looks for files, reads and writes them, and follows the includes of the rules.
  `ProjectSteps.{h,cpp}` are the calls.

Results (Linux container, GCC): the C++ before and Fledge on 14000 random projects of up to 30 files (broken JSON, comments, texts that are not
UTF-8, two project files, links): same reports and edits, every fourth also written and compared. One difference in 1 of 7000: a project
file with a number like `-` stopped the C++ with an uncaught error, now the file counts as one without a format.
`tests/fledge/project_steps.cpp` has the digest of the C++ before (dc3b55c954f6421e) and passes, `project_migrate_test`: 0 failures, both linked
by hand. Times, best of five, before and now: 85 MB of maps 43 and 39 ms, five files of native code 1.1 and 0.8 ms, four small examples
0.05-0.17 and 0.05-0.10 ms.

NOT RUN: the full build and CTest of this stage, `tests/project_migrate_template.py`, the dialog in Studio, WebAssembly, MSVC, macOS.
