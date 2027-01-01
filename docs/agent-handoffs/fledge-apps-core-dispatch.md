# Standalone project VM and ScriptStd

Base 3faabc3ebc. Plan f04c34d4d5, nested calls eb6cc87e6b, integration dff6e01970, extended fixtures c0c6639f7f. See the world project core waves, defs and events handoffs for the other 36 registrations in this batch.

The project VM now recognizes all 88 functions registered in ScriptStd.cpp. engine/fledge/game/twin_core.fdg and twin_syntax.fdg cover the two remaining script dispatch operations. script_triggers uses one-based definition and callback indexes. Check bounds before narrowing and mask the slot to eight bits. Conditions return one boolean and actions return no values. Do not send malformed wide indexes to the legacy host with unchecked indexing.

In project_hooks.fdg a reentrant named callback gets a fresh vm.nested_project frame when the handler still has arguments. Compiled bodies and the project_state.Session including its budget stay shared. MAX_CALLS bounds recursion at 24. The test reenters the same function for team 1 inside team 2, checks unit and coordinates and observes both state increments.

## Evidence

- tests/fledge/modules/project_core_dispatch_test.fdg initially failed both cases because the host required compiled scripts. After integration 426/426 combined cases passed in each of fixed and float, JIT and interpreter.
- tests/tools/fledge_project_core_dispatch.py against Release 257968fad3 in both modes with --repeat 8 matched script lines, expected errors and checksums for eight scenarios. Removed unrelated triggers from the surface fixture after three setup errors. That fixture parses the 88 calls in a dead branch and compares 27 live constants. The other seven scripts contain real call sites for all 88 functions. This does not cover every branch.
- tests/tools/fledge_project_hooks_auto.py checks admission and rejection of core.unknown_route. The first integrated build passed 32/32 selected CTests and matched 108 native project checksums.
- After 4fdc5bc530 the 2,400 tick nested dispatch run (seed 7, zero workers, eight pairs) took 5 to 3 ms median loop time in both modes. Mean step time fell from 1.467 to 0.501 us fixed and 1.441 to 0.504 us float. Actor archives, voxel CLI and standard override checks passed.

ScriptStd was already counted as ready for typed calls. This expands script compatibility without a second progress credit. Keep native registration for clients and unrestricted Lua. Next audit remaining native project entry points before retiring a host.
