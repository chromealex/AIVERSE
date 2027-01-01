# Custom boss stories in Lua projects

Base 89e47e5f4a synchronized as 2286f11bf3. Implementation 31e9e9f100.
Last shared progress.py result was 31.4% switched and 59.3% written.

## Scope

A custom copy of boss_arena/scripts/boss.lua needs indexed phase labels
and encounters.bosses() outside the standard compiled binding. The
project reader now admits dense nonempty file-local arrays of literal
strings, integers and booleans. They are frozen and cannot escape to
state or a mutable alias. The script parser recognizes direct calls to
the encounter table in project mode and preserves local table shadowing.

Compared engine/game/EncountersApi.cpp with game/twin_encounters.fdg.
The simulation adapter reuses rule_heroes.bosses and encounters for
active state, boss and mob queries, telegraphs in cast order, wave gates
and cast submission. Script tables hold copies. The existing ECS owns
all match state. No change to native twin admission, view scripts,
the compiled template binding or Ready.

## Checks

Copied game.json, rules.json, maps/pit.json and scripts/boss.lua from
boss_arena. Renamed only the script file and rules entry to
scripts/custom.lua. Ran the existing perf-arm-OFF and perf-arm-float-old
Release C++ runners with --project . --seed 7 --max-seconds 3, then the
same files through a temporary pinned Fledge CLI module. The phase
and engagement logs at tick 27 and final tick 60 hashes matched.
tools.fledge.headless_data --bound --catalog accepted both modes.

The independent project_encounters_test fixture exercises all seven
calls, two active telegraphs with progress 100 and 0, the hunt mode,
a missing configuration, shadowing and attempted writes. C++ ran with
the test MAP, RULES, SOURCE, a game.json listing a.json, seed 7 and
--max-seconds 1. Pinned Fledge passed 3/3 tests in each mode.

| Mode | Renamed Golem Pit | Small map |
| --- | --- | --- |
| Deterministic | 44c695facf83a4ea | b6a8d2d0a0dfb787 |
| Float | 9cc23ebe4568590c | 7d159ba0229837f4 |

No CMake or new runner build. Next verify the compiled executable
and review the remaining script APIs of user-edited templates.
