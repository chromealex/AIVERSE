# 4.3 · Replayable human responses

VIVID / Modeling · feature/medical_sdk · base 20e5550bd3d40c3e0b153f102a1b23bd069a4ace.
Scope and acceptance in docs/medical-sdk-plan.md §4.3. Delivery paths in docs/features/vital.json.
Public API in tools/modeling/Vital.h. Reuse Modeling Inspector, VIVID and MotionWeave.
Training content only. No clinical use. Tests deferred until development of 4.1–4.4 is complete.
XR hardware evidence is distinct from adapter tests. Next implement in plan order.

## 2026-12-03 · Native implementation

Source 39fc3009f7e92a9bd85dda0344d07870c9a919db on feature/medical_sdk. Registration 6b00011d4.
| Subsystem | Status | Remaining |
|---|---|---|
| VITAL and VIVID mixer | implemented in source | Run anatomy_vital and review cues in Studio |
| Atlas | not implemented | Next 4.4 learning session and XR adapter |

Recorded targets only. The example models no underlying physiology.
Files: CMakeLists.txt docs/anatomy-atlas.md tests/modeling/vital.cpp tools/modeling/Vital.h tools/modeling/Vital.cpp.
Not built or tested yet. Run the combined checks on KINGSTON after 4.4.
Shared MCP, skill and Studio integration pending. No main integration.

## 2026-12-03 · Visual acceptance reopened

d0fc7a0ff on feature/medical_sdk. The four native fixtures, MCP, Chrome and WKWebView passed on Mac for the original schematic model. The user rejected the mannequin and requested a realistic character and detailed organs. These results do not cover the replacement. Reopen all four items, replace the asset, update pose calibration, repeat measurements and captures. BodyParts3D 4.0, DBCLS CC BY 4.0. No device XR result.

## BodyParts3D · 2026-12-03 · initial regression

Implementation 7ca080dc8c41b0fb628881bc509fd4a93290c385 on feature/medical_sdk.
Replaced the reference body in tools/modeling/TeachingBody.cpp and tools/modeling/assets,
updated apps/studio-web/src/panels/AnatomySurfaces.ts and the shared ui/ClinicalWorkspace header.
Native anatomy tests 5/5. Chrome and WKWebView 3/3, ten widths including 356 px,
8 px minimum gap. See docs/evidence/anatomy-atlas-host.txt.
Combined Mac regression passed 22/23. studio_session timed out waiting for its
local agent fixture. See docs/evidence/anatomy-atlas-mac.json and its log.
Next rerun with one CTest worker, then complete the remaining checks. XR hardware unavailable.
