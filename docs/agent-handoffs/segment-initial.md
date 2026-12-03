# 3.4 · Volume segmentation

Physics / Medical Viewer · feature/medical_sdk at c4663ca5ac4c083ece6b18d386ded02418105bc4.
Scope and acceptance in docs/medical-sdk-plan.md §3.4. Delivery paths in docs/features/segment.json.
Native API in tools/modeling/Segmentation.h. Reuse RPAK, coordinate frames, Modeling and Clinical Workspace.
Only synthetic fixtures. Tests deferred until all six parts of stage 3 are implemented.
Next implement in plan order and record actual platform evidence.

## 2026-12-03 · Add physical mask editing, review, surface extraction and NIfTI export

feature/medical_sdk at 777d73ebf9d6b3bdb2d1ed8bdbd597557ef728d2.
Paths in docs/features/segment.json changed_paths. No existing save format changes.
Build, tests and CI NOT RUN pending 3.6 as requested.
Masks shares the calibrated Field layout. Review binds layer, geometry and
before/after bytes by SHA-256. A history delta allows up to 16M changes.
Surface is an exact exposed voxel boundary, capped at one million triangles.
After 3.6 run volume_segmentation. Next 3.5 adds landmark registration.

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
