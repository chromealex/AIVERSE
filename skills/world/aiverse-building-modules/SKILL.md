---
name: aiverse-building-modules
description: Open, close or toggle doors, gates, operable windows and the sliding roof of generated AIVERSE buildings during play, with per-command speed, collision and navigation updates, saves/replay and events for gameplay and AI; rehearse a script headless through MCP or Studio.
---

# Building functional modules (runtime)

Use when a game needs a building opening to change during play: a door an NPC opens, a hangar gate
on a timer, a window a player raises, a retractable roof. The recipe `open` value is only the spawn
pose; runtime state belongs to the ECS world. No genre code: any host that installs
`BuildingWorldRuntime` gets it.

## Owners (reuse, do not duplicate)

- `engine/buildings/BuildingWorldRuntime.h`: installs the "building.world" fixed-tick system and the
  shared building command handler; the canonical per-socket record is the persistent ECS resource
  `BuildingEcsSceneCollection` ("building.scenes" v2: position, open, moving, direction, speed).
- `BuildingDualLeafOwner` is the only writer of leaf colliders in `world::SpatialWorld`; every committed
  step invalidates registered graph owners (regional `nav::Mesh` refresh, gameplay owners).
- `BuildingAperturePresentation` / `BuildingRenderer3DScene` animate leaves from committed steps only.
- `engine/buildings/BuildingModuleRuntime.h`: facade (commands, queries, events) and the headless sandbox.

## Authoring

Doors, small/large gates and the sliding roof are always modules. Windows are modules only with
`"operable": true` (double-hung sash: the lower sash rises behind the fixed upper pane). Example
recipe: `engine/assets/building-recipes/functional-modules.json`. Studio: Building Generator →
feature → "Operable sash" checkbox; `operable` is persisted in the `.glb.recipe.json`.
Socket ids: `entrance/<feature>/<copy>`, `window/<feature>/<copy>`, `roof/<feature>`.

## Native API (authoritative world thread)

```cpp
#include "engine/buildings/BuildingModuleRuntime.h"
using namespace aiverse::building;
// Player input from an authenticated connection (slot stamped by the server):
requestBuildingModule(*runtime, slot, actor, sceneId, "entrance/1/0",
                      BuildingModuleAction::Toggle, seq,
                      buildingModuleStepForDuration(1500, sim.tickRate()));
// AI / gameplay system inside the simulation (same ordered command stream):
requestBuildingModuleFromSystem(*runtime, slot, npc, sceneId, "entrance/0/0",
                                BuildingModuleAction::Open, seq);
// Queries and events (systems registered after "building.world"):
auto door = runtime->moduleState(sceneId, "entrance/1/0"); // permille, moving, targetOpen, traversable
for (const auto& e : buildingModuleEvents(sim.world())) { /* started-opening, opened, closed, stalled, reversed */ }
bool walk = runtime->canTraverse(sceneId, "entrance/1/0"); // committed + graph-acknowledged + fully open
```

- Speed is permille of travel per fixed tick, 1..250; 0 uses the scene `Definition::stepPermille`.
- Toggle resolves when the owner consumes the command: fully open closes, anything else opens.
- One motion per scene at a time; later commands queue in order. A body (`BuildingPhysicalExtent`)
  in the swept volume stalls the motion (`stalled` events) until it leaves.
- `Command` wire: param 0 close, 1 open, 6 toggle; args `{scene, epoch, socket ordinal[, speed]}`.
  Use `makeModuleCommand`, never hand-build it. Replica wire already carries 3/4 args.
- Saves: authoritative checkpoint restores positions (motion is not resumed, re-issue it);
  `RecoveryMode::DeterministicLockstep` restores active motion, speed and queued commands
  ("building.lockstep" v2). v1 saves load through registered migrations.

## MCP / Studio

- `building_module_simulate {style, recipeFile|recipe, ticks, script:[{tick,socket,action,speed|durationMs}], blockers}`
  runs the real owners headless and returns per-tick module states, `passable` (SpatialWorld query
  through the closed aperture), `navigable` (native nav path through entrances), events and
  rerun + snapshot-restore checksum parity. Writes nothing.
- `building_module_list {sceneId}` reads a running play session ("building.modules" diagnostic channel).
- Studio Building Generator → Runtime page → Runtime modules: Open/Close/Toggle per module, speed,
  command tick, timeline scrubber, events, live play view.

## Verify

`ctest -R building_functional_modules` (native sandbox: speeds, toggle, window, roof, collision, nav,
events, obstruction stall, replay, snapshot restore, disk save/load mid-motion, v1 record migration);
`python3 tools/mcp/test_building_modules_stdio.py <aiversemcp> <engine>`. Captures:
`aiverse_building_modules_capture` renders authoritative frames through the headless Renderer3D (CPU device).
