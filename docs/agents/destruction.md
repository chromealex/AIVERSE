# SHATTER destruction — area rules and stage log

SHATTER is the engine's one destruction owner (planned for 4.2.0; roadmap `physics/shatter-destruction`, manifest
`docs/features/shatter-destruction.json`). Every destructible thing goes one way: damage → load → fracture → loss of
support → debris → owners update collision, navigation, rendering, VFX/audio, saves and network.

## Ownership

| Part | Owner | Rule |
|---|---|---|
| Damage inbox, chunks, hierarchy, events, budgets | `engine/destruction/` | The only place that decides a chunk breaks. |
| Support graph (Member/Bond/Collapse, cascade, outbox) | FRACTURE, `engine/world/FractureEcs.h` | Reused in place (not moved); persistence ids `fracture.*` never change. |
| Debris motion, float mode | Box3D (`engine/physics`) | SHATTER only requests bodies; never a second rigid-body solver. |
| Debris motion, deterministic mode | SHATTER `Real` integrator (D4, grown from `StructureDestruction` debris) | Box3D adds cosmetic shards only, outside the state hash. |
| Volumetric destruction of terrain | Caverns Carve/Fill | SHATTER sends carve requests; no second voxel store. |
| Environmental damage | PHYSIS fracture outbox | Adapter turns its events into damage requests; no second outbox. |
| Destruction assets | modeling library exports data (D2) | `engine/` never includes `libraries/`. |

Older destruction code stays as adapters with its current API: `engine/mechanics/StructureDestruction.h`,
`aiverselib/mechanics/Breakables.h`, `engine/buildings/BuildingDestruction*.h`. New work goes into SHATTER.

No genre: SHATTER knows nothing about weapons, buildings of a particular game or damage rules. Damage arrives as data.

## Determinism

Simulation state uses `Real` and `bits()` (never `.raw`), integer health/strength, event keys from `Hasher`, stable
ascending entity order. No RNG except seeds derived from the event key. Debris that affects play is simulation state;
cosmetic debris never enters the hash.

## GPU twins

| Algorithm | Stage | Twin | Check |
|---|---|---|---|
| Damage inbox drain, events, budgets (`Destruction.h`) | D1 | exempt: control/bookkeeping, O(requests) per tick | — |
| Support graph cascade (`FractureEcs.h`, `GraphSupportCache`), unchanged | existing | island labelling twin in D3 | bit for bit |
| Area damage falloff + load propagation over bonds | D3 | planned | bit for bit (deterministic), tolerance (float) |
| Island labelling | D3 | planned | bit for bit |
| Deterministic debris integrator | D4 | planned | bit for bit |
| Runtime Voronoi split | D5 | planned | bit for bit (deterministic), tolerance (float) |
| Interior faces / UV generation | D6 | planned | tolerance |

## Stage log

- **D0 (2026-12-13)**: audit. FRACTURE in main builds and passes `ecs_fracture_structure_test` and
  `physis_fracture_outbox` on Linux (handoff `docs/agent-handoffs/shatter-destruction-D0-2026-12-13.md`). Contract,
  manifest, roadmap in-progress.
