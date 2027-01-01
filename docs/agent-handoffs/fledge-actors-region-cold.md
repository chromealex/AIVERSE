# Portable cold region payloads

Base `31dd29c8bf` plus queue changes through `f20b57629a`.
Registration `eac72de6a8`, implementation `d84453d711`.
Shared progress before integration was 31.4% switched and 59.5% including Ready.

## Scope

Compared RegionColdStore.h schema 1, regionColdBytes, the resource codec
and the owner consistency check. engine/fledge/region_cold.fdg uses sorted
records by stable ID and arbitrary component blobs ordered by byte name.
A component can have zero bytes but needs a nonempty name and nonzero
32-bit version. Checks cover 65536 entities, 64 components, 128 name bytes,
1 MiB per payload and 16 MiB including the schema, owners and metadata.
Read bounds are checked before slicing a payload. The decoder publishes
rows only after the whole resource succeeds. The public writer takes sorted
rows so a host can encode one entity at a time without retaining a second
copy of all cold data.

game/actor_region_archive.fdg uses the shared schema. game/actor_regions.fdg
now supplies its existing typed loot and car serializers to that codec.
It decodes into a private list, checks each name, version and full payload
consumption, then replaces sleepers. The previous loop reset the list before
validation and searched all previous IDs per row. The ledger consistency
check still uses the actor host's position and identity logic.

## Results

Clang C++20 -O2 compiled tests/fledge/compare/old_sums/region_cold.cpp twice
with NEMI_NUMERIC_FLOAT=0 and 1. Both runs decoded 137 bytes, two entities
and three versioned components. The unordered input FNV was
7500990746723180662 and the canonical archive FNV was 4269120863849955108.
All 137 truncated prefixes and six malformed variants left the store intact.

region_cold_test.fdg matched both values. Its two tests passed per mode
in normal and interpreted runs. Additional cases covered invalid schema,
lengths and IDs. The 16 MiB boundary was checked by cursor arithmetic
without allocating a full-size resource. In each mode the interpreter passed
the native ownership save/restore test, the distant-object sleep/wake test
and the new actor test for a late bad component name, version or trailing
byte. The fixed actor_match_test.fdg compared actor_matches.txt from C++
across 32 matches and 2147 ticks with zero differences. No full build,
generated files or landing. No failing probe in this stage.

## Next

Leave RegionColdStore.h outside Ready. Generic typed parking, guarded
plan validation, advancement, wake and retirement still need work beyond
the actor-specific adapter. Keep transient ECS handles out of this archive.
