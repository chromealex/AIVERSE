# Lua wave and entity operations

Base 3faabc3ebc synchronized as c1ce35c783. Registration f15db6780d.
Implementation dc447ee40f. Integrated progress was 31.4% switched and
59.7% written.

## Scope

game/twin_core_waves.call accepts the full core name and VM arguments.
It projects ScriptStd.cpp rRngUnit through rWaveObjective and rWaveHasRoute,
rWaveRoute and rIsUnit. All 20 calls use script_waves or script_triggers
against the live match. Spawn pairs have named type and count fields.
Returned wave and lane tables are independent snapshots. A nil progress
argument reads the prior value. Clocks wrap to uint32. Invalid type indices
never wrap down to an existing type. Entity queries preserve the difference
between a missing result and one nil. Order ids beyond the known enum
return false instead of manufacturing an invalid order.

The integration branch owns twin_syntax admission and twin_core routing.
Neither shared file changed on this branch. For the checks only, staged
copies admitted the 20 names under the existing project-only core guard
and routed the remaining core calls to twin_core_waves.call. Recheck the
merged dispatch with the same test. No CMake, generated files or Ready edits.

## Checks

Use the constants in tests/fledge/modules/project_core_waves_test.fdg.
Put MAP in a.json, RULES in rules.json, WAVES in scripts/std/waves.lua
and USER in scripts/game.lua, decoding doubled quotes. With game.json
`{"maps":[{"file":"a.json"}]}`, run native and integrated headless with
`--project . --seed 7 --max-seconds 1`. The first draft used default
victory and ended before tick zero because player 2 supplies waves.
The fixture uses survive to execute the intended full second.

Release C++ perf-arm-reference gave aecd3055cf45726f and perf-arm-float-old
gave 5fb98eee6d1c4fbb. Both Fledge modes matched all 12 script records and
checksums. The test exercises every new call including two lane sources,
two spawn entries, a route before queued orders, RNG draws, invalid handles,
optional values and a wave event with narrowed player and event ids.
A second case verifies native twin rejection.

Pinned 7e23e18aa9 with combined imports project_core_waves_test,
project_core_test, project_standard_test and script_waves_test passed
387/387 JIT in each mode. The interpreter passed 2/2 per mode with
--filter "core waves project". No standalone build here.
