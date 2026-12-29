# fledge-render — how a scene is lit

Owner: render. Branch `claude/project-thread-nbcijd`, target `6.0.0`. After docs/agent-handoffs/fledge-render-luma-host.md.

- `lighting_settings.fdg`: `RenderLightingSettings.h`. Documents are those of `game_data.fdg`; `node_values.fdg` reads numbers and texts from them, also for
  `luma_host.fdg`, which took the `json` of the standard library before.
- `ao_host.fdg`: `HybridAoSceneHost.h` and `configureMobileAutomaticAoPbr` of `LumaHost.h`, which is whole now. The renderer is a struct of functions, `AoRenderer`.
- `lighting_host.fdg`: `RenderLightingRuntime.h`. `show` hands the light from walls to the renderer.
- No C functions were made. Callers left in C++: `apps/client/GameClient`, `CameraPostFxPool.h`.

Compared with the old headers by scratch programs, GCC and Clang, no difference: 40000 documents, 480 games of 80 views for shadows in corners (half with a card
that fails), and once more 1201 lines of the comparison of `luma_host.fdg`.
`fledge test ao_host.fdg` and `lighting_host.fdg`: passed, with the tests of the files they use.
Only read, not compared: the order of calls in `lighting_host.fdg`.

Next: the rosters of what throws shadows for LUMA, then `GeometryScene`.

RUN: cloud Linux x64, the comparisons and the tests above.
NOT RUN: the full build of the engine, a real graphics card, Studio, the client, MSVC, macOS, iOS, Android, WebAssembly.
