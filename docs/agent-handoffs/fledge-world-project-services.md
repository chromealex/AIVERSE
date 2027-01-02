# Traffic services in ordinary Lua projects

Base 67451ed728. Implementation 29619939f9.
Shared progress.py reading was 31.4% switched and 59.5% written.

## Scope

Compared all ten queries and eight actions in engine/game/ServicesApi.cpp.
game/twin_services.fdg reads the shared ServiceLedger without creating one,
uses seat components for custody, keeps the full generation for lookups
after a vehicle has gone and writes the match passenger, signals, door,
hold and citizen records. Pilot control remains independent of traffic.
Only project syntax and project dispatch enable these functions. This
stage leaves driving, CMake, generated files, native twins and Ready alone.

## Checks

Adapted the town, population and traffic rules from tests/tests_traffic.inc
to projects with a small tileset and ordinary Lua. Original Release C++
and the pinned Fledge CLI module ran seed 7 for 20 ticks. SOURCE sets the
overrides and exercises default results for absent service components.
FREE also releases the passenger, citizen and pilot and clears overrides
at tick 2. BAD compares six argument errors on invalid handles.
The test for populated ledger entries, custody ownership, crossings,
stand-ins and the latest carry after despawn constructs the records inside
Fledge according to the C++ field definitions. Only the three CLI scripts
were compared by execution in both languages.

| Fixture | Deterministic | Float |
| --- | --- | --- |
| SOURCE | 9bcd548611db817a | 8d73b9cb4c8aa494 |
| FREE | 484a07295bdc9745 | 8ebd67f966b5537b |
| BAD | 0d0c7c5f67c52db1 | 95767d94903e16e1 |

Both modes admitted SOURCE with headless_data --bound --catalog. Combined
project_services_test, project_prompts_test, project_commerce_test and
project_career_test passed 388/388 per mode.

## Reproduce

No standalone rebuild in this stage. Set NEW_FIXED and NEW_FLOAT to the
integrated executables for the next comparison. Run from repository root.

    work=$(mktemp -d "$BUILD_ROOT/tmp/services-copy.XXXXXX")
    python3 -B - "$work" <<'PY'
    import pathlib, re, sys
    text = pathlib.Path('tests/fledge/modules/project_services_test.fdg').read_text()
    values = {k:v.replace('""', '"') for k,v in re.findall(r'^const (\w+)=@"(.*?)(?<!")"$', text, re.M | re.S)}
    for key in ('SOURCE','BAD','FREE'):
        root = pathlib.Path(sys.argv[1]) / key
        (root/'scripts').mkdir(parents=True)
        (root/'scripts/custom.lua').write_text(values[key])
        (root/'game.json').write_text('{"maps":[{"file":"a.json"}]}')
        (root/'tiles.json').write_text(values['TILES'])
        (root/'a.json').write_text(values['MAP'])
        (root/'rules.json').write_text(values['RULES'])
    PY
    for runner in "$BUILD_ROOT/perf-arm-reference/nemi_headless" "$NEW_FIXED" "$BUILD_ROOT/perf-arm-float-old/nemi_headless" "$NEW_FLOAT"
    do
        for key in SOURCE BAD FREE
        do
            (cd "$work/$key" && "$runner" --project . --seed 7 --max-seconds 1)
        done
    done
