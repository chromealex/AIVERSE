# NEXUS · 2026-12-20 · 5.2.0 · Q3

Branch feature/aiv520_nexus from eef0da6d26a079655aa55a40acb3ca79723c0ee7.
The version already tracks gameplay/nexus in progress.
Owner gameplay. See docs/handoffs/nexus-delivery.md and docs/features/nexus.json.
No implementation or format changes yet. Runtime tests and CI NOT RUN.
Next implement the opt-in single-event split and test the queue invariants.

Stage 0 commit 7d1539226a012a14b5d51c1164cb301aad27fa23 adds the delivery record, manifest,
this handoff and docs/agents/feature-policy.json. Catalog queries confirmed
aiverse-ecs-impact-damage. python3 tools/agents/check_feature.py docs/features/nexus.json
and git diff --cached --check passed. No runtime, save, network or ABI changes.

## Stage 1 · 2026-12-20 · local only

Code 0d1d88c7a25bef96b21a776249cd5802b02819cf on feature/aiv520_nexus.
The local 5.2.0 roadmap commit is the base. The first attempt to advance
the worktree was blocked by sandbox Git metadata permissions. After the
successful fast-forward, the roadmap assertions and manifest checks passed.
No changes to main, release branches or tags.

- engine/mechanics/EcsDamageSystems.h extends ecs-impact-damage 0.2.0.
  NexusDamageLink, nexusDamageAccess and enqueueNexusDamage stage an ordered
  pair in DamageQueue. A single event follows at most one edge. Reciprocal
  links do not recurse. Rounding stays on the primary. A recycled peer
  index cannot absorb damage. The transfer conserves requested damage
  before mitigation. The existing resolver owns authoritative HP writes.
  Queue v1 and legacy entry points remain compatible. The optional link
  has schema 1 and needs explicit wiring in each host's archive and hash.
- CMakeLists.txt, tests/libraries/CMakeLists.txt and
  tests/libraries/nexus_damage_tests.cpp register the same test. The root
  links the package, the standalone runner exercises its inline API.
  libraries/catalog.json, skills/gameplay/aiverse-ecs-impact-damage/SKILL.md,
  tools/skills/catalog.py and generated skills/catalog.json update routing.
  docs/ecs-mechanic-composition.md includes a usage example and exemptions.
- [Mac commands and tested SHA](../evidence/nexus-one-hop.json) and
  [results](../evidence/nexus-one-hop.log.txt). Debug standalone target
  aiverse_nexus_damage_tests via ./run-tests.sh --no-build --build-dir
  "$B/standalone" --filter '^library_nexus_damage$' passed 1/1. ASan and
  UBSan passed. Clang integer HP/queue regression passed. Catalog checks,
  strict skill audit and routing tests passed. python3.12 -B
  tools/layers/check_layers.py and python3.12 -B tools/agents/audit_compliance.py
  --base 5.2.0 --allow-partial passed. Focused coverage only.
- NOT RUN full Mac quick, root engine build, cross-host and template tests,
  network replay, standalone exports, Studio/MCP, platform matrix or CI.
  No host automatically opts in. No integration or publication requested
  from this worktree. The version roadmap remains in progress.

Next add stable event identity and bounded multi-hop routing. Test
three-way cycles, repeated deliveries and conservation after rollback
before expanding to other channels. Keep a single health writer.

## Stage 2 · 2026-12-20 · Q3

Code 8802ad6a50834c362d55e6801a7bf2a195394b46 on feature/aiv520_nexus.
Fetched origin/5.2.0 at eef0da6d26a079655aa55a40acb3ca79723c0ee7.
engine/mechanics/EcsDamageSystems.h adds routeNexusDamage, nexusRouteAccess
and the versioned NexusDamageCursor resource. Preserve a single positive
monotonic event stream per World across producers. Out-of-order packets
must be sorted by the authoritative host before delivery. A rejected
event leaves the cursor and queue intact. Up to eight edges are followed
in sequence. Stale and cyclic edges keep the residue at the last unique
receiver. The queue v1 bytes and unsequenced one-hop API remain compatible.
No automatic activation. Save the optional cursor with the ECS rows and queue.

Updated docs/ecs-mechanic-composition.md, libraries/catalog.json
(ecs-impact-damage 0.3.0), skills/catalog.json and
skills/gameplay/aiverse-ecs-impact-damage/SKILL.md. Scope, evidence and
remaining work are tracked in docs/handoffs/nexus-delivery.md and
docs/features/nexus.json. See tests/libraries/nexus_damage_tests.cpp.

[Mac reproduction commands and SHA](../evidence/nexus-routes.json) and
[results](../evidence/nexus-routes.log.txt). Built aiverse_nexus_damage_tests
in the standalone Debug tree. ./run-tests.sh --no-build --build-dir
"$B/standalone" --filter '^library_nexus_damage$' passed 1/1. ASan and
UBSan passed. Verified 18+9+8 on a ring, capacity rejection, 100% links,
generation recycling, capped paths at maximum signed damage, archive
restore, delivery after queue drain, COW and deep rollback. Clang HP/queue
regression, both catalog checks, routing tests and strict skill audit passed.
The prior one-hop report remains historical. This stage supersedes it.

CI status unknown. Mac quick, full host saves, network transport, graphics,
Studio/MCP and non-Mac targets NOT RUN. No release or main integration.
Next stage independent movement intent through the locomotion owner,
then impulse and heat through their respective owners.
