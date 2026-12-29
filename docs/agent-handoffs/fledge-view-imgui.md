# fledge-view, stage 56: ImGui is gone

Owner: view, fx, ui. Branch `claude/project-thread-fwc56w`, into the port branch, target `6.0.0`.

- `tools/vivid-creator/main.cpp`, MARKUP (`apps/client/MarkupDebugHost.h`, `MarkupCausesView.h`, `MarkupPaint.h`) and the tests of MARKUP draw through
  `engine/render/FlatWindow.h`; `HostedClient.cpp` no longer keeps the context of another ImGui.
- Removed: `third_party/imgui`, its notices, `engine/render/ImGuiLayer.*`, the target `nemi_imgui`. `nemi_markup_causes_tests` and its Metal twin link
  `nemi_runtime`.
- New in `flat_window.fdg`: a look of its own for a window, areas without a drawing, "done after a change", numbers that are typed, colours, size of
  letters; in `flat_draw.fdg` ovals and arcs.
- Changed for people: "..." of MARKUP opens a panel above its button, the evidence of a frame is a panel under its chip.

Checked here: old and new MARKUP drawn in one test host (a screen, a phone, a phone on its side) with the same marks, notes, clicks and typing: every
part lies within three points of the old one. That found three faults, now fixed: the frozen frame was not drawn, windows without a title had a bar
for scrolling, a box asked for more height than there was left. 13 tests of `flat_draw.fdg`, 16 of `flat_window.fdg`; syntax of every C++ file that
changed; checks of layers, view and ECS.
Not run at this commit: the full build and its tests, the tests of MARKUP, Metal, vivid-creator on a screen, a phone.

Next: what is left of `engine/ui` (screen reader, texts that do not fit, keyboard, events of `UiLayer`, menus), then `engine/fx` and the core of the view.
