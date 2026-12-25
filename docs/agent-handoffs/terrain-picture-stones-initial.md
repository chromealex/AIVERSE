# terrain-picture-stones, stage 1: stones of the ground texture

Owner: render. Branch `claude/project-thread-johigv` from `origin/5.2.0` (2cf632db), target `5.2.0`.

## What

- `engine/render/PictureStones.h`: finder (height map to a list of stones), `*.stones.json`, placement that repeats the
  lookup of the terrain shader for plain and `stochastic` layers.
- `engine/view/game/GamePictureStones.h`: bodies around the camera, owned by `GameGroundCover`; kinds with `stones` in
  `terrain.groundCover`. No shader was changed: the ground shader is long already and grows slowly to build on Direct3D.
- `terrain_picture_stones` (MCP, Studio Terrain operations) and fields for such kinds in the Ground cover form.
- MACRO presets `fineSand` and `soil`: dense layout 10, grains at uneven heights.
- Sample `examples/world/picture-stones`.

## Reuse

`GameGroundCover` streaming and retirement, `StochasticTileSampling.h`, `makeRockModel`, `buildNormalHeightTile`,
MACRO layout 10. No new shader, texture, pass, entity or simulation state.

## Tests

`picture_stones` passed as a separately compiled program. The Studio form test passed in Chromium at 240 and 1440 px.
NOT RUN at this stage: full build, `view_ground_cover`, `macro_material`, `terrain_picture_stones_mcp`, frames.

## Known limits

- High tier, layer without `stochastic`: the 35 % second copy of the texture has no bodies.
- The terrain shader itself draws no MACRO grains; the new presets serve materials of models.

## Next

Run the listed tests, look at frames, evidence, then review.
