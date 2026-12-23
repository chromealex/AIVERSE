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
- No grown larch or willow: their recipes stay.
- The meadow renderer does not use the geometric tufts yet; they are for GLB export.
- A prototype costs about 5 s of one core. Hosts with many species should make them on a worker or keep files.

## Next step

Integrator: Mac quick on the merged tree, frame timing on a real GPU, then the owner's approval.

## Palm, savanna and street trees (branch `claude/terra-palm`, after #661)

- `ArborCrown::Palm`: coconut palm from fronds in overlapping folded cards, stalks and nuts as geometry, leaf scars on the trunk. Street trees linden, maple, plane, chestnut, poplar, blue spruce and silver birch carry boughs of about a metre on their cards (`TerraWeaveCardSprig.h`). Close-up strips of feathered leaves with painted leaflets (`TerraWeavePlantMacro.h`).
- The far level gives back more of the area lost by thinning (`grow` .95): its outline is now .84 to 1.04 of the near one, it was .82 to .85 for birch, pine and acacia. After merging 5.1.0 birch had failed the 18 % limit by a hair.
- Run on Linux: `terraweave_grown_plants` passed. Not run: Mac quick, Metal forest, real GPU timing.
- Next: Mac quick on the merged tree, then the owner's explicit yes to merge.

## Dark tops of far crowns (branch `claude/terra-far-crowns`, after #669)

- Seen on Metal: the far cards of oak, linden and birch were darker at the top than the near trees. Four causes, all fixed: `uploadModel()` took the card's tangent for a missing one and turned its relief upside down; the bake turned over normals that point away from the viewer, up became down; the far card lost the light through the leaves; near levels turned the crown's normal over on every card seen from behind. The relief of near leaves and bark was upside down as well.
- Light of the top quarter of an oak (level 0, 1, 2, far card; mean of squared display values, no shadows): 8743, 9008, 8543, 4171 before; 14969, 15401, 15392, 14287 after. Linden, birch and pine agree the same way. Frames: `docs/evidence/terraweave-grown-plants/far-crowns.jpg`, rows oak before, oak after, linden before, linden after.
- Run on Linux x64 gcc, Mesa GLES: 9 of 9 Terra and wind rig tests; `terraweave_grown_plants` has a new check of the far relief, which fails when the relief is turned over.
- Cost: leaf triangles in the index buffer double, half are culled; frame time was not measured. Not run: Mac quick, Metal, shadows of far cards, Vulkan, web.
- Looked at on Metal at 02cc1bf8 (M3 Ultra): no dark tops in 16 species, outlines the same to a pixel, GPU time of 400 near and 2000 far trees within noise. With shadows High the far card was lighter than the near tree; it is now drawn at .84 when shadows are on (GLES figures in the guide, on Metal the card is now 1.09 of the last mesh level for oak, 1.17 linden, 1.13 birch, 1.10 pine, in mean display value; it was 1.20, 1.29, 1.25, 1.20. One factor does not fit linden fully). Without shadows the frames did not change by a pixel.
- `terraweave_grown_plants` never ran on MSVC before this: `setvbuf(stdout, nullptr, _IOLBF, 0)` is an invalid parameter there and ends the process (0xc0000409, no output). It is unbuffered now, as in the neighbour tests; what the test itself says on MSVC is still to be seen in CI.
- Found, not changed: `generateTangents()` gives every model without tangents a relief that follows the rows down, the opposite of the +Y maps that glTF asks for.
- Next: Mac quick and a look on Metal, then the owner's explicit yes to merge.
