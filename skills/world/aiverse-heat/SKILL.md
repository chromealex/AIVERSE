---
name: aiverse-heat
description: Heat and cool matter in an AIVERSE world so it melts, runs down, freezes again or boils away. Use for ice walls that melt, frozen ponds that carry, candles, chocolate, molten metal and casting, lava that sets, torches, frost spells, thaw and temperature of objects.
---

# Heat and phase changes

Reference: `docs/heat.md`. Code: `engine/world/heat/HeatField.h`, `HeatEcs.h`; picture `engine/render/HeatSurface.h`.

1. Pick materials with `heat_materials`. Water is `water` (liquid `ice`), lava is `basalt` above 1177 °C.
2. Try the section without saving: `heat_preview {"heat": {"volumes": [...], "sources": [...]}, "seconds": 60}`. Read `firstMelting`, `melted` and `moments`.
3. Too slow or too fast: change `speed` (times nature) first, then `temperature` and `wind` of the source. Do not change the material.
4. `walls: true` makes ice block the way and carry over water. Use cells of 0.25 m or smaller for that. A wall also needs `drains: true`, or its water stays in the way; a pond must not have it.
5. Save with `heat_set`; it is undoable.
6. A torch or a spell in C++: a `HeatSource` on the entity that carries it. Only the system `heat.step` writes `HeatVolume`.
7. Own scene without GameCore: `HeatField::calm`, `air`, `step`, then `render::HeatMeshes`.
8. Check: CTest `heat_field`, `heat_map`, `heat_mcp`.

Not this skill: waves and splashes (`aiverse-liqua`), snow cover and weather (`aiverse-physis`), burning forests (the fire of PHYSIS).
