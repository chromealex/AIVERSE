# Project Lua trigger queries and campaign events

Base `3faabc3ebc`, registration `0b063bc487`, implementation and tests
`f590fa5974`. Last integrated progress was 31.4% switched and 59.8% including Ready.

## Scope

`game/twin_core_events.fdg` implements nine project bindings from
`engine/game/ScriptStd.cpp` through `game/script_triggers.fdg`.
`trig_events` projects masked events with optional integer handles and fixed coordinates.
`trig_players` and `trig_player_matches` preserve one-based definition offsets,
first-letter dispatch and uint8 slot narrowing. `trig_count`, `trig_targets` and
`trig_owner_targets` keep the existing living, triggering-unit and any-health policies.
`trig_area_update` returns the ordered enter or leave tuples. It restores the
previous membership if the VM cannot afford the result. `alive_entity` checks
the packed generation. `trig_campaign` uses the ordinary campaign owner and
returns zero results.

Invalid area indices yield an empty table. Calls that C++ would use to
index an unchecked definition, condition or action fail safely instead.
VM work is serial. No new gameplay, ECS storage, generated files or Ready edits.

## Reference and tests

Extract the quoted constants from `tests/fledge/modules/project_core_events_test.fdg`,
decoding doubled quotes. Write MAP to `a.json`, RULES to `rules.json`, USER to
`scripts/game.lua` and `{"maps":[{"file":"a.json"}]}` to `game.json`.
Run `nemi_headless --project . --seed 7 --max-seconds 1` in the fixture.
The initial map experiment preplaced both scouts and tick zero had already consumed
their crossings. The final script spawns them on tick one. It verifies both enter
records, the triggering target before removal and the stale leave handle on tick two.
The event trace includes a dialog at bit 63 and excludes the camera at bit 64.

| Native Release binary | Checksum | Ordered log lines |
| --- | --- | --- |
| perf-arm-reference | a61c6276cfc9a29e | 10 |
| perf-arm-float-old | d8495e8222398a4a | 10 |

Tested a staged project with the nine method names admitted under the project-only
core check in `twin_syntax` and the unhandled core branch of `twin_core.call`
delegating to `twin_core_events.call`. The integrator owns those two edits.
Fledge check passed. The filter `core trigger events` passed both tests
in JIT and interpreter for fixed and float, including complete script output,
native checksums and rejection of all nine methods in native twins. Next run
the same tests with the integrated dispatcher and standalone host. No full
build or land here.
