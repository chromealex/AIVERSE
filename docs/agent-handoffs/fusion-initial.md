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
