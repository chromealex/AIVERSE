---
name: aiverse-haptics
description: Add or tune vibration feedback in any AIVERSE game (gamepad rumble, phone vibration, web) from physics contacts, vehicle telemetry, PHYSIS quakes, damage, shots and sim events; game.json "haptics" effects and rules, the player's strength/off setting, haptics_* MCP ops and the Studio Haptics panel.
---

# Haptic feedback

Read `docs/haptics.md`, then `engine/platform/HapticsData.h` (data, rules, mixer),
`engine/platform/Haptics.h` (device system, backends) and `engine/platform/HapticSources.h` (event sources).
Haptics are presentation only: never feed them into a tick, command or checksum.

## Authoring a game's haptics (data only, no engine code)

1. `haptics_get` on the open game: the current `game.json` "haptics" block (null = defaults), what it
   resolves to, the built-in effects (`tap`, `click`, `impact`, `heavy`, `explosion`, `damage`, `fire`,
   `kerb`, `landing`, `road`, `skid`, `rumble`) and the default rules. Keep its `version`.
2. Write effects only for shapes the library lacks: `{"duration": s, "keys": [[t, intensity, sharpness]]}`
   (sharpness 0 = heavy / low motor, 1 = crisp / high motor) or flat `intensity` / `sharpness`.
3. Write rules: engine events (`physics.contact`, `vehicle.road|kerb|landing|surface|skid`, `quake`,
   `damage`, `weapon.fire`, `explosion`) or game sim events by name (`hit`, `died`, `attack`, ...) with
   `who` (`self`, `target`, `any`) and `magnitude` (`one`, `value`, `fixed`). Map the magnitude with
   `min` / `max` / `curve`; add `cooldown` for frequent one-shots; `continuous: true` for textures (road,
   skid, quake). A `rules` array replaces the default rules: copy the defaults you still want.
4. `haptics_validate` the block, then `haptics_preview` (`effect` + `scale`, or `event` + `magnitude`) to
   read the motor curves and the phone waveform, then `haptics_set` with `expectedVersion`. One History step.
5. Studio: panel **Haptics** (Gameplay group) runs the same ops.

## Wiring a host (engine / native module code)

- Configure once: `parseConfig(manifest["haptics"], config, &error)` (fall back to `defaultConfig()`),
  `system().configure(config)`, `system().setSettings(profile)`.
- Each frame: collect `SourceEvent`s from the owners' presentation copies (`physicsContacts` over
  `Scene::contactBegins()` with a focus filter for the player's bodies; `VehicleTracker::update` once per
  advanced tick with the time since the previous one; `quakeMagnitude` at the listener; `PlayerTracker`
  for health / shots), `trigger()` each, then `update(dt)`. Stop with `stopAll()` when the match ends.
- Native games on `lib_feedback`: map `FeedbackKind::Haptic` actions to `system().play(id, magnitude / 1000.f)`.
- Player preference: `UserProfiles::setHaptics(user, settings)` / `hapticSettings(user)` (InputFlow profile).
- Tests: `hp::detail::setBackend(&fake)` with a fake `Backend`; never require a real device in CI.

## Do not

- Do not poll devices or vibrate from simulation systems, or read wall time in sim code for haptics.
- Do not add a second rumble path beside `platform::haptics::system()` or a per-game backend.
- Do not claim device behaviour from unit tests: record which backend was exercised on which device.

## Validation

`ctest -R '^(haptics|haptics_mcp|library_enhanced_input_config)$'` on a build with tests and `aiversemcp`.
Device checks: Galaxy A05s (Android phone vibrator) through the Android acceptance jobs; desktop pads by
hand. Record untested backends (Windows XInput, Linux evdev, iOS, web) as untested.
