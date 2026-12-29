# Fledge render: sprites on the graphics card

Moved: shaders, pipelines, buffers and draws of `SpriteBatch.cpp` to `engine/fledge/sprite_draw.fdg`, which works on the device through `gfx::DeviceDoor`.
C++ keeps the lists of quads, `PreparedFrame` and the buffers that are retired. The numbers of what lies on the card are in `SpriteBatch::own_`.

Result: `tests/fledge/sprite_draw.cpp` notes every call of the device with `tests/fledge/trace_device.h`: the same with the old and the new code (GCC and
Clang), also when things fail. The files that include the header pass the syntax check. Slower places are in `docs/fledge/render.md`.
Not run: a build of the engine, `nemi_tests`, tests on a graphics card, Studio, MSVC, macOS, iOS, Android, WebAssembly.

Next: the other classes of `engine/render` that drive the device, in the same way.
