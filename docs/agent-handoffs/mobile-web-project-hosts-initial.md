# Actor and voxel projects on Android, iOS and web, with on-screen controls

Owner: inputflow. Branch `claude/project-thread-onhjrd`, target `main` (after 5.2.0).

## Problem

Exports of `module: "actor"` (racing, first person) and `module: "voxel"` for Android, iOS and web opened the strategy
menu: their clients were compiled into `aiverse_client` on desktops only. They also had no touch control.

## Change

- `engine/actor/CMakeLists.txt`, `games/voxel-sandbox/native/CMakeLists.txt`: both clients are part of the game client on
  every platform. `aiversebuild` copies `games/voxel-sandbox` into source exports of voxel projects.
- `platform::resolveContentRoot()` on Android, iOS and web; Android reads `contentRoot()/file` paths from the pack or the APK.
- `client::runHost` (`apps/client/HostBoot.h`): shared start of a project host; on the web the app lives as long as the
  page. It applies game.json graphics and gpu settings and logs `[client] project host: <module>`.
- A lost GPU device: presentation is rebuilt, the match (server and client) stays.
- `engine/ui/TouchControls.h`, `InputFlowAdapter::pressAction`, `setVirtualAxis`: stick, buttons, pedals, drag to look.
- The voxel client uses InputFlow actions (`VoxelInput.h`) instead of raw keys, and gets gamepad support with them.
- `TouchAccessibility.h` moved from the library to `engine/gameplay` (the engine includes it now).
- `TerraWeaveGrownTreeModel.h`: `std::thread` with join, the Android NDK has no `std::jthread`.
- `Renderer3D::drawCustomOpaqueAo` moved out of line: main did not compile for Android at all, because the NDK libc++ needs
  the complete `RtSourceItem` to copy the span.
- CI web job: racing, fps_arena, voxel_sandbox start their own client, on a desktop page and with touches.

## Results

- Web (Emscripten 6.0.13, -Werror), headless Chromium with software GL: the three templates start their own game on a
  desktop page and on an emulated phone (844x390, touch). Checked: throttle, steering; stick, fire, look; swimming,
  placing a block, picking an item by tap. After WEBGL_lose_context and restore all three go on.
- Linux x64 gcc -Werror: client builds, racing and voxel start; `aiverse_hosted_view_tests` (with the new touch
  controls check), `voxel_game`, `library_policy_mechanics` pass. `enhanced_input_adapter_tests.cpp` was compiled by
  hand with gcc and clang and passes.
- Android arm64 (NDK 28.2, `aiversebuild --target android`): release APKs of voxel_sandbox and racing are built.

## Not run

- Android: the APKs were not started (no emulator acceleration or device here).
- iOS: not compiled; asked for a check on a Mac.
- Real phones, frame time on them, the changed CI job, the full test suite, the Mac quick gate.
- Windows and macOS builds of the changed files.
- Mac quick NOT RUN: no Mac here, the project owner allows this check after landing.

## Known limits

After a race or a match ends there is no restart button (same as on a desktop). These clients load English texts only,
so the translated labels appear once they pick a language. The voxel sample starts the player in the sea.

## Next step

Start both APKs on a phone, build racing and voxel_sandbox for iOS, then close `accept-mobile-web-project-hosts`.
