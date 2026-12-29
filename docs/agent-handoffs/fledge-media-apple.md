# fledge-media — codecs, TLS and camera of Apple

Owner: engine. Branch `claude/project-thread-d9hega`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. After fledge-media-android.md.

- New in `engine/system/fledge`: `codecs_apple.fdg`, `tls_apple.fdg`, `camera_apple.fdg`, `AppleCalls.c`.
- `CameraApple.mm` is `CameraApple.cpp` now. `engine/video/SystemCodec.h` took the place of the one in `engine/video/android`.
- `nemi_video` and `nemi_grpc` no longer link Apple's frameworks. A program that used them only through these libraries has to name them itself.
- Tests: `fledge_apple_codecs`, `fledge_apple_tls`, `fledge_apple_camera` (x86-64), and `fledge_apple_layout` on a Mac.

Checks: docs/fledge/media.md, "Codecs, TLS and camera of Apple".

Not run: a Mac, an iPhone, real codecs, a real camera. The Mac Studio is free from 09:30 UTC on 2026-12-29.

Next: `PlatformMac`, `PlatformIOS`, `PlatformWeb` and the rest of `PlatformAndroid.cpp`.
