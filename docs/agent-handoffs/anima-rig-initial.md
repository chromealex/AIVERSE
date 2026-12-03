# 4.2 · Skeletal binding for internal layers

VIVID / Modeling · feature/medical_sdk · base 20e5550bd3d40c3e0b153f102a1b23bd069a4ace.
Scope and acceptance in docs/medical-sdk-plan.md §4.2. Delivery paths in docs/features/anima-rig.json.
Public API in tools/modeling/AnatomyRig.h. Reuse Modeling Inspector, VIVID and MotionWeave.
Training content only. No clinical use. Tests deferred until development of 4.1–4.4 is complete.
XR hardware evidence is distinct from adapter tests. Next implement in plan order.

## 2026-12-03 · Native implementation

Source 131132a1d970ca6ab9f8110ce4a6a08cb33e2084 on feature/medical_sdk. Registration 6b00011d4.
| Subsystem | Status | Remaining |
|---|---|---|
| Bindings and posture clip | implemented in source | Run anatomy_rig and review paired poses |
| Inspector published pose | not tested | Run model_inspector and anatomy_catalog |
| VITAL | not implemented | Next 4.3 timed face and body responses |

Rigid teaching attachments only. No tissue contact model.
Files: CMakeLists.txt docs/anatomy-atlas.md tests/modeling/anatomy.cpp tests/modeling/anatomy_rig.cpp tools/modeling/AnatomyRig.cpp tools/modeling/AnatomyRig.h tools/modeling/Inspector.cpp tools/modeling/Inspector.h.
Not built or tested yet. Run the combined checks on KINGSTON after 4.4.
Shared MCP, skill and Studio integration pending. No main integration.
