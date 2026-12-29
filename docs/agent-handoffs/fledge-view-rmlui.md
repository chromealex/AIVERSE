# fledge-view, stages 52 and 53: what RmlUi draws with

Owner: view, fx, ui. Branch `claude/project-thread-fwc56w`, into the port branch, target `6.0.0`.

- The owner keeps RmlUi (2026-12-29); its side in C++ in `engine/ui/fledge` is meant to stay and to be thin.
- Stage 52 (d3e75b33b): `ui_font.fdg`, `ui_letters.fdg`: fonts, glyphs on sheets, lines, effects of letters.
- Stage 53 (6a9bb41c8): `ui_paint.fdg`, `ui_linear.fdg` behind `Renderer.cpp`, `Letters.cpp`, `Linear.cpp`.
- 1,800 random plays of 150 steps make the same calls of the card and the same lines. 1.35 of the time, nearly all in `premultiply` and `picture`: to do.

Checked here: the comparison above, own tests of the modules, syntax of the C++ that uses them. Not run at this commit: the full build and its tests, Metal, a phone.

Next: drawing over a game without ImGui (fledge-view-flat.md).
