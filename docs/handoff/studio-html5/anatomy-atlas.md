# Anatomy Atlas · Studio

ModelGraphPanel mounts the project-keyed atlas on demand. StudioTools routes
anatomy_atlas_preview through studio.op. ClinicalWorkspace owns the dock,
spacing and colours. Inspector supplies the WebGL canvas, picking and sections.
Use an isolated native project and the bundled BodyParts3D reference only. Run
apps/studio-web/tests/anatomyAtlas.ts in Chrome and WKWebView after development.
Save the full document before changing project. XR needs separate host evidence.

## Mac · 2026-12-03

StudioSession discovery and the real panel passed in development WKWebView.
Chrome used the same source with a local stdio MCP fixture. Both restored
the chest exam with 3/3 after restart. Ten widths from 240 to 1400 px
gave a minimum gap of 8 px for 17 controls. Four other tabs also checked at
240, 671 and 1400 px. Checked both analysis LODs and all four view modes. On macOS the standalone header reserves 84 px at left or 44 px above the title up to 360 px wide.
See docs/evidence/anatomy-atlas-host.txt and docs/devlog/media/2026-12-03-vivid-anatomy-atlas/.
The screenshots are from the Studio panel in the Chrome harness.
The adapted BodyParts3D surfaces include a derived fat overlay and eight illustrative guides. No specialist or clinical validation.

The LENS adapter test uses synthetic views and a controller ray through a
section cap. No headset available on this Mac. Hardware test still open.
Supply two predicted eye poses and separate target keys, bind host swapchain
images, verify parallax and selection in each eye, isolate the heart,
select a cut cap, submit an answer and reopen the lesson. Record the headset,
runtime, per-eye sizes, timings, selection and saved score before XR sign-off.
