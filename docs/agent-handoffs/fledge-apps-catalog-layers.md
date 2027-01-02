# Combining built-in rule registrations

Base 36b6c9f367, implementation 3217e48329, compiler 7e23e18aa9. Last shared progress 31.3% switched, 58.4% written. Plan docs/fledge/apps.md, manifest docs/features/fledge-apps.json.

## Scope

engine/game/Script.cpp scriptFiles traverses rules then map entries and keeps the first occurrence of each path. game/battle_project.fdg script_files and tools/fledge/headless_data.py already implement this order. The gap was selecting a single binding for several independent templates on one map.

game/headless_rules.fdg and tools/fledge/headless_lab.py now accept ordered combinations of boss.lua, perks.lua, raid.lua and the contiguous pair rules.lua + abilities.lua. Each group uses its existing handler registration. Exact LF and CRLF pins cover the original template files, including lib/util.lua. Embedded replay sources retain the original bytes. A project may also contain a script-free map alongside a supported map.

Both raid.lua and rules.lua define on_start. ScriptEngine.cpp collects the final global rather than running both. Reject their combination on one map. Keep reversed or partial pairs, changed sources and mixed lab registrations outside this support. Explicit project bindings remain authoritative. No general Lua execution, custom wizard auto-detection or CMake changes.

## Checks

- tests/fledge/modules/headless_rules_test.fdg filter standard rule passed 2/2 each in fixed and float, including handler composition, conflict rejection and independent fresh state.
- tests/tools/fledge_headless_catalog_auto.py and fledge_headless_auto_lab.py passed with the pinned checkout. Tested shared-cache selection, mixed-script and empty maps, both numeric configurations, changed imports and same-time build checks. The old negative case for raid plus boss now expects ON. Missing and conflicting scripts still require OFF.
- tests/tools/fledge_headless_templates.py used arm64 fixed Release native C++ with Lua and a newly built standalone binary. Six runs per host at seed 7 up to 31 seconds agreed on summaries, per-second checksums and both cross-replay directions. The added maps repeat a script name and use CRLF for additional handlers. Script edits were rejected. The build tool reported Finder metadata left in its temporary staging area after success.

| Project | Final checksum |
| --- | --- |
| boss_arena | a52af2ef92d3a17c |
| extraction | 4698a0d0987e8fed |
| perk_arena | 7b0bfedb3cf4d6e7 |
| scripted | d0e478164e1cb3f8 |
| boss_arena with raid and perks | 5d23a68fd52718d0 |
| scripted with boss and perks | 1b2a2444ee7f3742 |

Next verify any additional combinations against native global-hook ownership before widening the catalog. No full module suite or float executable comparison in this stage.
