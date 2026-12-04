# Universal AI — Stage 11b owner-backed perception and interaction

Parent: 9f2cd48579ff159d5b03d77c64b7c2e14ac789dc; branch feature/universal-ai-20261204.

## Delivered
- BehaviorGameOrders.h: shared live Gather eligibility now checks actual computer-seat actor, resource node type and health, off-map/construction state, valid resource ID, stock, ownerOnly, matching gather vocabulary and GameCore visibility. No stale memory or hidden-world scan.
- BehaviorInteractionEcs.h: bounded serializable owner lease-reference scope using the existing canonical ReservationBook; one lease per actor in the scope, exact generation-safe object/slot/action, ticket owner/capacity, revision and expiry. Acquire requires fresh owner authorization; release/cancel checks ticket identity; reconcile validates the whole explicit scope before releasing stale/dead/expired/changed or no-longer-active leases. No extra capacity or inventory owner. Missing tickets are pruned idempotently. Persist scope and owner's book together.
- BehaviorGameInteractions.h: observe explicit bounded authored slots into PerceptionMemory using actual visible resource transforms; rank through existing queryEcsSmartSlots and owner-supplied path measurements. Claim only exact current observation/slot/key/object/action and current planner dispatch; provisional reservation rolls back on command refusal. Accepted order remains under GameCore; conservative reconciliation releases slot on Return, order changes, lost visibility/permission, despawn or expiry. Expiry does not cancel the underlying command; owner may explicitly cancel through normal command owner. No global worker occupancy constraint or second pathfinder.
- Existing AI diagnostics exposes an optional project lease resource. Catalog and skill updated.

## Verification
NOT RUN, features first. Native compile, deterministic/save/COW parity, bounded discovery, permission denial, contention, lease cleanup/despawn, command rewrites, real Gather path/return, Studio and performance acceptance pending. Actual shipped Gather project and production event consumer remain open. No merge or full production-completion claim.

## Next
Build a playable shared-resource interaction lab using these adapters with one canonical project ReservationBook and persisted scope, actual path/approach measurement and observed resource-delivery event. Then wire event and encounter/diplomacy consumers, capture export and full acceptance.
