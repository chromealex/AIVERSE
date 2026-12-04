# Universal AI — Stage 12c strategic campaign diplomacy

Parent: 6f5e9ce1f1a1700c3d91a428fe4cb96aa6d5d362; branch feature/universal-ai-20261204.

## Delivered
- Extracted existing pure diplomacy and social/treaty policies to engine/mechanics with unchanged public library forwarding headers; no engine-to-library include edge. StrategicGame owns opt-in bounded campaign diplomacy and calls canonical bilateral quote/rank/revalidate and stepDiplomacy once per round wrap. Uses actual army counts and explicit active autonomous faction scope. At most one accepted Peace or NonAggression per round; verifies Signed and Accepted receipts before state commit.
- Active truce and non-aggression gate actual army movement, bot traversal and MCP battle preview; legacy campaigns without diplomacy unchanged. JSON/checksum persist exact supported pair fields. No separate simulation clock. Existing strategic owner remains legacy turn-based (not ECS); shared pure policy is genre independent.
- Added documented example and native strategic acceptance fixture. Trade/open borders/alliance effects, human treaty commands, dynamic relations and treaty cancellation are not implemented here.

## Verification
NOT RUN: compile, CTest, catalog generation, actual campaign and roundtrip. Parent CI 47416393477 queued when inspected. No production completion or merge claim.

## Next
Stop adding features; resolve accumulated build debt and run native/TS, Studio/MCP, catalog generation/check, performance and mandatory merged-tree Mac acceptance.
