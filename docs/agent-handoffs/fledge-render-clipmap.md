# fledge-render — the ground around the eye

Owner: render. Branch `claude/project-thread-nbcijd`, target `6.0.0`. After docs/agent-handoffs/fledge-render-far-away.md.

- `ground_rings.fdg`: squares, their triangles in blocks, numbers for the shaders, what is seen. `ground_heights.fdg`: pages of heights, what to send.
  `ground_cover.fdg`: tiles that the squares may draw, edges, the change to the coarser square, triangles for the light.
- The headers `GeometryClipmap*.h` and `ConservativeClipAabb.h` only declare; `GeometryClipmap.cpp` and `GeometryClipmapCoverage.cpp` are in `nemi_engine`.
  Samplers are `std::function`s now; what they throw comes out of the call as before.
- In `GeometryClipmapBlock` and `GeometryClipmapHeightUpload` the large fields come first, as Fledge keeps them.
- Still C++: `GeometryClipmapGpuRenderer.h` and `GeometryClipmapHeightRhi.h` (the device), `GeometryClipmapSurfaceSource.h`, `GeometryClipmapLumaOccluders.h`.

Compared with the C++ before, on random and spoiled inputs, with GCC and with Clang: the same bits. Digests: tests/fledge/clipmap.cpp.
Speeds and differences: docs/fledge/render.md.

RUN (Linux, GCC, software Vulkan and GLES): `nemi_tests` 280,963 checks, 0 failed. Of 261 tests with the names horizon, impostor, forest, terraweave,
surface_proxy, wind_rig, sun_vsm, clipmap, fledge, terrain_control, nereid_renderer, vertex_override, mixed_luma and sparse_upload 148 passed;
110 were not run because programs of other areas were not built, and `planet_forest_mcp_stdio`, `terraweave_photo_mcp` and `terraweave_meadow_mcp`
failed because the program `nemimcp` was not built. `geometry_clipmap_masked` failed at first (it filled a block by the old order of its fields),
was corrected and then passed.

NOT RUN: Studio, the client, MSVC, macOS, iOS, Android, WebAssembly. Next: analytic materials of MACRO, sun shadows.
