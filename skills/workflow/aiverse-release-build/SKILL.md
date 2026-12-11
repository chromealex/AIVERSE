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
3c. PROTECTION question (optional, off by default): ask "Protected build (encrypt assets / strip symbols) for this build?". Protection raises the cost of AI-assisted unpacking of data and copying the game; it is never a wall (anything on the device is reachable). It is the project's choice, set in the build window or `protection` in `game.json`, and only applies to Release (incompatible with MARKUP, LivePatch and Agent Bridge debug tracts). Modes:
   - **Off** (default): same build as today; use for development.
   - **Basic**: encrypt resources + strip symbols + integrity check. A generic unpacker / `assetpipe extract` no longer yields asset bytes; minimal size/time overhead.
   - **Strengthened**: Basic + obfuscate marked native modules + key from server. A bare copy will not run without the key; noticeable size/time cost.

   `keySource` picks where the resource key comes from: `derived` (offline, reconstructed in the binary) or `server` (online activation; a bare copy will not run). Offline keys live in the binary, so a determined reverse engineer can still recover them — set expectations honestly. Each protection switch and the size/time trade-off are the user's; describe what each mode does and its outcome, do not enable anything by default.

4. `build_start {target, config: Release}` (macos, ios, android, web, windows, linux, all) -> poll `build_status`. Exit code 3 with `RTS_MISSING_TOOLCHAIN` = go back to step 2.
5. Run the result where possible: desktop/web launch to the main menu and one match; phones via the device or simulator when available.
6. Report per platform: built / launched / played / not verified (signing, store upload, devices not tried). Never claim a platform works because it compiled.

Runtime library: none. Workflow over the engine MCP build tools.
