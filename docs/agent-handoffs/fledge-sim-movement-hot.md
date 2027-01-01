# Unit movement and ORCA

Implementation f89c47d37d.

Reference 257968fad3. Last migration reading 31.3% switched, 57.8% written.

## Native comparison

The Release ARM64 profile reported 120 ms of movement compared to 73 ms in C++ for the Lua Lab bench on maps/n100_order.json, seed 1, 30 seconds, one worker. These are the before measurements. The fallback hash and planar grid are exercised independently of that script.

Inspected `engine/game/Units.cpp::sysMovement` and `engine/game/Avoidance.cpp` in the reference tree. The sphere path exits before planar movement. The candidate key is squared distance followed by entity index. An idle ally may yield without consuming the neighbour limit, so limiting the input list before applying the gameplay filters would lose valid obstacles. The batch row carries the current agent index. The planar slide tests the same three edges on a diagonal and permits exits from a blocked cell.

## Implementation

- `game/dense_cell_lists.fdg` iterates the clamped rectangle directly, invoking the visitor only for populated members. Both separation and avoidance retain cell order and insertion order. The small cell and rectangle types in `game/dense_buckets.fdg` have value semantics.
- `game/avoidance.fdg` stores candidate distances and tie keys inline and orders short rows by insertion. Larger rows use the ordinary sort. The ORCA batch takes the loop index directly. Empty dynamic rows still query static colliders when required. An empty row without static obstacles keeps the preferred velocity.
- The planar integrator uses scalar cell coordinates, looks up the road cell only when roads are enabled, and uses the same movement length for facing and stuck detection.
- `game/crowd.fdg` keeps neighbour data inline. `crowd_rules.fdg` exposes the same velocity boundary and nearest admissible velocity calculations to typed and packed callers. The synchronous CPU path reuses its line list and output slot per lane, avoiding the flat numeric copy. Fallback packed calls remain available. Neither path requests nor the benchmark script changed.

## Verification

`tests/fledge/modules/movement_hot_test.fdg` compares visit order, sparse and dense tie ordering, crossing traffic against the generic spatial hash, rollback and changing neighbour counts against the packed solver. Run together with `avoidance_scratch_test.fdg` and `separation_scratch_test.fdg` in fixed and float modes.

A compiler experiment isolated in staging rejected generic value storage for Two[T] with FDG0022. The implementation uses value types only for concrete numeric rows. Once the build volume recovered, locked fetch succeeded and the pinned interpreter passed 12/12 fixed and 12/12 float across all three modules. The integration owner is running the separate Release profile and comparison of the 30-second checksum.
