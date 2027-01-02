# World component changes

Base 7e61aefff2, registration fdf10aa14c, implementation 2e3758ab70.
Last shared progress was 31.4% switched and 59.3% written. The progress
script's ready-name and line helpers count 801 outstanding lines for
engine/core/ECS.h on this base.

## World contract

engine/fledge/change_journal.fdg now attaches an optional journal to an
ecs_world.Pool. Use one journal per tracked component pool. A mutable
write_row counts on access. A read via row does not. Insertion, replacement,
drop, entity destruction and flush report the original owner. Moving another
row into a free slot does not mark its entity. A snapshot holds component
pages and links, leaving the observer with the live pool. Untracked pools
allocate no journal and contain no callback until attached.

After direct column edits call column_touched with written row numbers on
the owner at the worker barrier. Independent workers may record batches and
merge them at the barrier. A shared mutable journal is not thread safe.
Drain transfers the pending set and overflow state without disabling future
tracking. A legacy take refuses an overflow without consuming it.

## Checks

Built tests/fledge/compare/old_sums/ecs_journal.cpp with Clang C++20 and
-O2 against engine/core/ECS.h. The default run and NEMI_NUMERIC_FLOAT=1
gave byte-identical output. The new tests/fledge/modules/ecs_journal_test.fdg
matched the observed values. Both numeric modes passed 9/9 with fledge test
and 9/9 with --interpret, including the existing dependency tests.

The first run exposed checked narrowing of 4294967294 during journal merge.
The high index and high generations now round-trip as their 32-bit patterns.
The sorted packed values in the native run were 4294967294, 4294967297,
9223372036854775817 and 18446744069414584327. The only invalid index is
UINT32_MAX. A duplicate at 65536 entries preserved the set. A new entry
raised the full-scan condition, also retained after a failed legacy take.

No Ready entry for the whole header. The generic C++ World also owns its
type registry, resource snapshot semantics, parallel preparation and
multi-component iteration. Those contracts need independent parity checks.
No generated files, large builds or integration runs in this stage.
