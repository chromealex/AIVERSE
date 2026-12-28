# Fixes after 6efe19ca (racing, shooter and voxel hosts on every platform)

CI run 52282652970 on main `6efe19ca` failed in four jobs. Three causes:

- Windows MSVC and MinGW: `apps/actor/client.cpp` includes `apps/client/HostBoot.h`, which now includes `engine/platform/EngineDir.h` and with it
  `windows.h`. Its macros `near` and `far` broke the engine headers after it. `EngineDir.h` removes both, as the editor headers do.
- Linux clang and arm64: `aiverse_hosted_view_tests`. Four checks fail exactly as in CI when a connected gamepad rests at 0.3 on both axes
  (tried with a fake pad). A CI machine most likely shows its virtual mouse as `/dev/input/js0`; the machine itself was not looked at.
  The test now reads no gamepads.
- Layer dependencies: `docs/runtime-flags.md` was not regenerated for `AIVERSE_TOUCH_CONTROLS`.

A player whose computer shows such a device as a gamepad would see drift in the game too. That is older than this change and is not fixed here.
