# Soft ground and soft bodies

Snow, mud, sand and clay give way under a load and keep the track. Jelly and rubber come back after a load, dough and clay keep
the dent. Both belong to the simulation: the same tracks on every machine, in saves and in replays.

The rules are in Fledge: `engine/fledge/soft_ground.fdg` and `soft_body.fdg`. Code: `engine/world/ground/`: `SoftGround.h` (a field of heights), `GpuGround.h` (its moving slopes on the GPU, bit for bit), `SoftBody.h`
(a lattice of links), `GroundEcs.h` (entities and the map section). Picture: `engine/render/GroundSurface.h`. Skill:
`skills/world/nemi-soft-ground/SKILL.md`. Demo: `demos/soft-ground`.

## In a map

```json
"ground": {
  "fields": [{"at": [4, 0, 4], "size": [16, 10], "is": "snow", "depth": 0.4, "cell": 0.1,
              "heaps": [{"at": [12, 5], "radius": 2, "height": 0.8}],
              "bodies": [{"is": "clay", "at": [3, 0.5, 3], "size": [0.8, 0.6, 0.8]}]}],
  "loads": {"tank": {"kind": "tracks", "mass": 40000, "width": 0.5, "length": 4, "gauge": 2.5}, "ghost": {"kind": "none"}}
}
```

| field | meaning |
|---|---|
| `at` | the lowest corner, metres: the hard floor under the soft matter |
| `size`, `depth` | metres; depth at most 4 (0.4) |
| `is` | `powder`, `snow`, `mud`, `sand`, `soil`, `clay`, `ash` |
| `cell` | edge of a cell (0.1); boots need 0.05 or less to look like boots. At most 1,048,576 cells |
| `heaps` | hills, or hollows with a negative height |
| `bodies` | `jelly`, `rubber`, `foam`, `flesh`, `dough`, `clay`; `at` counts from the corner of the field, `cells` 1..16 each (6) |

`loads` tells how a unit type presses the ground: `kind` is `feet`, `wheels`, `tracks`, `belly` or `none`, then `mass` in kg, `width`, `length`,
`gauge`, `stride`, `radius` in metres. Units on the ground without an entry walk on two feet with 80 kg; flyers and buildings leave nothing.

`GroundWalker::sink` of a unit is the depth of its last print. A game that wants slow going in deep snow reads it; the engine does not
change the speed by itself. Not here yet: planet maps.

## Grounds

How deep a load sinks into deep matter:

| ground | person, 80 kg | slope that holds | goes to the rim |
|---|---|---|---|
| `powder` | 58 cm | 42° | 5 % |
| `snow` | 13 cm | 50°, steps of 25 cm | 10 % |
| `mud` | 14 cm | 6°, flows back slowly | 85 % |
| `sand` | 3.6 cm | 32° | 75 % |
| `soil` | 0.4 cm | 42° | 45 % |
| `clay` | 2 cm | 56°, steps of 15 cm | 90 % |
| `ash` | 29 cm | 35° | 10 % |

The numbers of a material are set by hand to such depths, they are not laboratory data.

## In C++

```cpp
ground::GroundField field({.size = {200, 200}, .cell = .05f, .material = "snow", .depth = .4f});
const auto t = field.press({.shape = ground::GroundTool::Foot, .at = {5, 5}, .width = .1f, .length = .28f, .load = 800});
field.step();                                             // slopes slide
ground::SoftBody body({.at = {2, 1, 2}, .size = {.6f, .4f, .6f}, .material = "clay"});
body.step(1.f / 60, &field);                              // falls, bends, presses the field
render::GroundMeshes land; land.update(device, field); land.draw(renderer, corner);
```

In a world: `ground::installGround(sim)`, then `GroundVolume`, `GroundBody` and `GroundWalker` on entities. The system `ground.step` is the only
writer of fields and bodies.

## How it works

The ground carries a pressure that grows in a straight line with the depth it is pressed. A tool sinks until all cells under it together
carry its load. Every cell remembers how high it once stood, so pressed ground stays firm and the same step again goes no deeper.
What gives way is packed or goes to the rim; the sum of both and of the heights never changes. Steep sides slide until they hold.

A soft body is a lattice of points. A link pulls back in proportion to its stretch; past the yield limit its rest length follows, which is
the lasting dent. The weight of a body presses the ground below every point that touches it.

[PHYSIS](physis.md) keeps the depth and the melting of snow over a whole map, GRANULAR moves loose cells in a vertical section. This field is for places
where feet, wheels and bodies shape the ground from above.

Simplifications: a wheel does not push matter ahead of it, soft bodies do not touch each other, one field has one material, a body of the
physics engine presses the ground only when the game calls `press`.

## Tools

| operation | what it does |
|---|---|
| `ground_materials` | grounds and bodies, with the depth a person, a car and a tank sink |
| `ground_preview` | walks a load over a field without a game: depth, rim, what is left; saves nothing |
| `ground_set` | sets or removes the section of the open map; checked by the engine, undoable |

## Speed

One move of the slopes of 512x512 cells, all of them, on one x86-64 core: 1.84 ms scalar, 0.74 ms SSE2, 0.38 ms AVX2. Only the part that may still slide is
visited. A soft body of 10x10x10 cells takes 6 ms a tick, one of 6x6x6 about 1.5 ms.

## Checks

CTest `soft_ground`: depth under a plate follows the load within 1 mm for every ground, nothing is lost, slopes come to rest at their angle, every
SIMD backend equals the scalar loop, a saved field has the same future. `soft_body`: free fall, weight on the ground within 3 %, what
comes back and what stays. `ground_map`: steps and ruts of units in a match. `ground_mcp`: the three operations. `soft_ground_demo`: the scene
of the demo. `compute_gpu_vulkan` holds the GPU slopes to the CPU bit for bit.
