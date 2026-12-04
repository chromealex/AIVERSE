# STRATA editor cooking and Metal mesh raster

Follow-up in progress: reuse cooked meshlet vertices on both hardware backends.

Owner strata, branch codex/strata-metal-mesh, stage 7cdf10febc74f8b6e233b7ff6fa12908bc0c76de.
SceneStaging read-only mode disables builder work even on cache rejection.
Studio and editor save operations own cook writes. Renderer3D offers selected
opaque rigid aliases to Device::drawMeshTriangles and preserves indexed fallback.

Native arm64 Release on M3 Ultra. The recorded command in docs/evidence/strata-metal-mesh-m3.json
passed strata_cooked and two portable Metal runs. 35 vs 0 mesh draws, 44 frames each.
Both fine and coarse matched the legacy source with zero changed channels.
The coarse fixture crosses a group boundary. Actual GeometryScene load accepted
a current archive and rejected missing and corrupt inputs without any builds.
The initial editor links used a pre-change CMake graph and failed on DiskIndexPages.
Regenerate with the new aiverse_strata_disk dependency, retest strata_editor and MCP.
Next integrate Vulkan, GPU LOD and Hi-Z, recheck the combined renderer, benchmark
representative content, run device gates and merged-tree quick before main.

## Stage paths

- CMakeLists.txt
- apps/editor/core/GeometryOps.cpp
- docs/agent-handoffs/strata-metal-mesh-initial.md
- docs/agents/feature-policy.json
- docs/devlog/systems.json
- docs/features/strata-metal-mesh.json
- docs/strata.md
- engine/gfx/Gfx.h
- engine/gfx/metal/GfxMetal.mm
- engine/render/GeometryScene.cpp
- engine/render/GeometryScene.h
- engine/render/ModelShaders.h
- engine/render/Renderer3DModels.cpp
- engine/render/StrataModelAdapter.cpp
- engine/render/StrataModelAdapter.h
- skills/visuals/aiverse-strata/SKILL.md
- tests/render/strata_cooked.cpp
- tests/render/strata_metal_portable_parity.cpp
- tests/render/terraweave_mixed_luma_scene_vulkan.cpp
- tests/strata_editor_test.cpp

## Table integration, December 4
18cabbe9cf0615534c5db1f704ceb6f1f31b71d5 — engine/render/StrataCooked.cpp, StrataModelAdapter.h, GeometryScene.cpp, StrataPortableRender.cpp, ModelShaders.h, Renderer3DModels.cpp and engine/gfx/{Gfx.h,metal/GfxMetal.mm}. See git show --name-only for the full inventory. Rebuilt and ran aiverse_strata_cooked_tests on arm64 after DFS ordering. strata_cooked OK, parent and child process hashes equal. Before reordering, tests/render/strata_metal_portable_parity.cpp counted 35 table dispatches on M3 Ultra. Browser harness loaded apps/studio-web StaticGeometryPanel over real aiversemcp and persisted STRATA after reload (422 byte v3 archive). Next check compact mixed-depth leaves, GPU fades, Vulkan and joined Metal paths.
