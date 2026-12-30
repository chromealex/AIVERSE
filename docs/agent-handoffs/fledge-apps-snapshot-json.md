# Retain script arguments when restoring a match
Apps, claude/project-thread-85kgdi.
Implementation 3a771038cf.


Compared the borrowed Json fields in engine/game/fledge/MatchCrossing.cpp
and the Lua bounty in tests/checksums/games/lua_lab. With seed 7, after
--verify-restore-at 0 --verify-restore-ticks 3, float diverged at tick
120. A save at second six showed reward 50 instead of 60 in the message
and both active flags. Without rollback the saves were identical.

The generated crossing previously wrote only the native address, zero
for every standalone tree. Native pointers and empty defaults still
occupy one word. Use -1, impossible for an aligned native Json object,
to mark an in-memory owned tree followed by lossless JSON text. Both
fresh decoding and in-place restoration use the same reader. Updated
the translator too. The on-disk save and replay formats are unchanged.

snapshot_json_test initially restored null instead of the nested object.
2/2 passed in fixed and float after the change. headless_cow including
imports passed 289/289 in each mode. fledge check nemi_game_fdg.fdg OK.
No full rebuild of the compatibility C++ bridge for this change.

ARM64 Release compared against pre-switch C++ 257968fad3. The float lab
now matches through tick 300, fc0cf89918f7b4b5. Fixed seed 7 ended at
3ac654c16350d629 and seed 1 at 112d28baefcf360c. Native and Fledge
checkpoint logs, six-second saves and bot state matched in fixed with
no restore, eager restore and shared restore. For seed 7, 300 ticks,
one worker and eight alternating pairs after warmup, median sim time
with the three restore checks was 63.5 vs 38 ms fixed, 64 vs 38 ms
float. With --cow-snapshots it was 65 vs 38 and 64.5 vs 38 ms.
Next check other rules using JSON triggers and deck data.
Progress 31.3% switched, 57.8% written.
