# Project callback state in standalone headless

Implementation 8c45403e39 based on 77e24276b5. ScriptEngine.cpp and ScriptApi.cpp expose a single writable table per live handle. The Fledge project callback now keeps its own records only until return and publishes to the existing rule_scripts tables. Stale handles return nil. Repeated reads in the callback see the same object. A filter with has sees pending edits, including removals. Native twin queries still return detached copies. Script errors retain writes made before the error. The match archive and rollback remain responsible for restoring persistent values.

tests/fledge/modules/project_state_test.fdg exercises start, tick, invalid handles, logical false versus nil, repeated lookup, aliasing, a has filter, save/load, rollback and error cleanup. Project-filtered tests passed 3/3 in both fixed and float after b491fea84e. The codec tests and native Lua oracle are recorded separately in fledge-core-project-tables.md.

tests/tools/fledge_project_state.py and tests/tools/fledge_project_hooks.py against the 257968fad3 Release runner matched for both new projects and all four previous projects. With the initial codec before the child alias fix, state and entity checksums were fe50bc73e53d2409 and 506326b2ee66caf8. Both reproduced the native log, replay and save bytes, and loaded in both directions. Five timed pairs for 60 game seconds gave native to standalone simulation medians of 114 to 49 and 115 to 49 ms.

An invocation preserves aliases. Shared child identity across different callbacks remains unverified because serializing the same table under multiple keys copies its values. Arbitrary Lua modules and top-level declarations remain on the compatibility path. Next, check identity between callbacks and add named actions and timers. Progress before landing was 31.4% switched and 59.1% written.

The rebuilt runner with b491fea84e passed all six comparisons again. Simulation medians were 114 to 49 ms for state, 113 to 48 for unit data, 97 to 37 for the standard override, 113 to 50 for direct, 114 to 46 for tick and 113 to 45 for every. The whole headless CTest run is in progress.
