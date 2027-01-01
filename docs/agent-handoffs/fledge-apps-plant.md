# fledge-apps, stage 8: plants from photos

Owner: apps. Branch `claude/project-thread-cysi54`, after docs/agent-handoffs/fledge-apps-ground.md, target `6.0.0`.

- `apps/editor/fledge/plant.fdg` behind `apps/editor/fledge/Plant.h`: the cutout, the preview without backdrop, the normal map, the
  colour under the flower head, the stem at the soil, the crossed cards and the closed flower head.
- `tools/terrain/PhotoFoliage.cpp` keeps the settings, the files, the wind and catalog JSON, the material and the calls of engine C++:
  decoding, the silhouette, tangents, bounds and the GLB.

Results (Linux container, GCC, -O2): 240 random photos with random settings through the C++ before and through Fledge. 236 packs (GLB, wind,
catalog) and all previews are equal byte for byte, 4 photos are refused with the same text. The time is the same. `fledge test` 2 of 2.
`tests/terraweave_photo_foliage.cpp`, compiled by hand, passes.

NOT RUN: CTest `terraweave_photo_foliage`, a build in float mode, WebAssembly, MSVC, macOS, iOS, Android.
