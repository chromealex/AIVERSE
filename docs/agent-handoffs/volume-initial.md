# 3.1 · Volume data

Physics / Medical Viewer · feature/medical_sdk at c4663ca5ac4c083ece6b18d386ded02418105bc4.
Scope and acceptance in docs/medical-sdk-plan.md §3.1. Delivery paths in docs/features/volume.json.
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
and run volume_blocks on KINGSTON, including deferred chunk retry and LOD.
Risks include host memory and nearest decimation of thin structures.
Next 3.2 consumes Field and its calibrated voxel centres. Add the shared
Studio and MCP surfaces, then run the entire stage before marking ready.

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
