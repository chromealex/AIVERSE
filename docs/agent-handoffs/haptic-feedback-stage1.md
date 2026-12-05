# haptic-feedback — stage 1 handoff (implementation)

Owner: inputflow. Branch `feature/haptics-dec05` (base `origin/main` 298f727360).
Stage commits: cab1353acb (implementation), d08f3c70f8 (AIVERSE_HAPTICS_PROBE device probe).

## What exists

- `engine/platform/HapticsData.h` (header-only, device-free): `Effect` / `Key` envelopes, `sampleEffect`,
  `motorsFor` (sharpness -> low / high motor), `patternFor` (phone waveform), `Rule` / `Config` with
  `parseConfig` / `writeConfig` / `defaultConfig` (12 built-in effects, 10 default rules for engine
  sources), `Settings` + `parseSettings` / `writeSettings`, `Mixer` (16 voices by priority + continuous
  channels, max per motor), `RuleSet` (`evaluate`, `evaluateRule`, cooldowns).
- `engine/platform/Haptics.h` + `haptics/HapticsCommon.cpp`: `System` (`configure`, `setSettings`,
  `trigger`, `triggerRule`, `play`, `setContinuous`, `update`, `devices`, `stopAll`, `stats`), `Backend`,
  `system()`, `detail::setBackend`. Gamepads streamed (on change + 0.1 s keep-alive), phone by waveform /
  0.08 s slices for continuous levels.
- Backends `engine/platform/haptics/`: `HapticsWin.cpp` (XInputSetState), `HapticsLinux.cpp` (evdev
  FF_RUMBLE beside jsN), `HapticsApple.mm` (GCController.haptics + Core Haptics; iPhone Taptic Engine;
  ARC; `-framework CoreHaptics`), `HapticsAndroid.cpp` (JNI to `AiverseActivity.hapticPhone/Pattern/
  Cancel/PadAvailable/Pad`; `androidGameThreadEnv`, `androidActivity` in PlatformAndroid.cpp,
  `androidGamepadDeviceId` in GamepadAndroid.cpp; VIBRATE in the template manifest), `HapticsWeb.cpp`
  (vibrationActuator dual-rumble, navigator.vibrate PWM), `HapticsNone.cpp`.
- `engine/platform/HapticSources.h`: `physicsContacts` (closing speed), `VehicleTracker` (road, kerb,
  landing, surface, skid from `VehicleTelemetry`), `quakeMagnitude` (`physis::QuakeEvent`), `PlayerTracker`
  (damage, weapon.fire). Templates: no Box3D / vehicle / PHYSIS include in the platform header.
- InputFlow profile: optional `Profile::haptics`; `UserProfiles::setHaptics` / `hapticSettings`; `reset`
  keeps it. `lib_feedback`: `FeedbackKind::Haptic` (appended).
- Hosts: `GameClient` (game.json block, `haptics.cfg`, sim events by name with who / magnitude, update per
  frame, stop on leaving a match, probe); FPS / actor client (damage / shots, driven vehicle telemetry once
  per advanced tick with a local authority, F10 settings: Vibration, Gamepad, Phone, strength).
- MCP `haptics_get`, `haptics_validate`, `haptics_set` (Project::saveManifest History step,
  expectedVersion), `haptics_preview` (effect, inline definition or event through rules); audit baseline
  family `haptics`. Studio tool panel `haptics` (Gameplay group, dock right).
- Skill `skills/ui/aiverse-haptics` (catalog regenerated), docs `docs/haptics.md`, sections in
  `docs/game-format.md`, `docs/enhanced-input.md`; roadmap text physics/haptic.

## Checks actually run (container, on the stage tree)

- `clang++ -std=c++20 -fsyntax-only` (and g++): tests/haptics_tests.cpp, HapticsCommon.cpp, HapticsLinux.cpp,
  HapticsNone.cpp (-Werror), tests/libraries/enhanced_input_config_tests.cpp (-Wall -Wextra -Werror
  -pedantic, both compilers), apps/editor/core/HapticsOps.cpp, apps/fps/client.cpp, apps/client/GameClient.cpp:
  PASS (no diagnostics from the new code). Syntax only: nothing linked or executed.
- `python3 tools/layers/check_layers.py` OK; `tools/genre/check_registry.py` OK; `tools/agents/check_contracts.py`
  0 errors; `tools/skills/catalog.py check` OK; `tools/skills/audit.py --strict` 0 errors;
  `tools/libraries/catalog.py check` OK; `tools/libraries/generate_gameplay.py --check` OK;
  `tools/agents/check_feature.py docs/features/haptic-feedback.json` 0 errors; JSON of systems.json and
  feature-policy.json valid.
- `tools/studio/test_design_system.py`, `test_new_panel.py`, `test_web_bundle.py`: OK.
- Node 22 `--experimental-strip-types --test` toolSchema, workspaces, nested-dock, dock-layout, layoutPresets,
  workspaceTabs: 63/65; the 2 failures (nested-dock "default tree ... exactly one copy", "on-demand tools
  reopen ...": `ai_graph` missing) fail identically on origin/main 298f727360 (checked on an archive of main):
  pre-existing, not caused by this branch.

## NOT RUN

- Any build, link or test execution: `haptics`, `library_enhanced_input_config`, `library_gameplay`,
  `haptics_mcp`, MCP registry audit, `aiverse_client` build (Mac job 76-haptics-stage1 queued/launched).
- Windows, Linux evdev, web, iOS backends: not compiled anywhere yet (only Linux syntax-checked); macOS
  backend compiles in job 76 with `aiverse_client`; Android in device job 78-haptics-a05s.
- Device behaviour on any pad or phone; Studio panel live run; npm typecheck (no node_modules here).

## Risks / open questions

- Apple: `GCDeviceHaptics` engines per handle locality may not start on some pads; then the pad is not listed.
- Linux evdev needs write access to the event node; without a udev uaccess rule the pad has no haptics.
- Android pad vibrators are single-motor (low/high merged); phone waveform amplitude falls back to on/off
  when `hasAmplitudeControl()` is false.
- No default sim-event rules: RTS games vibrate only after authoring `haptics` rules (deliberate).

## Next

1. Read `done/76-haptics-stage1.log`; fix compile/test failures; record evidence under docs/evidence.
2. Device job 78-haptics-a05s (A05s phone vibrator via the probe): record logcat / dumpsys result.
3. Evidence report via `tools/agents/evidence.py` is not possible here (needs the build); keep tests not_run
   in the manifest unless MAIN accepts the Mac log as evidence.
