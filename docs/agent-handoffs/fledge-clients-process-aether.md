# AETHER transport for game matches

Implementation 97b9dca7ca.

Base `4ec90e33c0` on `codex/nemi-dec29-port`. The last integration
measurement with `python3 tools/fledge/progress.py` was 31.3% switched
and 55.7% written.

Compared `engine/world/AetherEcs.h`, `engine/world/fledge/Processes.cpp`,
`WorldProcessesAuthoring.h` and `WorldProcessesLinkedAuthoring.h` with
`engine/fledge/game/process_aether.fdg`. Call `install(r,items)` after
`game/process_map.prepare` validates the complete map. That pass bounds
the component counts and settings. The adapter creates cells before
links, registers all three version 1 components for any AETHER item
and adds only `aether.transport`. Disabled links can have null targets.
The map plan and its IDs do not become persistent simulation state.

The shared `aether.ready` kernel selects directed ways. The adapter
passes only those ways, with no bias, to `aether.advance` on a copy
of the cell data. It marks changed ECS rows and commits only on
success. A refused tick does not publish any of the three species.
The native component payloads are 29 bytes for `aether.gas_cell`,
26 for `aether.duct` and 33 for `aether.flux`, plus eight bytes per
owner and four bytes per pool count.

The first check rejected a block lambda, replaced by a named callback.
The pinned `fledge check` passed. On
`tests/fledge/modules/process_aether_test.fdg`,
`fledge test --interpret --filter "process aether"` passed 4/4 in
fixed mode and 4/4 with `--feature float` (162 filtered in each).
The GasHost example in `tests/ecs_aether_gas_test.cpp` gives
(210,100,100) and (100,100,100) on tick zero. The test reproduces
both triples, idempotence, save/reload and rejection of an invalid
mass or rate in each schema. Other cases cover flux underflow,
a one-way valve, disabled empty links via the map planner and stale
duct references after entity reuse (310 and 0 smoke).

Source comparison only for native C++. No build or full simulation
run. Next check combined world_processes saves, COW rollback, replay
and native CTest after the build pause. Keep PHYSIS stratification
out of this path and use a separate policy for maps that request it.
