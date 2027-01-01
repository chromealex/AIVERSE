# Library toolkit runtime and compilation example

Base `0bfcd91803`, implementation `66f1051803`. Latest integrated progress.py reading was 31.4% switched and 58.6% written.

## Scope

`examples/native/libraries/ToolkitConsumer.cpp` is a compile-time consumer with no call from library_demo setup and no persistent match state. `engine/fledge/game/library_toolkit.fdg` exercises its operations with the existing staged_value and game/recurring_work owners. Its first_difference compares native_fields.Projection in sorted key order through game/pairs, scalars before arrays, preserving the distinction between absent and zero values.

`engine/fledge/runtime_toolkit.fdg` implements bounded scratch storage with caller-provided capacity and default item, first-free slots with replace and stale handle rejection, and operation budgets. A slot retires after generation UINT64_MAX. Jobs must have strictly increasing IDs before any callback. Completed jobs consume no budget and refusal retains the cursor for retry.

Ready changes are limited to ToolkitConsumer.cpp in docs/fledge/clients.md and runtime/Bounded.h, StateDiff.h and WorkBudget.h under libraries/include/nemilib in docs/fledge/sim.md. No source deletion, generated files or new registration in match setup.

## Checks

* Independent C++20 probes ran the original consumer in deterministic and float modes. StateDiff probes checked a missing scalar against 4, missing array element q[1] against 8 and missing arrays. The original tests/libraries/runtime_tests.cpp passed against the deterministic library.
* For job IDs 1 through 3, vary each total from 0 to 5, cursor from 0 to 3, budget from 0 to 8 and refused ID from 0 to 3. Feed nemi::Hasher.u64 each callback ID and completed count, then the three final counts, cursor, operations, valid and blocked. All four runs yielded 1404827834834412645 over the 31,104 combinations.
* Pinned Fledge 7e23e18aa9 JIT on tests/fledge/modules/library_toolkit_test.fdg via stage_sources passed 5/5 deterministic and 5/5 float, including capacity, retirement, stale handles, failed staging, difference ordering, blocked retries, recurring index wrap and invalid jobs. No Release timing or integrated build was performed.

## Follow-up

engine/core/HotReload.h uses uint64_t revision. staged_value.fdg stores signed long and refuses at INT64_MAX, earlier than the C++ UINT64_MAX limit. The consumer only needs revision 0 to 1. Keep libraries/include/nemilib/runtime/HotReload.h out of Ready until the owner covers the full range and its boundary tests.
