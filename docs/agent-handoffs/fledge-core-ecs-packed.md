# Packed reads of copied ECS worlds

Base 6d8ca86741. Registration 4e70b2be4f, lazy copies 444d4eb57a.
Save consumer registration 24ab603cb9, persistence a03e3ae12f.
Last shared progress was 31.4% switched and 59.3% written.

## Runtime

A newly copied COW world now retains the original links and immutable
pages. ecs_registry.read_pool, ecs_world.data_at and read_row allow const
observation without assembling a dense array. Use the owner length for
the row count. Never mutate the borrowed indices, owners or reference
values. ecs_world.contiguous returns none for a packed pool.

Request a column for array access. A mutable borrow, preparation before
parallel writes or a structural edit materializes the affected pool once.
As in C++, destroying an entity without that component leaves its packed
pool untouched. When writing by entity, resolve write_row before borrowing
the data array. A mode change stages conversion directly from page rows.

The first regression run revealed a detached entry still marked paged.
Retirement now discards the obsolete packed view without copying rows
and disables paging. The original late-registration tests passed unchanged.

The earlier world_saves.pool counted dense data and would have emitted
zero rows for a packed world. It now writes rows in owner order, copies
mutable references before passing them to a serializer, clears a target
before decoding and materializes arrays on a column request.

## Differential checks

Built tests/fledge/compare/old_sums/ecs_packed.cpp using Clang C++20 -O2
with NEMI_NUMERIC_FLOAT=0 and 1. Outputs matched. Copy counts for 513
mutable components followed the C++ trace exactly.

| Operation | Total copies |
| --- | ---: |
| Initial snapshot, two worlds, const iteration, removal without a component | 513 |
| Write to row 256 | 1026 |
| First contiguous read of the other world | 1539 |
| Second contiguous read | 1539 |
| Removal of an existing component in a new copy | 2052 |
| Assignment between packed worlds | 2052 |
| Disable COW | 2565 |

The const traversal summed to 131328. A separate native PersistentEcsRegistry
fixture wrote two rows, including a recycled generation. Fledge matched its
28 payload bytes exactly, read them back and isolated a mutating serializer.

In both numeric modes the packed suite passed 16/16 under fledge test and
--interpret. Existing ECS suites passed 10/10 copy, 11/11 registry, 9/9
journal, 8/8 audit and 14/14 COW. Counts include dependencies. Additional
checks passed for anim_world.fdg and mind_turns.fdg.

## Boundaries

No full rebuild, generated bridge or application speed result. A smaller
copy count verifies the deferred work only. Retain engine/core/ECS.h
outside Ready. Remaining differences include native thread-ID filtering
of direct audit calls and throwing constructors during ordinary snapshot
capture. Run the normal generated-consumer checks before integration.
