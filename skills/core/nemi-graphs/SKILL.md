---
name: nemi-graphs
description: Use Nemi C++ graphs capabilities for ways, order and connected parts, including native modules of external game projects.
---

# Nemi graphs

Resolve paths relative to the engine root. Read `libraries/catalog.json`,
`docs/libraries.md` and `docs/native-modules.md` before integration.

## Select and integrate

- Layer: **simulation**. Current coverage: `bfs`, `topological`, `multiSourceDijkstra`, `weakComponents`.
- Read `engine/fledge/Graphs.h` as the current API authority; `engine/core/Graphs.h` gives it to `nemi::lib`. The code is the Fledge package `graphs`; Fledge code uses that package itself, which also has single-source ways, strong parts, spanning forests, flows and cuts. No Lua implementation is required.
- Use dense IDs. Test unreachable nodes, cycles and duplicate edges.
- Call `nemi_native_module(...)` in the external game native/CMakeLists.txt, then `target_link_libraries(nemi_native_<id> PRIVATE NEMI::libraries)`. Include `"engine/core/Graphs.h"`. The engine defines the target before loading game modules; do not add a second libraries subdirectory.
- Use `examples/native/libraries` as a compiling project-local example.
- Pin with `python3 tools/libraries/catalog.py pin graphs --project /absolute/game` for C++ foundation entries; verify with the same command using `verify` before upgrading.
- Do not copy algorithms into the game. Extend the common library if a reusable operation is missing.

## Contracts

IDs and indices are zero-based unless documented otherwise; task worker IDs are positive.
Keep definitions immutable. Store persistent gameplay values in NativeState values/arrays,
reconstruct transient structures locally and write changes back before returning from a tick.
Library containers do not register ECS pools, hash themselves or serialize automatically.
Never retain references across rollback. Validate commands before calling helpers.
No floating-point scores or platform RNG in simulation. Supply sim.rng() through an explicit adapter
with the documented integer range. Resolve ties deterministically; sort entity inputs by index.
Presentation.h is presentation only and must not drive simulation outcomes.

## Verify

Run `python3 tools/libraries/catalog.py check`, `python3 tests/libraries/run.py` and
`python3 tests/libraries/native_consumer.py` after integration changes.
For simulation integration run full engine tests and headless restore/template checks from AGENTS.md.
Coverage is deliberately bounded by the catalog; do not claim BT/GOAP, flow solvers or the entire
category is implemented when only its foundational API exists.

Build selection: `NEMI::lib_graphs` (links `nemi_fledge`); native OBJECT modules call
`nemi_native_use_libraries(target graphs)`. Only this library and its
declared dependencies are selected. See `skills/catalog.json` for dependency and responsibility routing.

## Shared multi-source weighted paths (World Processes Stage 85)
`engine/core/Graphs.h`: `multiSourceDijkstra(WeightedGraph, vector<WeightedSeed>, maxCost)` returns optional MultiSourcePaths (distance and stable uint64 sourceId per vertex). Seeds carry vertex, nonnegative initial cost and source ID. Equal costs prefer the smaller source ID even through zero-cost cycles. kInfiniteCost is 2^63 - 1. Inclusive maxCost must be below it; invalid vertices, infinite edge costs and out-of-budget seeds reject, overflowing/beyond-cutoff extensions are skipped. Unreachable distance is kInfiniteCost; sourceId is meaningful only for reachable vertices. This is a label query, not a parent tree. ECHO uses it for max-intensity attenuation without a traversal per source. No new graph library target; tests in ecs_echo_acoustics_test.cpp and tests/fledge/graphs.cpp.

## Stage 95: finite-budget directed power allocation
`GraphSupportCache::labels()` exposes derived canonical weak-component labels until update/reset. `GraphPowerAllocation.h` accepts ordered PowerVertex supply/demand/enabled plus directed Graph; returns optional powered bits and PowerAllocationActivity. Exact normalized graph + vertex inputs, local component BFS in stable generator/neighbor order, no shared budget across weak components. Reset on vertex identity remapping. Cache is nonpersistent and exact after restored inputs; no cached logic signals. Full input scan remains; only changed components rerun generator traversal. No test execution yet.
