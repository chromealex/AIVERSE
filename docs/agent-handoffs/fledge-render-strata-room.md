# fledge-render — STRATA in memory, groups of triangles, stones of a picture

Owner: render. Branch `claude/project-thread-nbcijd`, target `6.0.0`. After docs/agent-handoffs/fledge-render-speed.md.

- `strata_room.fdg`: which pages of a model are in memory (`StrataIndexResidency.cpp` asks; `StrataIndexPages.cpp` is gone). `strata.part_of` gathers
  the vertices of a part. `strata_tree.plan` gives the clusters for a picture (`StrataView.cpp` calls it).
- `screen_box.fdg` and `mesh_clusters.fdg`: boxes in a picture, what hides them, groups of triangles with coarser forms (`Geometry.cpp`). New for the
  renderer: `chooseClusters` for a whole primitive and `GeometryOcclusion::triangles` for a list, one call each.
- `picture_stones.fdg`: stones that a picture of ground shows. Their file (JSON) is still read in `PictureStones.cpp`.

Compared with the C++ before, on random and spoiled models, pictures and budgets: the same bits, but for budgets of exabytes, which are exact now.
Digests: tests/fledge/strata_room.cpp, strata_model.cpp, geometry_clusters.cpp, picture_stones.cpp. Speeds: docs/fledge/render.md.

What was learned: a call into the library is 15 to 20 ns, of which `setjmp` and the count of the arenas are the most. Questions about one box are slower
than in C++ by that much. A matrix goes in faster as a list of one (`[mat4]`) than as a value: it is not copied twice.

Run on Linux with GCC and Mesa: `nemi_tests` (280964 checks, 0 failed), the tests of STRATA, the clipmap of the ground, pictures of stones and
all `fledge_*` tests that this area builds. Not built and so not run: `strata_editor`, `sound_rooms_demo`, `terrain_picture_stones_mcp`.
NOT RUN: Studio, the client, MSVC, macOS, iOS, Android, WebAssembly. Next: `LightmapUv.cpp`, `ModelMerge.cpp`, `ModelClips.cpp`, `AutoLodRuntime.cpp`.
