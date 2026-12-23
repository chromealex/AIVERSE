# Heat: matter that melts, freezes and boils

Blocks of ice, wax, metal, glass or lava conduct heat, melt, run down, freeze again and boil away. Melting takes the latent
heat of the material: ice stays at 0 °C until the last of it has melted.

Code: `engine/world/heat/`: `HeatField.h` (one volume of cells), `GpuHeat.h` (the same conduction on the GPU, bit for bit),
`HeatEcs.h` (entities and the map section). Picture: `engine/render/HeatSurface.h`. Skill: `skills/world/aiverse-heat/SKILL.md`.
Demo: `demos/melting`.

## In a map

```json
"heat": {
  "volumes": [{"at": [10, 0, 14], "size": [6, 3, 1], "walls": true, "drains": true,
               "matter": [{"is": "ice", "at": [0, 0, 0], "size": [6, 3, 1], "temperature": -10}]}],
  "sources": [{"at": [13, 1, 15.5], "radius": 2, "temperature": 900, "enabled": true}]
}
```

Metres and degrees Celsius. `at` and `size` of `matter` count from the corner of the volume.

| volume | meaning |
|---|---|
| `cell` | edge of a cell (0.25); a volume holds at most 1,048,576 cells |
| `ambient` | temperature of the air (20) |
| `speed` | how much faster than nature (60): a block of ice melts in minutes, not in hours |
| `climate` | the air follows the weather of [PHYSIS](physis.md) at the volume |
| `airExchange` | W/(m² K) of still air (12) |
| `ground` | the ground below takes heat (false) |
| `drains` | liquid runs out over the sides (false: they hold it like the shore of a pond). A melting wall needs it, or its water stays in the way |
| `walls` | solid matter in the way and liquid deeper than 0.45 m stop walkers: a wall of ice opens the road when it has melted, a frozen pond carries |
| `matter` | list of blocks; `is` names a material, `water` is liquid ice, `air` cuts a hole |

A source warms or cools the air around a point: `radius`, `temperature`, `wind` (times the exchange of still air, 6), `enabled`.
On an entity with a `Transform`, `HeatSource::at` is an offset, so a torch in a hand melts what it passes.

Not here yet: walls on planet maps.

## Materials

| name | melts, °C | latent heat, MJ/m³ | boils, °C |
|---|---|---|---|
| `ice` | 0 | 306 | 100 |
| `snow` | 0 | 100 | 100 |
| `chocolate` | 33 | 60 | |
| `wax` | 57 | 180 | |
| `lead` | 328 | 260 | |
| `aluminium` | 660 | 1070 | |
| `gold` | 1064 | 1220 | |
| `glass` | 1127 | 300 | |
| `basalt` | 1177 | 1100 | |
| `iron` | 1538 | 1940 | |
| `stone`, `sand`, `wood` | never | | |

`basalt` above its melting point is lava: it runs slowly and sets when it cools. Wood does not burn here.

## In C++

```cpp
heat::HeatField field({.size = {48, 24, 48}, .cell = .1f, .ambient = 293});
field.box({10, 0, 10}, {20, 12, 20}, "ice", 263);         // cells and kelvins
field.calm(); field.air({{15, 6, 9}, 4, 900, 8});         // the air of this step
const auto r = field.step();                              // r.melted, r.frozen, r.boiled
render::HeatMeshes skin; skin.update(device, field); skin.draw(renderer, corner);
```

In a world: `heat::installHeat(sim)` and a `HeatVolume`; the system `heat.step` is its only writer. `field.version()` grows when the
shape changes.

## How it works

Every cell keeps its energy; temperature follows from it (enthalpy method). Neighbours exchange heat through the harmonic mean of
their conductances. What one cell loses the other gains to the last unit. After conduction, melted cells run: down, then
sideways to the lowest place in reach; loose solids without support fall. Everything is integer, so all machines, SIMD
backends and the GPU give the same result, and saves continue with the same future.

Simplifications: a liquid moves by whole cells and has no waves or splashes (use [LIQUA](liqua.md) for that), radiation is part of the
exchange with the air, materials do not mix or burn, a cell holds one material.

## Tools

| operation | what it does |
|---|---|
| `heat_materials` | the table above with capacities and conductivities |
| `heat_preview` | runs a section without a game: what melts, freezes and boils, and when; saves nothing |
| `heat_set` | sets or removes the section of the open map; checked by the engine, undoable |

## Checks

CTest `heat_field`: energy is conserved exactly, conduction follows the exact profile of a half-space within 2.5 K, the melting front
follows Stefan's solution within 25 %, every SIMD backend equals the scalar loop, a saved field has the same future. `heat_map`: a wall
of ice melts and opens the road, a pond freezes and carries. `heat_mcp`: the three operations. `melting_demo`: the scenes of the demo.
`compute_gpu_vulkan` holds the GPU conduction to the CPU bit for bit.
