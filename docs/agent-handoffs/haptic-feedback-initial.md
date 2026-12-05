# haptic-feedback — initial handoff

Owner: inputflow (haptic output devices live beside InputFlow's gamepad devices in `engine/platform`).
Branch: `feature/haptics-dec05` from `origin/main` 298f727360.
Roadmap: `physics` / `haptic` (in-progress; text updated in `docs/devlog/systems.json`).

Scope agreed with the integrator brief:
- Shared engine haptics layer: effect description (intensity / sharpness envelopes, low / high motor),
  per-device backends (Windows XInput, Linux evdev, macOS / iOS GameController + Core Haptics, Android
  Vibrator / InputDevice vibrator, web Gamepad vibrationActuator / navigator.vibrate), no-op elsewhere.
- Event sources from existing owners only (physics contacts, vehicle telemetry, PHYSIS quake, damage /
  shots, sim events); no competing solver; presentation only, never in ticks or checksums.
- Data-driven rules in game.json "haptics"; player preference in the InputFlow user profile.
- Native API, skill, MCP ops, Studio panel, tests (unit + fake backends + MCP), docs.

Reuse found: `engine/platform/Gamepad.h` slots and backends (same platform split), InputFlow
`UserProfiles` for persistence, `lib_feedback` (new `FeedbackKind::Haptic`), the client's existing
sim-event-by-name routing (`game::script::simEventType`, as camera shakes do). No haptics code existed
(only the FMOD importer records a Unity `vibrateType`).

Acceptance: `haptics`, `library_enhanced_input_config`, `haptics_mcp` CTest pass on the Mac; client
targets build; device evidence where feasible (Galaxy A05s phone vibrator).
