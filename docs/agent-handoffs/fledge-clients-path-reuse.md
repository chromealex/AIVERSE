# Reuse grid path masks and active move orders

Implementation ab4f051af6.

The pre-landing progress report was 31.3% switched and 57.8% written.

## Reference

Compare `257968fad3` in `engine/game/MapGrid.cpp` (land, sees, findPath,
stepsFor and solvePaths) and `engine/game/Units.cpp` (pathsMayWait,
runOrder and sysOrders). The C++ grid hands out const spans over the
cached step and passability bytes. The old Fledge translation sliced both
arrays for every line test, pull or A* step. Each pair spans 32 KiB on
the 128 by 128 Lua Lab bench map. Its order script picks new random goals
every 20 ticks. A clear line finishes before A* starts.

## Changes

`engine/fledge/game/map_grid.fdg` borrows empty or exact masks and still
bounds longer buffers to the grid. A clean flat cache can return before
building terrain descriptors. The edit rectangle, slope, layer, epoch
and planetary dirty paths are unchanged. Synchronous open_job clears and
refills the caller's path directly. Batch jobs own their result arrays.
All masks refresh before dispatch. The lane code reads them and writes
to local search rows. Results and counts are applied after the join.
No search result cache or new solver was introduced.

`engine/fledge/game/units.fdg` skips the unit and transform lookups for
moving mobiles in the soft obstacle pass. The order pass still collects
entities before processing and checks stun and busy state. A started
Move that is still moving needs no private order copy. This branch is
eligible for deferred paths, so it has no flush barrier. New moves,
arrival, missing mobiles and other orders follow the regular path.

## Verification

`tests/fledge/modules/path_reuse_test.fdg` checks a wall edit and removal
through an existing borrowed view, direct line versus actual A* row
generation, a failed off-map request with a reused output, bounded masks,
six searches on three lanes against every serial waypoint, unchanged
mask bytes and a 20-tick order queue with an independently owned successor.

Pinned Fledge check passed for game/units. Checking the test directly
outside staging could not resolve game imports. The staged interpreter
run resumed after a build-volume I/O stall and passed path_reuse 3/3
in fixed and 3/3 in float. Fixed regression filters passed
orders_workspace 1/1, path_workers short batches 1/1 and grid_host
step budgets 1/1. This verifies lane results and unchanged mask bytes.
It does not establish concurrent overlap in a compiled build.

## Timing

Compare the Release headless binaries on the same host and architecture.
Use the project `tests/checksums/games/lua_lab/bench` with
`--map maps/n100_order.json --seed 1 --max-seconds 30 --workers 1 --profile`.
Check gameplay checksums before interpreting timings. The baseline
reported by integration was approximately 12 ms for orders versus 6 ms
for C++. Movement and ORCA are measured separately. No speedup is
inferred from interpreter tests.
