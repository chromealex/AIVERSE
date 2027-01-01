# Project Lua territories, formations, routes and screens

Base e22fdd0e63 synchronized as 7ac8cd70b1. Implementation 17aab4b6d9.
Shared progress.py reading was 31.4% switched and 59.5% written.

## Scope

All game.* names directly listed in ScriptApi.cpp were already present in
the VM sources. Auditing the extra libraries attached by openGameApi found
six missing ScriptTerritory.cpp functions and five ScriptRoutes.cpp calls.
game/twin_spatial.fdg projects existing rule_api borders, orders, formation
positions and the routes owner into project Lua. dungeon owns the territory
count. Script-facing validation preserves the Surface restrictions,
player checks, typed coordinates, radius bounds and missing-screen errors.
No new pathfinder, movement code or territory solver was added. No changes
to native twin admission, generated files, CMake or Ready.

## Checks

Adapted tests/tests_world.cpp territory brush and tests/game/script_data.cpp
queries to a map with a bidirectional route and a bounded screen. Compared
all 12 edges in order, a nine-cell connected expansion, a live move target,
cancellation on formation placement, a route of length 12 and screen
clamping to (6,12). BAD compares seven handler failures. ABSENT checks
neutral ground, stale handles and error order without optional rules.

Original Release C++ against the pinned Fledge CLI module, seed 7, 20 ticks.

| Fixture | Deterministic | Float |
| --- | --- | --- |
| SOURCE | c2302caa6885ba9c | b1f7b1380b469527 |
| BAD | 60cd745f3159a843 | 98cb4444d53dc424 |
| ABSENT | acfe751884b73a2e | cb7ab338924038ee |

Both modes admitted SOURCE with headless_data --bound --catalog. Combined
project_services_test, project_prompts_test, project_commerce_test and
project_spatial_test passed 389/389 per mode. No Surface runtime fixture in
this stage. The two ScriptGrid.cpp navigation calls still need VM binding.

## Reproduce

No standalone rebuild in this stage. Set NEW_FIXED and NEW_FLOAT to the
integrated executables for the next comparison. Run from repository root.

    work=$(mktemp -d "$BUILD_ROOT/tmp/spatial-copy.XXXXXX")
    python3 -B - "$work" <<'PY'
    import pathlib, re, sys
    text = pathlib.Path('tests/fledge/modules/project_spatial_test.fdg').read_text()
    values = {k:v.replace('""', '"') for k,v in re.findall(r'^const (\w+)=@"(.*?)(?<!")"$', text, re.M | re.S)}
    for key in ('SOURCE','BAD','ABSENT'):
        root = pathlib.Path(sys.argv[1]) / key
        (root/'scripts').mkdir(parents=True)
        (root/'scripts/custom.lua').write_text(values[key])
        (root/'game.json').write_text('{"maps":[{"file":"a.json"}]}')
        (root/'a.json').write_text(values['EMPTY' if key=='ABSENT' else 'MAP'])
        (root/'rules.json').write_text(values['PLAIN' if key=='ABSENT' else 'RULES'])
    PY
    for runner in "$BUILD_ROOT/perf-arm-reference/nemi_headless" "$NEW_FIXED" "$BUILD_ROOT/perf-arm-float-old/nemi_headless" "$NEW_FLOAT"
    do
        for key in SOURCE BAD ABSENT
        do
            (cd "$work/$key" && "$runner" --project . --seed 7 --max-seconds 1)
        done
    done
