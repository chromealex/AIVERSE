# Version changes for linked Fledge modules

Implementation d3aaa71116.

Started at ae233be78b. The match_run changes follow c31ee2627f.
Shared progress 31.3% switched and 57.6% written.

## Scope

Compared Native.cpp offerCode, compatibleNativeCode, relink and the
code and Lua LiveData owners, SystemAccess.h and tests/livepatch/native_hot.cpp.
game/native_code accepts trusted project callbacks for one loaded legacy
module. The project supplies a 64-digit lowercase hex identifier and
revises a copy of the static definition. Offers are per match. A live
command selects only an offered key or static. No path, library bytes
or executable payload enter this API. Dynamic loaders and C++ ABI
negotiation remain outside this stage.

The matching declaration includes hooks, ordered live fields and their
titles and kinds, config support and tick dependencies. game/native_system
preserves the access stage. The Fledge owner also checks the config target
and size and requires a preexisting tick slot to replace a tick.
Adoption probes copy both maps. A successful live edit commits the
adopted state once. A restore only relinks the callbacks. game/twin_hook
retains the selected underlying version across overlay removal.
game/match_run rejects overlapping versions in either direction, including
the incoming save history. Successfully offered migrations can retain
additional fields and arrays across a later return to static.

## Checks

The staged Pulse installer and live_test use the two linked tick formulas
in tests/livepatch/generated/{,v2/}PulseModule.cpp. Their source digests
identify the fixture versions. Like the C++ test, the room sets period
10 and amount 2, swaps after 15 ticks, rolls back, reapplies, and checks
the pulse at tick 20, replay with and without the offer, missing version
load refusal, restored execution and return to static. The pinned
interpreter passed tests/tools/fledge_headless_pulse.py --live, 7/7 in
each of fixed and float with each of the two starting versions.

native_code_test passed 3/3 in each mode including incompatible declarations,
failed adoption isolation, command and field relinking, forced Lua overlap
in a save and loading into a match with an active overlay. Static code
passed 3/3 in each mode. Fixed native edit, native system and legacy load
passed 3/3, 5/5 and 4/4. JSON and git diff --check passed.
No C++ build or native executable ran. No Ready additions. Next check
the remaining project library initialization hooks and concrete callers.
