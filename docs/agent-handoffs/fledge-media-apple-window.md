# fledge-media — window, services, web requests and plugins of Apple

Owner: engine. Branch `claude/project-thread-d9hega`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. After fledge-media-apple.md.

- New library `engine/platform/apple/fledge` (`nemi_apple`). `tools/fledge/generate.py` makes it for a target of Apple (`FOR_APPLE`).
- `PlatformMac`, `PlatformIOS`, `GamepadApple`, `HapticsApple`, `SystemSpeechApple` and `HttpApple` are `.cpp` files now. `PermissionsApple.cpp` took the
  place of `MicrophoneApple.mm` and `CameraPermissionApple.mm`, `PlatformApple.cpp` has what both systems share.
- `nemi_pack` and `nemi_runtime` link `nemi_apple`.
- Tests on a Mac: `fledge_apple_window`, `fledge_apple_services`. Their sums are still 0: take them from the files of before (4bf5ab555d) with `--print`,
  compare the texts, then write the sum.

Checks: docs/fledge/media.md, "Window, services, web requests and plugins of Apple".

Not run: a Mac, an iPhone, a simulator, real pads and motors.

Next: the check on the Mac Studio, then `ArKitBackend.mm` and `PlatformWeb.cpp`.
