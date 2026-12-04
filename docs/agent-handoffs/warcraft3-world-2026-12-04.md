
## Native map conversion • 2026-12-04

Head 4ccfeca6ae39e25d598e76335b8bbd2c0b574dca

- docs/agent-handoffs/warcraft3-world-initial.md
- docs/agents/feature-policy.json
- docs/devlog/systems.json
- docs/features/warcraft3-world.json
- docs/ru/warcraft3-import.md
- docs/warcraft3-import.md
- skills/workflow/aiverse-warcraft3-import/SKILL.md
- tools/importers/warcraft3/cli.py
- tools/importers/warcraft3/install_scene.py
- tools/importers/warcraft3/native_world.py
- tools/importers/warcraft3/resolver.py

Visual-only import remains the default. Native conversion is opt-in. It produces ordinary MapGrid rows and bounded NEREID boxes. Existing native tree and unit rules can replace model lookup. Generated unit types recognize explicit health and speed. Flights, blight, scripts, player mapping and exact cliffs remain outside the conversion. Next use rectangular W3E, WPM and object fixtures, inspect real native map load, and verify rollback on overflow. No third-party assets included.

Tests not run. Combined verification follows the implementation batch at the user's request.
