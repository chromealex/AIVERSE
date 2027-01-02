# Planetary bank sediment transport

Implementation 3d13dc8534.

Branch `codex/nemi-dec29-port`, starting revision `834a7d166b`.
Engine progress is 31.3% switched and 55.8% written.

## Scope and comparison

`engine/fledge/game/process_sediment.fdg` follows
`libraries/include/nemilib/world/NereidPlanetSedimentTransport.h`.
Call `install(r)` to register the eight-byte v1 component
`nereid.planet_bank_transport`. The two unsigned 32-bit words store
the fractional remainder and the last transport tick. Destruction
removes the component through the same lifecycle as other match pools.

After erosion, call `move_current` with the expected terrain revision,
soil and transport pools, tick, elapsed milliseconds, simulation seconds,
transfer limit and a predicate for incompatible flat soil ownership.
`move` accepts an explicit immutable Surface for the lower-level host.
A caller with exclusively spherical banks can supply a constant false
predicate. No automatic tick is installed here.

Each live opt-in requires current soil, a fresh transport tick and a
matching cell and ocean. `process_bank.body` checks the cell and water
anchor. `process_water.shore` samples the existing NEREID sphere water.
Use the simulation-space flow projected onto each cardinal tangent.
The strongest positive projection determines the downstream cell.
Equal positive speeds choose the smaller cell ID, including at a seam.
The globally addressed cells are indexed only after ownership checks.

The original `shore.leaves` rate kernel updates fractional carry before
capacity and per-tick clamping. Reservations follow body, cell, then
packed entity order. Outgoing volume frees room on the next step.
Incoming volume also waits for the next step. Copy soil before staging
and commit both component columns only after checking total mass.

## Verification

Direct Fledge checks passed. The filtered interpreter run of
`tests/fledge/modules/process_sediment_test.fdg` passed 4/4 in fixed
and 4/4 in float. The source fixture is checkPlanetSedimentTransport
in tests/world_processes_gamecore_native_test.cpp. It uses two bodies,
a radius-64 planet, cell (7,3) on face 0, the actual seam neighbor,
a 10 m/s current, tick 7 and 100 ms. The transfer saturates the default
limit of one billion cubic centimetres. Tests also cover a full target,
duplicate cells, repeat calls, stale terrain and erosion ticks, flat
ownership conflicts, carry validation, competing reservations, lifecycle,
save checksum and rollback.

Comparison was by source review and reproduction of the C++ fixture.
No native build, CTest or full module suite in this stage. Next connect
the planetary bank owner after erosion and compare cross-language saves.
The integrator records the final SHA in the NEREID handoff.
