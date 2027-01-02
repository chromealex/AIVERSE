# Project Lua career ladders

Base 31dd29c8bf synchronized as 1f8cde5525. Implementation 6c8b409416.
The shared progress.py reading was 31.4% switched and 59.5% written.

## Scope

Compared all seven simulation calls in engine/game/CareerApi.cpp, including
the order of argument validation, slot clamping, one-based ranks, missing
next_points at the top and the ability of a script to join closed careers.
engine/fledge/game/twin_career.fdg builds fresh lists and status records.
Existing game/career owns rank changes, perks, saving and hashing. Direct
calls use the project VM in twin_syntax and twin_tick. Shadowing by local
tables still works. Native twin loading keeps the five hidden world APIs
listed in NativeLua.cpp. No changes to view, generated files or Ready.

## Checks

Adapted the ladder and script checks from tests/tests_career.inc to a
headless project with an open police career and an invitation-only gang.
The test includes overlapping perks, a fractional increase, demotion by
two ranks, mutation of a returned table and a player number above 255.
The separate commerce fine and debt calls remain outside this stage.

Original Release C++ runners and the pinned Fledge CLI module ran seed 7
for 20 ticks. Checked script output and the four independent Lua errors.
Both modes admitted the project with headless_data --bound --catalog.
The combined project_career_test, project_hooks_test, project_encounters_test
and project_progression_test module run passed 387/387 per mode.

| Scenario | Deterministic | Float |
| --- | --- | --- |
| SOURCE | ba25cd90cf02009f | 7f6ea74f989cfd1b |
| BAD | de7de69572f7b232 | ec02fd55b9e7bccd |

## Reproduce

No standalone rebuild in this stage. Set NEW_FIXED and NEW_FLOAT to the
integrated executables for the next comparison. Run from repository root.

    work=$(mktemp -d "$BUILD_ROOT/tmp/career-copy.XXXXXX")
    python3 -B - "$work" <<'PY'
    import pathlib, re, sys
    text = pathlib.Path('tests/fledge/modules/project_career_test.fdg').read_text()
    values = {k:v.replace('""', '"') for k,v in re.findall(r'^const (\w+)=@"(.*?)(?<!")"$', text, re.M | re.S)}
    for key in ('SOURCE','BAD'):
        root = pathlib.Path(sys.argv[1]) / key
        (root/'scripts').mkdir(parents=True)
        (root/'scripts/custom.lua').write_text(values[key])
        (root/'game.json').write_text('{"maps":[{"file":"a.json"}]}')
        (root/'a.json').write_text(values['MAP'])
        (root/'rules.json').write_text(values['RULES'])
    PY
    for runner in "$BUILD_ROOT/perf-arm-reference/nemi_headless" "$NEW_FIXED" "$BUILD_ROOT/perf-arm-float-old/nemi_headless" "$NEW_FLOAT"
    do
        for key in SOURCE BAD
        do
            (cd "$work/$key" && "$runner" --project . --seed 7 --max-seconds 1)
        done
    done
