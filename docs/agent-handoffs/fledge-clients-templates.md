# fledge-clients, stage 9: screen templates without Lua

Owner: engine. Branch `claude/project-thread-y0t1j4`, goes into `claude/project-thread-85kgdi`, target `6.0.0`.

- `engine/ui/templates/*.rml` have no scripts and no `onclick`. `<body menu="shop|levels|profile|settings|result">` names the part of a screen.
- `engine/ui/fledge/ready.fdg`: rows of levels, stars, the player's level, the reward of a match. `menus.fdg` fills the value `menu` of the data model
  when such a screen opens and does the actions of `call('shop.press', it.id, it.kind)` and others.
- `engine/ui/GameMenus.cpp` binds `call`, `open` and `back` of documents itself: a function of the game's Lua goes first, then an action. They work
  without a Lua state. New for the host: the languages, and `notice`, `howto`, `language`, `start` in `Host::service`.
- `ui/screens.json` may have `"result"`: rewards, XP of a level and seconds for stars, which were numbers in the scripts.
- Games with screens from the old templates keep them: they do the same as before.

Differences for a game that takes a new template: a match saves the profile at most twice; a hook that `ui/main.lua` sets with `ui.screen(...)` before the
screen loads stays (the script of the old template took its place); a new language does not set the shown reward to zero.

Results (Linux container, x64, GCC, Release):

- `fledge_game_menus` with the old `meta.lua` and the old templates: old templates, new templates and the wizard kit look and ask the same as with
  Lua in all steps and in 400 clicks and events by chance each. The new templates do the same without a Lua state.
- No slower: numbers in [clients](../fledge/clients.md). The bare event of a click takes 0.3 us more, which its redraw of about 0.1 ms hides.
- `ready.fdg` and `profiles.fdg`: 5 tests. `fledge_match_documents` and `fledge_view_scripts` pass.
- `NemiGame` under Xvfb: seven screens of the new templates are the same pictures as those of the old ones; clicks change the language, open the shop, buy,
  go back and start a match from the list of levels.

NOT RUN: a real store and ads, WebAssembly, MSVC and MinGW, macOS, iOS, Android, `nemi_tests` as a whole.

Next: scripts of the UI in Fledge (`ui/main.fdg`). `ui_api` in `apps/editor/core/UiOps.cpp` should name `menu` and the actions; that file belongs to
the thread of Studio.
