# Universal AI — Stage 11e encounter and alliance owner integration

Parent: ee4a59ec6a8134417f90dfb6db9ae6332a1afd5a; branch feature/universal-ai-20261204.

## Delivered
- BehaviorGameDirector.h extracts existing encounter admission adapter for shared use; prior example API wraps it. Rest uses canonical pacing owner; challenge event means admission only, not spawn.
- BehaviorGameAlliance.h connects Negotiation to GameCore's actual bilateral alliance request owner. Each independently admitted computer faction sends only its own normal command, live seat/actor/permission checked. Receipt distinguishes pending request from actual alliance event/team change; no forced human consent or parallel relationship state. Rich treaty-only BehaviorTreaty remains separate for DiplomacyState owners, not mapped incorrectly to GameCore alliances.
- Native Director & Alliance Laboratory: real health/active challenge observation, shared budget and dispatch, independently valued bilateral alliance, bounded persistent content event cursor/progress, explicit live challenge spawn gate and actual owner spawn/attack. One active and at most three spawned challenges; no automatic spawn from policy. Four seats, human observer excluded from negotiation. Authored bilateral utilities are fixed scenario preferences; not inferred diplomacy utility. No ordinary map-wave or boss schedule changes.
- Catalog, skill, manifest and project README updated.

## Verification
NOT RUN. Native build, actual scenario, encounter-enabled configuration, challenge spawn/attack, pressure/rest, refusal and mutual alliance event, persistent rollback, ordinary gameplay regressions and Studio acceptance remain unverified. No full production completion, no merge. Rich treaty owner is available as policy/fixture, not wired to strategic campaign production.

## Next
Resolve accumulated compilation debt before claiming any playable or production acceptance. Run stable-head native CI/checkout, add owner integration regressions, catalog generate/check, Studio/MCP, performance and merged-tree Mac quick gate. Remaining feature gaps include strategic treaty owner integration and model publication.
