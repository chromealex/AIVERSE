# TerraWeave Geometry Clipmap — stage 6c7k6a

Branch: `integration/terraweave-macro-20261130`. Parent: `5000b371662e20bfb230da3319d3700d82a1db98`. Keep isolated from main.

## Implementation
- Explicit Vulkan BufferPushConstants capability admission. Complete STRATA caster dispatch uses the existing traversal in a four-buffer specialization with no raster indirect commands, temporal or frustum culling. Existing ordinary selection unchanged; checked transfers, fenced scratch slots and exact source receipts retained.
- GLSL450 scan, indexed expansion and fixed-topology refit mirror the existing Metal contracts. Reuse shared pooled VB/IB, selected ranges/counters and selector scratch. GPU-invalid/overflow status cannot become a partial visibility packet.
- Existing two Luma BVH slots allocate one extra physical node for Vulkan. After final refit, checked storage copy mirrors status into tail meta.x. The dedicated PBR shader gates reads on the exact complete word and logical node count; skips empty inverted bounds. No new screen descriptor, geometry owner or CPU dependency. Diagnostics require actual dispatch success plus accepted status.
- CPU prefix and complete GPU cluster batches share existing 65536-triangle cap. Dedicated override and posed streams are deliberately refused on Vulkan pending their actual buffer/raster contracts. Metal APIs remain backwards compatible.

## Remaining
Vulkan dedicated/skinned/baked sources, actual render receiver parity, whole-scene auto-enumeration, indirect GI and analytical MACRO. No production switch or main merge.

## Tests
Extended existing strata_gpu_culling recording fixture with explicit Vulkan caps, status mirror copy/refusal and slot quarantine. Extended strata_vulkan_compile/strata_vulkan_kernel with GLSL compile fixtures and an actual pooled offscreen expansion/refit/status GPU diagnostic. Authored, NOT RUN; no native GPU or full CTest claim.

Executed isolated clang++ C++20 -Wall -Wextra -Werror -O2 on the exact new GiGpuCasterStatusTail.h (686 bytes, FNV-1a 1612332027, verified against fetched candidate): 1233265 cases covering logical/physical sizes, all small aligned/invalid strides and offsets, and SIZE_MAX boundaries PASS. 48/48 structural source integration checks PASS. The GLSL compiler, repository recording and native GPU fixtures were authored, NOT executed. No glslangValidator/glslc installed; full repository clone unavailable (git ls-remote: Could not resolve host github.com). CTest, catalog, native Metal/Vulkan and performance NOT RUN.
