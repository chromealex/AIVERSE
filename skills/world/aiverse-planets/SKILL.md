---
name: aiverse-planets
description: Make AIVERSE planet and orbit battle maps - world bodies, planet generation presets, shared or separate layouts, orbit fleets of bots, checksum safety for flat maps.
---

# Planets and orbits

Contract: `docs/planets.md`. A map without `world` / `generate` behaves exactly as before.

1. Bodies: the map's `world.bodies` (star, planet, moon: id, kind, radius, orbit, visual) via `map_set`; `planet_info` reports what the engine sees.
2. Generate: `gen_presets` -> `map_generate {preset: rocky|ocean|moon, players, params}`; `params.layout` `shared` (all players on one body, polar rotational symmetry) or `separate` (an identical planet each); moons get `params.moonResources`. Read the answer: starts, path lengths, connectivity.
3. Heights come from the generator (TerraWeave fields on the sphere: relief and climate biomes;
   `params.heights: "fbm"` only for old maps), not from hand-made formulas: a height function built from bands
   (`abs(z)`, latitude rings) gives straight-edged lowlands that the sea fills as squares on the cube faces.
   Bake a static map with `aiverse_headless --project <dir> --generate rocky --seed N --players 2 --gen-out <map>`
   (the project's first map supplies the bodies; `~/.aiverse/packages/templates/planets/maps/big_planet.json` is made this way).
   The ocean is cut per pixel where the ground is above `seaLevel`; coasts follow the heights at any LOD.
4. TerraWeave on spheres (`skills/workflow/aiverse-terra-first/SKILL.md` applies to planets too):
   relief and land biomes come from `engine/world/TerraWeaveSphere.h` (`heightAtSphere`, `climateAtSphere`,
   `placeOnSphere`); never write a separate planet noise or tree placer. Trees and rocks are TerraWeave
   Arbor / rock prototypes placed per cell by the planet view (`engine/view/game/GamePlanetFlora.*`): body
   `visual.flora` `{"density": 0..1 (0.22 planets, 0 moons), "scale": world units per metre (0.06)}` or `false`.
   Check them on a close screenshot (`AIVERSE_PLANET_CAM=40,20`): trees on land, none in the sea or on steep rock.
5. Water: oceans of planets belong to NEREID (`skills/gameplay/aiverse-nereid-water/SKILL.md`). The planet sea
   uses NEREID's wave model (`engine/render/NereidWaveShaders.h`, the same functions as plane water) sampled
   triplanar on the sphere, with colour by depth, shallow water and foam along the coast, cut per pixel where
   the ground is above `seaLevel`. Change waves or foam in `NereidWaveShaders.h`, not in the planet shader.
   Set the sea with `seaLevel` / the generator's `water`; check the coast on a close screenshot. For gameplay in
   the sea (ships, swimmers, floating wrecks) add `"nereid": true` or `{"depth", "current", "axis"}` to the body:
   the sea becomes a NEREID sphere water body (`NereidSphereWater.h`, docs/planets.md §1). Give the floating
   entities `WaterProbeComponent` + `WaterSphereContactComponent` (+ buoyancy components) from a native module;
   depth, up and buoyancy are radial, the current flows east about the axis, `waves` adds a swell. Naval units get
   probes and splash / wake events automatically. Never write planet-only water code.
6. Cube-sphere terrain: relief and materials with the heightfield tools; check seams between faces on screenshots (`view_focus` on edges).
7. Bots: `rules.ai.invasionSize` sets the orbit fleet; bots build orbital yards when the enemy is reachable only through orbit. `match_run` must show transfers between bodies and a winner (`skills/ai/aiverse-bots-debug` otherwise).
8. Determinism: same seed -> same checksum; sample-game checksums (`tests/checksums/check.sh`) unchanged when engine code is touched.

Runtime library: none. Workflow over the engine MCP map and planet tools.

## World Processes on planets
All World Processes must respect canonical body/face/cell coordinates, seam neighbors, local tangent frames and PHYSIS gravity where applicable. Read `docs/world-processes-planet-compatibility.md`. Shared frame and opt-in gravity APIs are authored; do not claim all mechanics already support planets. Configure radial PHYSIS fields explicitly with correct units and baseline; geometric radial up alone is not actual gravity. Verify flat parity, all faces, seams, distinct bodies and rollback.

### Stage 20I2 — canonical planetary snow columns

Planetary hosts explicitly install `physis::installPlanetSnowpack` (`engine/world/PhysisPlanetSnowIntegration.h`) with immutable sparse `PlanetSnowSeed` coverage (body ID, face, x, y), a canonical Surface provider and a deterministic weather provider. Native scheduling uses the Simulation tick rate and completed tick. `initializePlanetSnowpack` / `advancePlanetSnowpack` are also available at serialized World barriers. No automatic map opt-in; the old planar map snowpack block continues to reject planet maps. Existing planar PHYSIS and its save schema are unchanged. `readMappedPlanetSnowWeather` can consume a committed, active PHYSIS atmosphere cell explicitly associated with the requested planet site by its host; the host supplies body-local 3D wind. No automatic XZ projection, new atmosphere solver or implicit body association.

`PlanetSnowCell` owns exact integer water-equivalent volume and geometric bulk volume, in units of cm² × Q47.16 metres (one unit = 1/(10000 × 65536) m³). Area comes from two canonical CubeSphere reference-shell chord triangles, vertices quantized to mm and area rounded to cm². It is an approximate reference footprint, not exact curved or terrain-slope area; stable under terrain edits. Bounded coverage: 1..4096 sparse cells, reference radius <=1500 simulation metres, positive area <=100000000000 cm² per cell, total <=1000000000000 cm², 10 m SWE capacity. Existing local snow rate/temperature/density policies and rational carries operate on exact volumes, retaining incoming fractions smaller than one SWE depth quantum. Bulk compaction changes volume/height, not mass. Portable overflow-safe proportional transfer and exact water ledger (after = before + accepted - melted); one frozen donor budget and deterministic ordering; canonical cardinal seam neighbors and body-local tangent wind, no cross-body transfer or same-tick cascading. Missing sparse cells are closed. Bulk is normalized to authored density bounds after transport; exact mass conservation is for the quantized water volume, not bulk or analytic sphere area.

Separate opt-in component/resource schemas `physis.planet_snow_cell` / `physis.planet_snowpack_state` v1 persist columns, rates, coverage and tick. Staged load validates authored keys, config, reference radius/resolution/area and bounds; scheduler rejects mismatched completed ticks. A rejected snow batch publishes no snow writes (not a rollback of unrelated earlier systems). World staging/copy, transient planning arrays and sparse lookup require performance profiling. `samplePlanetSnowpack` exposes committed rounded SWE/depth, exact water/melt volume and radial snow top at the cell centre. `terraweave::samplePlanetSnowTerrain` samples the existing canonical ground at a supplied grounded point in the same body/cell and adds snow along radial up. MACRO's existing `applySnowpackCoating` consumes the returned snow sample without becoming simulation authority. Terrain corners/colliders remain unchanged. No live geometry/collision update, seam-blended mesh, automatic Studio authoring, contact compaction or NEREID meltwater delivery yet.

Verification: exact area kernel and standalone oracle Git blobs built with Linux Clang C++20, warnings-as-errors and UBSan, default and portable Fixed multiplication PASS. Each variant: 100000 full-width proportional transfer comparisons to a 128-bit reference, 160000 randomized unequal-area columns with exact water conservation, sub-quantum melt, compaction, 20/60 Hz hour parity (water=646913108, bulk=5390942567). 15 source/identity checks PASS, legacy planar core files unchanged. Native `physis_planet_snowpack` fixture authored for all six faces, reciprocal seams, unequal area, two bodies, stale/wrong-site weather rejection, no cascade, radial sampling, edited substrate, COW/replay/save/restore; full engine/CMake CTest, native topology fixture, Metal/Vulkan, Studio, catalog, geometry/visual/performance acceptance NOT RUN. See `docs/agent-handoffs/physis-snowpack-stage20i2-2026-12-01.md` / `docs/handoffs/macro-stage20i2-planet-snow-2026-12-01.md`.
