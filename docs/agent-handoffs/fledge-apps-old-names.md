# fledge-apps, stage 12: old names in projects

Owner: apps. Branch `claude/project-thread-cysi54`, after docs/agent-handoffs/fledge-apps-cells.md, target `6.0.0`.

- `apps/editor/fledge/old_names.fdg` behind `apps/editor/fledge/OldNames.h`: finds members in JSON with comments, whole words, the name
  of the engine before 6.0 in code, targets that CMake commands link and global functions in Lua, and changes only the names.
- `tools/migrate/ProjectMigrate.cpp` keeps the steps: which files, the report, InputFlow checks, reading and writing.

Results (Linux container, GCC, -O1): 600000 random texts (JSON with comments, code, CMake, input profiles) with the C++ before and with
Fledge: texts, counts, messages and errors are equal; 118805 of them had something to change, in each of the seven kinds.
`tests/project_migrate_test.cpp`: 0 failures. `fledge test` 2 of 2.

NOT RUN: `nemibuild` and Studio builds with this stage, WebAssembly, MSVC, macOS, iOS, Android.
