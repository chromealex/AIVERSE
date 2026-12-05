# Clinical Workspace · 2026-12-03

The shared ClinicalWorkspace component owns a scoped header, collapsible aside,
scrollable content and a separate timeline. It is mounted only by Inspector and
TimeSeriesView. The integration keeps the native bridge, model source history,
clip sampling and time-series projections. No generic shell theme change.
The approved design is documented in https://github.com/chromealex/AIVERSE-SDK-Medical/blob/main/docs/medical-sdk-windows.md.

The first Chrome run exposed a truncated motion selector and false spacing failures
from collapsed details and clipped controls. The selector now has its own flex basis.
The DOM helper checks complete rows inside each panel and visible bounds between
scroll ports. Use verifyClinical from apps/studio-web/tests/clinicalWorkspace.ts with
the .clinical-workspace element. At 240, 300, 460, 670, 780, 1050 and 1400 CSS px,
49 inspector controls (two planes, box and joint offset) and eight time series controls
(expanded export) passed with minimum gap 8 px. The narrow panel stacks below the
model. The inspector retained Core, Slide and time 1 after collapse. The graph retained
the 2 s missing speed sample. Mac WKWebView exercised both using a fixture and native
studio.op. See docs/evidence/clinical-host.txt and docs/agent-handoffs/clinical-workspace.md.

Reference sizing pass. See https://github.com/chromealex/AIVERSE-SDK-Medical/blob/main/docs/medical-sdk-windows.md for the official OHIF and
Slicer captures and measured bounds. The inspector is 280 px at 780, 1050 and
1400 px and stacks through 670 px. At 1030 px the main column grew from 700 to
750 px. Camera controls wrap above the model. Both panels passed the same seven
width checks again and WKWebView repeated the native verification.
