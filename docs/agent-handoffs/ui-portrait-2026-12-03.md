# UI portrait, 2026-12-03

Owner UI verification, codex/ui-model-demo-dec03 at 1061c2442674e506ffe6b9848625d84f3c8c15dc. Paths

- docs/agent-handoffs/ui-portrait-initial.md
- docs/agents/feature-policy.json
- docs/devlog/systems.json
- demos/ui-model-view/main.cpp
- demos/ui-model-view/index.html
- demos/ui-model-view/build.sh
- demos/ui-model-view/README.md
- site/manifest.json
- demos/ui-model-view/check.cjs
- docs/devlog/entries/2026-12-03-render-ui-model-view.json
- docs/agent-handoffs/ui-portrait-2026-12-03.md
- docs/devlog/media/2026-12-03-render-ui-model-view/narrow.jpg
- docs/devlog/media/2026-12-03-render-ui-model-view/metal.jpg
- docs/devlog/media/2026-12-03-render-ui-model-view/web.png

The earlier native Metal harness rendered a RmlUi image from the independent animator, captured frames 6 and 26 and shut down after GPU idle. Matched the same poses with the Emscripten GLES backend under Chrome WebGL 2 SwiftShader. The first small fixture lacked keyboard assets. Rebuilt with UI and font resources. Released and recreated the view at frame four, confirmed the unbound view rejected rendering, then compared screenshots. Both poses matched byte-for-byte between WebGL runs with and without recreation. Orange silhouette intersection over union against Metal was 0.9489 and 0.9503 vs 0.626 and 0.600 after vertical inversion. Separate desktop OpenGL and physical phones were not tested.

The first narrow layout clipped and a percentage size under an unmeasured RmlUi parent produced a blank preview. The final layout uses the real framebuffer and density-scaled dimensions. Chrome tests verify pause stability, frame change, reset equality and playback on initial 760x780 and repeat 375x690 visits. Checked the actual screenshots. Four web bundle tests passed. The site build recorded 115 entries and nine locales with 225 done, 36 current and 11 planned. No impact on existing APIs or saved data. Next sync with integrated routes and rerun Mac quick before squash.
