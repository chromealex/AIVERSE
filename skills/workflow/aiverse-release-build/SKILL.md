---
name: aiverse-release-build
description: Package an AIVERSE game for macOS, iOS, Android, web, Windows or Linux through MCP - branding, splash, toolchain check and install, size estimate, background build and status, honest verification report.
---

# Release build

Reference: `docs/overview.md` "Building for platforms - aiversebuild". Output: `<project>/Builds/<platform>/` with a size report; never the engine checkout's `build/`.

1. Identity: `branding_get` / `branding_set` (name, icon, ids), `set_manifest`; `splash_preview` for the loading screen.
2. `toolchain_check` for the target; `toolchain_install` (or `build_start {installMissing: true}`) for what is missing - Android pulls JDK 17, SDK, NDK, Gradle.
3. `build_estimate` - size per part; shrink big assets before building.
3b. MARKUP question (device and desktop test builds): ask "Use MARKUP (bug reports from the build with Send to Agent)?". MARKUP is never in Release: offer it only for Debug/dev builds. If yes, follow skill `aiverse-markup-bridge`: state the network limits (same Wi-Fi/LAN as the bridge computer, that computer on and awake, no mobile data, guest Wi-Fi, client isolation or VPN, port 8443/TCP, first-run certificate trust), check or start the bridge on the user's computer (`tools/agent_bridge/run_bridge.py status` / `start --project`), then `build_start {target, markup: true}` (Debug with the bridge origin, build and project; Android Debug also pins the bridge's local CA). If no, build as usual.
   Two MARKUP levels, both Debug-only (compiled out of Release by `NDEBUG`): (a) local MARKUP, in every Debug build with no flags (`build_start {target, config: "Debug"}`): F9 or the on-screen MARKUP button on touch devices pauses the game; marks with a note each, frame zoom, Camera mode (move the real camera while paused, Capture frame; Resume puts the camera back), Copy for agent / Save bundle; no network needed. (b) Send to Agent: `markup: true` plus the bridge, as above. Tell the user which one the build has. A Release build never has either; if MARKUP code changed, check that Release still compiles before reporting.
4. `build_start {target, config: Release}` (macos, ios, android, web, windows, linux, all) -> poll `build_status`. Exit code 3 with `RTS_MISSING_TOOLCHAIN` = go back to step 2.
5. Run the result where possible: desktop/web launch to the main menu and one match; phones via the device or simulator when available.
6. Report per platform: built / launched / played / not verified (signing, store upload, devices not tried). Never claim a platform works because it compiled.

Runtime library: none. Workflow over the engine MCP build tools.
