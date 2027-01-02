# World Processes knowledge and NPC reactions

Implementation 948fc4b27c.

Branch `codex/nemi-dec29-port`, starting revision `7544e7d558`.
At handoff the engine is 31.3% switched and 55.7% written.

## Scope

`engine/fledge/game/process_society.fdg` follows WorldProcessesSuite.h,
SocietyEcs.h, SocietyNpcTriggers.h, ProcessReactions.h and the two
WorldProcessesExtended authoring adapters. Call `install(r,items)` after
`process_map.prepare` when the suite enables SOCIETY. An explicit opt-in
on an empty map still installs the four v1 schemas and both systems.
Existing schema owners are rejected. All people are bound before contacts,
messages and triggers so forward links retain full entity generations.
Hex masks are decoded directly into unsigned 64-bit values.

`game/gather_society.fdg` now exposes pool construction and registration
of `society.person`, `society.contact` and `society.message` separately.
The original Gather installer retains the disclosure schema, scoped workers
and six contacts. The World Processes suite adds only `society.npc_trigger`.
The NPC record follows native archive order, including both tick stamps
and the transition counter.

`society.knowledge` uses the existing staged propagation pass.
`society.npc_reactions` checks the native 16384-trigger limit and runs
`society.may_react` before marking any output changed, then calls
`society.react`. The project decides how to consume a new transition
using the trigger entity and counter. The scope ends at ECS output.
No quest, dialogue, sound or presentation state is installed.

## Checks

A direct compiler check passed. The lightweight filtered tests in
`tests/fledge/modules/process_society_test.fdg` passed 4/4 in fixed and
4/4 with `--feature float`. The original `gather_society_test.fdg` passed
1/1 in each mode. Temporary package-root links were removed.

The fixture follows `checkPlanetLiveSociety` in
`tests/world_processes_gamecore_native_test.cpp`. At tick 7 the middle
person knew 0x8000000000000001 while the third knew zero. The low-trust
direct contact did not convey it. At tick 8 action 42 activated and
transition became 1. Tick 9 cleared active and preserved fired and the
counter. Disk and shared snapshot restores matched the original checksums.
Other checks cover threshold equality, repeated and inverted conditions,
recycled entity slots, disabled empty links, malformed 37-byte records and
transition overflow. These compare with C++ source expectations. No new
native build or CTest was run.

Next verify this installer together with the other enabled map processes
in the standalone project dispatcher and compare full native saves.
