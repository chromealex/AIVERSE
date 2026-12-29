# fledge-media — web requests of Android

Owner: engine. Branch `claude/project-thread-d9hega`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. After fledge-media-phone-ar.md.

- `engine/pack/http/HttpAndroid.cpp` calls `engine/system/fledge/http_java.fdg`; `jni.h` is not used there any more. `nemi_pack` links `nemi_system` on
  Android.
- Headers longer than 4 KB arrive whole. A header that Java refuses fails the request; before, the next call ran with the error still open.
- The server and the requests of `apple_services.mm` moved to `tests/fledge/web_server.h`.

Checks on Linux: `fledge_android_http` has the sum of the C++ of before. `HttpAndroid.cpp` builds with NDK r27 for 64-bit and 32-bit ARM.

Not run: a phone, `apple_services.mm` on a Mac.

Next: the check on the Mac Studio, then the rest of `PlatformAndroid.cpp`.
