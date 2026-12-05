# 3.2 · Slices and volume rendering

Physics / Medical Viewer · feature/medical_sdk at c4663ca5ac4c083ece6b18d386ded02418105bc4.
Scope and acceptance in docs/medical-sdk-plan.md §3.2. Delivery paths in docs/features/volume-renderer.json.
Native API in tools/modeling/VolumeRenderer.h. Reuse RPAK, coordinate frames, Modeling and Clinical Workspace.
Only synthetic fixtures. Tests deferred until all six parts of stage 3 are implemented.
Next implement in plan order and record actual platform evidence.

## 2026-12-03 · 3.2 CPU reference projection

feature/medical_sdk at 7e818b06f4a5211c3ddb0ecaccbd463c1aaac0af.
tools/modeling/VolumeRenderer.h and .cpp expose imaging::project, sampleAt
and voxelToMm. docs/volume-fields.md describes camera, registration, units,
transfer and mesh depth. No simulation or saved format changes. CMakeLists.txt
registers tests/modeling/volume_renderer.cpp with aiverse_volume_renderer_test.
Build, volume_renderer and CI NOT RUN pending 3.6 as requested. Sampling
can miss thin structures. GPU preview, MCP and UI still pending. Next 3.3
import into volume::Field, preserving calibrated world coordinates.

## 2026-12-03 · Shared viewer integration

feature/medical_sdk at ee1afc4221b13ce20cc1e6c3782923df3cb8bb90.
See changed_paths in this feature manifest and docs/medical-viewer.md.
MedicalViewerOps.cpp and ModelingOps.cpp register medical_viewer_preview
for Studio and MCP. MedicalViewer.tsx in ModelGraphPanel consumes four
native CPU projections. JSON v1 stores references, settings, edits and
content fingerprint. No existing project files are modified.
Build, CI, CTest, TypeScript and visual checks NOT RUN. Tests deferred
until development finishes. GPU volume path still pending. Then run
all six native cases, medical_viewer_mcp and the Studio exerciseViewer
helper on the isolated Mac fixture, record images and update manifests.
No unverified platform claims. Main integration is excluded.

## Stage 3 · 2026-12-03

Physics / Modeling · feature/medical_sdk · registration 9365947e0.
Tested implementation 04900e20fce5340d9a53a465768eb05879adebfd.
Ray integration and linked orthogonal views. CPU reference and WebGL 2 preview.
Native API tools/modeling/VolumeRenderer.h, implementation tools/modeling/VolumeRenderer.cpp, fixture tests/modeling/volume_renderer.cpp.
Shared projection apps/editor/core/MedicalViewerOps.cpp, Studio apps/studio-web/src/panels/MedicalViewer.tsx. Full paths in docs/features/volume-renderer.json.
See docs/medical-viewer.md and docs/handoff/studio-html5/medical-viewer.md.

Verification started after development of 3.1–3.6. Reused the build volume medical-sdk/debug.
Built aiverse_volume_test aiverse_volume_renderer_test aiverse_medical_import_test aiverse_volume_segmentation_test aiverse_volume_registration_test aiverse_volume_comparison_test aiverse_scenario_timeline_test aiverse_ecs_native_persistence_test aiverse_inspector_tests aiversemcp aiverse_modeling_cli aiverse_modeling_tests aiverse_studio_session_tests aiverse_studio.
Commands and results in docs/evidence/medical-viewer-mac.json and docs/evidence/medical-viewer-mac.log.txt.
18/18 CTests and 320/320 web tests passed. Python Studio 54 passed, 1 skipped.
Registry, catalogs, site (115 entries), typecheck, web build and stage 0 UBSan passed.
Six new native samples ran in 0.01–0.14 s, peak RSS up to 18,726,912 bytes.
Initial WK check sampled before WebGL initialization. Fixed the readiness wait and reran.
Chrome and WKWebView ran the synthetic study, undo, redo, export, comparison
and restore. See docs/evidence/medical-viewer-host.txt. Preview GPU limits in docs/medical-viewer.md. Only supported local
subsets, review pixel content separately. No clinical validation.
No Windows, Linux or merged-tree Mac quick run. No main integration.
Next 4.1 ANIMA. Run merged-tree quick before main.
