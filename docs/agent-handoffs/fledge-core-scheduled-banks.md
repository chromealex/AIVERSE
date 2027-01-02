# Scheduled erosion, foundations and transport

Implementation b6f5586b3f.

Base 8eb87bde4e. Progress 31.3% switched, 55.8% written.
Compared WorldProcessesPlanetBankPipeline.h, NereidPlanetBankErosion.h
and checkScheduledPlanetBanks in world_processes_gamecore_native_test.cpp.
process_module attaches process_banks after the regular groups. Snapshot
terrain, sea balances, transforms and FRACTURE on the first geometry edit.
Restore them and soil if transport refuses the batch.

process_banks_test passed 3/3 fixed and 3/3 float in memory. The demo
advanced at ticks 0 and 2, rewound and resumed a save. Missing foundation
coverage rejected the batch. A stale transport tick forced rejection
after staging terrain. Resetting the rejection counters gave identical
save bytes, then retry advanced the terrain revision and moved sediment.
Initial demand -100 did not force a geometry edit in float. The test now
uses -200 and asserts the edit exists before testing rollback.
Native comparison pending. Next connect rootFalls and forest authority.
