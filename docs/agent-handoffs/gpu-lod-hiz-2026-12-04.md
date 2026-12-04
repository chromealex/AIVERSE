# Integrated Metal GPU LOD and Hi-Z

Code SHA 4d21c51d0477afe7eff3b377ac0fd7fc9cc0a023 on codex/strata-gpu-fades, based on 4d8aaf49d.

## Scope

Automatic support requires healthy Metal compute and indirect, native switches
on and no process disable. The default admits static rigid opaque surfaces,
preserves STRATA portable mesh ownership and excludes unsafe permutations.
Encoded ICB remains opt-in. Hi-Z requires single-sample offscreen targets of
the exact view size and ordinary depth. Model LOD uses the existing scale,
width and shared shadow floor. Wider authored LOD bounds retain CPU selection.
GpuOcclusionSpan maps both candidates to the same draw state. Each command
rejected by an encoder retries its original indirect slot. Only successful
partitioned submissions enter the late replay mask. Failure to rebuild depth
keeps all deferred commands. If both buffers fail, the renderer resubmits the
opaque CPU fallback. No runtime readback was added.

## Checks

Exact commands and log digest are in docs/evidence/gpu-lod-hiz-m3-20261204.json. Apple M3 Ultra, macOS arm64,
Metal validation on. Both GPU executables compiled from this commit without
external object files. Eleven real RHI frames passed on a 33 by 17 target.
Frames 2 and 4 recovered 45 pixels (22 near, 23 far) after forced second-slot
rejections in the late and early passes, including missing current depth.
The two one-pixel holes survived on opposite LOD halves. The final shifted
quad recovered 54 pixels, 27 per half. Its first assertion expected 45 before
accounting for the shifted raster covering six rows. A separate 4 by 4
production dither test passed 8 configurations. No speedup claim.

The two Renderer3D translation units passed syntax checks only, using an
external Clang overlay that supplies the integration worktree's TextureInfo
definition (int sampleCount = 1 appended to the 4d8aaf49d structure).
This commit intentionally requires the integrator's matching Gfx.h and
Metal textureInfo update before full compilation. No complete game run,
merged-tree Mac quick gate, representative performance profile or other
platform testing on this branch. Next compile and rerun on the joined tree.

## Changed implementation paths

docs/agent-handoffs/gpu-lod-hiz-initial.md
docs/devlog/systems.json
docs/features/gpu-lod-crossfade.json
docs/features/strata-two-pass-hiz.json
docs/metal-batching-agent-handoff.md
docs/strata.md
engine/render/GpuSceneDrawCommands.h
engine/render/GpuTwoPassOcclusion.h
engine/render/Renderer3D.cpp
engine/render/Renderer3D.h
engine/render/Renderer3DModels.cpp
skills/visuals/aiverse-strata/SKILL.md
tests/render/metal_two_pass_hiz.mm
