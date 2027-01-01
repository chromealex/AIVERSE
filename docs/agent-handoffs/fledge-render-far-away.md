# fledge-render — pictures of models far away, the horizon

Owner: render. Branch `claude/project-thread-nbcijd`, target `6.0.0`. After docs/agent-handoffs/fledge-render-walks-wind.md.

- `model_cards.fdg`: crossed cards, trees out of their skeleton or model, cards cut to the picture. The four headers only declare; `ModelCards.cpp` calls.
- `far_ground.fdg`, `far_updates.fdg`: the model of the horizon and what of it goes to the graphics card again. The headers only declare;
  `TerraWeaveHorizonModel.cpp` and `TerraWeaveHorizonUpdates.cpp` call. In `HorizonClipTriangle` the corners come first, as Fledge keeps large fields first.
- Programs that include these headers link `nemi_models`. The headers no longer bring `<algorithm>`, `<cmath>` or `<stdexcept>` along.
- Still C++: `TerraWeaveHorizonScene.h` (threads and the device), `TerraWeaveHorizonGpuCache.h`, `TerraWeaveHorizonVsmCoverage.h`, the shader texts of
  `TerraWeaveVertexWind.h`, and the baking of the horizon in `engine/world` (the world thread).

Compared with the C++ before, on random and spoiled inputs, with GCC and with Clang: the same bits. Digests: tests/fledge/model_cards.cpp, horizon_model.cpp.
Speeds: docs/fledge/render.md.

RUN (Linux, GCC, software Vulkan and GLES): `nemi_tests` 280,963 checks, 0 failed. Of 261 tests with the names horizon, impostor, forest, terraweave,
surface_proxy, wind_rig, sun_vsm, clipmap, fledge, terrain_control, nereid_renderer, vertex_override, mixed_luma and sparse_upload 148 passed;
110 were not run because programs of other areas were not built, and `planet_forest_mcp_stdio`, `terraweave_photo_mcp` and `terraweave_meadow_mcp`
failed because the program `nemimcp` was not built. `geometry_clipmap_masked` failed at first (it filled a block by the old order of its fields),
was corrected and then passed.

NOT RUN: Studio, the client, MSVC, macOS, iOS, Android, WebAssembly. Next: analytic materials of MACRO, the cover of the ground clipmap.
