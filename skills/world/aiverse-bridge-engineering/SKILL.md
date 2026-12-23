---
name: aiverse-bridge-engineering
description: Generate ARCHON engineering bridges (16 constructive schemes x 5 material systems, unified LOD0-3 GLB, adaptive STRATA high-poly), attach them to spline roads (RoadView + RoadDecks movable drawbridge passability), and bind river piers & floating pontoons to NEREID water flow deflection and buoyancy. Also how to choose a scheme for a span, bridges longer than 320 m, clearances and grades, cost per detail level and known traps.
---

# aiverse-bridge-engineering

Use whenever a map needs road, rail, pedestrian, fortress, industrial, or military bridges over rivers, gorges, canals, or harbors. All water remains owned by **NEREID** and terrain by **TerraWeave** — never fake water planes or custom bridge physics.

## 16 Constructive Schemes (`scheme`)

| Scheme id | Engineering description | Typical span / use |
|---|---|---|
| `beam` | Simple-span beam bridge (разрезной балочный) | Short crossings (12–40 m) |
| `continuous-beam` | Continuous haunched girder over piers (неразрезная балка с вутами) | Highway / urban river crossings |
| `cantilever` | Gerber cantilever wings + suspended drop-in center span | Medium–long navigable spans |
| `frame` | Rigid frame with inclined concrete/steel legs (рамный) | Gorges, highway overpasses |
| `frame-suspended` | Rigid frame + central suspended span (рамно-подвесной) | Wide valleys / canals |
| `arch-under` | Deck arch (езда поверху) — classic stone viaduct / concrete arch | Historic towns, gorges, rail |
| `arch-through` | Tied through-arch with vertical hangers (езда понизу) | Wide river crossings |
| `truss-deck` | Spatial Warren/Pratt truss beneath the deck (ферма снизу) | Deep gorges, industrial rail |
| `truss-through` | Overhead through-truss with portal wind bracing (ферма сверху) | Classic military / steel river bridges |
| `cable-stayed` | Twin H-pylons + fan stay cables (вантовый) | Modern wide rivers (60–240 m) |
| `suspension` | Portal towers, parabolic catenary cables, shore anchorages & stiffening truss | Major long crossings (80–320 m) |
| `combined` | Tied arch + under-deck stiffening truss + network stay hangers | Landmark heavy-load spans |
| `movable-bascule` | Twin-leaf counterweighted bascule drawbridge + operator towers + gates | Navigable urban rivers (`openFraction` 0..1) |
| `movable-lift` | Vertical-lift truss span between twin steel lift towers + counterweights | Industrial ports (`openFraction` 0..1) |
| `movable-swing` | Horizontal swing span rotating up to 84° on central circular river pier | Canals & harbors (`openFraction` 0..1) |
| `pontoon` | Floating pointed-prow pontoons + mooring piles + hinged shore ramps | Tactical river crossings (NEREID buoyancy) |

## 5 Material Systems (`material`)

- `steel` — steel I-beams, Warren trusses, gusset plates, rivets (STRATA), cables, concrete river piers.
- `rc-prestressed` — slender trapezoidal prestressed concrete box girder (`L/19`).
- `rc-precast` — parallel precast concrete T-beams on concrete pier caps (`L/13`).
- `stone` — carved stone masonry arches, spandrel walls, parapet walls, cutwater piers.
- `timber` — timber beams, planked deck, timber pile bents / pontoon saddles.

## MCP Authoring Workflow

1. **Standalone GLB Asset (`bridge_generate`)**:
   Writes `<project>/content/GeneratedBridges/<name>.glb` and returns exact `piers[]`, `pontoons[]`, `gates[]`, `clearNavigationHeight`, and `trafficPassable`:
   ```json
   {
     "name": "river_truss_crossing",
     "scheme": "truss-through",
     "material": "steel",
     "length": 64,
     "height": 9.5,
     "width": 10.5,
     "spans": 2,
     "waterLevel": 2.4,
     "footingDepth": 2.0,
     "detail": "lod"
   }
   ```
   For movable bridges (`movable-bascule`, `movable-lift`, `movable-swing`), pass `"openFraction": 0.0` (closed, `trafficPassable: true`) or `0.65` (raised/swung for ships, `trafficPassable: false`).

2. **Spline Road Integration (`road_edge_set`)**:
   Attach any of the 16 bridge schemes directly to an elevated road edge (`y > 1.5 m`):
   ```json
   {
     "edge": 10,
     "bridge": {
       "scheme": "cable-stayed",
       "material": "steel",
       "spans": 3,
       "open": 0.0,
       "waterLevel": 2.5
     }
   }
   ```
   `RoadView` renders the full spline-deformed ARCHON bridge geometry instead of plain concrete boxes, and `roadDecks()` automatically blocks vehicle deck traffic whenever a movable bridge has `open >= 0.05`.

3. **Native ECS + NEREID Water Integration (`engine/buildings/BridgeWorldIntegration.h`)**:
   - `buildBridgeSpecFromWaterAndTerrain(world, bankA, bankB, scheme, material, width, clearance, terrainFn)` queries live NEREID `sampleWater()` and TerraWeave elevations to auto-solve `length`, `deckHeight`, `waterLevel`, and `footingDepth`.
   - `attachBridgeToNereid(world, riverEntity, bridge, worldOrigin, bridgeId)` automatically registers:
     - `WaterFlowObstructionComponent` on every river pier (`inWater == true`) so NEREID currents physically deflect around pier cutwaters.
     - `WaterBuoyancyComponent` + `WaterProbeComponent` + `WaterForceComponent` on every floating pontoon hull.
   - `setRoadDrawbridgeOpen(roadNetwork, edgeId, openFraction)` synchronizes movable span passability.

## Choosing the scheme

Decide by the span between supports, not by the total length. These lengths looked right on real city bridges and are
not limits of the generator:

| What is known | Scheme, material | Span that looks right |
|---|---|---|
| Short street or trestle bridge | `beam` | 18 m |
| Nothing but length and width, over 60 m | `continuous-beam`, `rc-prestressed` | 46 m |
| Old stone bridge or viaduct | `arch-under`, `stone` | 19 m |
| Concrete or steel arch below the road | `arch-under` | 42 m |
| Railway or industrial crossing | `truss-deck` (deep valley), `truss-through` (little room below) | 70 m |
| Deep girders, wide navigable middle | `cantilever`, `frame-suspended` | 3 spans up to 350 m, then 90 m each |
| One large arch over the road | `arch-through` | up to 170 m |
| Two pylons | `cable-stayed` if modern, `suspension` if the main cable hangs between them | 3 spans |
| Opening span | `movable-*` for the opening part only | see below |

- `spans: 0` lets the generator decide. Three spans of the tall, cantilever, bascule and lift schemes are split
  22 / 56 / 22 % of the length, any other count is equal.
- `cable-stayed` puts a pylon on every inner pier: `spans: 2` is one pylon in the middle (Erasmusbrug has one, off
  centre), `spans: 4` is three small ones. `spans: 1` has no pylon at all.
- `suspension` always has two towers. Use 0, 1 or 3 spans: 2 adds a pier in the middle of the main span, 4 and more
  stand piers under the main cable.
- `movable-swing` always has its one pier in the middle.
- A long bridge that opens is several bridges: fixed spans, one short opening part, fixed spans. Tower Bridge is
  `continuous-beam` 82 m, `movable-bascule` 61 m, `continuous-beam` 82 m. Never make a whole 240 m bridge `bascule`.
- Known pairs: Brooklyn Bridge `suspension` + `stone`; Krymsky Bridge in Moscow `suspension` + `steel`, 47.5 + 168 +
  47.5 m; Erasmusbrug `cable-stayed` + `steel`. Tell the user when a scheme or pier spacing is a guess.

## Limits, and bridges beyond them

`generateBridge()` (`engine/toolkit/BridgeGenerator.h`) rejects length outside 12..320 m, width outside 4..36 m, deck
outside 2..45 m and more than 12 spans: check the result and read `error`. It does **not** reject water above the deck.
It returns `clearNavigationHeight` 0 instead, so compare `waterLevel` with `deckHeight` yourself.

`road_edge_set` clamps instead of rejecting:
- a raised stretch over 320 m is stretched along the road: at 900 m piers and pylons are 2.8 times too thick;
- a deck more than 45 m above the ground gets piers that end in the air, a road over 36 m gets a narrower bridge;
- the ground is asked once, under the middle of the stretch, so look at the piers of an uneven valley.

For longer bridges build the mesh in native code:
- **Suspension and cable-stayed: one bridge at a scale.** Generate it `k` times smaller and multiply positions by `k`.
  Towers, cables and piers grow with it, which is right for a large bridge. Beyond `k` of about 4 use an own model.

  ```cpp
  #include "engine/toolkit/BridgeGenerator.h"
  using namespace aiverse::lib::systems;

  // Metres in, metres out; origin on the bed at the first bank, x along the bridge.
  GeneratedBridge largeHangingBridge(const BuildingStyle& style, float length, float width, float deck, float water) {
      const float k = std::max({length / 320.f, width / 36.f, deck / 45.f, 1.f});
      BridgeSpec q;
      q.scheme = BridgeScheme::Suspension;
      q.length = std::min(length / k, 320.f);
      q.width = std::clamp(width / k, 4.f, 36.f);
      q.deckHeight = std::clamp(deck / k, 2.5f, 45.f);
      q.waterLevel = std::clamp(water / k, 0.f, q.deckHeight * .75f);
      q.footingDepth = .5f;
      q.sidewalks = q.streetLamps = false;  // these would be k times too large
      auto b = generateBridge(style, q);
      if (!b) return b;
      const float across = width / q.width;
      for (auto& v : b.structure.mesh.vertices) { v.pos[0] *= k; v.pos[1] *= k; v.pos[2] *= across; }
      return b;
  }
  ```

  Bounds, colliders, gates, piers and pontoons stay in small metres: scale the ones you use the same way.
- **Girders, arches and trusses: a row of pieces** of at most 8 spans at true size. Let every piece but the first
  begin one span early and drop that span, so that the joint gets a pier and not the abutment of a bank. Leave out the
  abutments of the inner ends.
- **Piers at given places:** the generator spaces them equally. Move vertices along x piecewise between
  `bridgeDetail::computeBridgeSpanJoints(spec)` and the wanted places, and keep about 2.4 m on each side of a pier
  unstretched, or the pier changes its thickness.
- **Own road on top:** drop the triangles between the underside of the deck and the top of the railing, or two decks
  lie in one plane.

## Height, clearance and approaches

- `clearNavigationHeight` is computed from the girder depth. Under `truss-deck` the truss hangs lower (2.3 m lower at 40 m
  spans) and under `arch-under` only the middle of the span is that high (3.6 m lower at a quarter of a 40 m span).
  Take the clearance from the mesh for these two.
- Room to leave under a deck, its own thickness included: road 5.7 m, railway 7.2 m, footway 4.2 m. A bridge over water
  needs at least 4.5 m if the banks have room for the climb. A tall bridge over 300 m that ships pass was drawn well
  with a deck raised by 3 % of its length, 6 to 48 m. That is an estimate, not a rule of shipping.
- Grades, comfortable and steepest: railway 2.5 / 5 %, main road 4.5 / 8 %, street 6 / 11.5 %, footway 7 / 15 %. The road
  network reports more than 12 %. A deck 6 m up on a street needs about 100 m of approach on each side.
- Parallel carriageways of one crossing are one bridge at one height. Where bridges cross, the one with more room to
  climb goes above.
- Put no pier on a street, a track or a quay below: shift a guessed pier by 4 to 12 m along the bridge.
- Height maps from satellites often contain the bridge itself as a wall of earth across the river. Lower the terrain to
  the water where the map says water, or the deck disappears in it.
- In a streamed world let the cell that holds the middle of a bridge build all of it, and let its neighbours draw
  nothing there.

## Cost and distance

Triangles of one bridge, 14 m wide (one thread of a cloud x64 machine: 0.1 to 1.3 ms for a standard one):

| Length | `standard` | `lod2` | `lod3` | `strata` |
|---|---|---|---|---|
| 60 m | 1.8 to 7.4 thousand | 0.3 to 2.4 | 0.2 to 2.2 | 4 to 21 |
| 120 m | 2.6 to 13 | 0.4 to 3.7 | 0.3 to 3.6 | 7 to 37 |
| 320 m | 5.5 to 25 | 0.5 to 5.2 | 0.4 to 5.1 | 16 to 63 |

- `continuous-beam` is the heaviest, `truss-deck` loses most at a distance.
- `lod1` is the same mesh as `standard`, so a `lod` file holds three levels: full, 110 px and 50 px.
- `road_edge_set` bridges always use `standard`. For many bridges in view place GLB files with `detail: "lod"`.
- Stay cables are 17 cm thick and break into dots from about 500 m. `lod2` and `lod3` keep fewer stays of the same
  thickness, so widen or fade them yourself if they matter in the view.
- Generate on a loading thread, and ask terrain heights on a coarse grid for far bridges: a query at every point of the
  road cost more than the bridge.
- Some triangles (48 to 168 of a bridge) are wound against their normals. When reading `structure.mesh` directly,
  turn a triangle whose winding disagrees with its vertex normals, or draw it two-sided. `RoadView` already does.

## Look before you finish

Take a screenshot from the water, from the bank along the deck and from far away. Check that every pier reaches the bed,
no pier stands in a road, the deck meets the road at both ends without a step, boats fit under the middle span, and
towers do not stand on land by mistake.

## CLI & Interactive Testing

- CLI export: `aiverse_building_export --style engine/assets/building-styles/industrial-steel.json --bridge cable-stayed --bridge-material steel --size 80 10.5 12 --bridge-spans 3 --water-level 2.5 --detail lod --out bridge.glb`
- Zero-recompile browser workbench (Tab «Мосты (16)»): `python tools/buildings/building_workbench.py`
- CTests: `library_bridge_generator`, `bridge_world_integration`.
