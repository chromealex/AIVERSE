# Universal AI stage 8b — owner-backed query evidence

Date: 2026-12-04. Isolated Linux C++20 builds, GCC 14.2.0 and Clang 17.0.0. The copied source bytes were checked locally with git hash-object and compared to the branch through the GitHub connector:

| Source | Git blob SHA |
|---|---|
| libraries/include/aiverselib/BehaviorContext.h | ce51e9e44b183e1fd18218d9b27024d15cfae980 |
| libraries/include/aiverselib/BehaviorSmartObjects.h | 7963bef5499b28ed92500a0f59a266c204ac35cd |
| engine/systems/Reservations.h | 39a358fe8c92a650a2bca0d519ae4f2dad592ed1 |
| libraries/include/aiverselib/BehaviorPerception.h | 3d77b1cd018508cdf9864e9310e15f29c7a0473c |
| libraries/include/aiverselib/systems/Perception.h | cfff5dfb63b8ae6710ff7bdd6b020ca268ef73d6 |
| tests/libraries/behavior_owner_query_tests.cpp | 38f0d0e83a4f9d501cf7d57e7c926dd47293adac |

All six matched. Executed from equivalent repository-relative layout:

~~~sh
g++ -std=c++20 -Wall -Wextra -Werror -pedantic -O2 -Ilibraries/include -I. tests/libraries/behavior_owner_query_tests.cpp -o check-gcc
./check-gcc
clang++ -std=c++20 -Wall -Wextra -Werror -pedantic -O2 -Ilibraries/include -I. tests/libraries/behavior_owner_query_tests.cpp -o check-clang
./check-clang
clang++ -std=c++20 -Wall -Wextra -Werror -pedantic -fsanitize=address,undefined -fno-omit-frame-pointer -g -Ilibraries/include -I. tests/libraries/behavior_owner_query_tests.cpp -o check-san
./check-san
~~~

All three binaries exited zero and printed `Owner-backed perception and smart reservation policies passed`. Assertions cover current observation authorization before measurement, exclusion of stale/expired observations, no callbacks on malformed/future or over-budget data, incomplete measurement refusal, full/missing capacity exclusion, read-only discovery, contention/release, duplicate descriptor rejection, ticket-scan cap, 252 capacity/held/request combinations with multi-resource new-ticket admission parity, zero and negative demands.

CI observation: previous stage-8a HEAD f676abe86755ee73800eab49b62ab27606e91ca7, GitHub Actions run 47399075012: Layer dependencies success; remaining build/test jobs cancelled. This is evidence for the earlier commit only, not a pass of stage 8b. Local full checkout failed DNS resolution of github.com; GitHub connector writes and exact-source isolated tests succeeded.

NOT RUN: native ECS discovery fixture, GameCore/production visibility/navigation bindings, actual interaction command owner wiring, encounter/diplomacy adapters, complete CMake/CTest, Studio/MCP, catalog generator/check, performance and mandatory merged-tree Mac quick gate.
