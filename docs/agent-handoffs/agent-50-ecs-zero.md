# agent-50-ecs-zero: strict ECS gate for 5.0.0 (theme 1)

Branch `agent-50-ecs-zero`, based on `main` 4f8862a3. The branch is committed locally only. Per the owner rule it is not pushed, has no PR and triggers no CI. MAIN reads it from the shared repository.

## Starting state (measured, not taken from older notes)

`python3 tools/ecs/check_ecs.py --report` on 4f8862a3 printed `PASS ecs_only_engine: zero findings`.
There is no allowance file (`tools/ecs/ecs_debt.json` is gone), every finding fails, and the checker runs
as CTest `ecs_only_engine` and as the `aiverse_ecs_check` dependency of `aiverse_engine`. CTest
`ecs_strict_gate` (`tests/ecs/strict_gate.py`) proves each rule rejects a fixture and that no `--init` /
`--lower` ratchet exists. The figures of 288–305 "known" findings in `release-50-pr-integration.md` predate that change and no longer apply.
So the 5.0 goal of zero findings under a hard ban was already met on `main`.

Evasion check: searched the scanned trees for entity-keyed maps spelled with a namespace
(`ecs::Entity`, `::aiverse::Entity`), `std::pmr` maps, multimaps, `EntityId`/`EntityPacked` keys, map
aliases and macros that expand to `virtual`, and for empty `SystemAccess{}` passed to `addSystem`. Nothing
was found. The only `virtual` words in `engine/game` appear in comments and strings.

## Stage G1 — 8702fd70

- `tools/ecs/check_ecs.py`: `entity_map` now also matches namespace-qualified `Entity` keys, `std::pmr`
  maps and (unordered) multimaps, and the same forms for `uint64_t` keys in presentation code. Findings on the tree: 0 before, 0 after.
- `tests/ecs/strict_gate.py`: rejects `std::unordered_map<aiverse::ecs::Entity,…>`,
  `std::pmr::map<::aiverse::Entity,…>`, `std::multimap<Entity,…>` and a `uint64_t` multimap in
  `engine/view`.
- `docs/agents/ecs-only-audit.md` (row "Gate"), `docs/features/ecs-only-migration.json`.

Evidence (Linux x64, run locally):
- `python3 tools/ecs/check_ecs.py` → `PASS ecs_only_engine: zero findings`.
- `python3 tests/ecs/strict_gate.py` → all rejections printed, `PASS strict ECS gate`.
- The new gate cases were run against the previous checker and failed with an AssertionError on the qualified-key fixture, so they cover the change.
- `python3 tools/agents/check_feature.py docs/features/ecs-only-migration.json` → 0 errors.
- No C++ was changed, so no C++ target was built and no save, replay or checksum test applies. `ecs_system_access` and the determinism tests were **not run** here.
- The Mac quick gate cannot be run here. CI was not run for this branch: the owner rule allows a single CI run on `main` after integration. That run covers all other platforms.

## Stage E7-Spine — 8cba8eb0

- `SpinePlayer` and `SpineFrame` (object per portrait and its scoped wrapper) are removed. Each portrait
  remains a `SpinePlayback` component in the presentation World of `ClientSpine`. Free functions over the
  component data do the work: `makePose`, `makeTracks`, `stepSkeleton`, `playAnimation`, `setPoseSkin`,
  `poseBounds` (`engine/spine/SpineSkeleton.h`, GPU-free) and `makePlayback`, `stepPlayback`, `drawSkeleton`
  (`engine/spine/SpineRender.h`). The runtime classes borrow the buffers for one call and always give them
  back, also on throw.
- The component case (`tests/render/spine_playback.inc`) now runs in its own CTest `spine_components`
  (`tests/render/spine_components.cpp`, links only `aiverse_spine`). Before, it ran in `aiverse_tests`, which
  needs the template packages. The case additionally checks that an unknown animation or skin changes
  nothing, that buffers keep their addresses across steps, that no listener is kept, that a copied World
  steps independently (its 0.75 s event fires there only) and the framing bounds.
- Presentation only: no simulation, save stream or checksum change.

Evidence (Linux x64, gcc 13, Release, -j1):
- `aiverse_spine_components_test` → `15 checks, 0 failed`.
- `g++ -fsyntax-only` passed for `engine/spine/SpineRender.cpp`, `apps/client/ClientSpine.cpp`,
  `apps/client/ClientSpineDisabled.cpp` (with `AIVERSE_CLIENT_NO_SPINE`) and `tests/tests_gameplay_kits.cpp`.
  The client targets are not configured in this build tree, so these files were not linked.
- Not run: on-screen portrait rendering. This needs a GPU and a client build; that check is left to the final
  main run.

## Remaining object-model debt the regexes do not see (inventory for E5/E7/E9)

| Area | What | Where | Stage |
|---|---|---|---|
| Scene objects | Road graph, per-cell road components and the lane list live in the `GameState` resource and are not entities | `engine/game/GameState.h` (`roads`, `roadComp`, `lanes`) | E5 |
| Scene objects | Planet bodies (map `world` block) are held in `GameState`, not on entities | `engine/game/GameState.h` (planets block) | E5 |
| Scene objects | The trigger handler pool and shared script globals are held in `GameState::trig`; rectangles are already `MapZone` | `engine/game/GameState.h` | E5 |
| Presentation | Map lamps are a `std::vector<MapLight>` in `GameLights`; there is no point/spot `Light` component yet | `engine/view/game/GameLights.h` | E5/E7 (6.2) |
| Systems | 15 `GameCore` and 1 `ActorModule` registrations capture `this` (declared access, but tied to the host object) | `engine/game/GameCore.cpp`, `engine/actor/ActorModule.cpp` | E3 tail |
| Presentation | `SpinePlayer` is a class per portrait, outside components | `engine/spine/SpineRender.h`, `apps/client/ClientSpine.h` | E7 (5.4) |
| Net | `net::city::Mirror` maps server ids to local entities (S4) | `engine/net/city/CityMirror.h` | E7 (7.3) |
| SDK | Hospital and Simulation SDKs are separate repositories, outside this tree | — | E9 |

Suggested rule extensions, once the table above is cleared:
- flag `[this]` captures in `addSystem` within `engine/game`;
- flag vectors of map scene records in `GameState`.

## Next step

MAIN squashes this branch with the others, then runs the single CI pass on `main`. That pass is the first test of this branch on Windows, macOS, iOS, Web and Android. The remaining E5/E7 items above need their own branches with save-format review. For E5 roads and lamps, the map format and Studio selection are affected.
