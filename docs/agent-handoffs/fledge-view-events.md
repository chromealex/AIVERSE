# fledge-view, stage 58: events, scrolling with a finger, fields, keyboard on the screen

Owner: view, fx, ui. Branch `claude/project-thread-fwc56w`, into the port branch, target `6.0.0`.

- `engine/fledge/ui_layer.fdg`: all that `UiLayer` does with events: pointer, keys, the finger that scrolls a list (InputFlow context `UI.TouchScroll`),
  the keyboard of the system and the one on the screen, right-to-left classes, the order of a frame. One export, `nemi_fdg_ui_layer`.
- `ui_tree.fdg`, `Tree.cpp`: the door gives events to RmlUi, scrolls, watches elements that may go away, reads files; questions from 60 on are about the
  window and go to `UiLayer::Impl::window`.
- `ui_touch.fdg` holds its settings (`fresh`) and the tests of the gesture that were in `tests/ui_touch_scroll.cpp`.
- Removed: `UiTouchScroll.h`, `UiKeyboard.*`, `fledge/KeyboardFile.*`, `exports/view_keyboard.fdg`, the calls of the finger in `exports/view.fdg`.
- RmlUi: an element pressed twice without a release between (finger and mouse) and then removed crashed at the release, before the port too. Mended in
  `third_party/rmlui/Source/Core/Context.cpp`, noted in `README-vendor.txt`.

Checked here: old and new layer with the same 3,100 random screens, 150 steps each: the same (see `docs/fledge/view.md`); time 0.95; memory over 200,000
steps; own tests of the modules; syntax of the files that changed and of their users.
Not run at this commit: the full build and its tests (`ui_touch_scroll.cpp`, `ui_viewport.cpp`), a phone with a real keyboard, a browser.

Next: menus (`GameMenus.cpp`, `UiLua.cpp`, `MatchDocuments.cpp`), touch controls, race HUD, frames of pictures, the rest of `UiLayer.cpp`.
