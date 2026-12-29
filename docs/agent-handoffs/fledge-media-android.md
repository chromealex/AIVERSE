# fledge-media — camera, TLS, window and input of Android

Owner: engine. Branch `claude/project-thread-d9hega`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. After fledge-media-windows-codecs.md.

- New in `engine/system/fledge`: `jni.fdg`, `activity.fdg`, `android_input.fdg`, `android_start.fdg`, `camera_ndk.fdg`, `tls_java.fdg`.
- `engine/platform/android/ActivityAndroid.cpp` and `AndroidGame.h` took over what `PlatformAndroid.cpp`, `CameraPermissionAndroid.cpp` and
  `MicrophoneAndroid.cpp` asked of Java. The last two are gone. `ArCoreBackend.cpp` takes the activity from `AndroidGame.h`.
- Tests: `fledge_android_camera`, `fledge_tls_java`, `fledge_android_activity`. The last one needs `javac` too.

Checks: docs/fledge/media.md, "Camera, TLS, window and input of Android".

Not run: a phone, an APK, ARCore, a gamepad.

Next: EGL, the scale of the picture and the asset packs of `PlatformAndroid.cpp`, then codecs and TLS of Apple, then iOS, macOS and web.
