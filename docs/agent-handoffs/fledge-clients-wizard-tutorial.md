# Wizard tutorial simulation

Implementation 9e128b26c8.

Base `6d7c698ffc`. The branch measurement before integration was 31.3% switched and 57.4% written.

Compared `tools/wizard/kit/scripts/wizard/tutorial.lua` with the tables emitted by `apps/editor/fledge/wizard_tutorial.fdg`. The simulation in `engine/fledge/game/wizard_tutorial.fdg` registers one callback per watched event, chains the previous order veto, handles the three panel actions and advances automatic play once per second through the normal command gate. The panel state, focus, progress, enemy release and retry window live in `state.wiz_tut` and survive match saves. Lua's `fxIdiv` in `engine/game/Script.cpp` floors the damage before subtraction. Losing half of 43 HP leaves 22.

The new `engine/fledge/game/script_command_names.fdg` maps the 65 writable names in `engine/game/ScriptApi.cpp` to command numbers. Checked the full list against the C++ table and Fledge command constants. Script orders are read-only and unlisted numbers appear as `other`.

The pinned interpreter passed both numeric modes.

- `tests/fledge/modules/script_command_names_test.fdg` passed 1/1 per mode, including aliases, direct control and unlisted orders.
- `tests/fledge/modules/wizard_tutorial_test.fdg` passed 5/5 per mode, covering parsed wizard data, hard and soft gates, duplicate event subscriptions, resource top-up, save and restore, fallback targets, old owners, panel controls, automatic movement, retries and expiry.

The loader must call `valid(cfg)` on parsed wizard data before `register(s,cfg)`. The contract covers the kit's literal tables and command parameters. It does not evaluate arbitrary Lua or implement the full script command constructor. Keep the original kit scripts until integrated headless runs compare generated projects with the original host. No native build or side-by-side native run in this stage.
