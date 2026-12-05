# Universal AI stage 8c — isolated wave pacing evidence

Date: 2026-12-04. Isolated Linux GCC 14.2.0 and Clang 17.0.0. Actual source bytes checked locally with git hash-object and compared to GitHub:

| Source | Git blob SHA |
|---|---|
| engine/mechanics/EncounterPacing.h | 3e2b2615c6c23ddf7affd73754990cb84dc1c44d |
| tests/libraries/behavior_wave_pacing_tests.cpp | e915bf3e61d3f0ea974e91d0346dfd9cdb2e02a8 |

Executed from equivalent repository-relative layout:

~~~sh
g++ -std=c++20 -Wall -Wextra -Werror -pedantic -O2 -I. tests/libraries/behavior_wave_pacing_tests.cpp -o pacing-gcc
./pacing-gcc
clang++ -std=c++20 -Wall -Wextra -Werror -pedantic -O2 -I. tests/libraries/behavior_wave_pacing_tests.cpp -o pacing-clang
./pacing-clang
clang++ -std=c++20 -Wall -Wextra -Werror -pedantic -fsanitize=address,undefined -fno-omit-frame-pointer -g -I. tests/libraries/behavior_wave_pacing_tests.cpp -o pacing-san
./pacing-san
~~~

All three exited zero and printed `Encounter wave pacing policies passed`. Assertions cover participant isolation, next-tick start, exact exclusive end, pending/active duplicate/extension refusal, duration bounds, snapshot-copy replay, reserved seat IDs, corrupt state and uint32 tick overflow.

Prior stage-8b HEAD dade272a1fb5f80f7fe2515ff4eb4907490647ee CI run 47401093322: Layer dependencies success; all other jobs cancelled. This does not verify stage 8c. Local git ls-remote failed DNS for github.com. NOT RUN: actual treaty policy test, Encounters/GameCore compilation and Lua gate, native director and treaty delivery tests, binary persistence/COW fixture, whole CTest, Studio/MCP, catalog generator/check, performance, platform and merged-tree Mac quick gate.
