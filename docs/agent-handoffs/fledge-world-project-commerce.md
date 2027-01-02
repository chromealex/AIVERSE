# Commerce in project Lua

Base 31dd29c8bf after career stage ed09525f92. Implementation 75f2ee8904.
Shared progress.py reading was 31.4% switched and 59.5% written.

## Scope

Compared CommerceApi.cpp and commercePack in Commerce.h. The 15 simulation
calls in game/twin_commerce.fdg use the existing game/commerce ledger.
Deal validation, account changes, shop transactions and fines still run
there. The adapter supplies the Lua field names, per-call result counts,
one-based premises and 16 deal codes. An absent account holder has slot
255 and retains the account ID. The private stash needs the exact integer
slot, so a fixed-point value equal to that slot does not expose it.
twin_syntax and twin_tick restrict calls to the project VM and retain
local table shadowing. No view, native twin, CMake or Ready changes.

## Checks

Adapted tests/tests_commerce.inc for a one-second match at seed 7.
The SOURCE case checks rent, opening, loan limits, offers, ticket income,
fines exceeding cash, unbinding and rebinding the tenant, liquidation and
the tick-12 clock. BAD checks six messages and separate handler disablement.
PACK checks all 16 operation codes, stash amount bits and Lua return counts.
Compared each with perf-arm-reference and perf-arm-float-old Release C++
and a temporary pinned Fledge CLI module.

| Fixture | Deterministic | Float |
| --- | --- | --- |
| SOURCE | f8a7b78f2a7aa392 | f9fcb6469b78dbd8 |
| BAD | 4c72bb91ebc08ec3 | 69d8631ff8e4c589 |
| PACK | 903586ffad35b2f3 | 88c2fc05c6d64579 |

Both modes admitted SOURCE with headless_data --bound --catalog. Combined
project_commerce_test, project_career_test, project_encounters_test and
project_hooks_test passed 388/388 per mode, including disabled commerce.

## Reproduce

No standalone rebuild in this stage. Set NEW_FIXED and NEW_FLOAT to the
integrated executables for the next comparison. Run from repository root.

    work=$(mktemp -d "$BUILD_ROOT/tmp/commerce-copy.XXXXXX")
    python3 -B - "$work" <<'PY'
    import pathlib, re, sys
    text = pathlib.Path('tests/fledge/modules/project_commerce_test.fdg').read_text()
    values = {k:v.replace('""', '"') for k,v in re.findall(r'^const (\w+)=@"(.*?)(?<!")"$', text, re.M | re.S)}
    for key in ('SOURCE','BAD','PACK'):
        root = pathlib.Path(sys.argv[1]) / key
        (root/'scripts').mkdir(parents=True)
        (root/'scripts/custom.lua').write_text(values[key])
        (root/'game.json').write_text('{"maps":[{"file":"a.json"}]}')
        (root/'a.json').write_text(values['MAP'])
        (root/'rules.json').write_text(values['RULES'])
    PY
    for runner in "$BUILD_ROOT/perf-arm-reference/nemi_headless" "$NEW_FIXED" "$BUILD_ROOT/perf-arm-float-old/nemi_headless" "$NEW_FLOAT"
    do
        for key in SOURCE BAD PACK
        do
            (cd "$work/$key" && "$runner" --project . --seed 7 --max-seconds 1)
        done
    done
