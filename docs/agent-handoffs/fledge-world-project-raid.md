# Customized Extraction Raid in the Lua project VM

Base cbcbb0f370 synchronized as 62e900da92. Implementation 0e666a925c.
Last shared progress.py result was 31.4% switched and 59.4% written.

## Scope

Compared all nine queries and six actions of engine/game/RaidApi.cpp.
game/twin_raid.fdg maps direct simulation calls onto the existing raid,
raid_queries and rule_heroes functions and projects fresh tables for Lua.
The owner still determines raid state, loot rolls, point eligibility,
player ordering, extraction and the receipt. Shared argument conversion
for coordinates now lives in twin_tick. Project table shadowing remains
available. No change to native twin scope, view scripts, the compiled
template binding, generated code or Ready.

## Checks

Copied game.json, rules.json, maps/salvage.json, maps/crossfire.json
and scripts/raid.lua from the extraction template. Renamed the script
and its rules entry to scripts/custom.lua to exercise ordinary project
loading. The existing perf-arm-OFF and perf-arm-float-old Release C++
runners used --project . --seed 7 --max-seconds 3 on the first map.
The temporary pinned Fledge CLI module matched both 60-tick checksums.
tools.fledge.headless_data --bound --catalog accepted both modes.

The independent project_raid_test fixture uses MAP, RULES, SOURCE and
a game.json listing a.json. Ran C++ with seed 7 and --max-seconds 1.
The second tick checks two raiders, point access before and after the
objective, carried and secured items, spawned loot, abandonment and
extraction. The entire raid.receipt(1) string matched, including the
pre-final winner flag. The match ended before the time limit. Separately
compared five invalid arguments on independent start handlers against
the C++ messages. The test also covers inactive raids and local shadowing.

| Mode | Renamed Extraction Raid | Two raiders |
| --- | --- | --- |
| Deterministic | 9793219cbb34baf5 | fa23882110f1aa29 |
| Float | da3702b890115779 | a30870a843dde806 |

Pinned tests combining the temporary template comparison, project_raid_test
and project_encounters_test passed 380/380 per mode. No full runner build.
Next verify compiled execution and review custom Perk Arena scripts.
