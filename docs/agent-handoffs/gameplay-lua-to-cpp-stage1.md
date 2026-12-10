# Handoff: gameplay Lua -> C++ (stage 1, 2026-12-05)

Branch `feature/lua-to-cpp-dec05`. Tested commit `783cc5f72` (Mac job 40-lua2cpp-parity, RESULT 0,
evidence `docs/evidence/lua2cpp-mac-783cc5f72.{json,log.txt}`).

## Done
- Engine (generic): rules `"commands"` may name a project module (`"native": "<id>"`), handled by
  `NativeModule::scriptCommand` after the shared validation/cost/cooldown (`ScriptEngine::runCommand`);
  `scriptArgIndex`; load error for a native command whose module is not listed. `GameCore` gameplay actions
  (`engine/game/GameplayActions.cpp`) are the single owner; the Lua `game.*` bindings call them.
- Ported (simulation Lua deleted, `native/` module added):
  - batch A (resource goal): examples/genres/rts/{idle,city-builder,colony,survival}
  - batch B (arena rules): examples/genres/rts/{tower-defense,moba,action-rpg,survivors}
  - batch C (demos): demos/{order-upgrade,campaign-encounter,selection-targeting}
- `tests/lua_port_parity_test.cpp` (ctest `lua_port_parity`), baseline `tests/lua_port/baseline.txt`
  recorded on Mac from the Lua version (base 601497adf).
- `tools/agent_bridge/lua_policy.py`: explicit `EXEMPT` for `tests/checksums/games/lua_lab`; test added.
- Docs/skills/README: rule stated (gameplay C++, Lua for UI only).

## Mac evidence (job 40, commit 783cc5f72)
- Parity: 33/33 outcomes (11 projects x seeds 1-3) identical to the Lua baseline; mid-match save/restore
  checksums identical; native-command validation check passed.
- aiverse_tests `script`: 401 checks, 0 failed; `lua`: 221 checks, 0 failed.
- Checksum fixtures lua_lab and triggerlab seeds 1-3 equal to tests/checksums/baseline.txt.
- ctest: ecs_native_rts_integration_test, native_simulation_checks_mcp, order_upgrade_mcp,
  selection_targeting_mcp: 4/4 passed. tests/agent_bridge/test_carry_over.py passed.

## Justified differences
- `Simulation::checksum` differs by design (Lua state in ScriptStore vs NativeStore); the parity digest covers
  the gameplay state. MatchOutcome freeze happens one tick later for native victories (native modules run after
  the `outcome` system); `result()` and the end tick are identical.
- campaign-encounter: an out-of-range wound part / missing captor made the Lua handler error and disable itself;
  the C++ version skips that event instead.
- Generic MCP/Studio tests run the demo fixtures without the project modules (authoring only).

## Remaining
- Web demos order-upgrade and selection-targeting are pinned in site/manifest.json: rebuild via the site
  pipeline (MAIN). campaign-encounter is not published.
- demos/order-upgrade `scripts/view/orders.lua` stays (UI logic; lua_policy warning).
- Job 48 (merged-tree rerun) queued; merged-tree Mac quick gate before main (MAIN).
