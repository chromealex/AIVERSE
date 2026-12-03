# 3.3 · Local DICOM and NIfTI import

Physics / Medical Viewer · feature/medical_sdk at c4663ca5ac4c083ece6b18d386ded02418105bc4.
Scope and acceptance in docs/medical-sdk-plan.md §3.3. Delivery paths in docs/features/medical-import.json.
Native API in tools/modeling/MedicalImport.h. Reuse RPAK, coordinate frames, Modeling and Clinical Workspace.
Only synthetic fixtures. Tests deferred until all six parts of stage 3 are implemented.
Next implement in plan order and record actual platform evidence.

## 2026-12-03 · 3.3 Local image adapters

feature/medical_sdk at cd666e8086c0f5e425979cd810ad7541250556e4.
Paths in docs/features/medical-import.json changed_paths. No existing save format changes.
Build, tests and CI NOT RUN pending 3.6 as requested.
importNifti and importDicom return LPS fields with an allowlist of metadata.
Known limits and pixel review requirements in docs/medical-import.md. Run
aiverse_medical_import_test via medical_import after 3.6. Next 3.4 SEGMENT
uses the same Field geometry. Wire the adapters to Studio and MCP with
explicit pixel review and local-only storage.
