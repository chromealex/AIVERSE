# Stage 3Y — functional volume Studio inspector

Branch: feature/spectrafx-functional-volumes-20261204.
Source/fixture head: cf0de0c9402bd498f9147b6019e8b0abf7aee435.
New apps/studio-web/src/panels/spectraFunctionalModel.ts,
SpectraFunctionalInspector.tsx/.css; updated SpectraGraphCanvas.tsx,
SpectraNativePreview.tsx, src/types.ts, package.json; new
apps/studio-web/tests/spectraFunctionalModel.test.mjs. Updated
engine/fx/SpectraFunctionalGraph.h, apps/editor/core/SpectraGraphOps.cpp,
apps/studio-native/StudioSpectraPreview.h, tests/spectrafx_functional_asset_test.h;
skill, manifest and roadmap updated.

Existing Graph v2 functional preset creation and dedicated inspector.
Global/parts/masks, immutable local draft, limits and remapped mask bits,
typed fields, native smoothstep curve plot/peak slider, local XY/XZ/ZY
center drag and numeric radii, authored activity estimate. Atomic native
replaceFunctionalProperties validates candidate before replacing graph.
Existing save/history and HDR preview reload/timeline reused. Native
status reports packed functions, masks, LOD and sample caps. No new
renderer, no actual 3D gizmos, no arbitrary curve keys, no GPU timings.

Exact model a081b22e and test 1aabd69f locally checked. Standalone strict
tsc ES2022 noEmit PASS, Node 22 five tests PASS including 1048576 mask
bit remaps. Added to test:graphs; full suite not run. Exact graph helper
0f08b2cd, native test 12237e23, Json.cpp 0b1ccb5b; standalone C++20
minimal dependency subset build with strict warnings and linker GC:
1262511 assertions PASS. Native transaction commit and rejection
checks included. CPU preview using Stage 3X asset_preview, 128x128,
t=2.1, before/after model-added inverted box global mask, 13 functions,
1->2 masks, 1237 display pixels changed. No actual Studio screenshot.

Full repo checkout and React dependencies absent. Full TS/Vite, native
host build/CTest, browser interaction validation, GPU shader compile/
execution, actual native preview, GLES/A05s and catalog NOT RUN.
No merge/publish. Next: native build/acceptance and GPU timing, then
interactive 3D support gizmos, live reload/preview and mixed graphs.
