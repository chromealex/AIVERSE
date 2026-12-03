# TerraWeave Geometry Clipmap — stage 6c7k4b

Branch: `integration/terraweave-macro-20261130`. Parent: `bd3c44bb94e9dc63d82b954e0e057d10cf359139`. Keep isolated from main.

## Implementation
- Generic borrowed GPU cluster batch and shared reserve arithmetic. STRATA exports the actual checked frontier through its owner/asset/source/frame/fence/scene/revision validation; no hard STRATA dependency in Luma. Same scan/expand shaders and standalone compatibility adapter.
- The explicit masked request accepts CPU terrain/scene prefix, vertex override ranges and generic GPU cluster batches. All count/reserve checks share one bounded capacity, reject duplicate selection and cross-source scratch/destination aliasing. Host certifies the full disjoint caster roster.
- Existing two Luma slots and fixed optional scan/expand pipelines. One status reset and topology upload, all expansions, then one bottom-up refit. Only root writes complete. Existing same-frame PBR status and no-history gating preserved; CPU publication repair and fence quarantine retained.
- GPU refit ignores exactly coincident triangles (including unused reserved cluster tails). Empty leaf bounds are finite inverted sentinels, propagate through parent union and are skipped by the shared Metal box test. No origin inflation or intersection from padding. CPU-built BVH validator/ABI and ordinary valid packets unchanged.

## Remaining
Explicit host must prepare all disjoint caster batches, keep sources frozen, and provide appropriate conservative pass policy and capacity. No whole-scene enumeration, GPU-only skin/baked geometry, streamed GPU STRATA residency, Vulkan parity, indirect GI, analytical MACRO, production switch, spatial SAH/refit quality or native performance proof. No main merge.

## Tests
Added mixed count/overflow/stale checks, padding shader contracts and a recording RHI test for actual pooled STRATA frontier -> live Luma producer publication, including duplicate/stale/over-budget refusal. Native execution is not simulated. Repository build/CTest, catalog, native Metal/Vulkan and performance NOT RUN.

Executed isolated clang++ C++20 -Wall -Wextra -Werror -O2 on the exact new GiGpuCasterTriangleBudget.h (729 bytes, FNV-1a 2688510356, verified against fetched candidate): 357321 reservation groups (all small limit/add/index combinations and every 1..65536 reserve) plus SIZE_MAX overflow boundary PASS. 52/52 structural source integration checks PASS. The mixed recording RHI and CPU ray-oracle repository fixtures were authored, NOT executed. Full repository clone/build blocked: git ls-remote failed DNS: Could not resolve host github.com. CTest, catalog and native Metal/Vulkan NOT RUN.
