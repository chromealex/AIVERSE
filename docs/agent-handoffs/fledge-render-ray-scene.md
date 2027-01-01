# Fledge render: the scene of rays

Moved: the logic of `RtScene.{h,cpp}` to `engine/fledge/ray_scene.fdg`. C++ keeps the calls of `gfx::Device`, the debug view and the lists that others read.

Results: `tests/fledge/ray_scene.cpp` gives the same digest with the old and the new code (GCC and Clang); `rt_scene_contract`: 144 checks, 0
failures; memory stays the same over 60 000 frames. The files that include `RtScene.h` pass the syntax check on the merged tree.
Not run: a build of the engine, `nemi_tests`, tests on a graphics card, Studio, MSVC, macOS, iOS, Android, WebAssembly.

Next: what is left of GI, LUMA and shadows without the card.
