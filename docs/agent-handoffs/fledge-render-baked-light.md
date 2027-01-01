# fledge-render — lamps of a frame, light worked out when a scene loads

Owner: render. Branch `claude/project-thread-nbcijd`, target `6.0.0`. After docs/agent-handoffs/fledge-render-relief-history.md.

- `lamp_frame.fdg`: the lamps of a frame and rooms without sky. `Lights.cpp` keeps only the calls of the graphics device.
- `lit_scene.fdg`: rays through the triangles of a scene (tree: `ray_tree.fdg`), light maps, what a probe sees, how open a corner is.
- `lit_probes.fdg`: grids of probes, sun and sky, bounces between surfaces and probes, light of lamps thrown back.
- `lamp_grid.fdg`: lamps that stand still in boxes of the world, with light maps and probes, dimming, one sky for all, the file.
- `mesh_open.fdg`: how open the corners of a mesh are, in their colours, and the file.
- C++ that is left: `engine/render/fledge/{InteriorVolumes,LitScene,LampGrid,MeshOpen}.cpp` hand the numbers over.
- `engine/spatial/SphereCellBins.h` is gone; its only user was the grid of lamps.
- Next: the same rays for light that changes (`Gi*.h`), which still walks its own trees in C++, then `GeometryScene.cpp` and the passes of `Renderer3D`.

Compared with the C++ before: equal bit for bit on 40 and 18.5 million numbers with Clang and GCC; digests: tests/fledge/lamp_frame.cpp and
baked_light.cpp. The parity test `spatium_migrations_render` compares the triangles of the tree as a set: their order is another one. Speeds:
docs/fledge/render.md.

Tests run on Linux with GCC: 116 of 116 around light, relief, bake, terrain and LUMA (GLES and Vulkan on software drivers), nemi_tests (280962 checks),
nemi_gameplay_tests, and after the last change of `ray_tree.fdg` those of ray_tree, baked_light, bake, texture bake and fur.
`ray_tree.fdg` makes a tree of 43200 triangles in 12 instead of 15 ms: nodes with less than 24 triangles are cut in the middle, large ones ask 128 of
theirs where to cut.
NOT RUN: Studio, the client, MSVC, macOS, iOS, Android, WebAssembly; a picture of the renderbench with a graphics card.
