# Authored navigation for actor bots

Base bf2ab84142. Fledge API 82c1da39ef, optimized sweeps and parity tests 6c15cd656a. Compiler 7e23e18aa9. Shared progress at base was 31.4% switched and 58.4% written. The integrator owns registration, generated builds and Ready accounting.

## Header coverage

engine/bots/Navigation.h is ready for the standalone host. engine/fledge/game/bot_navigation.fdg provides Waypoint, the list of waypoints, the flattened Points snapshot and valid via prepare. Existing bot_ways.sound verifies coordinates and link destinations. The host checks limits before allocating the snapshot. It preserves cover, repeated links and their order. A prepared graph must be replaced when authoring data change.

clear_path casts a standing box with a 1/100 vertical skin against the current world_solids. A boolean query can finish at the first contact. The shared cast continues to choose the nearest contact and lowest id on ties. waypoint_step and prepared step try the straight line first. An invalid graph permits only the straight path. The default budget of 2048 is explicit at the call site. Queries spend one unit for the direct sweep and bot_ways.after_blocked handles the remainder with the original sort, bounded edge pass and breadth-first search.

The consumers are engine/bots/Combatant.h, engine/bots/NavMesh.h and libraries/include/nemilib/bots/Waypoints.h. Combatants reject invalid graphs before asking for a route. The JSON reader sorts and deduplicates links before validation. Mesh connections use the sweep for each leg of a step. Keep the header until those native consumers are switched. The separate actor_bots integration uses the same API. This change does not add a new level format.

## Checks

The initial fixture shared one mutable node with array and was rejected by FDG0032. The test now shares that node explicitly. Interpreted tests/fledge/modules/bot_navigation_test.fdg passed 3/3 in each mode, including the wall from tests/libraries/bots/combatant_tests.cpp, new obstacles after preparation, floor skin, graph limits, budget edges, invalid links and nearest/tie order with both broad phases. Interpreted bot_ways.fdg passed 5/5. Built tests/fledge/world_solids.cpp with engine/world/fledge/SpatialWorld.cpp and isolated world exports from the changed sources. Both modes printed world_solids ok. That C++ test asserts its old digests only in deterministic mode.

Run the following with a pinned FLEDGE and build-volume TMPDIR. Supply existing arm64 Release CMake builds of the engine and Fledge archives for the original C++ host.

```sh
python3 tests/tools/fledge_bot_navigation.py "$FIXED_BUILD"
python3 tests/tools/fledge_bot_navigation.py --float "$FLOAT_BUILD"
```

Per mode all 128 graph admissions, 8192 sweeps and 8192 first steps agreed with Navigation.h for both one-shot and prepared queries. The fixtures use exact integral coordinates and compare all three Q16 coordinates or absence. They include empty and broken graphs, repeated links, arbitrary link order, zero and limited budgets and the usual 2048. The linker warned about reducing common-section alignment on macOS. No full libraries were regenerated.

## Timing

Median milliseconds over seven runs for the complete batch, including setup of 128 small worlds. The initial standalone implementation took 10.08 ms fixed and 10.91 ms float against 9.10 and 9.08 ms in C++. Deferring preparation alone was insufficient. The final implementation also skips remaining collision candidates for yes/no sweeps.

| Mode | Navigation.h | waypoint_step | Prepared step |
| --- | ---: | ---: | ---: |
| Deterministic | 9.183 | 8.738 | 8.094 |
| Float | 9.716 | 8.988 | 8.214 |

These are navigation timings. Check full actor simulations again after the independently owned combatant integration and regeneration.
