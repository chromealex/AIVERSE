# Prompt menus in project Lua

Base e4447c2a16. Implementation 7c16a2c93f.
Shared progress.py reading was 31.4% switched and 59.5% written.

## Scope

Compared engine/game/PromptApi.cpp, Prompts.cpp and ScriptEngine::allowNamed
with the Fledge simulation path. Project-only prompt.show, get and close
in game/twin_prompts.fdg use the existing game/prompts store. The VM shares
its string conversion with prompt.show, which reads raw sequence entries
to the first nil, respects a protected __tostring and clips each entry at
200 bytes. Returned tables are copies. Opaque values lacking a conversion
use deterministic type names instead of Lua host addresses. This remaining
difference excludes arbitrary opaque contents from parity claims.

Existing game_core command dispatch, outside.script_engine_allow_named,
rule_scripts.may and project_guards already supply the two named callbacks
and hook-depth guard. No new callback registry was needed. No changes to
the view, native twins, generated files, CMake or Ready.

## Checks

Adapted tests/tests_career.inc prompts_show_pick_and_interact. SOURCE sends
real prompt commands on ticks 1 through 3. on_interact receives an empty
argument, another interaction and an invalid option are ignored and
on_prompt receives hello:1 then work:1 with the previous menu already
closed. BAD checks four bad calls and one failing global across two
interactions. CLIP checks a multibyte string, a protected metatable and
the rejection of oversized menus. META checks the two failure paths of
luaL_tolstring. Compared all four against Release C++ and the pinned
Fledge CLI module using seed 7 for 20 ticks.

| Fixture | Deterministic | Float |
| --- | --- | --- |
| SOURCE | a23f893cee2e8543 | 8fae5f7693729054 |
| BAD | 1fcbc00c8dc5c4d9 | 52f65252542a2904 |
| CLIP | fa921c5f90be1190 | e8e2c69e5406995b |
| META | 5c910171f83084d1 | 3cb7f5b90e0ad10e |

Both modes admitted SOURCE with headless_data --bound --catalog. Combined
project_prompts_test, project_commerce_test, project_encounters_test,
twin_base_test and twin_sandbox_test passed 392/392 per mode.

## Reproduce

No standalone rebuild in this stage. Set NEW_FIXED and NEW_FLOAT to the
integrated executables for the next comparison. Run from repository root.

    work=$(mktemp -d "$BUILD_ROOT/tmp/prompts-copy.XXXXXX")
    python3 -B - "$work" <<'PY'
    import pathlib, re, sys
    text = pathlib.Path('tests/fledge/modules/project_prompts_test.fdg').read_text()
    values = {k:v.replace('""', '"') for k,v in re.findall(r'^const (\w+)=@"(.*?)(?<!")"$', text, re.M | re.S)}
    for key in ('SOURCE','BAD','CLIP','META'):
        root = pathlib.Path(sys.argv[1]) / key
        (root/'scripts').mkdir(parents=True)
        (root/'scripts/custom.lua').write_text(values[key])
        (root/'game.json').write_text('{"maps":[{"file":"a.json"}]}')
        (root/'a.json').write_text(values['MAP'])
        (root/'rules.json').write_text(values['RULES'])
    PY
    for runner in "$BUILD_ROOT/perf-arm-reference/nemi_headless" "$NEW_FIXED" "$BUILD_ROOT/perf-arm-float-old/nemi_headless" "$NEW_FLOAT"
    do
        for key in SOURCE BAD CLIP META
        do
            (cd "$work/$key" && "$runner" --project . --seed 7 --max-seconds 1)
        done
    done
