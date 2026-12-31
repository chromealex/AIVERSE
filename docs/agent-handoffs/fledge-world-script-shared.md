# Native script loading and state checks through the match library

Base e00e9b4c43. Core exports 1c64556524 and f1d56998d1, integration
test f499e51ef1, input guards 35ac906168. Pin 7e23e18aa9.
See [blob lookup](fledge-world-blob-key.md), [numeric literals](fledge-world-literal-scan.md)
and [dependency names](fledge-world-required-files.md).

The native host now calls the same Fledge functions for simulation literal
admission, dependency path normalization and serialized state queries.
It keeps the VM, reader and lifetime of the borrowed input. The first
marker search skips calls for sources with no dependencies. Blob keys use
the same zero-terminated length as the original C++ query. Lua sources and
stored strings have explicit byte counts. The literal guard rejects a failed
export before entering Lua. Script.cpp has 94 fewer lines. It still owns
other operations and remains outside the Ready list.

## Integration results on macOS arm64

- Regenerated nemi_game_fdg and compiled the game unit and changed Script.cpp
  in both numeric modes. Linked against the cached Release libraries, with
  the original Script.cpp rebuilt from the base as control. The linker capped
  common section alignment at 0x4000. CMake rebuilt both standalone runners.
- Original and switched script_data and livepatch_lua_twin passed in each
  mode, including save continuation, dirty keys, rollback and rejected edits.
  New reads cover dependencies in a cycle, missing optional files, reentry,
  physical lines, embedded zero bytes and different view/simulation policies.
  script_queries.py found 113 query registrations without direct GameCore access.
- module_tests.py lua_tokens required_files script_blob headless_generate
  passed. The native oracle runs agreed on 288532 blob queries, 30012 literal
  inputs and 16435 dependency cases. Repeated isolated scanner timings on the
  nine-script corpus gave 5.210 vs 3.362 ms, and dependency discovery across
  49 tracked files took 86.083 vs 78.792 microseconds. The late-dependency
  synthetic case went from 1.292 to 1.333 microseconds.
- tests/tools/fledge_headless_interop.py with lua_lab passed in each mode,
  300 ticks, 32 commands and 15 checkpoints, 3ac654c16350d629 fixed and
  fc0cf89918f7b4b5 float. Built-in rule selection, modified dependencies and
  registration order passed fledge_headless_binding.py --builtin.
- Seed 1, 120 s, workers 0, warmup and five rotated trials. Deterministic
  simulation median ms: original C++ 257968fad3 590, previous mixed runner
  4187, new mixed runner 4199, previous standalone 109, new standalone 109.
  All produced 5f5331f70130c008. Float mixed 4169 vs 4152, standalone 104,
  e2af17d09499e50e. The compatibility runner still pays for repeated
  Lua callbacks that transfer match state. These changes do not eliminate
  that overhead. Use the complete Fledge rules for the lab in AUTO.
- The repository's seven-pair script_queries.py --benchmark with default
  workers measured 4163 vs 4149 ms for the old and revised mixed hosts,
  with the same checksum. No consistent mixed-mode speedup is established.
- Next check remaining script registrations and the per-tick host calls.
  Before landing: 31.3% switched, 58.4% written.
