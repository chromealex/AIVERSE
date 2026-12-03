# Medical Viewer · integration in progress

ModelGraphPanel mounts MedicalViewer on first open, keyed by project.
ClinicalWorkspace owns the palette and inspect rail. The 793 × 522 Slicer
reference in docs/medical-sdk-windows.md places four views in approximately
490 × 414 px. We retain the two-by-two grid with a right inspector, stack
views through 475 CSS px and use the shared rail breakpoint at 670 px.
The modelling allowlist exposes medical_viewer_preview through studio.op.
Date, filename references and edits are included in the explicit JSON copy.
No background writes. Avoid filming private local files. Use Load phantom.

The acceptance helper apps/studio-web/tests/medicalViewer.ts expects a
mounted .medical-viewer and a live native project. It exercises the mask
count, undo, redo, NIfTI output, comparison, document restore and widths.
Build, browser and native acceptance are pending the remaining integration.
