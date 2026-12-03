# 3.5 · Volume registration

Physics / Medical Viewer · feature/medical_sdk at c4663ca5ac4c083ece6b18d386ded02418105bc4.
Scope and acceptance in docs/medical-sdk-plan.md §3.5. Delivery paths in docs/features/fusion.json.
Native API in tools/modeling/VolumeRegistration.h. Reuse RPAK, coordinate frames, Modeling and Clinical Workspace.
Only synthetic fixtures. Tests deferred until all six parts of stage 3 are implemented.
Next implement in plan order and record actual platform evidence.

## 2026-12-03 · Align calibrated volumes using manual and rigid landmark transforms

feature/medical_sdk at 9903322339dca9e1b8b99b06527e43f936e5cea0.
Paths in docs/features/fusion.json changed_paths. No existing save format changes.
Build, tests and CI NOT RUN pending 3.6 as requested.
manual and fitLandmarks return a moving-to-reference transform plus
per-pair, maximum and RMS residuals. Pass the matrix to Layer::registration.
Rigid fits require non-collinear points. Run volume_registration after 3.6.
Next compare registered follow-up volumes on the baseline grid.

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
