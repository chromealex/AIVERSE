# Script table leaf and entity marking costs

Implementation b437da2adc.

Previous world implementation 6ef33e393f. Shared progress was 31.3%
switched and 57.7% written.

The first release comparison against 28544c3ddb showed a slowdown in
n100_state (28.66 to 35.54 microseconds), n100_field (79.10 to 97.58)
and n100_data (26.00 to 26.46). The original check enumerated scalar
keys each time a parent replaced one of its tables.

Script.cpp only rejects tables deeper than 32. Scalars are always safe
at the next depth. game/tables now records whether a group may have been
inserted, including after archive or snapshot restore. The same tag check
handles removal, group insertion and scalar assignment. A leaf root skips
allocation and traversal. A nested leaf first joins the parent's depth
check so that a later insertion through a held reference invalidates it.
The serialized representation stays unchanged.

ScriptEngine.cpp pushData marks each entity once until flush. In
game/rule_scripts a slot-indexed vector records generation plus one.
Zero means untouched. The alive check precedes growth. Only accessed
slots need clearing. Recycled entities share an index but have distinct
generations. The scratch vector retains capacity up to the largest
accessed live slot.

tests/fledge/modules/script_leaf_test.fdg covers a 4096-value scalar
table, check attachment, group insertion via flag, numeric and string
keys, restoration of both shapes, and destruction and slot reuse
before the same flush. The tests also keep the exact C++ diagnostic
messages checked in [the previous stage](fledge-world-script-flush.md).

The same five-sample interpreter probe over 64 child tables and 1000
edits had medians 2.80 ms with forced depth rechecking, 0.059 ms with
reuse, and 0.035 ms for isolated scalar edits. This probe cannot establish
release performance. Track the release matrix separately.

Pinned interpreter passed script_leaf 2/2, script_flush 4/4,
script_blob 4/4 and script_moment 3/3 in both fixed and float.
No changes to lab_bench or the native programs.
