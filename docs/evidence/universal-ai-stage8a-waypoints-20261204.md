# Universal AI stage 8a — isolated waypoint progress evidence

Date: 2026-12-04. Isolated Linux GCC 14.2.0 and Clang 17.0.0. Actual compiled files were copied into an isolated repository-relative tree and checked using git hash-object against the GitHub branch:

| Source | Git blob SHA |
|---|---|
| examples/native/universal_ai/native/WaypointPolicy.h | 8eb272481170013e45d07002a83ef8b876c03cb8 |
| tests/libraries/behavior_waypoint_policy_tests.cpp | 746831a867277bc39bdc0d4f09fd11c5c57b5cdf |

Executed from equivalent repository root:

~~~sh
g++ -std=c++20 -Wall -Wextra -Werror -pedantic -O2 -I. tests/libraries/behavior_waypoint_policy_tests.cpp -o check
./check
clang++ -std=c++20 -Wall -Wextra -Werror -pedantic -O2 -I. tests/libraries/behavior_waypoint_policy_tests.cpp -o check
./check
clang++ -std=c++20 -fsanitize=address,undefined -fno-omit-frame-pointer -g -I. tests/libraries/behavior_waypoint_policy_tests.cpp -o check-san
./check-san
~~~

All three binary runs exited zero and printed `Waypoint progress policy passed`. Assertions cover eligibility refusal, actual idle arrival versus active movement, cooldown retry and revision renewal, task completion, snapshot-copy replay, integer exhaustion and saturating retry tick. Both hashes match committed source.

NOT RUN: NativeModule/GameCore compilation and actual order/path execution, real GameCore test, save/load/COW, actual project-native build, Studio/WebView or screenshots, web build, full CTest, catalog generation, MCP, performance and merged-tree Mac quick gate. Local git ls-remote failed DNS resolution of github.com; GitHub connector operations succeeded. This is focused policy evidence only.
