# Fledge render: pages of shadows on the graphics card

Moved: what `VirtualShadowDepthAtlas.h`, `SunShadowReceiverFeedback.h`, `VirtualShadowLocalFeedback.h` and `SunVirtualShadows.h` told the device, to
`engine/fledge/shadow_atlas.fdg`, `shadow_seek.fdg` and `shadow_tiles.fdg`; called from `engine/render/fledge/ShadowAtlas.cpp` through
`engine/render/ShadowPageCards.h`.

Result: `tests/fledge/shadow_atlas.cpp` and `shadow_tiles.cpp` note every call of the device: the same with the old and the new code (GCC and Clang).
`trace_device.h` answers reads of textures now, and prints every call with NEMI_TRACE in the environment. Slower places are in `docs/fledge/render.md`.
Not run: a build of the engine, `nemi_tests`, tests on a graphics card, Studio, MSVC, macOS, iOS, Android, WebAssembly.

Next: the rosters of what casts shadows into pages (`SunShadowCasterPages.h`, `VirtualShadowLocalCasterPages.h`), then LUMA.
