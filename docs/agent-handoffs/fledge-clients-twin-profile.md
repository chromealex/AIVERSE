# Normal-match hook profiling

Implementation 0dbc216470.

Follows `12bf9d99ec98`. Progress before integration was 31.3% switched
and 57.7% written.

## Reference and scope

Reviewed apps/headless/main.cpp around sim.step and luaProfileWrite, and
engine/game/Script.cpp LuaProfile, countHook and luaProfileTickBegin/End.
The standalone entry reads NEMI_LUA_PROFILE. An empty prefix disables
collection. NEMI_LUA_PROFILE_US defaults to 100 microseconds and clamps
to at least one. NEMI_LUA_PROFILE_SLOW is in milliseconds and defaults
to 50. NEMI_LUA_PROFILE_LINES starting with 1 adds executing lines.
NEMI_LUA_PROFILE_SPLIT selects a substring of the folded stack.

game/headless_cli brackets only the regular simulation step. Bot updates,
verification and replay are outside the measured interval. The same
elapsed microseconds feed --tick-times and the optional split rows.
game/twin_profile aggregates stack time and the unsampled tail. It appends
.all.folded, .slow.folded and .ticks.folded after the match and .split
when requested. The host supplies the clocks and file append operation.
game/twin_hook attaches the optional observer to current and future
imported hooks, including swapped sources. No profile data is archived.

## Reference runs

The previous standalone binary produced no profile files for
examples/projectiles at seed 37, one second, zero workers and --quiet
--profile --tick-times. Existing C++ headless produced 20 split rows
and 20 tick rows at threshold 0 with a split filter. Both had 20
tick-times rows and checksum 2a24f7b923ba22f7.

Used the existing C++ genres-native headless executable with MAP and
RULES from twin_profile_test and SOURCE in the income entry's modTwin.
Two runs of --project . --seed 37 --max-seconds 1 --quiet --workers 0
with prefix test, US=1, SLOW=0, LINES=1 and SPLIT=work returned 0 and
checksum 0d1609f14902299c. The split file grew from 20 to 40 rows,
ticks.folded from 40 to 80 and both aggregate files from 2 to 4.
C++ sampled `?@income.twin.lua:8#9;work@income.twin.lua:1#3` and
`[after last sample]`.

## Fledge checks

The pinned compiler checked twin_hook, headless_cli and the staged
headless main. The interpreter passed twin_profile 3/3 fixed and 3/3
float, plus twin_locations 2/2 fixed. Injected clocks check period and
threshold boundaries, append, stack names, tail and split totals.
The CLI test compares all 20 tick times with their corresponding split
rows and verifies setup-only mode writes no profile. The previous executable failed the new CLI check on the missing
split file. The rebuilt deterministic x86-64 CMake target passed that
test, both lab bindings, Income and module loading. On the modTwin case
above it reproduced the checksum and row counts of the C++ program on
both runs, with a matching nested work frame on every tick. The native
and standalone programs both passed the separate no-script comparison
in tests/tools/fledge_headless_test.py including disabled collection.

## Limits

The importer counts its own evaluated instructions at a cadence of
1000. Their source-line distribution and elapsed time can differ from
Lua bytecode. Compiled Fledge callbacks have no Lua stack and contribute
to the elapsed interval. The fifth split field is zero because the
importer has no Lua VM heap. No process memory probing is involved.
