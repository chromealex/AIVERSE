# Scene collision streams · 2026-12-29

Commit `68fbd91230` from `13d9bf18aa`. Branch progress via `python3 tools/fledge/progress.py` is 31.3% moved and 55.4% written. The stage shares the apps manifest with `bc5657fcaa`.
Added `engine/fledge/game/scene_walls.fdg` to connect `scene_colliders` to
the existing `game/wall_loads` and `world_solids`. The latter loader now accepts
per-call budgets via `bring_limited`. Its existing `bring` keeps 4/4.

Compared against `tests/ecs_scene_collision_bridge_test.cpp`. The existing
`nemi_ecs_scene_collision_bridge_test` binary passed. A standalone call to
`SceneCollisionNamespaces::fingerprint()` linked with the existing engine
library produced these exact marks, also checked in Fledge.

| Layout | Fingerprint |
| --- | ---: |
| cave/global/town 1/1/1 | 17391851352481710470 |
| cave/global/town 2/1/1 | 15402298751514746615 |
| a/b 2/1 | 17975318167814984004 |
| a/b 1/1 | 9311859896892004926 |

Direct `fledge test` of `tests/fledge/modules/scene_colliders_test.fdg`
from the engine package passed 55/55 including imported tests in each of
fixed and `--feature float` modes. A first isolated copy without the package
failed to resolve spatial. The test runs both synchronous and threaded chunk
reads, checks the zero budget, global/town load, town unload, shared global
lease, cave replacement, disjoint IDs, final cleanup, archive and bad layout.
It uses in-memory assets. No full build or full module suite in this stage.

Retain both headers, their CMake test, and the cmp25 reference in
`tests/fledge/compare/studio/cmp25/others.cpp`. That reference substitutes
a test simulation and stream. `scene_colliders.mark` serializes one u64.
Still needed before removal is the native simulation registration of
`aiverse.scene.collision-namespaces` v1, validation against world state after
snapshot and cold restore, and the original whole-simulation checksum check.
`tools/ecs-static-scene-validate.sh` also expects the CTest name.
