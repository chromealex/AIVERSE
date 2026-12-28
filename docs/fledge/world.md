# Fledge in the engine: world

Code: `game`, `world`, `buildings`, `actor`, `character`, `gameplay`, `strategy`, `bots`. Rules: [Fledge in the engine](../fledge-in-engine.md).

| Part | In Fledge | It took the place of |
| --- | --- | --- |
| Trees: growth towards light, whorls, palms, 16 species; the older recipe of trunk, limbs and twigs; what an old tree loses | `trees.fdg`, `tree_species.fdg` | C++ of `engine/world/TerraWeaveArbor.h`, `TerraWeaveArborGrowth.h`, `TerraWeaveArborForms.h`, `TerraWeaveArborGrownTree.h` |
| Pictures of grown trees: the light in a crown, sprigs, wood and cards for four levels of detail | `tree_foliage.fdg` | C++ of `TerraWeaveArborGrowthMesh.h` |
| The older trees: curves of limbs, bark, roots, needles and leaves, capsules of limbs for collisions | `tree_curves.fdg`, `tree_mesh.fdg` | C++ of `TerraWeaveArborMesh.h`, `TerraWeaveTreeLimbColliders.h` |
| Shoots, leaves and cones on them, copies of whole sprigs | `tree_shoots.fdg` | C++ of `TerraWeaveArborShoots.h`, `TerraWeaveArborCones.h` |
| The whole life of one tree: growth, death, colours, ages to draw it from | `tree_life.fdg` | C++ of `TerraWeaveArborLife.h` |
| Leaves: outline, veins, relief down to pores, for 18 species; sprigs and boughs of them; their pictures for cards | `leaf.fdg`, `sprig.fdg`, `sprig_picture.fdg` | C++ of `TerraWeaveLeafForm.h`, `TerraWeaveLeafSprig.h`, `TerraWeaveSprigAtlas.h` |
| Close-ups: real leaves, skins of leaves and bark, the stem of a palm | `plant_macro.fdg` | C++ of `TerraWeavePlantMacro.h` |
| Far plants: pictures from a dome of directions | `plant_far.fdg` | C++ of `TerraWeavePlantImpostor.h` |
| Tufts of grass, sedge and flowers, and their picture | `grass_tuft.fdg`, `grass_strip.fdg`, `grass_picture.fdg` | C++ of `TerraWeaveGrassTuft.h` |
| Where rocks lie | `rocks.fdg` | C++ of `TerraWeaveRocks.h` |
| Water of the simulation: what a pool or river covers, currents, banks, waves of a round planet, joints and falls of rivers | `water.fdg` | C++ of `engine/world/nereid`: `NereidFootprintDistance.h`, `NereidCurrentField.h`, `NereidRiverGrade.h`, `NereidFlowObstacles.h`, `NereidSphereWater.h`, `NereidConfluenceFlow.h`, `NereidCascadeFlow.h`, `NereidBuoyancySystems.h` |
| Floods along rivers; banks that wash away and sand that settles | `flood.fdg`, `shore.fdg` | C++ of `NereidFloodRouting.h`, `NereidErosion.h`, `NereidSedimentTransport.h`, a part of `NereidPlanetSedimentTransport.h` |
| Pools and rivers from the wet cells of old maps | `water_cells.fdg` | C++ of `NereidRasterImport.h` |
| The surface of pools, rivers and falls to draw | `water_sheet.fdg` | C++ of `NereidWaterSurfaceMesh.h`, `NereidCascades.h` |

## Measurements and differences

Linux, x64, Release, GCC. Results are the same to the bit; `tests/fledge/trees.cpp` and `water.cpp` keep digests of the C++, `tree_foliage.cpp`, `tree_mesh.cpp`
and `plants.cpp` keep sums of its meshes and pictures.

| Work | Before | Now |
| --- | --- | --- |
| An oak grows, 29742 nodes | 311 ms | 57 ms |
| A London plane grows, 16029 nodes | 177 ms | 26 ms |
| A spruce grows, 25179 nodes | 6.5 ms | 5.1 ms |
| A small tree by recipe, near and far | 0.78 us, 0.21 us | 0.82 us, 0.26 us |
| A tree by recipe with all twigs | 11.0 us | 10.1 us |
| Dead wood of that tree | 3.7 us | 4.3 us |
| Light and sprigs of a grown oak | 21.5 ms | 24.8 ms |
| Its mesh: near, middle, far | 4.7, 2.65, 2.3 ms | 4.8, 1.6, 1.2 ms |
| Meshes of ten older species, 120 trees | 278 ms | 121 ms |
| Their meshes at an age, 144 trees | 559 ms | 268 ms |
| Capsules of their limbs, 120 trees | 4.55 ms | 4.45 ms |
| Shoots of 80 crowns, 1.35 million leaves | 137 ms | 155 ms |
| Copies of sprigs, cones, plans of a life | 12.7, 3.3, 14.6 ms | 11.6, 1.4, 13.6 ms |
| 3200 views of a life | 32 ms | 46 ms |
| Close-ups of plants: sprigs, their pictures | 0.12, 9.0 s | 0.14, 7.4 s |
| Skins of leaves, bark, bark of a palm | 228, 756, 175 ms | 215, 741, 176 ms |
| Meshes of plants close by, tufts of grass | 270, 601 ms | 211, 745 ms |
| Pictures of grass | 13.6 s | 11.9 s |
| Pictures of plants far away, two sets | 2.72, 2.17 s | 3.24, 2.37 s |
| Where 123492 rocks lie | 82 ms | 89 ms |
| Is a place in the water, how far is the bank | 211, 487 ns | 156, 354 ns |
| Current at a place: open, past obstacles | 847, 73 ns | 919, 87 ns |
| Height of a river, joint of rivers, a fall, wave of a planet | 97, 1112, 1436, 242 ns | 226, 1788, 2009, 369 ns |
| A bank washes away, sand settles | 154 ns, 78 us | 195 ns, 72 us |
| A flood runs down | 186 us | 202 us |
| Boxes and rings from the cells of a map | 19.8 us, 3.4 ms | 16.4 us, 1.6 ms |
| Meshes of a pool and of a fall | 147, 10 us | 174, 12.5 us |
- Leaves, grass and rocks against the old C++ built by Clang: 123492 rocks, all sizes, close-ups, skins, sheets, bark, far plants and the pictures of 20
  species of 21 are the same to the bit. In 14 of 135 meshes of grass a few numbers have another last bit, because GCC works out powers of
  constants itself. The skin of an acacia leaflet now ends at the edge of the leaflet; the C++ took the edge of the whole leaf for it (3 %
  of the pixels, at most 60 of 255).
- A sprig is not kept in C++: `LeafSprig` is its species, seed, form and size, and Fledge makes it again (0.05 ms) where it is drawn.
- Lights in a crown are compared only with the nodes that are new to them. The C++ began again with all nodes for every light when one
  node was full.
- `GPU-TWIN: exempt` and `SIMD: exempt` for trees: once for each tree when a place loads, and each branch depends on the ones before it.
- Slower than the C++: the light in a crown (1.15), shoots (1.13), a view of a life (1.4), sprigs (1.16), tufts of grass (1.24), pictures of plants far
  away (1.1 to 1.2), rocks (1.1), the smallest meshes. The times of one run differ by a tenth or more on the shared machine. An oak as a whole, from growth to its
  mesh, takes a quarter of the time it did.
- Water: all numbers of the simulation are the same to the bit. The 2973 meshes of water have the same points and triangles; a place differs by at most
  0.02 mm, because GCC joined multiplications and additions differently.
- Water, slower: single questions that take less than 2 us, by the 20 to 80 ns of a call from C++ with its lists. The systems that ask them move to
  Fledge with the ECS, and then nothing crosses the border.
