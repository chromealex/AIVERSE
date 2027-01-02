# Imported unit control and combat

Implementation fec470bb5a.

Follows `734a37fd4a`. Before landing the branch measured 31.3% switched
and 57.6% written. This stage leaves the C++ owners in place.

## Scope

Compared `engine/game/ScriptApi.cpp` from gSpawn through gBuff, pushOrder
through gSetGarrison, gSetEnergy, gSetStatBase and gTransform against
`game/rule_api.fdg`, `game/gameplay_actions.fdg` and `game/game_core.fdg`.
`game/twin_actions.fdg` decodes Lua arguments and builds snapshots. It uses
the existing match for all writes. The extended parser and Lua return lists
in `game/twin_syntax.fdg` and `game/twin_tick.fdg` expose 26 names including
the teleport alias. No additional combat or movement simulation was added.

Spawn checks player presence after narrowing to a byte, with explicit
neutral and hostile-neutral exceptions. Capture validates the player
before resolving a stale unit. A killed unit can still resolve before
cleanup. Healing cannot revive it. The attack cue has no damage. A queued
target handle stays visible in the order even when game.target rejects
it. A zero numeric silent flag is truthy in Lua.

## Checks and findings

* Pinned Fledge check passed for the new module before wiring it in, then
  for `game/twin_hook.fdg`. The interpreter ran `twin_actions_test.fdg`
  with filter `twin`, 5/5 fixed and 5/5 with `--feature float`.
* Used the test map and rules plus the native income module, with the
  first Lua body as `native/income.twin.lua`. The existing C++ headless
  with `--lua-twin-parity --require-twins --seed 37 --twin-ticks 42` passed
  42 ticks with firstDivergence -1, no differences and no errors.
* For the second body replaced only the final assignment to the test's
  target field with a completion log. It changes the world, so the Income
  comparison intentionally differs on tick 1. The native Lua hook reached
  the completion log with no errors. This verifies assertions inside the
  scripted encounter, without claiming matching world checksums.
* Both engines initially rejected the HP fraction assertion without a
  registered user script. GameCore.cpp gates ScriptStats on hasUserScripts.
  The encounter now checks unchanged HP in that case. The last test enables
  user scripts and checks proportional HP on override and restore. For the
  C++ probe, adding a file alone left the gate closed. Listing that file
  in rules.scripts enabled it. The last Lua body then reached the added
  completion log with no errors and the expected tick 1 difference from
  Income. The Fledge tests also exercise nonempty order and path snapshots,
  stale targets and invalid arguments.

## Next

Continue with game.command, game.order and ability casts. No whole-file
Ready declaration, CMake rebuild or full integration gate in this stage.
