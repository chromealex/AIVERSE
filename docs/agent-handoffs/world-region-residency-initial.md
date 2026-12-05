# world-region-residency — initial handoff (W1.40, plan)

Owner: World region lifecycle (W1). Branch `feature/w1-regions-dec05`, base origin/main `f723e550b`.
Roadmap: `world/world-region-residency` added as `in-progress` (nine languages), approved by the owner.

## Gap (from capability-status W1 and the W1.38 handoff)

The shared owners exist: `RegionEntityLedger`, `RegionEcsBridge`, `RegionColdStore` /
`RegionDormancyController`, `RegionLifecycleRuntime::installGuarded`, `CollisionStream`,
`ActorHost` world-space region ownership. Missing: a real host that decides which regions are
resident, parks and restores its dynamic objects through those owners, keeps parked objects in
the ledger (today the ActorHost reconciliation would tombstone them), and a transition test.

## Plan (stages, each with its own handoff)

1. W1.40a ActorHost residency: opt-in `rules.regionOwnership.residency`; observers are live
   characters and projectiles; regions outside the observer radius whose members are all parkable
   (loot, unoccupied resting arcade vehicles) are parked through the guarded lifecycle queue and
   woken before an observer arrives. Dormant entities keep a position anchor (new opt-in
   `RegionDormantAnchor` in the generic controller) and remain in the ledger. Native save and
   rollback carry the cold store.
2. W1.40b Collision and AI streaming: wake admission requires resident streamed collision; the
   collision residency request covers regions queued for wake; bots keep their regions hot.
3. W1.40c Seamless transition test: a car driven across many regions with residency and streamed
   collision, no refused tick, gameplay projection hash equal to the all-resident reference,
   save/load and rollback in the middle.

Tests: NOT RUN (Mac jobs queued per stage).
