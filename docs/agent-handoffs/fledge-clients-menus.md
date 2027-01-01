# fledge-clients, stage 8: menus of a game

Owner: engine. Branch `claude/project-thread-y0t1j4`, goes into `claude/project-thread-85kgdi`, target `6.0.0`.

- `engine/ui/fledge/menus.fdg` and `profiles.fdg` have the player's profile, the shop, the history of screens and the popups. They are a library
  of their own, `nemi_menus_fdg`, made by `tools/fledge/generate.py`.
- `engine/ui/GameMenus.cpp` is the host: documents and the data model `meta` of RmlUi, and the way to the Lua of a game. The client gives it files, texts,
  the store and ads (`GameClient::initMenus`). `JsonModel.h` is shared with `MatchDocuments.cpp`.
- `engine/assets/ui/lib/meta.lua` went from 551 lines to 186: the Lua names of these functions, handlers and hooks of the game. Lua games work as before.
- `third_party/rmlui/Source/Lua/LuaDataModel.cpp` takes a model that the host made without an error in the log.

Results (Linux container, x64, GCC, Release):

- `fledge_game_menus`: a game of the screen templates and one of the wizard kit look and ask the same as with the old `meta.lua`, in the written
  steps and in 800 clicks and events by chance. No slower in any of the measured operations; numbers in [clients](../fledge/clients.md).
- Memory stays the same over 75 000 asks. Before the host opened the menus again with their state, each change of a profile left 16 KB.
- `NemiGame` under Xvfb with a game of the templates: home, shop, a purchase, one that costs too much, the saved profile in a second run, a match and back
  to the menu, a popup in `--ui-screen`, which saves nothing.
- `fledge_match_documents`, `fledge_view_scripts`, `nemi_ui_viewport_tests` and `nemi_pulse_source_test` pass.

Found, not changed: the language button of the wizard kit (`tools/wizard/kit/ui/screens/settings.rml`) gives `game.setLanguage` a row of
`game.languages()` instead of its `id`, so it only writes an error. The kit belongs to the thread of Studio and tools.

NOT RUN: a real store and ads, WebAssembly, MSVC and MinGW, macOS, iOS, Android, the whole CTest suite.

Next: scripts of the UI in Fledge (`ui/main.fdg`), then the screen templates without Lua.
