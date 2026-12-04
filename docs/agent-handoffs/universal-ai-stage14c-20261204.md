# Universal AI — Stage 14c campaign diplomacy Studio integration

Parent: cf3a2495de04b02f329f7c3f27f22d251585314c; branch feature/universal-ai-20261204.

## Delivered
- Native StrategicGame diplomacy projection: effective relations, current treaty/war permissions, passage, route, active factions and resource IDs from canonical owner. No frontend simulation.
- Workspace-owned campaign session replaces static pointer map and is fenced by project lifetime. New strategic_campaign_state/apply APIs return exact token and canonical save, require reviewed token and explicit confirmation, stage mutations on a detached campaign then publish. Existing MCP operations use same owner and invalidate reviews. Project-relative campaign file load rejects symlinks/traversal and bounds size.
- AI Graph Campaign diplomacy tab: load file/inline, show faction treasury, pair relations, treaty terms, pending requests, payment/tribute editor, hierarchy, receipts; queue explicit current-seat actions, end turn, authorized bot turn and copyable canonical save. No write to disk/Asset History, no live Play mutation. Native bridge and registry updated.

## Scope and gaps
All planned policy families have source-level implementations and the campaign treaty/economy UI is integrated. Intentional limits: legacy StrategicGame remains a turn owner rather than ECS, flat vassal hierarchy, bounded contracts, local campaign sandbox not network-authenticated, export JSON instead of tracked campaign file publication, single local breakpoint capture, owner-specific planar order adapters, frozen linear policy not a general neural trainer. Actual owner adapters for unrelated project actions still need project-owned binding. These are stated boundaries, not claims of universal gameplay support. Compile/tests deliberately deferred by owner; do not mark any acceptance PASS.

## Next
Feature freeze for this scoped release; resolve native/TS compile and integration issues, verify all CTest, Studio/MCP, history, deterministic saves, performance, catalog and mandatory Mac gates before merge.
