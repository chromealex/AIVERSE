---
name: aiverse-bridge-engineering
description: Generate ARCHON engineering bridges (16 constructive schemes x 5 material systems, unified LOD0-3 GLB, adaptive STRATA high-poly), attach them to spline roads (RoadView + RoadDecks movable drawbridge passability), and bind river piers & floating pontoons to NEREID water flow deflection and buoyancy.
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

## CLI & Interactive Testing

- CLI export: `aiverse_building_export --style engine/assets/building-styles/industrial-steel.json --bridge cable-stayed --bridge-material steel --size 80 10.5 12 --bridge-spans 3 --water-level 2.5 --detail lod --out bridge.glb`
- Zero-recompile browser workbench (Tab «Мосты (16)»): `python tools/buildings/building_workbench.py`
- CTests: `library_bridge_generator`, `bridge_world_integration`.
