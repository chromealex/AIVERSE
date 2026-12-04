# Universal AI stage 3 — focused policy evidence

Date: 2026-12-04. Linux, GCC 14.2.0 and Clang 17.0.0. Exact source blobs verified against the branch via GitHub contents API and local git hash-object:

| File | Git blob SHA |
|---|---|
| libraries/include/aiverselib/BehaviorAdaptive.h | 291bc373a8c643a878ebd735ebe45ca3c78a43c5 |
| libraries/include/aiverselib/BehaviorSocial.h | 9c3a9f3058e72b117dd05c23d1f1612ff666b98d |
| tests/libraries/behavior_adaptive_tests.cpp | 062d9c8031545aed2a0bb95f6a6762b7a837c048 |

The isolated include layout was compiled and executed before upload; all three resulting Git blob hashes match the committed bytes. The entire repository was not checked out: local git ls-remote failed with Could not resolve host: github.com.

Commands (repository-relative):

~~~sh
g++ -std=c++20 -Wall -Wextra -Werror -pedantic -O2 -Ilibraries/include tests/libraries/behavior_adaptive_tests.cpp -o test
./test
clang++ -std=c++20 -Wall -Wextra -Werror -pedantic -O2 -Ilibraries/include tests/libraries/behavior_adaptive_tests.cpp -o test-clang
./test-clang
g++ -std=c++20 -Wall -Wextra -Werror -pedantic -fsanitize=address,undefined -fno-omit-frame-pointer -g -Ilibraries/include tests/libraries/behavior_adaptive_tests.cpp -o test-san
./test-san
~~~

All three binaries exited 0 and printed `behavior adaptive and social policies passed`. Assertions cover director interval, cooldown, clamped difficulty and deadband, invalid observations and repeated evaluated ticks, stable frozen inference and eligibility, deterministic offline training under sample permutation, malformed model/data rejection, knowledge/trust gates, deterministic social ties and multi-party reservation utility/fairness/budget/duplicate handling.

NOT RUN: native ECS headers/fixture compile, real diplomacy/SOCIETY runtime, full CMake/CTest, catalog generator/check, model import/export tooling, Studio/MCP, actual gameplay/performance and merged-tree Mac quick gate.
