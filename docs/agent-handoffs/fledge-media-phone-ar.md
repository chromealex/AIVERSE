# fledge-media — augmented reality of phones

Owner: engine. Branch `claude/project-thread-d9hega`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. After fledge-media-apple-window.md.

- `ArCoreBackend.cpp` calls `engine/system/fledge/arcore.fdg`, `ArKitBackend.mm` became `ArKitBackend.cpp` over
  `engine/platform/apple/fledge/apple/ar.fdg`.
- `NativeCall.c` has two more ways to call: with two floats, and a list of questions about one thing.
- `ArSession::update` fills one of two frames again, so the memory of the planes stays.
- CMake no longer asks for `arcore_c_api.h`. `tools/nemibuild/fledge/platforms.fdg` still copies it and passes `ARCORE_INCLUDE_DIR`; that can go.

Checks on Linux: `fledge_android_ar` (sum of the C++ of before), `fledge_xr_ar`, `xr_*`, and `ArCoreBackend.cpp` with NDK r27 for 64-bit and 32-bit
ARM. `ArKitBackend.cpp`, `api.c` and the generated C compile with Zig for arm64 and x86-64 macOS.

Not run: `fledge_apple_ar` on a Mac (its sum is still 0), an iPhone, an ARCore phone.

To take the sum of `fledge_apple_ar`: build the test with `ArKitBackend.mm` of 685de2e1a0 and a folder where `ARKit/ARKit.h` and `UIKit/UIKit.h` include
`tests/fledge/played_arkit.h`, run both with `--print`, compare the texts, write the sum into the test.

Next: the check on the Mac Studio for this and the two stages before.
