# Modeling · 3D Inspector

2026-12-03, feature/medical_sdk from 93ad0355f. Exact implementation SHA and paths in
docs/agent-handoffs/measure-initial.md and docs/features/measure.json. Modeling → Graph
opens ModelGraphPanel. Inspector.tsx uses the existing graph draft, history, project and
epoch checks. inspectorView.ts clips only the local WebGL2 analysis canvas. No native
viewport replacement or direct project I/O. Inspector demo creation is explicit.

Chrome cold and repeated load with the native modeling CLI, picking and a 300 px dock
passed. WKWebView development host on macOS created a fixture asset, moved anchors,
isolated a layer, saved, reopened, restored and used undo/redo. modelInspectorGPU.ts
compares the CPU contour with the raster boundary and cap fill at two times. Results
in docs/evidence/inspector-wkwebview.txt. Studio web typecheck, build and 320 tests
passed. Studio Python suite ran 55 cases with one skip. Other platforms unverified.
The user selected Clinical Workspace on 2026-12-03. See https://github.com/chromealex/AIVERSE-SDK-Medical/blob/main/docs/medical-sdk-windows.md for the approved design. The palette is a design reference pending implementation.

The initial nested section rows had touching borders. MedicalFields.css now shares
the minimum gap with TimeSeriesView. Browser DOM acceptance via medicalFieldSpacing.ts
measured 48 controls with two planes, a box and local anchors. Widths 240, 300, 460,
670, 780, 1050 and 1400 px each had a minimum gap of 8 px and no horizontal overflow.
