# Lua Lab benchmark handlers

Implementation a04bb9e194.

Based on `6d7c698ffc` on `codex/nemi-dec29-port`. Compared
`tests/checksums/games/lua_lab/bench/scripts/bench.lua` with
`engine/game/ScriptApi.cpp` (gUnit, query, gOrder, gMapSize),
`Script.cpp` (fxTruncL, mRandom) and `ScriptInternal.h` (8-cell buckets).
The 21 supplied maps use 128 by 128 cells and modes 0 through 7.

The entry point is `game/lab_bench.register(s)`. The integration owner
selects it in `game/headless_rules.fdg` for exactly one entry
`scripts/bench.lua`. SHA-256 of the original source bytes:

- LF `13177fe64132993480b1603d7656bc2d644647f2839cde2bd4ac1cde82dc1676`
- CRLF `fa0bac0ef1b247ca794c557c17934361b7a5d87c8feccf9fedd363a0df817788`

Start reads the trigger variables and positions the square of neutral
dummies at half cells. Both axes use map width. Tick zero follows start.
Idle keeps the empty table and fixed-point zero. Read sums position and HP.
Unit builds the full temporary unit record before comparing HP with 50.
State replaces the table indexed by packed handles. Data updates the
persistent ECS records. Order consumes two inclusive draws from the match
RNG per neutral unit every twentieth tick and calls the usual move action.
Field updates all 4096 integers from the previous table, including the
linear neighbour from 64 to 65. Near uses a fresh map_grid spatial index
after spawn. Only the first 100 centres are filtered to mobile units.
The counts include the centre and nearby buildings.

The first test helper attempted optional propagation from a fallible
function and failed validation. Using the existing required script accessor
fixed it. Filtered interpreter runs on `tests/fledge/modules/lab_bench_test.fdg`
passed 5/5 fixed and 5/5 float, including both save paths, continued hashes,
tick 0/19/20 RNG, and independent field totals 2037771 and 2029262 after
the first two updates. A 24 by 24 test map keeps the fixture small.

No CMake build or native comparison was run in this stage. Next compare
C++ and standalone checksum logs for each supplied mode. Monitor peak RSS
before long runs of the 5000-unit cases with fresh tables. These tests
establish semantics on the short fixture and make no performance claim.
