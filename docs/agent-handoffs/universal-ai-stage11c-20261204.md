# Universal AI — Stage 11c Gather Laboratory

Parent: 89ec0eb8985d2547d087a408725828c40439f50a; branch feature/universal-ai-20261204.

## Delivered
- GameCore adds opt-in exact-node one-trip Gather via existing Order.param (kGatherOnceParam). Invalid target never becomes field gather; exhausted/missing node or full node never auto-retargets to another slot. A direct-credit resource completes after one credit; cargo Return carries marker and completes after deposit rather than automatically restarting Gather. Ordinary commands unchanged; no save/wire layout change. AI order receipts and active lease checks require marker.
- New native project examples/native/universal_ai_gather: three authored GOAP/HTN/BT workers, two real infinite nonblocking ore nodes with one explicit AI slot each, shared depot and obstacle. Shared planning budget, bounded current PerceptionMemory and existing grid path query, canonical project ReservationBook plus persistent lease scope, exact slot claim/receipt, owner Stop for lost active lease, release on Return, actual kEvGathered deposit at depot advances goal. Three deliveries each, expected 90 ore, not measured. No direct stock/position writes, no second pathfinder, no genre branch in shared policy. No human logging or AI takeover. Rule-inline graph is runtime authority; matching saved graph asset is for inspection only.
- Catalog, skill and feature source status updated.

## Verification
NOT RUN, feature-first. No verified runnable build, screenshots or performance claim. Verify ordinary Gather replay parity, exact one-trip and stale node behavior, contention, lease expiry/despawn/cancel, actual deposit/90 ore, COW/save/replay, Studio trace identity and native package build. Failed Return with remaining cargo requires explicit owner recovery; demo has a valid base. Shared AI reservation limits only the opted-in project scope.

## Next
Wire production event consumers and capture export, finish director/diplomacy/playable acceptance, resolve earlier native build debt, run full tests and catalog generator/check, then mandatory merged-tree Mac gate before merge.
