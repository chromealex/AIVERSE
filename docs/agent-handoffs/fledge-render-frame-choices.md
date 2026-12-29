# fledge-render — what is chosen for a frame

Owner: render. Branch `claude/project-thread-nbcijd`, target `6.0.0`. After docs/agent-handoffs/fledge-render-macro-rays.md.

- `quality_steps.fdg`: steps of quality of a slow device and of reflections by rays. `lens_focus.fdg`: the lens of close views.
  `screen_tiles.fdg`: squares of the screen for MACRO, their work by the time of the graphics card, turns of views, samples to pixels.
  `lamp_cells.fdg`: what changed among the lamps of LumaWeave and which of them reach a cell. `mirror_rooms.fdg`: reflection probes.
- The headers only declare. `LumaLight`, `LumaLightEdit`, `RtReflectionSettings`, `MacroFocusFrame`, `MacroFocusSettings` and `MacroFocusPlan` have their fields in
  the order of Fledge now, the largest first: fill them by name.
- `MacroFocus.cpp` and `MacroScreenTiles.cpp` are in `nemi_macro`, `LumaWeaveLights.cpp` and `ReflectionProbes.cpp` in `nemi_engine`.
- Still C++: `parse` and `toJson` of the probes (they need `Json`), `LumaWeaveClusters::query`, `MacroScreenDemand.h`.

Compared with the C++ before, on random and spoiled inputs, with GCC and with Clang: the same bits, but for the reset of the governor (docs/fledge/render.md).
Digests: tests/fledge/frame_choices.cpp.

RUN: cloud Linux x64, GCC, build with the engine: ctest 199 of 199 selected tests (rendering, MACRO, shadows, cameras, games, Fledge); nemi_tests 280962 checks and nemi_gameplay_tests without a failure.
NOT RUN: Studio, the client, MSVC, macOS, iOS, Android, WebAssembly. Next: rays of MACRO at terrain, sun shadows.
