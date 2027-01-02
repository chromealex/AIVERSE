# Workshop in the standalone game

Implementation a3c9d5b0f6.

Based on f485693096. Before updating the verified action list, progress
was 31.3% switched and 55.6% written. Compared ProjectMechanics.h and
tests/libraries/mechanics520_actions_tests.cpp. match_setup passes the
resolved map, including generated placements, to project_modules. Its
project_mechanics installer decodes before binding, installs time, physics
and rules in order and enables only the requested command groups.

First integration failed before registering the module, then a parameter
name collided with the standard config module. Fixed both. Five filtered
workshop_module cases passed in each number mode. They cover passive
setup, invalid groups and fields, exact opening HP, duplicate and forged
orders, rollback, all 19 actions and historical archives. Read the six
native saves from tests/libraries/fixtures/mechanics520 at ticks 8, 13
and 31 and resumed each to tick 160. The three final checksums agreed
within each mode. In a separate fresh match queued all 27 recorded
commands from the first save. All six complete saves matched byte for
byte, including all 32 schemas and the final checksums. Two additional
fixed physics cases passed. The fixed Gather Lab regressions also passed
for contention and the full 36 deliveries with review and restore.

The current native Workshop factory and view remain in use. The standalone
project does not yet compose a second SOCIETY or chronos.clip owner. Keep
the affected binding headers out of the ready list. After the build hold,
run the CLI on examples/native/mechanics520 at seed 41, record and replay
both ways, and test the combined host through tools/fledge/land.sh.
