# Fledge render: lamps on the graphics card

Moved: everything that `Lights.cpp` told the device, to `engine/fledge/lamp_draw.fdg`: shaders, pipelines, buffers, the ring of corners, the map of the
ground, the targets of the spot and of what water mirrors, glows, beams, dark spots, the grid of lamps that stay where they are.
C++ keeps the lists of lamps, the choice of lamps with pages of shadows and the retirement of textures. The numbers of what lies on the card are in
`LightSystem::own_`.

Result: `tests/fledge/lamp_draw.cpp` notes every call of the device: the same with the old and the new code (GCC and Clang), also when things fail.
Not run: a build of the engine, `nemi_tests`, tests on a graphics card, Studio, MSVC, macOS, iOS, Android, WebAssembly.

Next: the atlas of shadow pages (`VirtualShadowDepthAtlas.h`).
