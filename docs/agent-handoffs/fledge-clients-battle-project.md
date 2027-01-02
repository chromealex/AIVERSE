# Hosted unit battles, projects and rollback

2026-12-29. Started at `7db0a7b672`, checked on `de7cd35228` with Fledge `daf7494932`. Branch of the port is `claude/project-thread-85kgdi`.

`python3 tools/fledge/progress.py` before landing reports 31.2% moved and 55.4% written.

The Fledge equivalent of `apps/battle/UnitBattle.cpp` now waits for `BattleLoad.cpp`. The C++ target `nemi_battle` still calls the deleted `directControlBotCommand`. No new bridge or target was added. This stage did not build the whole engine.

- `engine/fledge/game/battle_project.fdg` takes a reader scoped to the project's root, loads the manifest, composes rules, upgrades legacy control keys in both the rules and patch, applies the patch and embeds listed scripts with their dependencies. `create` uses the map supplied by the allocation. A project with simulation scripts must supply its compiled `rule_scripts.Scripts` at match creation. Embedded legacy sources supply compatibility data only. The reader reports errors relative to its root.
- `engine/fledge/game/battle_map.fdg` loads external corner heights, prepares the generator and passes the layer to `tile_maps` for terrain, levels and field rows.
- The previous stage's `battle_bot` appends to the host queue. The client keeps its thumbs and queued commands outside the match snapshot. Hero positions are keyed by seat and squad members by their packed entity with bit 63 set. The result uses `game_core.outcome_blob`.
- GPU-TWIN and SIMD exempt for serial file loading, JSON assembly and sparse per-seat queries. Tile generation and steering reuse the existing implementations.

## Comparison

Temporary Clang drivers on macOS, with the C++ bodies from `UnitBattle.cpp` and the engine's own JSON, map and script helpers. The fixture inputs and expected values stay in `tests/fledge/modules/battle_project_test.fdg`.

1. Three project loads gave identical id, map and rules text. They cover a rules include, an old key in the patch, nested overrides, replacing a list, required files, a tile resource overlay and generator templates.
2. The original `heroPositions` and `corrupt` ran with a small ECS world and fixed seat queries. Across 4,096 frames with two heroes and two squad members, hash each sorted position key as u64 and both coordinates times 16 as i32, then the two hit point counts as i32. Both implementations gave `5515554457350493853`.
3. The Fledge match test confirms the `UnitBattleOptions` defaults of 100 ms steering and 2,500 ms abilities, the overrides 37 and 12 ms and disabling taps with zero. It checks which commands remain queued, restores the checksum and positions after a step, and verifies that changing a returned result cannot overwrite the frozen blob.

## Checks

`fledge test battle_project_test.fdg` in `engine/fledge` with a temporary link to the module test passed 209/209 on macOS arm64. All three new tests also passed with `--feature float` (207/209 overall). The two failures at `game/match_setup.fdg` lines 361 and 381 match the [earlier isolated run](fledge-clients-battle-bot.md). Initial checks caught syntax and value-struct mutation errors, fixed before the passing runs. Removed the test link.

Not compared against C++: binary corner files, malformed project diagnostics, full network rollback, execution of compiled rules and end-of-match timing. No timing measurements.

Next move the battle load host and connect its network submissions, corrections and result reports. Verify against `tests/net_mobile/battle_tests.cpp` before retiring the C++ client.
