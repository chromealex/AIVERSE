# GameCore shared snapshot preparation

Implementation e517eee6f7.

Follows the copy-on-write checkpoints in 068051347d. Last migration reading 31.3% switched, 57.8% written.

## Native comparison

`engine/sim/Simulation.cpp::saveState` invokes the module preparation hook before copying or sharing the World. In `engine/game/GameCore.h::prepareSnapshot`, script flush precedes collection of pipelined avoidance. `engine/game/Avoidance.cpp::collectAvoidance` accepts a result only for the matching tick and restore serial. It commits velocity to Mobile.plan and planTick, with a CPU fallback when an asynchronous result is unavailable. The batch itself is transient.

The eager Fledge path already does this when it fills the snapshot words. The shared path waited for the first world write. This made a just-published checkpoint observe a pending job and the previous plan. The two new tests failed before the change. The first saw the job still pending and the second read plan tick 0 instead of 1.

## Change and checks

`game/match_run.fdg::share_moment` calls the same collector after script preparation, before returning the shared moment. The collector immediately returns on an empty job. It drains a pending job exactly once. No eager world copy, new write barrier, change to normal stepping or change to the internal load-recovery checkpoint was added.

`tests/fledge/modules/core_orca_snapshot_test.fdg` exercises real pipelined movement, comparing eager and shared publication, two simultaneous holders, zero buffered words until the first write, restoration and continuation, plus transfer through the save archive. The tests use the CPU fallback. A physical GPU was not tested.

The pinned compiler fetched locked dependencies in a separate build directory. The interpreter passed 26/26 fixed and 26/26 float across core_orca_snapshot, headless_cow, module_callbacks, script_flush, avoidance_scratch and movement_hot. This includes the 800-entity copy-on-write test and separate command queues for two holders.

The whole-world copy-on-write contract in `fledge-world-headless-cow.md` still applies. Any host directly modifying a world must call before_write before acquiring writable references. Further native compute device integration remains outside this snapshot change.
