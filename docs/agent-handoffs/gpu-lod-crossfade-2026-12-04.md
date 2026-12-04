# Metal model LOD crossfade verification

Implementation 1624b3fbd0d3570b35070d08cfbdef6b2a7da19b, branch codex/strata-gpu-fades from 386f44a1d.

## Paths

CMakeLists.txt
docs/agent-handoffs/gpu-lod-crossfade-initial.md
docs/agents/feature-policy.json
docs/devlog/systems.json
docs/features/gpu-lod-crossfade.json
docs/metal-batching-agent-handoff.md
engine/render/GpuSceneDrawCommands.h
engine/render/ModelShaders.h
engine/render/Renderer3D.h
engine/render/Renderer3DModels.cpp
skills/visuals/aiverse-strata/SKILL.md
tests/render/metal_lod_fade.mm
tests/render/model_batching_policy.cpp

## Results

The exact clang++ invocations, SHA and log digest are in docs/evidence/gpu-lod-crossfade-m3-20261204.json.
Arm64 Renderer3DModels.cpp syntax check passed. Apple M3 Ultra passed the
offscreen Metal test (8 scenarios, all 16 pixels complementary each time).
The production command kernel and vertex shader ran with production dither
logic and a diagnostic fragment colour. This is a kernel-to-raster test,
not a full Renderer3D scene. CPU model_batching_policy passed using local
Model.cpp and GlobalGeometryPool.cpp with remaining support libraries linked
from the arm64 external drive build. An initial mixed-tree link without recompiling
those units failed the pool check at line 224. A subsequent sparse checkout
was missing stb_image.h. The final recorded run includes the corrected build.

## Integration

Renderer3D::setModelLodFadeWidth controls the screen-space band. Model scale
and the shared shadow floor are included. GPU-authored direct indirect draws
encode coverage in base instance for a single constant MU0. Encoded ICB owns
base instance for its table and stays excluded. Active CPU fallback pairs have
one record per half. Settled fallback items get both candidates. Compute alone
selects active candidates and coverage on this path. Both halves have
gpuLodAvailable=true, bypass the sibling Hi-Z partition (!gpuLodAvailable)
and consume original unpartitioned output before its draw branch. Both
branches were inspected separately. No combined executable was run here.

## Next

Integrate with the sibling Metal changes, rerun GPU tests and perform
same-scene CPU/GPU A/B/A profiling, including camera movement and shadows.
No speedup claim. Non-Metal regressions, full renderer scene acceptance and
merged-tree Mac quick gate remain open. No default enablement or main merge.
