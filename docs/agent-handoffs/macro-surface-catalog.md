# MACRO surface catalog
2026-12-03. Base af42162a4. Extend the existing Texture Graph catalog from eight to sixteen metric materials. Verify native profiles, periodic relief, non-flat deterministic sampling and MCP discovery. No new texture assets or render passes. Status in progress.

Stage 07b6d079ce39793ef4145b0c1d03e4f50bc21c0f registered the scope in docs/devlog/systems.json and docs/features/macro-microgeometry.json.
Implementation 67e582a3ac7f420a44597732250e60eecde88ca7 updates engine/render/graph/TextureGraph{,Templates,MacroSurface}.h, tests/render/macro_material.cpp, tools/macro/check_material_authoring.py, docs/macro.md and skills/visuals/aiverse-macro/SKILL.md.
Initial one-off link against the in-progress integration cache exited 139. Rebuilt aiverse_macro_material_tests and aiversemcp in /Volumes/KINGSTON/AIVERSE-builds/macro-surfaces-dec03 and repeated both after the final scatter change. CTest ^macro_material$ passed 1/1 in 4.88s. MCP authoring fixture passed with 16 unique metric starters and bark save/reload. Separately validated all eight new graphs via MCP and baked their height and normal maps at 256x256 in a temporary showcase copy. Sampled all 16 native SurfaceRay fields on a 384-square grid under raking light. These are CPU relief previews only. Partial manifest audit against af42162a4 passed. Next, compare the new materials at matched grazing angles on GPU and review the parent integration audit before main.

2026-12-03. 1b326a8ee01544e6e70f961d7c4a2f86c6c357bf, skills/visuals/aiverse-macro/SKILL.md. The merged-tree audit mistook a literal starter name for an MCP tool. Quoted all starter names as data. CTest ^skill_audit$ passed 1/1 (59.14 s) on the surface branch. Parent strict readiness still pending.

Custom surfaces, 2026-12-03. Extend the existing Texture Graph operations with metric validation, analytical eligibility and guarded saves. Reuse the native project document and material variant. Fixture and registry checks pending.
