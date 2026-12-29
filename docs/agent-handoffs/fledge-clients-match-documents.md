# fledge-clients, stage 7: documents of a match without Lua

Owner: engine. Branch `claude/project-thread-y0t1j4`, goes into `claude/project-thread-85kgdi`, target `6.0.0`.

- `engine/fledge/scripts/documents.fdg` decides which documents `ui/hud/<name>.rml` are loaded and shown. `tools/fledge/scripts.py` puts it into the
  program of every game.
- `engine/ui/MatchDocuments.cpp` gives RmlUi the values of `ui.set` as the data model `script`, straight from JSON, and passes `event(...)` and
  `send(...)` of documents on. It stays C++ as long as RmlUi is.
- `engine/assets/ui/lib/scriptui.lua` and its bridge are gone, with the Lua tables `scriptui` and `scripthost`.
- The docs said `send('id', {...})` could pass values. RmlUi has no tables in expressions, so it never did; the docs say so now.

Results (Linux container, x64, GCC, Release):

- 16 steps with two real documents (screens, lists, conditions, input, clicks, reload, another match) look the same as with the Lua and ask the same.
- A frame with new values: 34-41 microseconds in RmlUi, with the Lua 41-45.
- `fledge_match_documents`, `fledge_view_scripts` and `nemi_ui_viewport_tests` pass; the client files compile.

NOT RUN: a match on a screen, WebAssembly, MSVC and MinGW, macOS, iOS, Android, the whole CTest suite.

Next: `engine/assets/ui/lib/meta.lua` (profile, shop, screens). Documents of games call it from `onclick` in Lua, so it needs scripts of the UI in
Fledge first (`ui/main.fdg`).
