# terraweave-grown-plants

Branch `claude/terra-photoreal-vegetation-5.1.0` from `5.1.0`. Owner request: Terra must make photoreal
vegetation for GENESIS. Reader's guide: `docs/terrain/terra-plants.md`.

## What changed

- New headers in `engine/world/`: growth towards light, species, levels, leaf forms, shoots, shoot pictures, grass
  tufts, close-up and dome pictures. `engine/render/TerraWeaveGrownTreeModel.h` makes the render model.
- `TreeProfile` has `grownForm` and `crownRadiusCm`, both 0 by default. `generateTree` hands grown profiles to the
  grower. Nothing else in the recipe path changed.
- `ArborForestAdapter::addPrototype` takes the grown model, a winter model of wood, and far cards with relief.
- `applyBotanicalTexture` resets `uvScale`, because the painted bark repeats twice as often.
- Tool `aiverse_terraweave_plants`, test `terraweave_grown_plants`.

## Checked (Linux x64, clang, Release)

- `terraweave_grown_plants`: integer digests of six species, parents before children, skeleton limits, level outline
  within 18 % and light within 10 % of the near level, model bounds and pictures, winter wood, grass tufts.
- The other Terra tests for arbor, flora, model, forest scene, streaming, tree life and lifecycle, horizon, meadow,
  photo foliage, wind rig, and the Vulkan (lavapipe) and GLES forest renders passed on the same sources over `main`.
  See the evidence report for this branch.
- Frames of a GENESIS host on lavapipe: summer, autumn, winter, blossom. `docs/evidence/terraweave-grown-plants/`.

## Not run

- Mac quick, Metal, Windows, mobile, real GPU timing. `terraweave_photo_mcp` and `terraweave_meadow_mcp`: the editor
  was not built.
- No web demo and no devlog entry yet.
- Digests of the growth are integer, but were only compared on one compiler.

## Known limits

- Far cards of bare trees show the thick branches only.
- No grown larch, willow or palm: their recipes stay.
- The meadow renderer does not use the geometric tufts yet; they are for GLB export.
- A prototype costs about 5 s of one core. Hosts with many species should make them on a worker or keep files.

## Next step

Integrator: Mac quick on the merged tree, frame timing on a real GPU, then the owner's approval.

## Release branch, 2026-12-22

The owner chose to ship these trees in 5.1.0. PR 661 is squashed on `claude/project-thread-l28plj` over main 0dd4c0dcb5; the engine
sources are those of d1f93e9277. Added there:

- `demos/grown-trees`: the engine's growth in WebAssembly with a viewer of its own. `check.cjs` passed in Chromium 159 on a software
  rasteriser (seasons, levels, bare wood, evergreen, seed, height by keyboard, reset, touch). First tree after 1.4 s of loading there;
  leaf pictures of 1024 pixels follow in the background. Not opened in Safari or Firefox, nor on a phone.
- Devlog entry `2026-12-22-terraweave-grown-trees`. Its `verified` text waits for the Mac run.

Next: Metal tests and frame timing on the Mac, then fresh evidence for the manifest.
