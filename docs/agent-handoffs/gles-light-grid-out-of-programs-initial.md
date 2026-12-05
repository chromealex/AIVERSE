# The static light grid code stays out of the client's GL programs on GLES and WebGL

PR pending. Every lit GL program (lit, model, groundfx, terrain) includes the static light grid code of `LightShaders.h`. The game client never sets a static light grid: `setStaticPointLights` / `setStaticLightGrid` are called only by `apps/renderbench` and by tests. The code is compiled into the client's programs and never runs (`l_gridSize.x` is 0), but on Mali-T8xx in Chrome it is most of the build time of the first map frame.

Implementation paths: apps/client/GameClient.cpp, engine/render/LightShaders.h, engine/render/Lights.cpp, engine/render/Lights.h, tests/render/light_shaders_glsl_test.cpp.

- `LightShaders.h`, GLSL only: under `AIVERSE_NO_LIGHT_GRID` the body of the 8-argument `gridLight` is `dd = 0, ds = 0, ambientVisibility = 1`. Without the define the source is unchanged. The MSL copy is unchanged.
- `GameClient.cpp`: on `Backend::GLES3` (WebGL and native GLES) the client puts the define into the GLSL prelude before the renderer creates its pipelines and calls `r3d_.lights.setStaticLightGridShaders(false)`. `AIVERSE_LIGHT_GRID=1` keeps the old programs. The prelude is now built from both defines (this one and `AIVERSE_HW_SHADOW`), because `setGlslPrelude` replaces the string.
- `Lights.h` / `Lights.cpp`: with `setStaticLightGridShaders(false)` a non-empty grid is refused (`setStaticLightGrid` returns false and logs), so a grid can't be set over programs that do not read it. An empty grid (clear) still succeeds.
- Hosts that do not go through this client branch (renderbench, tests) and the other backends (desktop GL 3.3, Vulkan, Metal) do not set the define and are unchanged.

Verification at 95cff4936 (main 31d9b2211 plus this change): Web Release build on Windows 11 (emsdk 6.0.13), skirmish `?map=0&spectate`, one build, the old programs selected at run time with `AIVERSE_LIGHT_GRID=1`, runs interleaved, a new Chrome process per run.
- Galaxy S7, Chrome 101 (Mali-T880): first map frame after navigation 103.3 / 101.9 s with the grid code, 24.1 / 23.0 s without; map assets ready after 42.1 / 41.4 s against 16.2 / 16.0 s; 14.7 / 14.1 fps against 14.5 / 14.0 fps.
- Galaxy J5 2017, Chrome 138 (Mali-T830): with the grid code the WebGL2 context is lost before the first map frame (2 of 2 items, 2 attempts each); without it the match runs: first map frame 52.0 / 44.1 s, 11.1 / 10.9 fps.
- Desktop Chrome on Windows (ANGLE D3D11, RTX 4080 Laptop GPU), a new profile per run: first map frame 152.4 s with the grid code, 9.1 / 9.2 s without; 60 fps in both.
- Picture: desktop screenshots of both variants at game time 0:48 show the same terrain, sun shadows, buildings and lighting; a screenshot without the grid code at game time 3:11 (evening) shows the dynamic point lights around the buildings.
- `light_shaders_glsl` (MSVC, Windows): passed, with the new `GLSL ES 300, AIVERSE_NO_LIGHT_GRID` variant.

Not run: native Android (the same `GLES3` branch), iOS Safari, Firefox, a scene with a static light grid on a GLES host with `AIVERSE_LIGHT_GRID=1`, Linux, macOS.

Next step: none in this change. A host that wants a static light grid on GLES sets `AIVERSE_LIGHT_GRID=1` or does not call `setStaticLightGridShaders(false)`.

## More devices (2026-12-04, same build)

- OnePlus Nord 2, Chrome (Mali-G77): first map frame 18.3 / 14.6 s with the grid code, 9.6 / 9.6 s without; 26.5 / 26.3 fps against 31.6 / 24.6 fps.
- OnePlus Nord 2, Firefox 159, one run each: 16.6 s and 36.6 fps with, 9.9 s and 40.7 fps without.
- Galaxy S7, Firefox 159: with the grid code the page is still on the loading screen after 7 minutes (one run); without it the first map frame comes after 56.4 / 50.1 s, 20.8 / 20.6 fps.
- Galaxy J5 2017, Firefox 159: still on the loading screen ("Loading Peasant 0%") without the grid code. The tab process works for about 30 s, the GPU process for about 45 s, then every Firefox process is idle; no error and no killed process in logcat. Cause not known; not fixed by this change.
- Fork CI on the branch merged with main 0e4958465: web build and `smoke.mjs` passed; Linux x64 gcc 632 of 634 tests passed, `macro_appearance_shaders` and `macro_analytic` fail as on main (upstream run 47280799139).
- `aiverse_client` builds with MSVC (Release) on Windows.

## Three runs per point and native Android (2026-12-04, same build and branch)

Before = with the grid code (`AIVERSE_LIGHT_GRID=1`), after = without. A cell is the median with the lowest and highest run in brackets; 3 runs unless noted. Native Android: Release APK (arm64-v8a), `--gfx gl`, `pm clear` before every run. These tables replace the single-run numbers above where they differ.

**First map frame, seconds** (web: after navigation; native: the engine's `first map frame in` time, app data cleared before every run)

| device | before | after | change |
|---|---|---|---|
| Galaxy S7, Chrome 101 (Mali-T880) | 103.1 (101.9-103.3) | 23.1 (23.0-24.1) | -78% (4.5x faster) |
| Galaxy S7, native Android (GLES) | 69.6 (69.5-71.5) | 8.1 (8.0-8.1) | -88% (8.6x faster) |
| Galaxy S7, Firefox 159 | still loading after 7 minutes (1 run) | 53.4 (50.2-56.6), 2 runs | now runs |
| Galaxy J5 2017, Chrome 138 (Mali-T830) | WebGL2 context lost (3 of 3) | 44.1 (31.5-52.0) | now runs |
| OnePlus Nord 2, Chrome (Mali-G77) | 17.5 (14.7-18.4) | 9.7 (9.7-10.6) | -45% (1.8x faster) |
| OnePlus Nord 2, native Android (GLES) | 7.4 (7.2-9.4) | 3.4 (3.3-4.2) | -54% (2.2x faster) |
| OnePlus Nord 2, Firefox 159 | 16.7 (1 run) | 10.0 (1 run) | -40% (1.7x faster) |
| iPad A16, Safari | 1.7 (1.7-3.7) | 1.7 (1.7-2.7) | same |
| iPhone 8, Safari | 11.2 (9.7-13.9) | 12.0 (10.5-13.0) | same |
| Desktop Chrome, Windows (ANGLE D3D11, RTX 4080 Laptop GPU), new profile | 152.4 (1 run) | 9.2 (9.1-9.2), 2 runs | -94% (16.7x faster) |

**Frame rate in the match, fps**

| device | before | after | change |
|---|---|---|---|
| Galaxy S7, Chrome 101 (Mali-T880) | 14.1 (14.0-14.7) | 14.0 (13.7-14.5) | same |
| Galaxy S7, native Android (GLES) | 59.6 (59.5-59.6) | 59.7 (59.7-59.7) | same |
| Galaxy S7, Firefox 159 | no match | 20.7 (20.6-20.8), 2 runs | now runs |
| Galaxy J5 2017, Chrome 138 (Mali-T830) | no match | 10.9 (10.9-11.1) | now runs |
| OnePlus Nord 2, Chrome (Mali-G77) | 26.3 (25.6-26.5) | 26.5 (24.6-31.6) | same |
| OnePlus Nord 2, native Android (GLES) | 59.4 (59.4-59.5) | 59.4 (59.4-59.4) | same |
| OnePlus Nord 2, Firefox 159 | 36.6 (1 run) | 40.7 (1 run) | +11% (1 run) |
| iPad A16, Safari | 55.3 (55.2-55.4) | 55.1 (55.0-55.6) | same |
| iPhone 8, Safari | 12.2 (11.7-12.5) | 13.3 (12.2-13.7) | same |
| Desktop Chrome, Windows (ANGLE D3D11, RTX 4080 Laptop GPU), new profile | 60.0 (1 run) | 60.0 (60.0-60.0), 2 runs | same |

- The APK does not install on the Galaxy J5 2017 (32-bit Android, `INSTALL_FAILED_NO_MATCHING_ABIS`), so there is no native run for it.
- iPhone 8, Safari: every run of both variants reports "WebGL2 context lost" after its result; not caused by this change.
