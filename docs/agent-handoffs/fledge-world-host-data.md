# Host registration, commands and game data

Implementation 422ca63d4e.

Starting revision `59bdc53484`. Before this stage the progress report
showed 31.3% switched and 57.1% written. The report counts committed
revisions. Recheck after landing.

## Standalone owners

* `engine/game/HostSystems.h` and `HostSystems.cpp` map to
  `game/headless_hosts.fdg`, `game/headless_project.fdg` and
  `game/headless_actor.fdg`. A project's registry replaces a matching
  name in place, skips incomplete entries and takes the first match.
  World-space actors take precedence, including the disabled-host error.
  Voxel registration follows both VoxelHostRegistration.cpp and
  VoxelHostDisabled.cpp. Each call creates an independent simulation.
  Started retains the optional typed actor and host() enforces its presence.
  The dedicated actor runner reads the world-space rate. An explicit replay
  rate remains authoritative and the actor checks it against its rules.
* `Prompts.cpp` uses town_setup for enabled sides and core_access for the
  ordered command declaration. The menus in game/prompts now own copies of
  both arrays just as showPrompt takes a value. The existing picks, tick
  filtering, hashes, side count and 100000-pick archive limit are retained.
* `MatchChat.h` maps to game/match_chat and game/command. The sender and
  live edits share byte packing. The receiver masks each byte before
  narrowing the signed argument word and tolerates unused high bytes.
  GameCore still emits the chat event. Invalid input carries no payload.
* `GameData.cpp` uses game/game_data for lookups, tags, damage and target
  checks. Unknown stats now preserve both the failure flag and Damage
  fallback. rules_game and rules_read own presets, AI players, victory
  and flow. rules_ready handles inheritance, designs, character insertion
  and alias validation before object diagnostics. match_setup reads
  deformation, progression and raids in native order. Policy.validate
  handles the map-free controller pass. Bunker Wars uses its existing
  config reader and creates a factory only in the match loader. Project
  policies without a validation hook use `validate:none`.
* `GridFieldData.h` maps to game/grid_field_data and rules_data for
  enums, effects, emitters, fuel, kernels and defaults. game/outside
  owns fuel tests and raw conversions. rules_fields applies map overrides.
  game/grid_field_setup copies definitions and keeps the resolved rules
  view unless a map supplies its own. Row numbers from the rules document
  were previously interpreted in the combined match document. The actual
  view value is the GridFieldDef JSON member. The unused C++ FieldViewDef
  wrapper has no separate consumer. field_start and map_fields own rounded
  dimensions, fills and RLE.

## Checks

Pinned `fledge test --interpret --filter "host data"` passed 6/6 in
fixed and 6/6 with `--feature float`. The real actor test first exposed
the intentional ActorModule.cpp refusal for tick rate 20 versus 30.
It now asserts that refusal and then launches at 30. The remaining cases
exercise optional host registration from tests/build/optional_host_factory.cpp,
UTF-8 boundaries and signed words, menu isolation and malformed archives,
view inheritance and overrides, Q16/RLE and rules diagnostic precedence.

Fixed filters passed for project AI (5), registered bots (6), wave rules
(3), prompt decisions (1), a default headless project (1), actor map
override (1), both live edit packing checks (2), project aliases (1)
and composed rules (1). Staged Bunker Wars passed `fledge check` for
project_native and bw_ai_controller_test with its real project_ai.

The six Ready entries cover standalone behavior. No C++ files were
removed. Check packaged builds and remaining C++ callers before switching.
No native build, full test run or regeneration was performed in this stage.
