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
