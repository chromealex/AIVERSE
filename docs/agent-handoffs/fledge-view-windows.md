# fledge-view, stage 55: windows of tools without ImGui

Owner: view, fx, ui. Branch `claude/project-thread-fwc56w`, into the port branch, target `6.0.0`.

- `engine/fledge/flat_window.fdg` (15 tests), `exports/view_flat.fdg`; for C++ that is left `engine/render/FlatWindow.h`, one method for a call of ImGui.
- Moved: `apps/renderbench`, `examples/physics`, `examples/cloth`, `demos/anatomy-fps-spas`, settings of `apps/actor/client.cpp`, `apps/modelview`.
- Compared in one program that sends the same clicks, wheel and keys to both: same states after each; pictures look the same. Differences and times:
  docs/fledge/view.md, "What lies over the picture of a game".
- ImGui is still used by `tools/vivid-creator/main.cpp`, MARKUP in `apps/client` (`MarkupDebugHost.h`, `MarkupCausesView.h`, `MarkupPaint.h`,
  `HostedClient.cpp`), `tests/hosted_view.cpp`, `tests/markup`.

Checked here: the comparison above, own tests of the module, syntax of every C++ file that changed. Not run at this commit: the full build and its tests, the
tools on a real screen, Metal, a phone.

Next: vivid-creator and MARKUP, then `third_party/imgui`, `engine/render/ImGuiLayer.*` and their targets in CMakeLists.txt go.
