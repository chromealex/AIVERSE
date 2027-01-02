# Wizard data and starting upgrades

Implementation ed67d27fc4.

Base `6d7c698ffc`. Shared progress 31.3% switched and 57.4% written.

## Source and integration

Compared `apps/editor/fledge/wizard_kit.fdg` (lua and its own table example),
`apps/editor/fledge/wizard_meta.fdg` (_upgrades),
`tools/wizard/kit/scripts/wizard/meta_bonus.lua`, and the numeric, player,
resource, HP and buff methods in `engine/game/Script.cpp` and `ScriptApi.cpp`.

`game/wizard_data.parse(source)` reads one return statement with an optional
wizard header. It handles whole numbers, quoted strings, booleans, nil,
lists and named tables. An empty table yields an empty object, since the
writer emits the same text for both empty containers. Duplicate or mixed
keys, expressions, functions and trailing code fail before registration.
Limits are 1 MiB, depth 48, 65536 nodes and signed 64-bit literals.

Check `game/wizard_bonus.valid(cfg)` before calling `register(s,cfg)`.
The accepted fields follow the wizard with optional additive modifiers
and default player and resource amount. The adapter limits whole upgrade
parameters to ±1000000. Resource names resolve in the match. The start
handler reads wiz_up_ variables, sets wiz_meta for stat upgrades and grants
resources once. Spawned, trained and built handlers reuse the same
per-entity wiz_b marker, permanent buffs and HP scaling as the original.
The shared script state owns persistence. No parallel unit store is needed.

## Checks

The initial check caught an unsupported nested optional result in the
parser. The key reader now returns a record containing an optional name.
`tests/fledge/modules/wizard_bonus_test.fdg` passed 6/6 in fixed and 6/6
in float using the pinned interpreter and filter `wizard bonus`. Cases
include rejected code and invalid config, no purchased upgrades, resources
only, wounded units, owner filtering, all three creation events separately
and together, and save/load followed by repeated delivery.

No native or CMake build. The host owns source identity checks and binding
composition with template and tutorial handlers. Next verify a generated
project against its original Lua run with save and replay.
