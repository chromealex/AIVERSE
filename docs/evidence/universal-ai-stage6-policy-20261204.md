# Universal AI stage 6 — focused admission and capture evidence

Date: 2026-12-04. Isolated Linux C++20 builds, GCC 14.2.0 and Clang 17.0.0. These five Git blob hashes match the committed source bytes reconstructed into an isolated include layout and verified with git hash-object:

| Source | Git blob SHA |
|---|---|
| libraries/include/aiverselib/BehaviorAdmission.h | 71590b36bd0fa6217028fa145aa814c04078cb9a |
| tests/libraries/behavior_admission_tests.cpp | f2c64a3be82c358c72a5c29d744eab36b2991035 |
| libraries/include/aiverselib/BehaviorAdaptive.h | 291bc373a8c643a878ebd735ebe45ca3c78a43c5 |
| libraries/include/aiverselib/BehaviorCapture.h | abe53cc943ad46a5c9875a2630fc8851354e6550 |
| tests/libraries/behavior_capture_tests.cpp | 484b87e69c0be1d1b722f98c4efcd12835ce5515 |

Equivalent repository-relative commands for each suite (the isolated layout used include/ and copied test files):

~~~sh
for suite in admission capture; do
    g++ -std=c++20 -Wall -Wextra -Werror -pedantic -O2 -Ilibraries/include tests/libraries/behavior_${suite}_tests.cpp -o test-gcc
    ./test-gcc
    clang++ -std=c++20 -Wall -Wextra -Werror -pedantic -O2 -Ilibraries/include tests/libraries/behavior_${suite}_tests.cpp -o test-clang
    ./test-clang
    g++ -std=c++20 -Wall -Wextra -Werror -pedantic -fsanitize=address,undefined -fno-omit-frame-pointer -g -Ilibraries/include tests/libraries/behavior_${suite}_tests.cpp -o test-san
    ./test-san
done
~~~

Both suites passed each of three configurations (six successful binary runs). Admission output: `AI shared admission policies passed`. Capture output: `AI committed demonstration capture passed`. Assertions cover sum of caps, zero/invalid budget, all seven grants, duplicate consumption, restricted channels, rejection of context as executable action, full uint64 proposal ID, stale revision/tick, cross-channel duplicate, refused command and retry, accepted demonstration ordering, exact event IDs, duplicate/conflict/stale rows, unknown labels, invalid features, full storage refusal and actual offline training from captured rows.

NOT RUN: shared scheduler ECS compilation/runtime, all-channel and updated context native fixtures, PerceptionMemory adapter, smart reservation cleanup integration, root or standalone CTest, catalog generator/check, actual game host wiring, Studio/MCP, performance, merged-tree Mac quick gate. Local git ls-remote still failed DNS. No full checkout was available.
