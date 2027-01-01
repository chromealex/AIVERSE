# Fledge render: lamps with shadows, memory of dark corners, costs of ground

Moved: `VirtualShadowLightRegistry.h`, `VirtualShadowLocalSampling.h`, `VirtualShadowSurfaceLights.h` to `engine/fledge/lamp_choice.fdg`; free pieces, joined
trees, moved boxes and checks of rows of `LumaWeaveHybridAoRegionalArena.h`, `HybridAoReactiveHistory.h`, `LumaWeaveHybridAoInstanceBuild.h` to
`ao_ranges.fdg`; `SunVsmResidentCostPolicy.h`, `SunVsmResidentRasterPolicy.h` to `sun_costs.fdg`. C++ keeps the types and thin calls.
The readers of models have digests for Clang too (`tests/fledge/model_*.cpp`).

Results: `tests/fledge/{lamp_choice,ao_ranges}.cpp` give the same digests with the old and the new code (GCC and Clang). The files that include the
headers pass the syntax check. Slower places are in `docs/fledge/render.md`.
Not run: a build of the engine, `nemi_tests`, tests on a graphics card, Studio, MSVC, macOS, iOS, Android, WebAssembly.

Next: clipmaps of the shadows of the sun, casters, rosters of LUMA, replay of MACRO.
