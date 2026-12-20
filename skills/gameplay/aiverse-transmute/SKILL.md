---
name: aiverse-transmute
description: Author and validate mass and restitution exchanges, conservative transfers and temporary effects between two living ECS entities.
---

# TRANSMUTE

Use the gameplay package `transmute` for exchanges of a compatible property between two entities. Keep the existing component as sole owner. See [the plan](../../../docs/gameplay/transmute.md).

1. Open a project and saved map. Resolve the map entity through `scene_entity_list`. In Studio use Inspector → Add Component → Gameplay → TRANSMUTE.
2. Call `transmute_get` with the returned entityId. Send its map, revision and entityId to `transmute_set` with a nonempty patch. Read again before each write. Use remove=true alone for removal. Check the result, undo, redo, map_save, reopen and read again.
3. Set massKg in 0.001–10000 kg and restitution in 0–1. Both must stay inside their own minimum and maximum. Enable only the intended properties. A transfer requires send on the source and receive on the destination. Copying is restricted to restitution and requires bilateral permission.
4. Link `AIVERSE::lib_transmute`. Include `engine/mechanics/EcsTransmute.h` to exchange typed fields and `engine/mechanics/TransmuteDocument.h` to decode components.TransmuteBody. The host must explicitly install and drive the ECS policy. Preview is advisory. Validate ownership and recheck all constraints at the authoritative tick.
5. Check the two numeric modes, stale handles, duplicates and rollback. See `tests/ecs_transmute_test.cpp`, `tests/libraries/transmute_document_test.cpp` and `tools/mcp/test_transmute_stdio.py`. Registration alone does not demonstrate a playable scene.
