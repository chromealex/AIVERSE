# fledge-media — windows, cameras and pads of the desktops

Owner: engine. Branch `claude/project-thread-d9hega`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. After fledge-media-sockets.md.

- `engine/net/fledge` with its library is now `engine/system/fledge`, `nemi_system_fdg`, target `nemi_system` (`platform/cmake/Fledge.cmake`), linked by
  `nemi_net`, `nemi_video` on Linux and `nemi_plugins` (so by every program with a window). Not on Emscripten.
- New there: `window_x11.fdg`, `window_win32.fdg`, `desktop.fdg` (numbers of events and wishes), `camera_v4l2.fdg`, `pads.fdg` (joysticks, motors, XInput),
  `speech_linux.fdg`, `vitals.fdg`. Thin C++: `PlatformLinux.cpp`, `PlatformWin32.cpp`, `DesktopWindow.h`, `CameraV4l2.cpp`, `Gamepad*.cpp`, `Haptics*.cpp`,
  `PadMotors.h`, `SystemSpeechLinux.cpp`, `DeviceVitals.cpp`.
- `memoryLine` of `HostRules.h` is gone, its line in `tests/fledge/host.cpp` too, which gives that test a new digest.

Checks: docs/fledge/media.md, "Windows, cameras, pads". The comparisons with the old C++ ran on Linux x64 and under Wine with MinGW.

Not run: real Windows and MSVC, a screen with another density than 96, a true camera, pad or motor, Android (its memory, version and heat now come from
`vitals.fdg`), Wayland without XWayland (as before there is no window).

Next: codecs of the systems, TLS of Android and Apple, then the platforms Android, iOS, macOS and web.
