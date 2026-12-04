# STRATA editor and GPU integration on macOS

Branch codex/strata-metal-mesh. Integration commits ecdebbec5 (Vulkan),
f72d9a509 (LOD), 29009c745 and 307612366 (Hi-Z), 7c55d4eab (MCP and docs).
Combined test SHA 0699c76f72835e455be51d1d66fc448f7581021d. The MCP and SPIR-V run used 7c55d4eabfeb15f00b671884f2d0c6dab43e8a45.
All source files in these two runs are identical. Only evidence followed.

## Routing

Static Geometry saves cook the selected sources. The editor reuses current
archives, publishes missing disk pages for streaming and preserves explicit
opt-outs. Existing scenes need a save or an offline cook and archive reference.
The game uploads original vertex data and reads prebuilt STRATA geometry.
A miss leaves the source model intact. Normal model decoding and upload
still take place. Editor cooking currently runs synchronously during save.

Metal and Vulkan mesh stages use the selected index ranges. They expand
triangle corners and do not yet use the optional leaf remap tables.
The opaque rigid path declines unsupported permutations before submission.
Hi-Z and GPU fade pairs are opt-in Metal direct indirect paths. The former
uses previous depth for postponement and current depth for retest. Paired
two-level draws retain both original command slots and bypass the Hi-Z
partition. Cluster hysteresis and encoded ICB remain separate.

## Verification

- docs/evidence/strata-gpu-joined-m3.json records the exact arm64 Release
  CTest command with Metal validation, strict mesh and forced indexed runs
  and byte comparisons for fine and coarse images. Eight checks passed.
- docs/evidence/strata-mcp-vk-joined.json records the MCP save/readback
  and project reopen, registry audit, Vulkan translation and eight validated
  SPIR-V modules. The GPU subtest returned 77 because no Vulkan loader was available.
- The initial editor link failed before CMake regenerated the disk library
  dependency. The regenerated arm64 and x86_64 editor tests both passed.
- No interactive Studio acceptance, production camera A/B/A, hardware Vulkan,
  full cross-platform gate or merged-tree Mac quick run. Do not merge to main.
  Next verify timings and memory on representative content, compare MeshEXT
  pixels on hardware and verify the Static Geometry UI in Studio.

## Paths relative to the repository

- CMakeLists.txt
- apps/editor/core/GeometryOps.cpp
- docs/agent-handoffs/gpu-lod-crossfade-2026-12-04.md
- docs/agent-handoffs/gpu-lod-crossfade-initial.md
- docs/agent-handoffs/strata-metal-mesh-initial.md
- docs/agent-handoffs/strata-two-pass-hiz-initial.md
- docs/agent-handoffs/strata-two-pass-hiz-stage1.md
- docs/agent-handoffs/strata-vk-mesh-2026-12-04.md
- docs/agent-handoffs/strata-vk-mesh-initial.md
- docs/agents/feature-policy.json
- docs/devlog/systems.json
- docs/evidence/gpu-lod-crossfade-m3-20261204.json
- docs/evidence/gpu-lod-crossfade-m3-20261204.log.txt
- docs/evidence/strata-mcp-vk-joined.json
- docs/evidence/strata-mcp-vk-joined.log.txt
- docs/evidence/strata-metal-mesh-m3.json
- docs/evidence/strata-metal-mesh-m3.log.txt
- docs/evidence/strata-two-pass-hiz-metal-20261204.json
- docs/evidence/strata-two-pass-hiz-metal-20261204.log.txt
- docs/features/gpu-lod-crossfade.json
- docs/features/strata-metal-mesh.json
- docs/features/strata-two-pass-hiz.json
- docs/features/strata-vk-mesh.json
- docs/metal-batching-agent-handoff.md
- docs/strata.md
- docs/vulkan.md
- engine/gfx/Gfx.h
- engine/gfx/metal/GfxMetal.mm
- engine/gfx/vulkan/GfxVulkan.cpp
- engine/gfx/vulkan/VkCompute.cpp
- engine/gfx/vulkan/VkDevice.h
- engine/gfx/vulkan/VkDraw.cpp
- engine/gfx/vulkan/VkResources.cpp
- engine/gfx/vulkan/VkShaderCompiler.cpp
- engine/gfx/vulkan/VkShaderCompiler.h
- engine/render/GeometryScene.cpp
- engine/render/GeometryScene.h
- engine/render/GpuOwnedMemory.h
- engine/render/GpuSceneDrawCommands.h
- engine/render/GpuTwoPassOcclusion.h
- engine/render/ModelShaders.h
- engine/render/Renderer3D.cpp
- engine/render/Renderer3D.h
- engine/render/Renderer3DModels.cpp
- engine/render/StrataModelAdapter.cpp
- engine/render/StrataModelAdapter.h
- skills/visuals/aiverse-strata/SKILL.md
- tests/render/metal_lod_fade.mm
- tests/render/metal_two_pass_hiz.mm
- tests/render/model_batching_policy.cpp
- tests/render/strata_cooked.cpp
- tests/render/strata_metal_portable_parity.cpp
- tests/render/strata_vk_mesh.cpp
- tests/render/terraweave_mixed_luma_scene_vulkan.cpp
- tests/strata_cook_mcp.py
- tests/strata_editor_test.cpp
