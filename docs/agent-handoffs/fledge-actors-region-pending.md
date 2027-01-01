# Region queue persistence and group admission

Base `31dd29c8bf`, registration `3972368c48`, code `cd53cdc5fc`.
Shared progress before integration was 31.4% switched and 59.5% including Ready.

## Comparison

Compared RegionDirtyQueue.h, RegionMoveRequests.h, PersistentEntityReferences.h
and the actual pre-tick group loop in engine/actor/ActorRegionAdmission.cpp.
The former actor-specific path could update the counter and replace some rows
before an archive failed. It moved groups before checking the entire batch's
remaining notification capacity.

game/region_pending.fdg now owns both codecs, the dirty mask API and move
validation. Dirty keys are packed handles plus one. The move queue instead
preserves stable tags through the version 1 migration. Both decode into
temporary storage, check bounds, reject zero and duplicate IDs and commit
counters together with the rows. Dirty entries occupy nine bytes each.
Group admission counts newly required handles once, even at capacity.
Only the near-full case needs a set of missing keys. Fledge has no recoverable
allocator exception. Invalid input and capacity failure are checked before
any flags change.

game/actor_regions.fdg validates the move count and all occupants before
updating positions and publishes their marks together. game/actor_region_archive.fdg
registers both resources and the prior move schema. Validation uses the
existing region_rest identity index, the live ledger slice and allocator
generations. It distinguishes missing identity data from an unresolved
requested entity. The actor host separately enforces a fully materialized
inventory including parked entities.

## Results

Clang C++20 -O2 built tests/fledge/compare/old_sums/region_pending.cpp
against the original headers in both numeric modes. Both runs passed
all prefix truncations, duplicate IDs and reordered archives. Dirty output
was 43 bytes and FNV 8767067653371074640. Move output was 80 bytes
and FNV 11382638613608688993 fixed or 8721744598613538172 float.
The full queue trace was 0113170 with 65536 retained keys.

The region pending filter in region_pending_test.fdg passed 4/4 per mode.
The interpreter passed both actor_region_archive_test.fdg scenarios and
the actor_regions orders test in each mode. They include pending moves,
native save registration, rollback, residency and handle reuse. No failing
test or complete engine rebuild in this stage. No generated files or land.

RegionDirtyQueue.h and RegionMoveRequests.h are Ready pending their callers.
Next extend RegionColdStore.h for general component codecs. The existing
actor specialization handles loot and cars. RegionLifecycleRuntime.h
also remains outside Ready.
