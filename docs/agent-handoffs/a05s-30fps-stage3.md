# a05s-30fps — stage 3 handoff: Vulkan on mobile GPUs takes the mobile GLSL path

Commit: f4396dbe15 (branch feature/a05s-30fps-dec05, after merging origin/main aec9f38621 as 8f6b975dac).
Earlier stages: stage 1 a48407b716 (lite NEREID program, opt-in since 0fd47fd51f), stage 2 edc2b7dafd (governor resolution rung).

## Diagnosis (code reading, from the device numbers of stages 0-2)
Vulkan was 3-4x slower than GLES in every scene, including the fragment-bound wet ocean (4.4 against 18 fps), so the
cost was in what the shaders do, not only in per-draw overhead. `[vk-gpu]` on skirmish: gpuFrame ~51 ms, almost all
in two 1200x540 depth passes (the scene pass and the reopened UI pass; the labels now carry the pass ordinal).
Cause: every mobile shading shortcut was gated on `Backend::GLES3`, and the Vulkan backend ignored `setGlslPrelude`:
- `GameClient` set `AIVERSE_NO_LIGHT_GRID` and `AIVERSE_HW_SHADOW` (hardware PCF; the manual filter cost ~6 ms at 540p
  on this GPU) only for GLES3; Vulkan would have dropped them anyway.
- `Renderer3D::mobileSingleCompare()` required GLES3: Vulkan's models and terrain ran the full shadow filter and the
  terrain shadow march (`shadowFactor` without AIVERSE_MOBILE_SINGLE_COMPARE).
- The NEREID mobile water program was built only for GLES3: Vulkan drew the full water program.

## What changed
- Vulkan backend: `setGlslPrelude` (defines in front of every graphics shader, stored with the source so the HDR and
  UByte4 variants keep them; part of the SPIR-V cache key).
- `Renderer3D::mobileGlslBackend(dev)`: GLES3, or Vulkan on a mobile GPU family (`gfx::isMobileGpu`). Gates
  `mobileSingleCompare`, the NEREID mobile programs and the NEREID LOD/capture policies. GameClient uses it for both
  prelude defines. Desktop Vulkan and Metal are unchanged.
- Vulkan: a pipeline change no longer allocates and writes a new descriptor set (all pipelines share one layout); only a
  different shadow-sampler mask (depth dummies) forces a rewrite.
- `AIVERSE_VK_GPU_TIMING` labels: `p<N>:WxH...` (pass ordinal in the frame).
- `docs/agents/lighting.md` rule (mobile GLSL path is per GPU, not per API).

## Tests
- Container: `g++ -fsyntax-only` of VkDraw.cpp, GfxVulkan.cpp, Renderer3D.cpp, GameClient.cpp: clean.
  `tools/agents/check_feature.py docs/features/a05s-30fps.json`: 0 errors.
- NOT RUN: Mac build/CTest, Android build, device. Risks to check: hardware PCF on Vulkan (compare sampler on the
  depth view; D32 linear filtering is chosen only where the format supports it), visuals on Vulkan now match GLES.

## Next
Mac job `09-a05s-stage3` (01 both APKs on the branch, then 04, 03, 05, 08, 10, with a digest of `[quality]` /
`[gfx] screen` / `[vk-gpu]` lines and screenshot luminance). Stage 2 acceptance on the wet map: `[quality] ...
resolution 0.667`, screenshot not black, >= 30 fps.
