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

## Generated styles • 2026-12-13

Implementation `9cccaee2ba87fa1f7f2f82d0a1c160c55d753fdd` on `feature/aiv20261213_ui_sprites`.

Generate a style opens with a new seed. New style refreshes the recipe. A manual
accent stays until Reset. An invalid seed or a preview for another seed cannot
be exported. The StudioSession test exercised the real host with seed 4294967295.
These Chrome views of the React panel use a native CLI fixture for seed 7.
Check the native WKWebView with a live project before release.

![Seed 7 in the 780 px Studio panel](ui-sprites-auto-780.png)
![Seed 7 in the narrow 240 px panel](ui-sprites-auto-240.png)

The standalone WebAssembly example below runs the shared baker locally.

![Standalone generator with seed 7 at double resolution](ui-sprites-generator.png)

## Illustrated designs and 50 resources • 2026-12-13

`feature/aiv20261213_ui_sprites` at `9f7e7b06a999b9e1ee05b2abec2ce072886d23f2`.

Choose Illustrated in Branding → UI sprites. New design changes the drawing
and palette. Use New palette for a fixed drawing or override Accent for a fixed
tint. Artwork and palette seed are separate. Resources switches between 10 and
50. The React fixture below uses a fixed native CLI sheet for design 26 and
echoes the requested seed. The StudioSession test exercised live dispatch for
design 100. Native window QA is still pending.

![Studio isolated panel](ui-sprites-illustrated.png)

The standalone example runs the real C++ baker via WebAssembly. The gallery
uses seed N for variant N. Its mobile view shows all 50 resource icons.

![Gallery in Chrome](ui-sprites-gallery.png)
![Mobile viewport at 375 px](ui-sprites-mobile.png)
