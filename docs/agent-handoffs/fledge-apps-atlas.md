# fledge-apps, stage 3: texture atlases

Owner: apps. Branch `claude/project-thread-cysi54`, after docs/agent-handoffs/fledge-apps-match-rules.md, target `6.0.0`.

- `apps/editor/fledge/atlas_pack.fdg`: rectangles (MaxRects) and shapes on the pages of an atlas, the smallest page, which pictures
  share a page. A row of a page is a list of taken runs, before it was a row of bits.
- `apps/editor/fledge/atlas_mesh.fdg`: the convex outline of a picture.
- `tools/atlas/AtlasPacker.cpp` and `AtlasMesh.cpp` only pass the data on. `meshRows` stays in `engine/atlas`, because games use it to
  read a page. `AtlasBuild.cpp` (files, groups, pictures) is still C++.

Results (Linux container, GCC, -O3 for the Fledge code):

- The C++ before and Fledge with the same input, 180000 random sets of pictures on pages of 32 to 512, 614000 outlines: no
  difference. 8 sets of 600 pictures on pages of 4096: no difference.
- Time for these: 37 s, before 46 s; on the pages of 4096 6.1 s, before 5.3 s.
- `fledge test` 9 of 9. `tests/fledge/atlas.cpp` gives the digest that the C++ gives.

- CTest, Release, deterministic mode: `fledge_atlas`, `fledge_resource_repair` and `fledge_match_rules` pass after the merge of the
  port branch.

NOT RUN: `nemi_tests` (has the older `atlas_*` tests), a build in float mode, WebAssembly, MSVC, macOS, iOS, Android.

Next: `tools/branding/BrandImage.cpp` (pictures of icons).
