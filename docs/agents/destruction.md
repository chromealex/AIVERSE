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
| Asset parse/instantiate (`Asset.h`), export (`libraries/modeling/Destruction.cpp`) | D2 | exempt: I/O and authoring, once per object/asset | — |
| Support graph cascade (`FractureEcs.h`, `GraphSupportCache`), unchanged | existing | supported set = `level != kNone` of the load-paths twin | bit for bit |
| Area damage falloff (`Load.h` `areaDamageReference`) | D3 | `GpuDestructionLoad.h`, catalog `destruction.area_damage` | bit for bit in both modes (Q8 integer kernel) |
| Load paths + island labelling (`Load.h` `loadPathsReference`) | D3 | `GpuDestructionLoad.h`, catalog `destruction.load_paths` | bit for bit in both modes (integer BFS + atomic sums) |
| Deterministic debris integrator (`Debris.h` `debrisStepReference`) | D4 | `GpuDestructionDebris.h`, catalog `destruction.debris` | bit for bit in both modes (int32 kinematics, truncating division) |
| Debris islands, spawn/expiry (`Destruction.h` `debrisStage`) | D4 | exempt: bookkeeping, part of `destruction.core` | — |
| Adapters: PHYSIS outbox delivery, StructureDestruction/BuildingDestruction import, breakables (`Adapters.h`, `aiverselib/mechanics/BreakablesShatter.h`) | D7 | exempt: I/O and control glue, once per event / import | — |
| Headless asset preview (`Preview.h`), MCP `destruction_inspect` / `destruction_preview` | D8 | exempt: tool glue around the twinned tick | — |
| Network: damage commands, server view/diff (`Net.h`) | D8b | exempt: I/O packing | — |
| Box3D debris bridge, float mode (`engine/physics/DestructionDebris.h`) | D4 | exempt: I/O glue between owners; motion is Box3D's | — |
| Runtime Voronoi split (`Split.h` `splitReference`: sample labelling + cell stats) | D5 | `GpuDestructionSplit.h`, catalog `destruction.runtime_split` | bit for bit in both modes (int32 distances, integer atomics) |
| Split pieces from cells, inherited bonds (`Destruction.h` `runtimeSplit`) | D5 | exempt: bookkeeping, part of `destruction.core`, once per break | — |
| Interior faces / UV generation (mesh layer: `engine/geometry/fracture` from PR #565 once merged) | D6 | planned | tolerance |

## Stage log

- **D0 (2026-12-13)**: audit. FRACTURE in main builds and passes `ecs_fracture_structure_test` and
  `physis_fracture_outbox` on Linux (handoff `docs/agent-handoffs/shatter-destruction-D0-2026-12-13.md`). Contract,
  manifest, roadmap in-progress.
- **D1 (2026-12-13)**: `engine/destruction/Destruction.h` core ECS (handoff `shatter-destruction-D1-2026-12-13.md`).
  Dormant child chunks carry no `fracture::Member` until their parent breaks.
- **D2 (2026-12-13)**: destruction asset format `aiverse.destruction` v1 (`engine/destruction/Asset.h`: parse, write,
  instantiate all-or-nothing), modeling export `destructionAsset`, op `destruction_bake` (writes
  `models/<name>.destruction.json`).
- **D3 (2026-12-13)**: `engine/destruction/Load.h` (area damage, load paths), stage `destruction.load` between apply
  and FRACTURE (bonds carrying more than strength - damage sever), `applyAreaDamage`, chunk/asset `mass`, GPU twins
  `GpuDestructionLoad.h` verified bit for bit on Vulkan (lavapipe) and GLES 3.1 (llvmpipe, `EGL_PLATFORM=surfaceless`);
  Metal not run. Handoff `shatter-destruction-D2-D3-2026-12-13.md`.
- **D4 (2026-12-13)**: debris. Chunks detached in one tick (not broken) form islands through their intact bonds; each
  island of a Gameplay destructible becomes a `DebrisBody` entity (chunks get `DebrisPiece`; `chunkBox` gives the
  moved box). Stage `destruction.debris` after publish. Deterministic mode: integer integrator `Debris.h` (gravity,
  ground plane `DebrisSettings::groundY`, bounce, friction, rest, lifetime, budget `maxBodies`; bodies do not collide
  with each other). Float mode: `DebrisSettings::external` hands bodies to Box3D through
  `engine/physics/DestructionDebris.h` (ignored in the deterministic build). Cosmetic destructibles get no bodies.
  Dirty region grows on rest and expiry, not while bodies fly.
- **D5 (2026-12-14)**: runtime Voronoi split. `RuntimeFracture` on a destructible: a breaking chunk without authored
  children (level < `maxLevel`, largest extent >= `minSize`) splits into cells around sites seeded by its break event
  key (`Split.h`, SplitMix64; grid sampling, nearest site, ties to the lower index). Pieces are active chunks (level + 1,
  `SplitPiece{parent, cell}`, health/mass by volume share, anchored if the parent was and the cell touches its bottom);
  bonds between pieces = `bondPerFace` x shared sample faces; the parent's holding bonds go to the pieces whose box
  touches the neighbour (else the nearest one). `SplitRecord{key, grid, pieces}` on the parent lets presentation rebuild
  the exact cells. Piece boxes are the cells' sample bounding boxes; exact polyhedra are D6.
- **PR #565 "Schism" review (2026-12-14)**: take its `engine/geometry/fracture` (float mesh slicer, caps, Voronoi cells,
  glass sites, shard properties) as the SHATTER mesh layer for D6 and float-mode visual shards; deterministic chunks stay
  integer (D5). Its demo-side destructible props, shard pool and collider sync are not taken: they would duplicate
  SHATTER and `engine/physics/DestructionDebris.h`.
- **D7 (2026-12-14)**: adapters. `deliverPhysisFractures` turns pending PHYSIS fracture events on SHATTER chunks (or
  the top chunks of a destructible) into break damage and acknowledges them; other entities' events stay pending.
  `importStructure` converts a `StructureState` (also what BuildingDestruction builds) into a destructible: touching
  pieces bonded, fracture grids as dormant children; `applyStructureDamage` maps legacy damage spheres to area damage.
  `aiverselib/mechanics/BreakablesShatter.h` maps breakables (scale, threshold, stages read from health). Keys come
  from `allocateDamageKey`. Legacy step functions are unchanged; whether to deprecate them in 4.3 is the user's call.
- **D8a (2026-12-14)**: tools. Asset key `runtimeFracture` (optional, v1 stays), applied by `instantiate`.
  `engine/destruction/Preview.h` (`inspectAsset`, `previewAsset`: throwaway Simulation, same install + tick as a game)
  behind MCP ops `destruction_inspect` and `destruction_preview` in `apps/editor/core/ModelingOps.cpp` (shared by MCP,
  CLI and Studio). Studio window and network replication are D8b.
- **D8b (2026-12-14)**: Studio and network. Modeling workbench section "Destruction (SHATTER)"
  (`apps/studio-web/src/panels/ModelingDestructionPanel.tsx`, logic `src/destructionPreview.ts`): bake, inspect,
  preview with a chunk hit or a blast, optional runtime split; ordinary widgets, no pointer actions. `Net.h`: lockstep
  damage commands (`damageCommand`, `areaDamageCommand`, `registerDamageCommands` on a reserved command type; keys from
  `allocateDamageKey` in command order) and the authoritative-server view (`makeView`, `diffView`, Archive io).
- **D9 demo (2026-12-14)**: `examples/destruction/wall_demo.cpp` (target `aiverse_shatter_wall_demo`, ctest
  `destruction_demo`): a brick gate built as an `Asset` (running bond, face bonds, weak lintel joints, `runtimeFracture`),
  two blasts at the foot of one pillar, frames from the CPU capture backend with fixed framing. The run checks that the
  lintel snapped and fell. Frames/video: `docs/devlog/media/2026-12-14-shatter-destruction/`. The deterministic
  integrator moves bodies without rotation and bodies do not collide with each other: tumbling is the float/Box3D path.
