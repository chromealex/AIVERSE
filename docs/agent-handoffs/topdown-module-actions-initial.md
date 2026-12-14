# topdown-module-actions — initial handoff

Owner: game
Branch/SHA: claude/taiga-engine-hooks; SHA in the commit that adds this file.
Architecture/API: `game.json` `topDown.moduleActions: [{action, command, param}]` →
`DirectControlControlConfig::moduleActions`. In `GameClient::directControlEvent` each triggered project InputFlow
action (when no UI widget / text field has input) issues `Command{type = command, param}`; it reaches
`NativeModule::command` through the normal command stream. Entries outside 32768..65535 or without an action are ignored.
Changed paths: engine/view/game/DirectControls.{h,cpp}, apps/client/ClientDirectControl.cpp,
tests/tests_direct_control.inc, docs/direct-control.md, docs/features/topdown-module-actions.json.
Tests: unit test `direct_control_module_actions_parse_and_reject_out_of_range` (see commit message for the run);
web build of aiverse_client with AIVERSE-Demo-Bear: headless Chrome pressed E, F, J and the module logged
swat / interact / journal.
Mac quick gate: NOT RUN.
Risks: none for games without the block.
Next: HUD override in the consumer project (engine HUD is project-overridable already).
