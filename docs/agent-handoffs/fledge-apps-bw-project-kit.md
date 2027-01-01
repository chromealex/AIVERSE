# Offline Bunker Wars project kits

Plan dbf966e89f on 2d853bb1bf, implementation 88fb8b6b70.

The Income-only catalog path excluded registered Bunker Wars copies. The offline kit now validates the project registration as copy_bw_ai through the same CMake policy as AUTO, checks the native inputs, installs the policy and decision sources and binds their identity to the catalog. Explicit ON also selects the project owner. The kit tests cover both numeric modes, altered AI rejection and universal selection using compiler fixtures. Runtime measurements below are Release on Mac arm64.

## Native comparison

The original 257968fad3 runner linked with the Bunker Wars factory and the offline runner agreed in tests/tools/fledge_headless_bw.py over 240 seconds including replays, player and bot archives. Easy finished at 2451 (c6812c204bfd8135), Bishop 1481 (bef721816859f942), Ashley 1961 (ca05915066cb6406), custom 3241 (1d74d361398e8ca6). The legacy Bishop save lacks the scan arrays. With --legacy-bishop the native self-load and both cross-loads finish at 1411 (5e036aa71645b496). Fledge self-load preserves the scans and reproduces uninterrupted play. The three kit data, verify and finish CTests passed. Seed 7 over 2400 ticks matched f2f3c280ebc1d4fb, median loop 220.5 to 217.5 ms, p95 step 121 to 117.5 us.

## Integration

Includes capture retry 1f51658f31, encounter hooks 3bdd4deb06 and perk match 2d853bb1bf. The copied boss_arena with renamed script matched native logs at tick 27 and checksums 44c695facf83a4ea and 9cc23ebe4568590c. After eight runs showed float p95 17 to 17.5 us, 32 paired runs measured fixed 17 to 15 ms (p95 19 to 18 us) and float 16 to 15 ms (p95 17 us both). The small encounter matched logs and took 7 to 6 ms in each mode. All 108 template checksums matched the original. Income ran 11000 ticks in 17 to 8 ms (e76bcf28977906a9).

All 22 kit tests and 32 desktop integration CTests passed. The exploratory combined JIT invocation of twelve modules was stopped after more than 17 minutes without a fixed result. Running those same modules in two groups passed 35 ECS and 390 gameplay checks including imports per mode. The cause of the combined delay is open.

Next isolate the combined JIT delay and check unsupported project registrations against the native selector before expanding AUTO. Keep the native path for unrecognized factories and protected content.
