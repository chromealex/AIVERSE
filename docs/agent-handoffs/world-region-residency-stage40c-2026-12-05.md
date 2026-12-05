# W1.40c — seamless transition acceptance on Mac, start gate, W1 to core

Branch `feature/w1-regions-dec05`. Verified commit `ed6438eb0` (contains origin/main `e6b246e75`).
Earlier stages: `world-region-residency-stage40a-2026-12-05.md`, `world-region-residency-stage40b-2026-12-05.md`.

## Changes since 40b
- `b420ba613`: shared parser `engine/world/RegionResidencyConfig.h`; MCP
  `world_region_residency_get/validate/set` (`apps/editor/core/WorldPersistenceOps.cpp`, Studio tool
  registry); Studio "Region residency" section in World Persistence → Simulation LOD tab.
- `ed6438eb0`: host start gate. After a content reader is attached (process start, server restart)
  the first admitted tick also requires the prefetch ring when it fits the budget, so no game time
  passes until it is loaded; prefetch boxes have a 64 m margin. The test allows a wait only before
  the first tick after (re)start; every later tick must run without refusal.

## Evidence (real runs)
- Mac job 74 (AppleClang Release, exact SHA `ed6438eb0`): 17/17 CTests passed —
  region_ecs_bridge, world_persistence_mcp_stdio, region_entity_ledger, region_cold_store,
  actor_navigation_stream_gate, vehicle_region_group, actor_vehicle_region_group,
  actor_region_position, actor_region_lifecycle, actor_region_residency, actor_region_admission,
  race_region_respawn_gate, region_dirty_queue, fps, authority_world_persistence, world_streaming,
  world_async. Residency detail: static and streamed drives each ~1500 m (~47 regions), max 5
  parked, 5 region wakes, 0 refused ticks after the start gate, gameplay projection equal to the
  all-resident reference on every tick across a 50-tick rollback and a native-save server restart;
  the bot crossed a region boundary to its loot goal (armor 100) in both runs.
  Record: `docs/evidence/world-region-residency-ed6438eb0.{json,log.txt}` (paths redacted).
- Earlier runs: job 72 (`b420ba613`) 16/17, the streamed drive refused ticks right after (re)start
  → fixed by the start gate. Job 73 (`5609245ce`, superseded warm-up variant) refused 2 attempts at
  tick 602, during the 50-tick rollback replay (rewound positions were outside the old prefetch); the
  64 m margin in `ed6438eb0` covers that rewind. Jobs 70/71 exited 2 (stale checkout, script issue).
- Local: g++ 13 syntax-only of touched sources, `tsc --noEmit` (studio-web), panel source test,
  layers, genre registry, skills catalog, feature manifest checks.

## State
- `docs/capability-status.json` W1 → `core` (acceptance: crossing regions without pause or object
  loss, server restart restores changes — shown by actor_region_residency_test on Mac).
- Roadmap `world/world-region-residency` stays `in-progress`: the manifest still has not_run checks
  (live Studio session, performance timing, Linux/Windows/Android/web, project example).

## Remaining (next)
- Portable authority WAL projection (`ActorPersistentSession`) for residency worlds (refused today).
- Parking typed `VehicleDrive` vehicles (needs a rest criterion or catch-up policy), offscreen AI.
- A larger rollback than the prefetch margin may wait for collision once (a rollback, not play).
- Live Studio exercise, performance numbers, other platforms, an example project.
