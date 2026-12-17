# Runtime deformation in 5.1.0

A plate can bend in several places and expose a cable bundle only where the shell moves.
The same game ECS component stores per-entity controls for 3D models and sprites. GameCore samples those controls for contacts at runtime.

![Closed panel rendered on Metal](handoff/studio-html5/deformation-intact.png)
![Two local displacements reveal only the left coils](handoff/studio-html5/deformation-damaged.png)

## Author a 3D model

Use a rigid imported model with dedicated shell and interior meshes. Bake transforms so the
mesh coordinates share a local origin and axes. Subdivide the shell near expected impact areas.
A point moves existing vertices. A small radius that contains no vertices cannot form a dent.
Interior parts must already exist as named mesh nodes. Use separate mesh primitives for these
parts. Do not instance the shell mesh as an interior part.

In **Studio → Rules → Types → 3D deformation**, add as many points as needed. Set each local
position, radius, push vector and strength. Add interior parts by node name, local sample position
and threshold. Apply to model saves the type defaults. Use an empty list of points to keep a
pristine shell until runtime. Preview HP tests thresholds at a given fraction of health. The panel
reports the calculated visibility of named zones. Check node names and the rendered shape in Play.

Set `types.plate.view.deformation` via `rules_set` or the rules editor. An empty object enables
runtime deformation for a 3D type without initial points. Keep the existing `view.model`.

```json
{
  "byHealth": false,
  "points": [
    {"x":-0.5,"y":0,"z":0,"radius":0.95,"dx":0,"dy":0,"dz":-1,"strength":0.51},
    {"x":0.72,"y":0.5,"z":0,"radius":0.43,"dx":0,"dy":-1,"dz":0,"strength":0.19}
  ],
  "interiors": [
    {"node":"left","x":-0.5,"y":0,"z":0,"threshold":0.1},
    {"node":"right","x":0.5,"y":0,"z":0,"threshold":0.1}
  ]
}
```

For each point the displacement is the push vector times nonnegative strength times
`max(0, 1 - distance² / radius²)²`. Default vector is (0,1,0), default radius 0.45,
default strength 1. Coordinates and displacement use mesh units. Overlaps add at the original
position. Opposite pushes can cancel. With `byHealth` the sum scales by the fraction of health lost.
Each interior subtree becomes visible when displacement magnitude at its anchor is positive and
reaches its threshold (default 0.01). Assign separate nodes and increasing thresholds for successive
layers of damage. The coils in the second image use these anchors. No new interior geometry is generated.

The MCP tool `object_deformation_preview` accepts this object as `recipe` plus optional `hp` in 0–1.
It returns active point count and interior visibility. Use `rules_get` to check saved data.

## Runtime ECS

Include `engine/game/ObjectDeformation.h`. GameCore registers the persistent schema
`game.deformation` version 1 for authored deformable types, maps with `components.Deformation`
or projects setting `objectDeformation: true`. For 3D also opt the asset into dedicated geometry
with `view.deformation`. Use `sprite.deformation` for upright or billboard sprites. A placed entity
can start with `components.Deformation` containing its own points, grid and health setting.
Interior node definitions belong to the asset type.

A native system declares a write to `game::ObjectDeformation` and structural access for add/remove.
Run changes during simulation setup or a simulation tick. Pass a full shape when replacing the component.
To edit one point, copy the current immutable shape, change it and publish the copy.

```cpp
using namespace aiverse;
game::DeformationShape next;
if (auto* current = world.tryGetConst<game::ObjectDeformation>(entity); current && current->shape)
    next = *current->shape;
game::DeformationPoint hit;
hit.x = Real::fromRatio(-1, 2);
hit.radius = Real::fromRatio(3, 4);
hit.dy = Real{};
hit.dz = Real::fromInt(-1);
hit.strength = Real::fromRatio(2, 5);
next.points.push_back(hit);
game::setObjectDeformation(world, entity, std::move(next));
// To restore the type defaults later
game::clearObjectDeformation(world, entity);
```

For sprites, pass `true` as the fourth argument to validate sprite ranges. Set `columns` and
`rows` on the same shape. Positions use the normalized 2D frame, strength is 0–1 and the
[grid limits](game-format.md#sprite-deformation) still apply. Clearing the component restores
type defaults. An explicit empty point list suppresses deformation for just that instance.

Simulation Lua uses the same component. Omitted fields keep their current values, initially
the type defaults. The points array, when present, replaces the whole list. Use integers or
`fx` values in simulation scripts.

```lua
game.set_deformation(plate, {points={
    {x=fx("-0.5"),radius=fx("0.75"),dy=0,dz=-1,strength=fx("0.4")}
}})
game.set_deformation(sprite, {columns=24,rows=12})
game.set_deformation(plate, nil)
```

## Rendering and limits

Scene projection shares immutable controls across frames. Sprite packets retain the selected
mesh for secondary cameras. For 3D the view retains the source geometry and builds a separate
vertex stream per changed instance. The CPU path updates positions and tangent frames and reuses
the stream until inputs change. The compute twin in `engine/render/PointDeformation.h` uses one
kernel body for Metal and GLSL. The Metal test checks positions, tangents and bitangents against
CPU with maximum vector error below 0.0001. The runtime draw path currently uses CPU-baked streams.
The dedicated stream requires Metal or a compatible Vulkan backend. Only Metal has been tested.
Baked animation, combinations with authored morph targets, independently transformed mesh spaces
and pooled geometry are outside the supported 3D path. A large displacement may exceed original
culling bounds. Very strong or conflicting 3D controls can cause self-intersection. Point count is
limited by available resources and document/save budgets. Work per rebake scales with vertices
times points. Grid controls affect sprites only.

See `tests/render/object_deformation.cpp` for ECS, persistence, independent instances and the
offscreen Metal comparison. Run CTest cases `object_deformation` and `object_deformation_metal`.

## Runtime contacts

In Studio open **Rules → Types → Sprite deformation** or **3D deformation**. Leave
**Deform collision body** checked, apply the recipe and run Play. To keep the original
body, set `collision: false` on the type's deformation object. Both native ECS updates
and simulation Lua change the same component. Clearing it restores the authored points.

For example, on a model facing +X with scale 1 and gameplay radius 0.5, set
`view.deformation` to the following object. The +X contact moves to 0.25 while
the opposite side remains at 0.5.

```json
{"collision":true,"points":[{"x":0.5,"y":0,"z":0,"radius":0.5,"dx":-1,"dy":0,"dz":0,"strength":0.25}]}
```

Unit separation and projectile contacts sample the original disk or sphere in the contact
direction. Each local push contributes its radial component times strength and squared
falloff. Health scales the sum for `byHealth`. The resulting radius is clamped between
zero and twice the base radius. World-aware ColliderShape queries and camera sweeps adjust
circle and capsule width while retaining the spine and height. For native queries use
`colliderGap(world, entity, shape, position, point)` with a GameCore unit.

Sprite gameplay maps U and V onto local east and south regardless of camera rotation.
A push uses up to 0.44 times the point radius in UV per unit strength. Screen picking
uses the projected deformed grid outline. Ground decals are excluded. Grid resolution
and the rendering fold guard do not affect simulation. Keep contact points near the
gameplay boundary. A dent entirely inside that boundary may only change appearance.
Narrow grazing hits can fall between projectile sweep samples. This approximation
does not rebuild Box3D meshes, add bodies for revealed interiors, or change terrain,
pathfinding or 3D selection bounds.

GPU-TWIN: exempt — individual contact queries refine candidates from the existing spatial
index using simulation Real. No mesh readback or additional simulation pass is needed.
