# TerraWeave Geometry Clipmap — stage 6c7k7d2a

Branch: `integration/terraweave-macro-20261130`. Parent: `e209574042815cbc030317258fa622365f183467`. Keep isolated from main.

## Implementation
- Tighten host preflight to exact height source/stamp, stable material observer/rebase, HDR format and fresh checked post admission before any optional caster/selector work. Keep ordinary draw and late barrier refusal.
- Fix recording fixture's Luma wrapper construction: the real wrapper requires borrowed downstream PostProcess and LightSystem.
- Add native mixed host Vulkan integration fixture with real WorldScene chunk hashes/residency, actual GeometryScene portable and GPU STRATA routes, hierarchy ECS, nonzero rebase, selected terrain tile plus retained fallback tile, exact PBR material and Luma source.
- Fixture checks actual combined scene publication and checked receiver completion, GPU status readback for GPU route, two independent camera/observer tokens, once-only ordinary registration on refusal, stale proof, both global and residual mask budgets, and 40 later views competing for the same 64-slot STRATA selector in a frame. Exhausted selection can fall back to complete CPU data or reject the diagnostic roster. Test-only GPU parity switches are isolated in the fixture.
- Add native compile-smoke includes for mixed host and ECS factory.

## Files
- tests/render/terraweave_mixed_luma_scene_vulkan.cpp
- engine/world/TerraWeaveMixedLumaScene.h
- tests/render/rt_deform_visibility_caster.cpp
- tests/terraweave_native_micro_compile_test.cpp
- CMakeLists.txt
- docs/features/terraweave-geometry-clipmap.json
- docs/terrain/geometry-clipmap.md
- docs/luma-native-lighting.md
- skills/world/aiverse-terraweave/SKILL.md

## Verification
- Full repository clone/build blocked in this environment (git ls-remote: Could not resolve host github.com). New test source and existing recording/native fixtures NOT compiled or run. No native PASS, pixel parity, or full application activation claimed.
- Driver-backed CTest registered only in Vulkan + STRATA builds; unsupported device reports skip (77), `--require-device` refuses skipping.
- GeometryScene instance matrices are host-rebased; arbitrary callbacks, embedded vegetation/grass/water/Caverns/buildings, unsupported materials/LOD/analytical MACRO and indirect GI still need complete coverage and native acceptance.

## Next
Stage 6c7k7d2b: review/compile/run the combined fixture on a real Vulkan device (fix any failures), add the Metal driver fixture with portable STRATA and real multi-view LENS scheduling, and cover remaining unsupported caster categories. Keep production off.
