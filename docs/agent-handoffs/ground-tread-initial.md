# ground-tread: plants under feet

Owner: render
Branch/SHA: `claude/project-thread-8mernr` from `origin/5.2.0` a1a8d3a7; merged with 5c775e98f3 (stones of the ground texture); tested code 118690cdf6
Architecture/API: presentation only. `render::TreadField` keeps where the ground around the camera was trodden,
`treadGraph()` bends the plants of `terrain.groundCover` in the shader, `render::bindTread()` finds the plants of a
patch at load so that each bends about its own root. Bodies are the scene objects that stand on the ground and can move
(`game::treadBody`), whatever the game. Settings: `tread` (switch, or `recover` seconds) and `bend` of a kind.
Changed paths: see `changed_paths` of [the manifest](../features/ground-tread.json).

## Results
- CI of the pull request passed on 5ad8fc78a3, before that merge: Linux gcc, clang and arm64, Windows MSVC and MinGW, Android,
  web. The macOS job is skipped there.
- After the merge the tests below were run again, with the two tests of picture stones; stones do not bend.
- Passed on Linux: view_ground_tread, ground_tread_glsl (GL 3.30, ES 3.00, 4.50), view_ground_cover,
  terrain_ground_cover_mcp in both storage layouts, the Studio form in Chromium, TypeScript check, twin catalogue, layers.
- [Same meadow without and with it](../evidence/ground-tread-meadow.jpg): the Linux client, OpenGL on Mesa llvmpipe.
- Frame time there was the same with and without it, before the roots were added. This says nothing about a real card.

## Mended on the way
- Grass behind a walker turned back towards it: cells behind the body keep their direction now.
- Blades on the edge of a trail were drawn out wide: every vertex asked the ground under itself. Now the root is asked.

## Not run
Seen by eye only with OpenGL on Linux: not on Metal, Vulkan, the web, Windows, phones, a real video card, nor in the
native Studio. The full engine CTest was not run by hand.

## Limits
- `GrassPatchRenderer` of TerraWeave does not read the field yet; only `terrain.groundCover` does.
- Models with a skin or a shader graph of their own lean as a whole.
- Texture coordinates past 4 repeats, or a tilted part: bends vertex by vertex, blades may be drawn out.
- 45 seconds to rise and the strength are chosen for the eye, not measured.

Next: look at it on Metal and a real card, then the devlog entry with frames and a web demo after the merge.
