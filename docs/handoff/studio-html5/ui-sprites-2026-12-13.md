# UI sprites in Branding

2026-12-13 · feature/aiv20261213_ui_sprites · 5f1fd4b725726ffe3c7c3dfacf3c4743cd6de2db

Open Branding → UI sprites. The inspector sends a debounced recipe to
`ui_sprites_preview`. Create uses the same recipe plus a new pack name and the
current project identity. No physical input mappings or project writes in React.
No undo entry is claimed for a file export.

TypeScript, Vite, the focused real StudioSession test and the MCP integration
test passed. Chrome viewport checks below use actual exported artwork via
fixture responses. Still needed before release: native WKWebView interaction
and screenshots, cross-platform QA and the merged-tree Mac quick gate.
See [full evidence](../../agent-handoffs/ui-sprites-2026-12-13.md).

![Branding sprite tab at 780 px](ui-sprites-780.png)
![Branding sprite tab in a 240 px dock](ui-sprites-240.png)
