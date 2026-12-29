# fledge-view, stage 59: controls on a touch screen, lines over a race, language of the interface

Owner: view, fx, ui. Branch `claude/project-thread-fwc56w`, into the port branch, target `6.0.0`.

- `engine/fledge/touch_controls.fdg`: stick, buttons, pedals and looking around, over `touch_screen.fdg`, `input_hands.fdg` and `flat_draw.fdg`.
- `engine/fledge/race_hud.fdg`: countdown, place, lap, order, "wrong way", result, over `game_texts.fdg` and `flat_draw.fdg`.
- `engine/fledge/ui_language.fdg`: fonts and direction of a language, the report for `NEMI_UI_TEXT_REPORT`.
- These three are called by nothing yet. `TouchControls.h`, `RaceHud.h`, `UiLanguage.h` go with `apps/actor` and `apps/client`; they stand in `docs/fledge/view.md`
  under "Ready, waits for its callers".
- `engine/fledge/ui_files.fdg`: where the interface looks for a file, which texts of a document are keys. `UiLayer.cpp` and `Renderer.cpp` use it.
- `flat_draw.fdg` has `room`, `measure`, `write` and `rgba` for modules that draw with it.

Checked here: controls and race against the old C++ with 9,500 random players, 64 million numbers, equal in every bit; `UiLayer` against the old one again with
600 random screens; own tests of the modules; syntax of the files that changed.
Not run at this commit: the full build and its tests, a phone.

What stays in C++ in `engine/ui` until its callers move: `GameMenus`, `UiLua` and `MatchDocuments` join Lua, JSON of C++ and RmlUi and have few rules of their own;
`UiModelView` needs `Renderer3D`; `UiPatch`, `UiLayer`, `Tree`, `Renderer`, `Letters` are the bridge to RmlUi.

Next: the rest of `engine/fx`, then the view of a game.
