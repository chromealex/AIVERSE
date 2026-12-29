# Fledge render: what throws the shadow of the sun, draws that MACRO repeats

Moved: envelopes, levels of ground and the list of figures to `engine/fledge/sun_sources.fdg`; owners, checks and prices of repeated draws to
`selected_draws.fdg`; triangles of clipmap ground on the screen to `ground_triangle.fdg`. New header `SunShadowActorRoster.h`.
C++ keeps the reading of `Model` and `ModelDraw`, and the calls of `gfx::Device`.

Result: `tests/fledge/sun_sources.cpp` gives the same digest with the old and the new code (GCC and Clang). The files that include the headers pass the
syntax check. Slower places are in `docs/fledge/render.md`.
Not run: a build of the engine, `nemi_tests`, tests on a graphics card, Studio, MSVC, macOS, iOS, Android, WebAssembly.

Next: resources of models (cache, transactions of pictures), post effects of LUMA, then the parts that call the card.
