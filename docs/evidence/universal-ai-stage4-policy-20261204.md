# Universal AI stage 4 — focused policy evidence

Date: 2026-12-04. Isolated Linux C++20 builds, GCC 14.2.0 and Clang 17.0.0. These six files were fetched via the GitHub connector, transferred into an isolated include layout, and verified with git hash-object before compilation:

| Source | Git blob SHA |
|---|---|
| libraries/include/aiverselib/BehaviorPlanning.h | a14b8f56d8ec9328768d33c2d29a17004b6e35c3 |
| libraries/include/aiverselib/BehaviorHtn.h | 486e268fc6555ad015526c626a55e314e45b341b |
| libraries/include/aiverselib/runtime/WorkBudget.h | 59c09d8ed70d8ae63ef01671de2e55667c3f3173 |
| engine/sim/RecurringWork.h | 0f8ccc1964ce06c304cb49a0f76f2f5dd6f43dcf |
| libraries/include/aiverselib/BehaviorRuntime.h | ee1e3f0b74cde7a0b6af012f03c0df6510daf8b7 |
| tests/libraries/behavior_runtime_tests.cpp | 5ae3c4cea3669ef9e10094c6f0fdefa5fa4a70ac |

All six matched the branch bytes. Executed commands (repository-relative):

~~~sh
g++ -std=c++20 -Wall -Wextra -Werror -pedantic -O2 -Ilibraries/include -I. tests/libraries/behavior_runtime_tests.cpp -o test
./test
clang++ -std=c++20 -Wall -Wextra -Werror -pedantic -O2 -Ilibraries/include -I. tests/libraries/behavior_runtime_tests.cpp -o test-clang
./test-clang
g++ -std=c++20 -Wall -Wextra -Werror -pedantic -fsanitize=address,undefined -fno-omit-frame-pointer -g -Ilibraries/include -I. tests/libraries/behavior_runtime_tests.cpp -o test-san
./test-san
~~~

All three binaries exited zero and printed `unified AI runtime policies passed`. Assertions cover common GOAP/HTN/BT definition selection, active/waiting feedback, invalid definitions and feedback, BT precondition failure, bounded recurring visits, zero entity ID, changed membership, cursor replay and wrapping, invalid budgets and duplicate IDs, stale tick/definition/revision, duplicate dispatch, refused command and retry only at a new revision.

NOT RUN: native ECS headers/fixtures, full CMake/CTest, catalog generator/check, actual game hosts, Studio/MCP, performance, cross-platform and merged-tree Mac quick gate. Local git ls-remote still failed with Could not resolve host: github.com. No full checkout was available.
