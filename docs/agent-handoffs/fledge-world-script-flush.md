# Omitted script state diagnostics

Implementation 6ef33e393f.

Previous world implementation cef740f17b. Last shared measurement
31.3% switched, 57.7% written.

## Native comparison

Script.cpp serialize omits the failing child at table depth 33 and
retains the first path in key order. ScriptEngine.cpp enter, pushData,
flushState and flushData mark globals on script entry and each entity
once in access order, flush globals first and ignore removed rows.
logLine reports the same error again after another dirty interval.

Ran the existing fixed and float C++ headless programs on a temporary
8 by 8 map with two pawns, seed 1 and one second. On tick 0 the Lua
handler assigned d[false]=d on the first player's entity, fetched its
data again to set count to 4, then assigned state.a=state. It cleared
state.a at tick 2. Compared both log files with the exact native messages.
Both emitted only the state and entity errors at tick 0 and the state
error at tick 1. Both paths had 33 keys. No C++ or CMake changes.

## Fledge

game/rule_scripts keeps pending diagnostics outside the saved state.
game/match_run publishes at scripts.flush, before user snapshots and
disk writes. Setup reports once and restoration clears pending marks.
Hashing and the audit observer have no log side effects. This deliberately
keeps standalone checksum calls read-only even when C++ would flush on
observation. Use the script API for mutation. Direct untracked map writes
are outside this contract.

game/tables checks paths in the canonical serializer only on an invalid
branch. A successful depth check is shared with the examined descendants.
Scalar writes and removals preserve it. Group insertion and restore
invalidate it. Sharing a group with another root invalidates the first
root's check before reassignment.

## Evidence

Pinned Fledge script_flush 4/4, script_blob 4/4 and script_moment 3/3
in each arithmetic mode. Includes access order, repeated flush, setup,
save, deep and shared snapshots, hashing, restore, deleted rows and
shared subtrees. In an isolated interpreter probe over 64 child tables,
five samples of 1000 scalar changes had median 9.70 ms when forcing
a traversal each time, 0.081 ms with reuse, and 0.047 ms for the scalar
loop alone. The first probe invocation supplied an incorrect temporary
test name. The corrected probe ran without filesystem fixtures.
These figures do not establish end-to-end throughput. Check release
tick times separately. Keep Script.cpp and ScriptEngine.cpp open for
the remaining script runtime work.
