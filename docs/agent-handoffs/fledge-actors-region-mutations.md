# Durable region ledger changes

Base `2533c2d11d`, plan `6fcaeafbfd`, implementation `a3dea38b1a`.
The team reported 31.4% switched and 59.7% covered before integration.
The remaining file inventory identified RegionEntityLedger.h as the
largest unfinished header in engine/mechanics/world at 219 nonblank lines.
The larger core ECS header still has the cross-thread closure restriction
described in the [thread checks](fledge-core-ecs-threads.md).

## Scope

Compared `engine/mechanics/world/RegionEntityLedger.h` and the native
wrapper in `engine/world/fledge/RegionEntityLedger.cpp` with the existing
region modules. Ledger reads previously changed the destination before
the last record passed validation. A private candidate now handles both
schema versions and resets both floors for legacy data. Invalid compaction
through a future revision is rejected.

`region_mutations.fdg` adds owner-scoped transaction callbacks, bounded
observation of intermediate mutations, latest-record pages, acknowledged
delivery and identity queries. A refused or failed transaction uses the
existing undo algorithm and truncates the observer to the starting revision.
Unlike the captured stream, the page contains just the latest change per
ID. The new `region_book.since_in` searches only used array prefixes without
copying capacity into a temporary buffer. Existing `since` keeps its ABI.

## Evidence

Clang C++20 -O2 built `tests/fledge/compare/old_sums/region_mutations.cpp`
in both numeric modes with the existing production integer ledger and
archive libraries. The ledger implementation matches the reference revision
257968fad3. The first probe build used the wrong field for the owner X
coordinate. After correcting that lookup, both executions produced the
same output. The linker warned about reducing common alignment from
0x8000 to 0x4000.

| Stage | Revision | Bytes | FNV-1a 64 |
|---|---:|---:|---:|
| Initial and rolled back | 3 | 119 | 5220529606686647944 |
| Committed and migrated from schema 1 | 7 | 119 | 12833827373887385710 |
| Compacted | 7 | 90 | 310715034329157174 |

All 119 incomplete prefixes and a duplicate ID left the compacted ledger
intact. The transaction trace included six changes before rollback. The
committed observer saw seven rows from revision one. The first page ended
at revision six and the delivery cursor stayed at five when the next
record was refused. Overflow of a one-record observer did not prevent the
ledger update.

Fixed and float passed the two `region mutations` tests in JIT and interpreter.
In both modes the four `region lifecycle` tests passed in JIT and the
`plain ownership and residency` actor archive test passed in interpreter.
The feature manifest was checked locally. No full build or land was run.

## Remaining integration

Keep the header outside Ready for now. A lane replaces the native owner
thread's implicit transaction and observer scope. Use a single writer per
ledger at a quiescent barrier. Direct array calls bypass it, in particular
the bulk `region_owners.reconcile` path. Integrate its transaction and
capture contract before relying on this observer for actor WAL frames.
The core integration run should regenerate the shared library for the
internal region_book change. Generated files were not edited here.
