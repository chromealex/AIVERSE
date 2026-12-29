# The list of a scene, layers of a live planet, plants in view and lights of actors, in Fledge

Branch `claude/project-thread-mg3t7w`, lands in `claude/project-thread-85kgdi`. Stage after `fledge-apps-studio-assets.md`.

- `apps/editor/fledge/scene_list.fdg`: groups of the hierarchy, and which entity may be put under which.
- `live_layers.fdg`: how much of a running planet is asked for at once, and in which order.
- `plant_focus.fdg`: where the camera goes to see one plant or a group of them.
- `actor_lights.fdg`: the document with the lights of an actor, its limits and the words of its refusals.
- `graph_drafts.fdg` (`is_shader_draft`), `studio_forms.fdg` (`map_light`, `is_light`), `engine/fledge/key_codes.fdg` (`of_page`): what the same
  headers needed from modules that were there already. The groups of the editor library answer as before.
- No new functions for C++: the old headers stay until their callers are Fledge (`docs/fledge/apps.md`, "Ready, waits for its callers").

| Check, x86-64 Linux | Result |
| --- | --- |
| `fledge test` of the editor library | 281 passed, 0 failed |
| Hierarchy, layers and plants beside the old headers: trees, groupings, fits, requests, lines | 12,000 rounds, 0 differ |
| Lights of actors, drafts of shader graphs, keys of a page beside the old headers | 12,000 rounds, every single character and named key, 0 differ |
| CTest, a real Studio, speed, other compilers, Windows, macOS, web | not run |

Next: editing planets in Studio (overlays of processes, fields of gravity, regions), then the small headers that are left.
