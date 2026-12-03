# 3.2 · Slices and volume rendering

Physics / Medical Viewer · feature/medical_sdk at c4663ca5ac4c083ece6b18d386ded02418105bc4.
Scope and acceptance in docs/medical-sdk-plan.md §3.2. Delivery paths in docs/features/volume-renderer.json.
Native API in tools/modeling/VolumeRenderer.h. Reuse RPAK, coordinate frames, Modeling and Clinical Workspace.
Only synthetic fixtures. Tests deferred until all six parts of stage 3 are implemented.
Next implement in plan order and record actual platform evidence.

## 2026-12-03 · 3.2 CPU reference projection

feature/medical_sdk at 7e818b06f4a5211c3ddb0ecaccbd463c1aaac0af.
tools/modeling/VolumeRenderer.h and .cpp expose imaging::project, sampleAt
and voxelToMm. docs/volume-fields.md describes camera, registration, units,
transfer and mesh depth. No simulation or saved format changes. CMakeLists.txt
registers tests/modeling/volume_renderer.cpp with aiverse_volume_renderer_test.
Build, volume_renderer and CI NOT RUN pending 3.6 as requested. Sampling
can miss thin structures. GPU preview, MCP and UI still pending. Next 3.3
import into volume::Field, preserving calibrated world coordinates.
