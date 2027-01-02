# Standalone project Raid and catalog integration

Plan 1f5a1d4576. Implementation 924667d849. Integrates ac179ec848 (Raid), 8bf600a269 (Senses), 24efae5685 (owner ECS requests) and fe2437cd75 (desktop loader selection) on cbcbb0f370.

Both catalog dependency lists now track twin_raid.fdg. Run tests/tools/fledge_headless_raid.py with the original 257968fad3 runner, the new binary and the installed template folder, adding --float for the float pair and --benchmark for speed. It extracts the two-player map and full receipt from the Fledge test and copies both Extraction maps under a renamed script registration.

Mac arm64 Release matched all script output and the four native checksums documented in fledge-world-project-raid.md. Seed 7, eight paired runs with a 120 second limit measured 9 to 5 ms in both modes, p95 11 to 6 us. Fixed ended at 1139 ticks (d9c0dd71f4443f54), float 1140 (c19378df2b47d96d). All 108 installed template rows matched the original. Desktop CTest passed 32/32. Income 11000 ticks matched e76bcf28977906a9 and took 16 to 7 ms. The separate float project hooks suite passed with expected cross-build replay rejection.

The eight ECS modules passed 37 checks and the seven gameplay modules passed 396 in each mode including imports. Before integration the prior combined JIT diagnostic exceeded 95 seconds with either ecs_capture or ecs_cow omitted, while ecs_capture plus five game modules passed 393 checks. Cause unresolved. ECS.h still waits on snapshot timing. Next compare a renamed Perk Arena script and the native Pulse factory versions.
