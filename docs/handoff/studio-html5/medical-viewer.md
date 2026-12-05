# Medical Viewer · macOS acceptance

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
On 2026-12-03 Chrome and the Studio development WKWebView passed on Mac.
The first WK run sampled before the GPU effect was ready. The test now waits
for a backend status and requires WebGL success. Mean channel errors against
CPU on 144 × 144 pixels were 0.0402 and 0.0397 respectively (limit 2).
Both covered 4935 pixels. Sixteen controls had 8 px minimum gaps at widths
240, 300, 475, 476, 670, 671, 920 and 1400. See docs/evidence/medical-viewer-host.txt
and docs/devlog/media/2026-12-03-physics-medical-viewer/.
The synthetic example requires a native project. No standalone web deployment.
Windows and Linux remain untested.
