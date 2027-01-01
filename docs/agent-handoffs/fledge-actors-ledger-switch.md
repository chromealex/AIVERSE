# Durable region ledger switch · 2026-12-30

Implementation a9e3037e1f.

Base `750de059cf` in the December port worktree. Last shared tracker reading was 31.3% switched
and 55.4% written. This stage removes 303 nonblank C++ lines before counting the include change.

The existing `engine/fledge/world_session.fdg` owns the ledger-only session. Removed six headers
from `engine/world` (`PersistentWorldSession`, `RegionWalFinality`, `RegionWalCommit`,
`RegionCheckpointBackup`, `RegionBackupCatalog`, `UnifiedBackupRecovery`).
`RegionCheckpointLoad.h` now includes the WAL reader and transaction it uses directly.
The remaining native actor session still uses `UnifiedWalSession.h`. The comparison driver
`tests/fledge/compare/actors/ledgers.cpp` uses headers from the old checkout as specified by
`run.sh build`. There is no current production caller of the removed declarations.

The old optional `forkGeneration(..., acceptIncomplete=true)` needed a public Fledge equivalent.
`fork_complete_frames` uses the existing replay path for a ledger-only copy, accepts a short
last frame and leaves the source untouched. Full corrupt records remain errors. Default
`fork` and backup validation stay strict. The new session uses the checkpoint budget provided
at construction and refuses generations newer than the active one.

## Reference and tests

* Before removal, compiled the original C++ comparison driver and a small native probe with
  the configured Mac flags and existing engine libraries. The probe spawned entity 1 at
  (-3, 4, 5), transferred it to (7, -2, 11) in the same commit, checkpointed generation 3,
  removed it and forked generation 1 into a fresh world. Repeated the fork after appending
  three bytes to the old WAL. Strict recovery refused it, opt-in recovery succeeded.
* `tests/fledge/modules/world_ledger_session_test.fdg` checks the twelve native file digests
  for the source, fork, partial source WAL and recovered copy. It also checks rejected
  validation, sequence reset, preserved revisions and a full corrupt header. Pinned Fledge
  passed 29/29 including imports in fixed and float modes, with sources linked into the
  isolated build folder. Formatter check passed.
* Ran `tests/fledge/compare/actors/run.sh ledgers 0 6` against the native reference and the
  Fledge executable both before and after the switch. Each run compared six worlds and
  36 damaged copies, 13 opened and zero differed.
* Rebuilt, linked and ran the isolated native `region_entity_ledger_test` with CMake target
  flags and libraries. It passed, including ECS v10, rollback and 100 crossings.
  Syntax checks passed for `engine/net/authority/Session.cpp` and
  `apps/editor/core/WorldPersistenceOps.cpp`. The first authority invocation picked up
  the directory change in the make recipe. Retried from its directory with Clang.
* Updated the persistent-world skill and regenerated its catalog. The catalog check
  validated 354 skills and 28 intents. The structural feature check passed.

The full merged build, all platforms and performance remain for integration.
