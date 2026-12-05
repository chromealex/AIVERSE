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
Not built or tested yet. Run the combined checks on the build volume after 4.4.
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

## Stage 4 · 2026-12-03

VIVID / Modeling · feature/medical_sdk · registration 6b00011d4.
Tested implementation 6e734c7bc4b30956abc6be6d66f16cd8d339f928.
Two lessons and exams, localized results, sections and LENS adapter with ray selection. Hardware unavailable.
Native API tools/modeling/AnatomyAtlas.h, implementation tools/modeling/AnatomyAtlas.cpp, fixture tests/modeling/anatomy_atlas.cpp.
Shared projection apps/editor/core/AnatomyAtlasOps.cpp, Studio apps/studio-web/src/panels/AnatomyAtlas.tsx. Full paths in docs/features/atlas.json.
See docs/anatomy-atlas.md and docs/handoff/studio-html5/anatomy-atlas.md.

Implementation 7ca080dc8c41b0fb628881bc509fd4a93290c385. Prior run 22/23 timed out in the local Studio agent fixture. Repeated with one CTest worker, same test code and timeouts.
Verification started after development of 4.1–4.4. Reused the build volume medical-sdk/debug.
Built aiverse_anatomy_test aiverse_anatomy_rig_test aiverse_vital_test aiverse_anatomy_atlas_test aiverse_volume_test aiverse_volume_renderer_test aiverse_medical_import_test aiverse_volume_segmentation_test aiverse_volume_registration_test aiverse_volume_comparison_test aiverse_scenario_timeline_test aiverse_ecs_native_persistence_test aiverse_inspector_tests aiversemcp aiverse_modeling_cli aiverse_modeling_tests aiverse_studio_session_tests aiverse_studio.
Commands and results in docs/evidence/anatomy-atlas-mac-serial.json and docs/evidence/anatomy-atlas-mac-serial.log.txt.
23/23 CTest, 320/320 web tests, 55 Python Studio tests with 1 skipped. UBSan fixtures, skill and library catalogs and site check passed. 116 entries, 0 errors. Chrome and WKWebView restored 3/3.
Initial TypeScript build rejected the initial request without a returned event list.
The initial request and returned document now have distinct types. After the visual review, replaced the procedural body with 117 indexed surfaces
including one illustrative fat layer. Eight separate routes remain schematic.
Fixed a stray TS brace during seam blending. Kept original skin boundaries
and separated coronary reduction from heart wall simplification. Aligned walls
and branches to 4.0. Chrome reloaded after HMR invalidated the React cache.
The shared ClinicalWorkspace header now clears macOS controls at 240–1400 px.
See docs/evidence/anatomy-atlas-host.txt for WKWebView results, tools/modeling/assets/NOTICE.md for attribution
and apps/studio-web/src/panels/AnatomySurfaces.ts for the rendering path.
Facial channels are metered, without facial mesh morphs.

| Subsystem | Status | Remaining |
|---|---|---|
| ANIMA, RIG and VITAL | verified on Mac | Expert review and deformable face work remain |
| ATLAS desktop | verified on Mac | Other desktop platforms untested |
| XR adapter | synthetic checks only | Device run with host swapchain and controller |

No XR device via USB, Xcode or ADB. No clinical validation.
No merged-tree quick or main integration. Next verify on device when available,
then 5.1 per plan. Run merged-tree quick before main.
