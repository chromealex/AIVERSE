# Courtyard guard house upgrade

Implementation 27d6a6df1a.

Started at 41c8f488f6. Current migration figures are 31.3% switched and 55.7% written.

## Scope

Compared demos/order-upgrade/native/CourtyardRules.cpp with engine/fledge/game/courtyard_rules.fdg. The six native fields preserve the Q16 delay, configured house and tower types, player, first-tick flag and scheduled tick. Only started and upgradeAt may change on restore. The first message retains the original wording even when the map author changes the delay.

The first update schedules the upgrade at least one tick later. The match command handler owns cancellation, refunds and upgrade production. A restart cancels the first house's training queue item or converts a completed tower back to a house before issuing the upgrade. A correctly addressed order remains accepted even with no house or tower. The original scheduled time survives a manual restart.

## Checks

The fixture in tests/fledge/modules/courtyard_rules_test.fdg reads the shipped rules and map. Its 45-second scenario follows tests/lua_port_parity_test.cpp for seed 1 and submits the restart command at 6 and 30 seconds with the default two-tick input delay. The shared sample_digest helper compares gameplay with the deterministic entry in tests/lua_port/baseline.txt. Other tests exercise configuration validation, Q16 time truncation, a negative delay, restore and the two mutable field bounds.

The first package checks used a temporary registration in setup.begin_with while the dispatcher change was pending. In both fixed and float the three filtered tests passed. The first helper alias used a different import name from the code. Correcting the alias resolved the check. The fixed gameplay digest was b70dcc17ea47e697 at turn 900, with one message and result 0. No Lua interpreter or C++ executable ran for this comparison. The map uses scripted AI and the test supplies both commands directly to the match queue without AI controllers.

After integration in game/project_modules.fdg the final fledge test --filter "Courtyard" runs passed 3/3 fixed and 3/3 float. They used the shipped project and normal dispatcher, with a temporary local import alias for sample_digest to avoid concurrent test links. Temporary test files were removed. The restore case also checks a manual restart before the scheduled tick and the restored production queue. The original C++ parity runner and the three-seed comparison remain for a later native build.
