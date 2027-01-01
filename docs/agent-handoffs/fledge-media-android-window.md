# fledge-media — the window of Android

Owner: engine. Branch `claude/project-thread-d9hega`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. After fledge-media-android-http.md.

- `engine/platform/android/PlatformAndroid.cpp` calls `android_screen.fdg`, `android_files.fdg` and `frame_times.fdg` of `engine/system/fledge`. It
  includes no header of EGL, OpenGL ES, the assets or the log any more.
- Still C++ there: the loop, the watchdog's thread, the Vulkan window, the device, the entry points of Java.
- When OpenGL ES finds no configuration, the next window tries again. Before, it made a surface without a context.
- A printed line longer than 4000 bytes goes to the log in parts. Before, the log cut it.
- A small phone (32 bits) reads files of the APK with sizes of 32 bits: up to 2 GB each.

Checks on Linux: `fledge_android_window` has the sum of the C++ of before (nine runs of a game, 2477 lines). `PlatformAndroid.cpp` builds with NDK r27
for 64-bit and 32-bit ARM, with Vulkan.

Not run: a phone.

Next: the check of the Apple stages on the Mac Studio, then the files for the browser, which wait for the compiler with Fledge PR 84 and 88.
