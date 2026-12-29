# fledge-view, stage 51: the whole loading screen and the skeletons, not switched on

Owner: view, fx, ui. Branch `claude/project-thread-fwc56w`, into the port branch, target `6.0.0`.

- Commit 37feec3b8: `splash_file.fdg`, `splash_play.fdg`, `splash_screen.fdg`, `splash_boot.fdg`, `spine_figure.fdg`: no C++ between a game in Fledge and them.
- Their C++ stays until `apps/client` moves; the list is in docs/fledge/view.md, "Ready, waits for its callers".
- 11,500 random files of a project with whole starts and 16,600 plays of skeletons, compared by a device that notes every call: no difference.

Checked here: the comparison above, own tests of the modules, syntax of the C++ that uses them. Not run at this commit: the full build and its tests, Metal, a phone.

Next: what RmlUi draws with (fledge-view-rmlui.md).
