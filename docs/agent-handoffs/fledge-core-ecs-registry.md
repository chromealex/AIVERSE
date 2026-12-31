# World type inventory, queries and snapshots

Base deaf61e3df, registration 470b2c67ff, code and tests 8e85544040.
The last shared progress measurement was 31.4% switched and 59.3% written.

## Runtime

engine/fledge/ecs_registry.fdg binds typed pools of ecs_world.fdg and singleton
resources under IDs from a shared setup table. IDs stay local. Components
and resources of the same type share an ID and have independent storage.
Active lists are in ascending ID order. A query visits only intersecting rows,
in first-pool order up to the original row count. The visitor borrows the row
numbers for one call. Mutable visits mark all matching components.

Snapshots include entity generations, living flags, recycled indices, pending
destruction, journal state, resource presence and values. The default deep
copy can be restored multiple times. Copy-on-write mode shares resource
boxes until mutable access or a switch back to deep copies. Release each
snapshot after use. Drop mutable borrows before keeping or restoring a
snapshot. A resource read is for observation only. Supply a copy constructor
for components containing mutable references. Plain values use the original
pool representation. keep_with and restore_with use that same page cache and
apply the copy constructor only on differing pages.

Call prepare_writes before disjoint lane edits. This marks data pages dirty
on the owner and keeps index links reusable. Report worker changes at the
barrier. The first Fledge test attempted writes to a captured pool inside a
callback in parallel for. The compiler correctly rejected it. The working
test binds p.data to a local and writes rows by the parallel loop index.
It checks each_range separately for clipping and row coverage.

## Verification

Built tests/fledge/compare/old_sums/ecs_registry.cpp against engine/core/ECS.h
using Clang C++20 -O2 with NEMI_NUMERIC_FLOAT set to 0 and 1. The outputs
matched byte for byte. The two-component query visited IDs 2 then 1, skipped
an appended entity and changed values to 33 and 22. Resource sharing counts
went from 2 to 1 to 0. Two C++ write lanes split the first page at row 7.
Shared page counts were 3, 0, 3 and the last values before and after the
writes were 599 and 600. Nested component copy counts were 257, 258, 259,
260 for initial capture, capture after one edit and both restores.

tests/fledge/modules/ecs_registry_test.fdg passed 11/11 per mode under
fledge test and --interpret. ecs_journal_test.fdg passed 9/9 per mode.
These counts include dependency tests. The parallel loop verifies results
without assuming a minimum number of available threads. No full builds.

## Boundaries

Keep engine/core/ECS.h out of Ready. The setup table is explicit and seals
when the first snapshot is taken. It does not provide arbitrary late C++
type registration or cross-world assignment of independent registries.
Snapshots restore their own typed handles. General world swap and audit
rebinding, active access diagnostics and C++ exception rollback remain
outside this API. Existing game-specific persistence still owns disk state.
Before switching a caller verify its registration lifetime, copy constructors,
audit requirements and performance under realistic load.
