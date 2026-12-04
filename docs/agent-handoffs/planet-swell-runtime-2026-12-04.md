## 2026-12-04 · Planet swell web runtime

Implementation 532056cb7634cbca2beb5f6f333f2f2f5593ee41. Changed demos/planet-swell/{README.md,check.cjs,web/{build.sh,index.html,swell.cpp,viewer.js}}, docs/devlog/systems.json, docs/devlog/entries/2026-12-04-planets-swell.json, docs/devlog/media/2026-12-04-planets-swell/wave-{90,270}.jpg, docs/features/planet-wave-sync.json and site/manifest.json.

First Emscripten build hit an ambiguous remainder symbol. Renamed it and linked the AIVERSE web client libraries successfully. Headless Chrome WebGL 2 SwiftShader, 1120x810 cold and 375x770 repeat, passed 10 samples each, nonzero planet draws and triangles, pause image equality, scrub, zero and 2 m amplitude, resume and overflow checks. Maximum absolute difference 0.006 mm between fixed sample and SwellFrame calculation. Reviewed screenshots and disabled the optional atmosphere that intersected the crest, then rebuilt and repeated both passes successfully.

Same URL and controls. Second value now describes renderer inputs, not GPU readback. No library, persistence, shader or Studio interface change. Next verify combined tree on Mac and check deployed demo.
