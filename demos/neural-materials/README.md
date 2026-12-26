# Materials compressed by a network

Three vases of one surface: the source maps, the detail tier and the small tier of `render::neural` (docs/neural-materials.md). The buttons change the
surface and bring the camera to one vase; the slider moves the light around, where wrong relief would show first.

`content/` holds the source maps and the compressed ones. The wood is `museum/textures/wood_*`, the tiles are `museum/textures/blocks_*` at half size.
To make them again:

```sh
for tier in detail small; do
  aiverse_neural_bake museum/textures/wood_albedo.png museum/textures/wood_normal.png museum/textures/wood_orm.png demos/neural-materials/content/wood $tier 9000
  aiverse_neural_bake museum/textures/blocks_albedo.png museum/textures/blocks_normal.png museum/textures/blocks_orm.png demos/neural-materials/content/blocks $tier 9000 1
done
```

`Exhibits.h` / `Exhibits.cpp` hold the scene without a device, `View.cpp` draws it. Frames of a scripted run: `aiverse_neural_materials_demo_native PREFIX
3=0 shot:wood 0=1 wait:4 shot:tiles 1=2 wait:4 shot:near` (widgets: 0 surface, 1 camera, 2 light, 3 turn).

Build: `bash demos/neural-materials/build.sh "$WEB_BUILD" "$OUT"`. Check and publish: `demos/shared/README.md`.
