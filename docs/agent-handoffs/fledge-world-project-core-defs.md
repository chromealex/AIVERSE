# Trigger tables and handler flags for project Lua

Base 3faabc3ebc. Registration 1bf6b1dd19. Implementation a1dad64ec6.
Fixture 6e7d90d0a4. Shared reading 31.4% switched, 59.8% written.

## Scope

Compared engine/game/ScriptStd.cpp rTriggerDefs through rTrigEdge.
game/twin_core_defs.call receives the full core name and delegates to
game/script_triggers. trigger_defs, trigger_areas and type_flags build
detached records and one-based sequences. Missing type fields are omitted.
Tag masks preserve their signed Lua integer bits. Trigger references retain
the native zero-based index. Handlers are selected by one-based definition
number, with a separate zero-based player slot. trig_init returns zero
values. trig_enabled, trig_fired and trig_edge return one boolean each.
Non-integer indices become zero, including strings. A supplied nil writes
false while omission reads. Lua zero and empty strings are true.

## Reproduction

Use the constants in tests/fledge/modules/project_core_defs_test.fdg,
decoding doubled quotes. MAP goes in a.json, RULES in rules.json, and
SOURCE in scripts/game.lua. Write game.json with
`{"maps":[{"file":"a.json"}]}`. Run with
`--project . --seed 7 --max-seconds 1`. The two existing native Release
executables perf-arm-reference and perf-arm-float-old gave the following
checksums, matched by Fledge.

| Mode | Checksum |
| --- | --- |
| Deterministic | c04e2128fc10b6aa |
| Float | 0ec8e094622b8661 |

The first draft referred to an unknown area, corrected to an inline area.
Booleans are converted with tostring because game.log otherwise prints
the type name. Checked 13 lines of output, nested player and field changes,
the combined rules and map trigger order, ignored out-of-range indices,
writes through slot 255 and repeated initialization. A second test rejects
all seven names in native twin hooks.

Pinned 7e23e18aa9 check passed. The two tests passed in both numeric
modes under test --interpret --filter "core definitions". The scratch
package supplied the project-only allowlist and dispatch to this module
in twin_syntax and twin_core. Shared source files were left untouched.
Integrate those registrations before running the fixture in the main
tree. No application rebuild, generated output, Ready change or land.
