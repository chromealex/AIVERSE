# WorldShard component and tick archives

Implementation d99282e327.

Baseline bd7a3aecb6. The game/world_shard.fdg message uses game/archive
for the exact little-endian widths and world_regions for region rows.
Callers supply map entries in native Cell order. Component bytes are opaque.
Malformed lengths stop the reader and leftover bytes reject a message.

Compiled a local clang++ C++20 -O3 driver including WorldShard.cpp with
test access to ShardCodec and dead stripping of unrelated code. Its fixture
in tests/fledge/modules/world_shard_test.fdg covers a negative cell, binary
effect, maximal sequence number and checksum, regional load, an arriving
entity including an empty component and a neighbour copy. Both readers
rejected all 166 strict prefixes. Fixed and float Fledge each passed the
fixture including excess bytes and invalid count. Initial module runs
22/22 each, then repeated the focused test in both modes after preserving
the high load bit.

On arm64 Release, 20,000 encodes plus decodes of this message per trial,
setting held to the iteration index, summing decoded held and encoded
length, both totals 203310000. Median of five after warmup 23.20 ms for
ShardCodec::write/read and 15.38 ms for Fledge. This measures only the
codec. The server, journal recovery and whole-world audit still need
their own comparisons. No caller switched.
