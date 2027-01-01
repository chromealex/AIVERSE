# Resource victory and sample income

Implementation 40f78d1ef1.

Started at 2208b16631. engine/fledge/game/resource_goal.fdg supplies setup, tick and handles to the sample module dispatcher.

The four GameRules.cpp files under examples/genres/rts/{idle,city-builder,colony,survival}/native differ in names and factories. All use the same ResourceGoal logic. The four saved settings are amount in Q16, period in ticks, player slot and resource index. Player validation uses the match roster. Positive periods truncate to whole ticks with a minimum of one. Tick zero is skipped. At each due tick, reaching the threshold sets the configured player's team as winner even if the player is no longer alive.

examples/native/income/Income.cpp has the two settings amount in Q16 and resource index. The typed and live adapters both credit stock directly for living players, starting at tick zero. This preserves the example's direct addition above capacity. The original C++ live patch adapter, Lua twin and CMake entries are untouched.

## Checks

tests/fledge/modules/resource_goal_test.fdg exercises all four module ids, the default threshold, the second resource and second team, time truncation, dead seats and the 2.5-unit income trace from tests/game/native_system.cpp. A first compiler check rejected a compound assignment through a function call. The update now looks up the economy once. Both numeric modes passed 204/204 direct checks including imports.

The native headless executable with the sample registrations used a pawn at [1,1] on an 8 by 8 map, team 3, 17 gold, survive for 600 seconds, seed 1 and a three-second limit. Each of the four rules reached 17 at the first check on tick 22 for an interval of 1.125 seconds at 20 Hz. The final checksum log entry is turn 23. With income 2.5 and idle_rules threshold 22, the same turn ended the match. The income-only case continued to turn 60. All six invalid configurations in the test were separately run through the native executable and returned code 2 with matching messages.

| Native case | Checksum |
| --- | --- |
| idle_rules | c7ad5d5b976b5db3 |
| city_builder_rules | 2d929d0c8bbc858e |
| colony_rules | 2848a04547098a7d |
| survival_rules | a9f2aa5a89a85073 |
| income | 91014f3a96165f0c |
| income then idle_rules | 188d0c92da7720ad |

Next verify those native checksums, saves and complete genre maps once the common module dispatcher is registered. This stage exercises setup and tick directly on a Fledge match.

python3 tools/fledge/module_tests.py resource_goal, feature manifest validation and git diff --check passed. python3 tools/fledge/progress.py reported 31.3% migrated and 55.4% written before integration.
