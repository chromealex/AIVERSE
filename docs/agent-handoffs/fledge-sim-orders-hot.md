# Orders in Skirmish

Base `7f566a86db`. Implementation `3626f695ae`. Last reading before integration was 31.3% switched and 58.3% written.

## Scope and comparison

The integration run of Skirmish over 2400 ticks with 81 commands measured 99 ms in Fledge orders and 83 ms in C++ before this change. The reference is `engine/game/Units.cpp` at `257968fad3`, specifically kDir32, attackSlot, runOrder and sysOrders.

- The translated dir32 built two nested arrays of 32 pairs for each slot candidate. The fixed Q16 samples now live once at module scope. Cosine indexes the same samples eight positions ahead. Float still converts the Q16 values. Ranged chases no longer allocate a melee output slot.
- Move, AttackMove and Patrol may defer path searches. A moving unit that already started its order needs no work until arrival or, for the latter two, a live target. Stun and backswing checks still precede this decision. The batch flush before orders that can change the grid remains intact.
- The initial order copy protects the queue during execution. Steering, gather and return handlers never pass their private copy to another queue, so the surviving copy can go straight back into the current queue after the liveness and queue checks. Gather uses its own component lookups directly. Other handlers keep their previous isolation.

## Checks

A source comparison extracted the native kDir32 initializer and matched all 32 pairs with the test oracle. The new test exercises wrapping, an interrupted patrol and attack move, resumed travel, arrival and queue independence. Pinned Fledge 1.0.0 (`7e23e18aa9`) ran the following staged modules sequentially in fixed and float modes. Counts include the same imported tests in each invocation.

| Module | Fixed | Float |
| --- | ---: | ---: |
| orders_hot_test.fdg | 286/286 | 286/286 |
| orders_workspace_test.fdg | 285/285 | 285/285 |
| path_reuse_test.fdg | 287/287 | 287/287 |

No failures in these runs. The integration owner will compare the Release profile and match checksum under the same workload. No new timing is claimed here. Movement, generated files and build configuration are unchanged in this stage.
