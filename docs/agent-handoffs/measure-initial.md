# 1.1 Spatial measurements

Physics / Modeling, feature/medical_sdk from fa4e8989a. Shared host API in tools/modeling/Inspector.h, modeling document history, Studio and MCP. Acceptance per https://github.com/chromealex/AIVERSE-SDK-Medical/blob/main/docs/medical-sdk-plan.md §1.1. Tests deferred until all four tools are implemented.

## Stage 1 handoff · 2026-12-03

Owner Physics / Modeling. Branch feature/medical_sdk. Registration 93ad0355f.
Implementation and tested SHA 0e52feff547e99a3952ff1bae97c8402c749daca.
Exact paths in docs/features/measure.json changed_paths.
Dimensions, polyline, edge routes, angles, radius, diameter, planar and mesh areas, closure-aware volume.
API in tools/modeling/Inspector.h and docs/model-inspector.md. Document history
is the only persistence owner. GPU work stays inside the analysis canvas.

All tests deferred until development of 1.1–1.4 was complete. Reuse the build volume
medical-sdk/debug, target aiverse_inspector_tests, aiverse_modeling_cli,
aiverse_modeling_tests, aiversemcp, aiverse_studio_session_tests and aiverse_studio.
Commands, timings and results in docs/evidence/inspector-mac.json and docs/evidence/inspector-mac.log.txt.
Eight focused CTests passed. All 320 Studio web tests, typecheck, build, site,
skill and registry checks passed. Python Studio suite ran 55 with one skip.
Mac WKWebView exercised demo creation, motion, readback and history. GPU boundary
error at most 0.5 px at t=0 and t=1. See docs/evidence/inspector-wkwebview.txt. Initial touching controls fixed,
minimum 8 px verified across seven widths. Clinical Workspace subsequently approved.

Limits include edge-based distances, stable triangle ordering for anchors,
transparent draw order, WebGL2 requirement and bounded section complexity.
No Windows/Linux or merged-tree Mac quick run. No main integration.
Next planned feature is 2.1 CHECKPOINT. Before main run the merged-tree quick gate.

## Design decision · 2026-12-03

feature/medical_sdk at 41f11174f63db24b629e8ec475dde4751a57f791.
Clinical Workspace is mandatory for Medical SDK windows. Reference and scope in
https://github.com/chromealex/AIVERSE-SDK-Medical/blob/main/docs/medical-sdk-windows.md, docs/design/medical-clinical-workspace.png,
https://github.com/chromealex/AIVERSE-SDK-Medical/blob/main/docs/medical-sdk-plan.md, docs/agents/contracts/studio-contract.md and
docs/handoff/studio-html5/model-inspector.md. Documentation checks and Studio
contracts passed with one skip, see docs/evidence/clinical-workspace-docs.json.
Previous executable test results remain in docs/evidence/inspector-mac.json.
No code changes. Apply the scoped palette when implementing the SDK window profile.
