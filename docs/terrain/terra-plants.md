# Terra plants: from a forest to a leaf

One generator makes a plant for every distance. The outline of a leaf and its surface are functions
(`TerraWeaveLeafForm.h`), so a card, a mesh and a close-up show the same leaf and approach only adds detail.

| Header (`engine/world/`) | What it does |
| --- | --- |
| `TerraWeaveArborGrowth.h`, `TerraWeaveArborForms.h` | growth towards light, whorls, bushes; integers only; species |
| `TerraWeaveArborGrowthMesh.h` | wood, sprig places with crown light, three levels |
| `TerraWeaveLeafForm.h`, `TerraWeaveLeafSprig.h`, `TerraWeaveSprigAtlas.h` | leaf, shoot, pictures of the shoot |
| `TerraWeaveGrassTuft.h` | grass, sedge, flowers as geometry, no alpha |
| `TerraWeavePlantMacro.h` | sprigs with real leaves, skins, repeating micro relief of leaf and bark |
| `TerraWeavePlantImpostor.h` | pictures from a dome of directions; also measures cover and light of a level |

Presentation only: nothing here is authoritative. Growth is deterministic, meshes use floats.

## Export

`tools/terrain/plants.cpp` writes GLB. It needs no engine library:

```
clang++ -std=c++20 -O2 -I. tools/terrain/plants.cpp -o plants -pthread
./plants --out OUT --species oak,spruce --pack trees --materials VEGETATION_TEXTURES
./plants --out OUT --tufts fescue,sedge --pack meadow
./plants --out OUT --species oak --levels macro --atlas 1536
```

`VEGETATION_TEXTURES` is the `textures` folder of the `vegetation-pbr` package (bark).

- Meshes: `species.variant.level`. Metres, y up, foot at the origin. Normal maps are +y up.
- Albedo is brightness without hue, mean about 0.62. Multiply by the colour of the leaf.
- `surface` picture: r transmission, g roughness, b wood (do not tint).
- `_OPEN` light that reaches the place in the crown, for ambient light. `_SWAY` freedom in the wind.
  `_DRY` (grass) 0 leaf colour, 1 straw; on petals 1 is the disc.

| Level | Triangles of a tree | Use |
| --- | --- | --- |
| film | 50-150 thousand | offline |
| 0 | up to 16 thousand | the nearest trees |
| 1 | about 4 thousand | from 30 m |
| 2 | about 500 | from 100 m |

A thinned level keeps the best lit sprig of every group, enlarges it towards its own stem and gives it the mean
light of the group. That holds outline, cover and brightness.

## Close-up

`--levels macro` writes for a tree or bush:

- `species.macro.glb`: `species.sprig.0..3`, the four sprigs of the atlas with real leaves, in the frame of the
  card: stem from the origin along +y, upper side +z. Material `leaf` holds four skins in a 2 x 2 sheet;
  `skinCm` in its extras is the size of one sheet cell.
- `species.variant.places.bin`: every sprig of the tree, 16 bytes, little endian: int16 x, y, z in cm; uint8 cell;
  uint8 light; int8 x3 direction of the stem; int8 x3 upper side; uint16 size of the card in mm. A mesh is scaled by
  size / `card` (extras of the GLB). Near the camera draw cards from this list and meshes for the nearest ones.
- `micro.leaf`, `micro.blade` (8 mm, r brightness around 0.5, g stomata, b hairs) and `micro.bark-rough`,
  `micro.bark-smooth` (20 cm, r brightness, g moss, b lichen). All repeat. Albedo x 2r, normals add up.
