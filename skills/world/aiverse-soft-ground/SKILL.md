---
name: aiverse-soft-ground
description: Let snow, mud, sand, soil or clay of an AIVERSE map sink under feet, wheels and tracks and keep the prints, and add soft bodies that spring back or keep dents. Use for footprints, ruts, tyre tracks, dunes, deep snow, swamp, jelly, rubber, dough, clay.
---

# Soft ground and soft bodies

Reference: `docs/soft-ground.md`. Code: `engine/world/ground/SoftGround.h`, `SoftBody.h`, `GroundEcs.h`; picture `engine/render/GroundSurface.h`.

1. Read `ground_materials`: `sinkPerson`, `sinkCar` and `sinkTank` show at once which ground fits.
2. Try it without saving: `ground_preview {"ground": {"fields": [...], "loads": {...}}, "type": "tank", "times": 2}`. Read `deepest`, `trackLeft`, `rim`.
3. Too deep: give the unit a real `width` and `length` first, then another ground. Do not lie about the mass.
4. `cell` 0.05 for boots, 0.1 for wheels, 0.2 for tanks on big fields. Keep fields where the action is; the rest of the map stays hard.
5. Save with `ground_set`; it is undoable. Types in `loads` must exist in the rules.
6. Slow going in deep matter: read `GroundWalker::sink` in the movement of the game.
7. Own scene without GameCore: `GroundField::press` and `step`, `SoftBody::step`, then `render::GroundMeshes`.
8. Check: CTest `soft_ground`, `soft_body`, `ground_map`, `ground_mcp`.

Not this skill: snow depth and weather of a whole map (`aiverse-physis`), piles in a vertical section (`aiverse-granular`), dents in models
(`docs/object-deformation.md`), liquids (`aiverse-liqua`).
