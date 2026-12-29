# Fledge, apps: stage 70, screens of a game

- `apps/editor/fledge/ui_ops.fdg` holds six operations: `ui_api`, `ui_screen_list`, `ui_screen_create`, `ui_screen_delete`,
  `ui_screens_config`, `ui_validate`. `UiOps.cpp` keeps what needs the engine: `ui_preview`, sprites, previews of deformations, and it
  tells whether a piece of Lua can be read.
- New in `ops.fdg`: the ask `texts` (several files at once, of the project or of the engine), `names:DIR` and `text:PATH` in `needs`, and
  `logged` for a line in the log of the editor.
- `ui_validate` reads documents without regular expressions.

Compared outside of the tree with the C++ from before on copies of two games with the screens of the wizard: 9600 random calls with bad
names, documents, settings, scripts and language files give the same answers, refusals, files and notes. After that two things changed on
purpose: `ui_api` tells of ready screens without scripts (`<body menu="...">`, the actions of `call`, `"result"` of `ui/screens.json`), and
`ui_validate` counts the screen `dialog` as used by `settings.reset`, which opens it. A `ui/screens.json` that is a list and not an object
is now read as an empty one.

Times: `ui_validate` 2.6 ms (3.4 before); create, delete, list and settings take the same time as before; `ui_api` 0.16 ms (0.07 before),
its long answer goes through JSON text.

`tests/fledge/editor_ops.cpp` checks the steps of these operations; built by hand, it passes.

Not run: the full build with this stage, Windows, macOS.
