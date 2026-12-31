# Imported configuration in ordinary Lua projects

Base 5c68625bb9 synchronized as 7b9b3b9d51. Implementation 5f00c8fdac.
The last shared progress.py result was 31.4% switched and 59.3% written.

## Scope

A user copy of tools/wizard/kit/scripts/wizard/meta_bonus.lua failed the
compiler-backed project catalog with an ordinary require outside the
reserved Wizard namespace. Compared Script.cpp sbRequire and the original
Lua handlers against game/project_hooks.fdg. The project loader now
resolves one immutable imported scalar into a file local, including Lua
or with a scalar literal. A missing key, nil or false takes the fallback.
Zero retains its value. No project initializer executes during the check.

A module can return named primitive settings and nonempty lists of
primitive records. The project VM freezes these records with the same
mechanism as local unit programs. Allow direct ipairs(cfg.rows or {})
and keep rejecting computed rows, assignments, escaping row references,
late imports of nested settings and arbitrary nested tables. This is a
limited read-only subset. The pinned Wizard binding remains unchanged.

## Reproduction and results

Use MAP and RULES from tests/fledge/modules/project_config_test.fdg as
a.json and rules.json with game.json listing a.json. Place the Wizard
source above in scripts/custom.lua, changing wizard.meta_config to
user_config. Write SETTINGS as scripts/user_config.lua. Invoke existing
perf-arm-OFF and perf-arm-float-old Release C++ runners with
--project . --seed 7 --max-seconds 1 and repeat after omitting player=2.

| Player | Deterministic | Float |
| --- | --- | --- |
| 2 | dcb660edb7df78f4 | 854b66a3ef7aa5ad |
| default 1 | 87e30f6babbef1b9 | c93769b767a972d0 |

The Fledge CLI matched all four hashes. The pinned Fledge aggregate of
project_config_test, project_callbacks_test, project_hooks_test and
project_programs_test passed 398/398 in both modes. The real
tools.fledge.headless_data --bound --catalog check failed before the
change, passed afterward in both modes and rejected a float fixture
writing u.id inside the upgrade loop. No runner rebuild or CMake change.
Next verify the compiled executable and review other imported data shapes.
