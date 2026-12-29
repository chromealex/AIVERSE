# fledge-apps, stages 90-93 and 95: buildings, branding, neural networks, lights, heat, cameras, overlays, raids

Owner: apps. Branch `claude/project-thread-cysi54`, after docs/agent-handoffs/fledge-apps-sound.md, target `6.0.0`.

- `apps/editor/fledge/{building,branding,neural,light,heat,lens,overlay,raid}_ops.fdg` hold parameters, order of steps, messages and
  answers. C++ of the same names answers what they ask the engine for (`lens.check`, `raid.run`, ...).
- `ops.fdg` got steps for rules.json (`"doc": "rules"`, `"checked"`), null in a part of a map, maps of a world (`"checked"` of a map).
- `light_rules` are functions that MapDoc and Studio call for a light, the block of light and the ids of lights.
- `lens::` of `LensOps.h` is gone, only the operations used it. `overlay_placement_preview`, `overlay_preview` and `view_lighting` stay
  in C++: they are about the cells of the open map and about windows.

Checks (Linux container, GCC, -O3), the old server against the new one with random calls: buildings and branding 300 with speech; neural,
light, heat 100 each; cameras 250; overlays 150; raids 150: only times of runs differ. Tests that pass: heat_mcp, neural_mcp,
lens_mcp_stdio, the tests of `tests/lens_ops_test.cpp`, `tests/fledge/editor_ops.cpp`, `tools/mcp/test_building_modules_stdio.py`,
`tests/editor/scene_entity_mcp.py`, xr_mcp_recording, difficulty_curve_mcp, online_mcp, haptics_mcp, ui_sprites_mcp and others.

Not run: Studio with these stages (its light document test), Windows, macOS, the web.

Next step: Motion Director, then scenarios and materials.
