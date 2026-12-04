# Universal AI stage 1 — focused policy evidence

Date: 2026-12-04. Linux, GCC 14.2.0 and Clang 17.0.0. Exact source blobs verified against the branch via GitHub contents API and local git hash-object:

| File | Git blob SHA |
|---|---|
| libraries/include/aiverselib/BehaviorPlanning.h | a14b8f56d8ec9328768d33c2d29a17004b6e35c3 |
| libraries/include/aiverselib/BehaviorHtn.h | 486e268fc6555ad015526c626a55e314e45b341b |
| tests/libraries/behavior_planning_tests.cpp | 3850cc4ee8fb4c625ac1b17881255e5591ccb9cb |

The three files were copied to a temporary include layout; their hashes match the committed bytes. The entire repository was not checked out. Focused standalone translation unit only, not a CTest or full-tree run.

Commands (relative to a checkout, or equivalent isolated layout):

~~~sh
c++ -std=c++20 -Wall -Wextra -Werror -pedantic -O2 -Ilibraries/include tests/libraries/behavior_planning_tests.cpp -o behavior-test
./behavior-test
c++ -std=c++20 -Wall -Wextra -Werror -pedantic -fsanitize=address,undefined -g -Ilibraries/include tests/libraries/behavior_planning_tests.cpp -o behavior-test-san
./behavior-test-san
clang++ -std=c++20 -Wall -Wextra -Werror -pedantic -O2 -Ilibraries/include tests/libraries/behavior_planning_tests.cpp -o behavior-test-clang
./behavior-test-clang
~~~

All three binaries exited 0 and printed `behavior planning policies passed`. Assertions cover minimum-cost GOAP, input order independence, impossible and malformed definitions, state/work caps, BT reactive selection, failure and success, invalid tree cycles, HTN alternate-method backtracking, invalid tasks and bounded recursive methods.

NOT RUN: native ECS integration test, complete CMake/CTest, catalog generator/check, native/export consumer, merged-tree Mac quick gate, Studio, MCP, performance and live gameplay. No release-ready claim.
