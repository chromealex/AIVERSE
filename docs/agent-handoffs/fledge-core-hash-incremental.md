# Incremental simulation checksums

Base `0946418fe4`, registration `cee82d23d0`, implementation `11aa329791`.
Last team measurement before integration was 31.4% switched and 59.4% including Ready.

## Comparison

The ordinary simulation path continues to use game/digest.fdg. Its running
FNV and primitive feeds also back the new game/hash_sections.fdg Pass.
Use ordinary for a checksum with ignored marks, begin for diagnostics,
value for the current hash and finish for closing a section. The existing
collector and incremental pass now share the same boundaries, integer
interpretation, labels and primitive records. Live replay and lockstep
callers continue using collect. The compact wire layout omits unused labels.

Compared all public operations of engine/core/Hash.h. Both explicit scalar
overloads are available regardless of build mode. Fixed accepts raw steps.
Floating canonicalizes signed zero for the hash and preserves the input
double for the diagnostic number. Point feeds x, y and z in order. String
values exclude the length included by the section checksum. A skipped
section retains the label. An accepted mark clamps its level and resets
the label. Repeated finishes leave the seed alone, and new bytes following
a finish can create another (start) section. The label table reuses a known
ID at saturation and ignores an unknown key while preserving the previous ID.

## Evidence

Clang C++20 -O2 built tests/fledge/compare/old_sums/hash_incremental.cpp
with NEMI_NUMERIC_FLOAT=0 and 1. The ordinary running prefix was
2729511908667769763 in both builds. The final hashes were
3487241517251960935 and 6054686590133796088 respectively. The diagnostic
body hashes were 8728813033962346773 and 12476066372684280702.
The last unnamed section hashed to 14788350434610717105. Label 42
survived overflow at 65535 labels.

The incremental Hash.h filter in tests/fledge/modules/hash_incremental_test.fdg
passed 2/2 per mode in both normal and interpreted runs, including the
12 captured primitive values. The hash sections filter in hash_sections_test.fdg
passed 3/3 per mode in the interpreter including live replay capture,
serialization, reload and comparison. The first isolated run missed the
gpu.c dependency. Adding links to the existing C sources in the temporary
test package resolved that staging issue.

Hash.h is Ready pending callers. Simulation.cpp still closes diagnostic
sections and PersistentEcs.h still gates dynamic section names. Keep the
native header until those consumers migrate. No generated files, large
builds or land. Verify the integrated full suite at landing.
