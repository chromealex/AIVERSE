# entity-collider-shape — initial handoff

Owner: gameplay ECS
Branch/SHA: claude/taiga-engine-hooks; SHA in the evidence report docs/evidence/entity-collider-shape-2026-12-14.json.
Why: the engine had no ECS component for a collision shape that differs per entity. A seeded forest (chromealex/AIVERSE-Demo-Bear)
otherwise needed a game-side shape component next to its unit entities.
API: `engine/game/ColliderShape.h` — `ColliderShape {kind Circle|Capsule, radius, halfLength, dir, height, layer}` on an
entity with a Transform; `colliderGap`, `colliderReach`, `forEachColliderNear` / `nearestColliderGap` through
`GameState::hash` (units only), `registerColliderShape(sim)` (persistent `game.collider_shape` v1).
Not done: no movement system collides with it (callers decide); no Studio / inspector entry; no rules key to give a type a default shape.
Tests: `$BUILD_ROOT/aiverse_collider_shape_tests` (see the evidence report).
Mac quick gate: NOT RUN.
Next: let DirectControl heroes / ORCA read ColliderShape when a game asks for it.
