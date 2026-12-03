# 4.4 · Anatomy lessons, exam and XR

VIVID / Modeling · feature/medical_sdk · base 20e5550bd3d40c3e0b153f102a1b23bd069a4ace.
Scope and acceptance in docs/medical-sdk-plan.md §4.4. Delivery paths in docs/features/atlas.json.
Public API in tools/modeling/AnatomyAtlas.h. Reuse Modeling Inspector, VIVID and MotionWeave.
Training content only. No clinical use. Tests deferred until development of 4.1–4.4 is complete.
XR hardware evidence is distinct from adapter tests. Next implement in plan order.

## 2026-12-03 · Native implementation

Source 75f6a42cc91e00a8f1fa915dd614f1f7fe664a6a on feature/medical_sdk. Registration 6b00011d4.
Source complete for 4.1–4.4 including shared Studio, skill and MCP. Next verify the complete stage, including a device check if hardware is available. Integration verification pending.
Files: CMakeLists.txt apps/editor/core/ModelingOps.cpp apps/editor/core/AnatomyAtlasOps.cpp apps/editor/core/AnatomyAtlasOps.h apps/studio-native/StudioTools.h apps/studio-web/src/graphs/ModelGraphPanel.tsx apps/studio-web/src/panels/AnatomyAtlas.css apps/studio-web/src/panels/AnatomyAtlas.tsx apps/studio-web/tests/anatomyAtlas.ts docs/anatomy-atlas.md docs/handoff/studio-html5/anatomy-atlas.md skills/visuals/aiverse-modeling/SKILL.md tests/modeling/anatomy_atlas.cpp tests/modeling/anatomy_atlas_mcp.py tools/mcp/audit_registry.py tools/modeling/AnatomyAtlas.cpp tools/modeling/AnatomyAtlas.h.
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
