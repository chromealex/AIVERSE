# Perk Arena through ordinary project scripts

Base 0946418fe4 synchronized as 0c26c93eaa. Implementation a6ab05ef61.
Shared progress.py measurement was 31.4% switched and 59.4% written.

## Scope

Compared the 17 simulation functions in engine/game/ProgressionApi.cpp.
game/twin_progression.fdg calls the shared progression, perks and rule_heroes
owners, preserving stat IDs from rule_perks, the offer veto and perk hooks.
Only the project language enables direct progression calls. Local tables
can still shadow that name. File defaults of the form state.k=state.k or
literal run in file order before start. They accept the same key with an
integer, boolean or string default. Lua treats zero as true. Mismatched
keys, calls and mutable defaults are rejected. No changes to native twin
admission, view, generated files, compiled template bindings or Ready.

## Comparison

The real template with its script renamed passed headless_data --bound
--catalog in both modes. This exercises the custom project path. The
pinned Fledge CLI in a temporary module matched both Release C++ runners
after 600 ticks. The deterministic run reported levels at ticks 150,
363, 429 and 440. Float reported 254, 275, 388 and 468.

| Check | Deterministic | Float |
| --- | --- | --- |
| Perk Arena | 747c3dd6e67ad453 | 90b2621b41184a0a |
| Offer veto and perk hook | 686a9d218bb2e3d9 | a13f698bf86d98d4 |
| Five bad arguments | 23e11210e722770b | 8d1aef2a905d5b90 |

The latter two checks used MAP and RULES from project_progression_test
with a.json listed in game.json, seed 7 and one second of gameplay.
Compared log fields, five independent handler errors and final checksums.
The older mixed perf-arm-OFF runner failed on the nested progression.open
veto call at tick 1 in game/match_transfer.fdg:20 (1 versus 7532).
The original perf-arm-reference runner completed this fixture.
The pinned module suite combining project_progression_test, project_hooks_test,
project_raid_test and project_encounters_test passed 387/387 per mode.

## Reproduce with compiled runners

No new binary was built here. Next set NEW_FIXED and NEW_FLOAT to the
newly integrated executables and repeat the comparison on the same host.

    base="$NEMI_TEMPLATES_DIR/perk_arena"
    work=$(mktemp -d "$BUILD_ROOT/tmp/perk-copy.XXXXXX")
    mkdir -p "$work/maps" "$work/scripts"
    cp "$base/game.json" "$work/game.json"
    cp "$base/maps/arena.json" "$work/maps/arena.json"
    cp -R "$base/scripts/view" "$work/scripts/view"
    cp "$base/scripts/perks.lua" "$work/scripts/custom.lua"
    sed 's|scripts/perks.lua|scripts/custom.lua|g' "$base/rules.json" > "$work/rules.json"
    for runner in "$BUILD_ROOT/perf-arm-reference/nemi_headless" "$NEW_FIXED" "$BUILD_ROOT/perf-arm-float-old/nemi_headless" "$NEW_FLOAT"
    do
        (cd "$work" && "$runner" --project . --seed 7 --max-seconds 30)
    done
