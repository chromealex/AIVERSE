# Typed region dormancy at a structural barrier

Base `c0174d1bdd`, plan `e9ae5d4d83`, implementation `961541abbc`.
The last project progress report measured 31.4% switched and 59.5% covered.
No change to the Ready list in this step.

## Scope

`engine/fledge/region_dormancy.fdg` implements the controller in
`engine/mechanics/world/RegionColdStore.h` with typed pool keys and the
existing ledger, resource format, access declarations and ECS registry.
The host supplies linked membership admission, a position reader, optional
anchor storage and deterministic component codecs. Population changes run
at a structural barrier. The host must skip parked entities in active systems
and read the anchor if the original position component is parked.

Guarded groups use stable ID order. Preparation checks every participating
record before any clock callback. Clock callbacks mutate private decoded
reference structs. Only changed component lists need copying. The controller
rechecks the encoded clock and aggregate archive budget before publication.
Wake predecodes the whole group. Retirement writes the ledger tombstone and
destroys the ECS entity. The consistency check compares markers with live
owners and stored revisions.

## Evidence

Built the small `tests/fledge/compare/old_sums/region_dormancy.cpp` oracle
with Clang C++20 at -O2 for NEMI_NUMERIC_FLOAT values 0 and 1. Both used the
existing fixed archives for integer ledger and tie operations. No floating
value crossed that boundary. The linker warned about aligning the common
data section to 0x4000 instead of 0x8000. Both probes exited successfully
with identical results.

| Operation | Entries | Bytes | FNV-1a 64 |
|---|---:|---:|---:|
| Park at 3 | 2 | 144 | 5264168611850045678 |
| Refuse the second update at 8 | 2 | 144 | 5264168611850045678 |
| Accept both updates at 8 | 2 | 144 | 11089242833250826684 |
| Park again and retire ID 101 | 1 | 65 | 15596730863675366141 |

The input order was 101 then 100. Refused admission produced no updates.
The refused update visited 100 then 101. At tick 10 the two counters in
input order were 27 and 28, wear stayed 7 and no anchors or parked records
remained. Retirement left revision 3 and a dead handle.

Ran `tests/fledge/modules/region_dormancy_test.fdg` with the filter
`region dormancy` in fixed and float, in JIT and interpreter. All four
runs passed 3/3 tests. The additional cases check incomplete plans,
duplicate membership, mixed-region rejection, stale ownership,
corruption on the second member, single-type advancement, clock overflow,
no-op, missing clock write and rewind. No full build or land was run.

## Boundaries and next step

Type and policy identity use host registration keys. Keep policies with
their registered codecs and rebind after swapping worlds. Codec and update
callbacks must restrict writes to their private objects. Tests cover
recoverable policy and data errors. They do not simulate allocator failure.
Wire the generic post-load validator and optional persistent marker, anchor
and resource registration into a host before claiming full header coverage.
Existing actor saves still use their own registered components.
