# Fledge, apps: stage 76, calls of editor operations without JSON texts

- `fledge::editorStep` (`apps/editor/fledge/EditorOps.h`) takes and gives `Json`. The values go over as rows with their texts (`JsonRows`), and
  come back the same way (`JsonRows::read`). Before, each call wrote and read JSON text twice on both sides.
- The memory of a small call stays for the next one of its thread; after a large one (above 1 MB) it is given back.
- All operations in Fledge and the parts `build_window`, `inspector_edits`, `replay_presets`, `studio_plugins`, `zone_edits` use it.

Times of the part that Fledge adds, for a block of about 1 KB: 15 us before, 5 us now. The state of the Build window takes 50 us, before the move
to Fledge 64 us; saving a preset 88 and 126 us, its list 46 and 46 us; the check of all screens of a game 0.8 and 2.3 ms.

Compared again with the C++ from before, outside of the tree: zones 11,000 calls, inspector 36,000, Build window 12,000, replays 3,200, projects
1500, effects 700, online 700, screens 380, curves 60: the same answers. `ui_validate` and `ui_api` differ only by what the clients' stages added
(`settings.reset`, results of a match).

Not run: the full build with this stage, Windows, macOS.
