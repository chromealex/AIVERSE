# terrain-picture-stones, stage 2: frames and a fix of turned normals

Owner: render. Branch `claude/project-thread-johigv`, target `5.2.0`.

## Changed after looking at frames

- Bodies ended in a square corner once 6000 were near. Now `GamePictureStones::nextReach` brings the end of every size
  nearer instead, and a stone goes down into the ground over the last quarter of its way (`sunk`).
- The sample keeps its two lists and gives each player a marker, so no "Match over" menu covers the picture.
- Defect found by comparing bodies with the ground: `terrainSplatNormal` turned the normals of `stochastic` layers back
  with green along v, while `planarNormal` reads green against v. Patches turned by 90 or 270 degrees were lit from the
  opposite side. One call changed in GLSL and in MSL; the shader is no longer than before. The clipmap terrain keeps
  its own convention and was not touched. `aiverse_stochastic_tile_tests` now covers it.

## Seen

`docs/evidence/terrain-picture-stones/gravel.jpg` (High tier) and `normals-before-after-stones.jpg` (ground before the
fix, after it, with bodies): the same sun side on ground and bodies, each body on its own picture. Linux, software
Vulkan (llvmpipe) for the High tier, software OpenGL ES for the Medium one.

## Cost

Software OpenGL ES, 1280x760, 6000 stones in reach: about 130 ms a frame against 36 ms without them. That is mostly
software rasterising and says little about a video card.

## NOT RUN

Metal, Windows, phones, WebGL, any real video card; the merged-tree Mac quick run.

## Next

Checks of the pull request, then the decision of the maintainer.
