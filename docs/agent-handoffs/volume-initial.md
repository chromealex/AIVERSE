# 3.1 · Volume data

Physics / Medical Viewer · feature/medical_sdk at c4663ca5ac4c083ece6b18d386ded02418105bc4.
Scope and acceptance in https://github.com/chromealex/AIVERSE-SDK-Medical/blob/main/docs/medical-sdk-plan.md §3.1. Delivery paths in docs/features/volume.json.
Native API in engine/pack/Volume.h. Reuse RPAK, coordinate frames, Modeling and Clinical Workspace.
Only synthetic fixtures. Tests deferred until all six parts of stage 3 are implemented.
Next implement in plan order and record actual platform evidence.

## 2026-12-03 · 3.1 native data layer

feature/medical_sdk, registration 9365947e0, implementation
348eccb3a3b1b8aa783f901fa4277d97af618b2b. Source only.
engine/pack/Volume.h, Volume.cpp, VolumeFormat.h, VolumeWriter.h and
VolumeWriter.cpp provide Layout, Field, Reader and buildPack. Existing
RPAK targets in CMakeLists.txt own reading and authoring. See
docs/volume-fields.md and tests/volume_test.cpp. No new GPU or scene owner.
No builds or tests run per request. After 3.6 build aiverse_volume_test
and run volume_blocks on the build volume, including deferred chunk retry and LOD.
Risks include host memory and nearest decimation of thin structures.
Next 3.2 consumes Field and its calibrated voxel centres. Add the shared
Studio and MCP surfaces, then run the entire stage before marking ready.

## 2026-12-03 · Shared viewer integration

feature/medical_sdk at ee1afc4221b13ce20cc1e6c3782923df3cb8bb90.
See changed_paths in this feature manifest and https://github.com/chromealex/AIVERSE-SDK-Medical/blob/main/docs/medical-viewer.md.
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
Block streaming, calibrated multichannel data, LOD and frame changes.
Native API engine/pack/Volume.h, implementation engine/pack/Volume.cpp, fixture tests/volume_test.cpp.
Shared projection https://github.com/chromealex/AIVERSE-SDK-Medical/blob/main/apps/editor/core/MedicalViewerOps.cpp, Studio https://github.com/chromealex/AIVERSE-SDK-Medical/blob/main/apps/studio-web/src/panels/MedicalViewer.tsx. Full paths in docs/features/volume.json.
See https://github.com/chromealex/AIVERSE-SDK-Medical/blob/main/docs/medical-viewer.md and https://github.com/chromealex/AIVERSE/blob/f483842ab616b73afe66fabe6a45e064d6bd28f7/docs/handoff/studio-html5/medical-viewer.md.

Verification started after development of 3.1–3.6. Reused the build volume medical-sdk/debug.
Built aiverse_volume_test aiverse_volume_renderer_test aiverse_medical_import_test aiverse_volume_segmentation_test aiverse_volume_registration_test aiverse_volume_comparison_test aiverse_scenario_timeline_test aiverse_ecs_native_persistence_test aiverse_inspector_tests aiversemcp aiverse_modeling_cli aiverse_modeling_tests aiverse_studio_session_tests aiverse_studio.
Commands and results in docs/evidence/medical-viewer-mac.json and docs/evidence/medical-viewer-mac.log.txt.
18/18 CTests and 320/320 web tests passed. Python Studio 54 passed, 1 skipped.
Registry, catalogs, site (115 entries), typecheck, web build and stage 0 UBSan passed.
Six new native samples ran in 0.01–0.14 s, peak RSS up to 18,726,912 bytes.
Initial WK check sampled before WebGL initialization. Fixed the readiness wait and reran.
Chrome and WKWebView ran the synthetic study, undo, redo, export, comparison
and restore. See docs/evidence/medical-viewer-host.txt. Preview GPU limits in https://github.com/chromealex/AIVERSE-SDK-Medical/blob/main/docs/medical-viewer.md. Only supported local
subsets, review pixel content separately. No clinical validation.
No Windows, Linux or merged-tree Mac quick run. No main integration.
Next 4.1 ANIMA. Run merged-tree quick before main.
