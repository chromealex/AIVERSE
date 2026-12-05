# Universal AI stage 2 — focused policy evidence

Date: 2026-12-04. Linux, GCC 14.2.0 and Clang 17.0.0. Exact source blobs verified against the branch via GitHub contents API and local git hash-object:

| File | Git blob SHA |
|---|---|
| libraries/include/aiverselib/BehaviorContext.h | ce51e9e44b183e1fd18218d9b27024d15cfae980 |
| libraries/include/aiverselib/BehaviorSmartObjects.h | bbfc0e6be3d53a386a26408dcbea11e99076e62c |
| engine/systems/Reservations.h | 2c20a00a7f4e5169fbed80fbd8f40b058c409bc9 |
| tests/libraries/behavior_context_tests.cpp | b89a8b07df9c8b187d6c7a8cab7862a0eae9169a |

The files were copied to an isolated include layout. All hashes matched the branch bytes. Entire repository checkout was not available (GitHub DNS unavailable in local environment).

Commands (repository-relative):

~~~sh
g++ -std=c++20 -Wall -Wextra -Werror -pedantic -O2 -Ilibraries/include -I. tests/libraries/behavior_context_tests.cpp -o behavior-context
./behavior-context
clang++ -std=c++20 -Wall -Wextra -Werror -pedantic -O2 -Ilibraries/include -I. tests/libraries/behavior_context_tests.cpp -o behavior-context-clang
./behavior-context-clang
g++ -std=c++20 -Wall -Wextra -Werror -pedantic -fsanitize=address,undefined -fno-omit-frame-pointer -g -Ilibraries/include -I. tests/libraries/behavior_context_tests.cpp -o behavior-context-san
./behavior-context-san
~~~

All three binaries exited 0 and printed `behavior context policies passed`. Assertions cover revision CAS, expiry, bounded board capacity and revision exhaustion, EQS eligibility/cost/tag filtering, stable ID ties, input permutation parity, strict budgets and duplicate rejection, influence signed sums and attenuation at maximum link cost, slot claim idempotency, competing owner rejection, authorization, release and capacity reuse.

NOT RUN: native ECS headers/fixture compile, full CMake/CTest, catalog generator/check, native/export consumer, actual navigation/spatial providers, merged-tree Mac quick gate, Studio, MCP, performance and live gameplay. Reservation book owner lifecycle is not exercised by these policy tests.
