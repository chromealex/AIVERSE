# Native headless FPS arenas

Base 8e3c1326e0, plans dd2db11ac2 and 76a1da323e, implementation 261f0f1ef8. The engine meter still rounds to 31.4% switched and 59.8% written. The adapter grew and no C++ file was retired.

The native ActorRunner now calls nemi_game_fdg_actor_arena for world-space non-grid maps without race data when actor systems are enabled. The native host retains composed inputs and the synchronous content reader, including missing versus empty files. game/arena_run.fdg shares simulation, restore and verification with the standalone actor path. Shared grids and races still use the previous host. AUTO selection is unchanged.

## Build and checks

Mac arm64 Release, NEMI_FLEDGE_HEADLESS=OFF compared to the same build at the base. The first build exposed a world import collision and mutable grid globals. Renaming the reader and extracting arena_run fixed both. Generation ran out of space once. A successful retry produced 395,543,710 bytes of C due to reachable task descriptors. The game library alone enables serial_cell_loads and asserts synchronous reads, reducing the file to 76,048,720 bytes. Standalone applications retain threaded support.

- module_tests.py passed headless_actor, actor_content, actor_timeline, headless_clock, shared_damage, shared_crowd, wall_loads and spatial_world. All four default cell_loads tests passed.
- tests/tools/fledge_headless_actors.py OLD NEW TEMPLATES --arena-host --shared --direct passed including overrides, invalid inputs, timeline, winners, save bytes and cross-load. The separate standalone build passed --shared --timeline --direct.
- tests/tools/fledge_headless_actor_content.py NEW --native OLD matched loose, packed and split at tick 20 (16446338482562249221). Missing and corrupt loose cell.json each matched exit 2 and stderr after the collision stall. Initial diagnostics used too short a timeout and allowed a pack fallback. Repeated with the full timeout and explicit loose mode.
- Float runtime, protected packs and the full client suite were not exercised here.

## Performance

Seed 7, workers 0, 60 simulated seconds, warmup then 12 rotated triples. Median simulation milliseconds for historical C++ 257968fad3, base and candidate before the race guard. Winners, ticks and hashes matched.

| Map | Original | Base | Fledge |
| --- | ---: | ---: | ---: |
| Training | 12 | 13 | 8 |
| Arena | 32 | 35 | 21 |
| Tactical | 32 | 34 | 21 |
| Survival | 208 | 212 | 131 |

The race candidate took 40 ms against 39 ms at the base. An earlier full-race candidate took 62 ms against 52 ms. Kept the previous race route and reran 12 triples at 120 seconds. Medians were 56.5 / 53 / 53 ms, winner 2, tick 4910, checksum 3822033451538982800. Next profile full race collision queries and remove the guard only after matching behavior and speed.
