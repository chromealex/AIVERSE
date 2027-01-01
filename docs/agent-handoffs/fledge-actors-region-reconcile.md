# Ownership batches in the actor tick journal

Base `8f2cff6da2`, plan `3094279b46`, implementation `94a60d5d84`.
Last team progress before integration was 31.4% switched and 59.7% covered.

## Changes

The existing `region_owners.reconcile` remains the only owner solver.
`region_mutations.reconcile` reserves the same upper bounds as the native
RegionOwners wrapper. It records undo rows in reusable scratch storage and
can join an external transaction. Failed audit or admission rolls the ledger
back even if a caller attempts to commit. A successful call reports the new
revision range to the active transaction and the owner-local observer.

Actor synchronization and explicit vehicle handovers use the same writer.
Dormant retirement also reports its tombstone to the controller's writer.
As in C++, keep mutations on the owner and detach writable resources before
opening a capture. Entity destruction needs a world snapshot for rollback,
so a ledger-only transaction cannot retire an ECS entity.

`game/actor_keeper.fdg` follows the capture window in NativeWorldFinality.h
around the actual tick. A waiting tick cannot have emitted a mutation.
Overflow, wrong initial revision or missing revisions require recovery.
The existing world session still privately replays the complete candidate
and checks it against the live projection before publishing a frame.
Capture and undo scratch are transient and never enter game saves.

## Checks

The production C++ ledger and RegionOwners probe in
`tests/fledge/compare/old_sums/region_reconcile.cpp` used Clang C++20 -O2
with both numeric defines and the existing integer implementation. The
linker warned about reducing common alignment from 0x8000 to 0x4000.
Both runs reported the same results.

- An unreported vehicle crossing rejected the batch after writes. The
  ledger stayed at revision 3, 119 bytes, FNV-1a 64 of 17923505013724124728.
- The accepted batch and subsequent move emitted IDs 4, 1, 2, 3, 4 at
  revisions 4 through 8. There were three ties, two seats and one group.
  The ledger had 148 bytes and FNV-1a 64 of 6930429516470386650.
- A changes-only batch removed 2 at revision 9 and moved 4 at revision 10.
  Rolling it back restored the same revision 8 bytes and five capture rows.

`region_reconcile_test.fdg` matched both traces and replayed the full
journal from revision 3. Reading only the latest rows lost the initial
creation of ID 4. Fixed and float each passed the JIT and interpreter test.
JIT also passed region mutations 2/2, lifecycle 4/4 and dormancy 5/5 per
mode. An earlier temporary actor test directory lacked the new module
link. The fresh staged directory passed the interpreted actor ownership
and residency save test in both modes. The fixed JIT keeper record ran
five native matches, 56 ticks, zero differences, including checkpoint and
recovery. No full build or land was run.

## Readiness

The [ledger checks](fledge-actors-region-mutations.md), earlier randomized
actor ownership comparisons recorded in actors.md, these batch checks and
the keeper replay cover RegionEntityLedger.h and RegionOwners.h. Both
headers now wait for their remaining native callers. Keep the existing
C++ sources until those callers move. Integrate after the preceding ledger
commits and regenerate the shared library in the normal landing workflow.
