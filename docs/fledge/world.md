# Fledge in the engine: world

Code: `game`, `world`, `buildings`, `actor`, `character`, `gameplay`, `strategy`, `bots`. Rules: [Fledge in the engine](../fledge-in-engine.md).

| Part | In Fledge | It took the place of |
| --- | --- | --- |
| Trees: growth towards light, whorls, palms, 16 species; the older recipe of trunk, limbs and twigs; what an old tree loses | `trees.fdg`, `tree_species.fdg` | C++ of `engine/world/TerraWeaveArbor.h`, `TerraWeaveArborGrowth.h`, `TerraWeaveArborForms.h`, `TerraWeaveArborGrownTree.h` |
| Pictures of grown trees: the light in a crown, sprigs, wood and cards for four levels of detail | `tree_foliage.fdg` | C++ of `TerraWeaveArborGrowthMesh.h` |
| The older trees: curves of limbs, bark, roots, needles and leaves, capsules of limbs for collisions | `tree_curves.fdg`, `tree_mesh.fdg` | C++ of `TerraWeaveArborMesh.h`, `TerraWeaveTreeLimbColliders.h` |
| Shoots, leaves and cones on them, copies of whole sprigs | `tree_shoots.fdg` | C++ of `TerraWeaveArborShoots.h`, `TerraWeaveArborCones.h` |
| The whole life of one tree: growth, death, colours, ages to draw it from | `tree_life.fdg` | C++ of `TerraWeaveArborLife.h` |

## Measurements and differences

Linux, x64, Release, GCC. Results are the same to the bit; `tests/fledge/trees.cpp` keeps digests of the C++, `tree_foliage.cpp` and `tree_mesh.cpp`
keep sums of its meshes.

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

- Lights in a crown are compared only with the nodes that are new to them. The C++ began again with all nodes for every light when one
  node was full.
- `GPU-TWIN: exempt` and `SIMD: exempt` for trees: once for each tree when a place loads, and each branch depends on the ones before it.
- Slower than the C++: the light in a crown (1.15), shoots (1.13), a view of a life (1.4), the smallest meshes. An oak as a whole, from growth to its
  mesh, takes a quarter of the time it did.
