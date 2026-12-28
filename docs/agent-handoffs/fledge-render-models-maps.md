# fledge-render — stage 2: files of models, maps

Owner: render. Branch `claude/project-thread-nbcijd`, target `6.0.0`. After docs/agent-handoffs/fledge-render-models-games.md.

BSP of Quake III with its scripts is read in `engine/fledge/model_bsp.fdg` and `bsp_scripts.fdg`; `engine/render/ModelBsp.cpp` and `BspShaderImages.h`
are gone. `model_draft.fdg` now has parts with baked light, what can be seen from where (`Sight`), and pictures that several models use (`exact`).

- 4000 random maps, a fifth of them spoiled, with random scripts: models, lists of visibility, messages and warnings are the same as those of
  the C++, which ran with the address and undefined behaviour sanitizers. `tests/fledge/model_bsp.cpp` records the result.

NOT RUN: real maps, a frame of a map (`tests/render/quake3_bsp_frame.cpp`), Studio, the client, MSVC, macOS, iOS, Android, WebAssembly.

Next: DAE, then FBX and glTF. `engine/render/BspVisibility.h` moves with the renderer that asks it.
