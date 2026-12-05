# NEREID conservative per-camera range rejection — 2026-12-04

Continued from df43498495caf19c2243ede97ff1662991bc3893 on codex/nereid-fragment-profile-dec04. Plan 0e2dc2790dadaca6adcc76e3ec74111b89c4431a. Implementation 423d9b504a712395b1f0ece2526db8bb6b217ae9; A/B and shared header separation ee59906c506e2fb06cb43607d732dacce48ef533.

## Architecture / API

Only existing tiled infinite ring ocean ranges receive verified mesh-local bounds. The resident scans actual referenced CPU vertices (including any final grade), once when uploading a replacement, and retains one optional bound per existing range. No world-coordinate reconstruction, new GPU buffers, index order change, extra draw packets, simulation state, shader uniforms or authored settings. Unknown/malformed ranges keep drawing. Resident tile lookup uses the original contiguous sorted first-index sequence and exact index count.

Extracted the existing conservative homogeneous clip test from GeometryClipmapBlocks into ConservativeClipAabb.h, retaining the original clipmap calculation and tolerance. NereidRangeBounds.h adds translation-only float model mapping with one ULP outward expansion. Arbitrary transforms and invalid coordinates keep drawing. Six common clip planes, no perspective divide, appropriate GL or zero-to-one depth. Renderer3D rejects only a proven outside range in the main translucent loop after the capture tap; capture demand, reflection plane selection, shadow logic, reactive-mask path and all submitted geometry remain unchanged. CameraGeometryCommand holds bounds by value; CameraModelSnapshot forwards them for each independently rendered LENS camera. The existing reactive-mask path still uses whole meshes; that separate issue is not changed here.

Renderer3D::setNereidRangeCullingEnabled defaults true; native renderbench --nereid-no-range-culling supplies the old submission path for diagnostics. Per-render stats distinguish actual encoded, capture-control skipped, and conservatively culled water ranges. NereidWaterScene drawStats still describes submitted ranges, not per-view encoded draws. No promise of speedup: outer annulus ranges have broad bounds and can remain visible; only the existing partition is culled. Further sector subdivision must preserve the existing ring ripple/wind/flow input contract and seam topology.

## Verification actually performed

- First connector edit aborted before writing because the expected class declaration omitted final; corrected and committed. Source/diff readback confirms all bounds propagation points and the original clipmap math extraction.
- Copied the two pure helper bodies into an isolated C++20 harness with a minimal float3/column-major mat4 stub. Built with -Wall -Wextra -Werror -fsanitize=undefined,address. PASS: 11 fixed checks (outside, translated camera/model, boundary, both near-plane conventions, arbitrary transform, missing/NaN bounds, nonfinite matrix, large translated coordinates) and 100000 random translated AABBs in identity clip space. 99179 were rejected; 20 random sample points per rejected box were checked outside the clip volume. This is sampled CPU math testing, not GPU proof or full engine compilation.
- Copied Python validate_range_culling and nine synthetic checks into Python 3; PASS. Rejects lost draws, unexpected skips, all-draw disappearance, nonzero baseline culls, bool/missing counters and empty samples.
- Added repository CPU regression cases for indexed bounds, camera-dependent visibility and fallback, plus retained LENS packet bounds. Repository CTest, native renderer build, clipmap regression, LENS integration, exact pixel comparison and full Python self-test NOT RUN.
- Device timing on Adreno/Metal and merged-tree Mac quick/compliance NOT RUN. Previous accepted 14.9–15.3 fps remains historical. Keep in progress; no main merge.

## Reproduce / next

```sh
python3 tests/render/verify_nereid_ocean_lod.py --self-test
python3 tests/render/verify_nereid_ocean_lod.py "$BUILD_ROOT/aiverse_renderbench" "$OUTPUT_ROOT/ocean-range-ab" 3 --range-culling-ab --capture-control
```

The optional A/B uses three frozen cameras, 30 samples per launch, alternating order, checks actual draw/cull conservation and byte-identical PPMs, requires at least one rejection overall and reports medians without substituting missing GPU values with zero. Build/run renderer contract, camera snapshot/LENS and geometry clipmap tests; compare primary/secondary views and planar reflections. Run real device timings before optimizing or changing the ring partition, then the exact integrated Mac quick gate and compliance.

Changed paths: engine/render/{ConservativeClipAabb.h,NereidRangeBounds.h,GeometryClipmapBlocks.h,Renderer3D.h,Renderer3D.cpp,NereidWaterRenderer.h,NereidSurfaceResident.h,CameraModelSnapshot.h}, apps/renderbench/Bench.h, tests/ecs_nereid_renderer_contract_test.cpp, tests/render/{camera_model_snapshot.cpp,verify_nereid_ocean_lod.py}, docs/features/nereid-ocean-acceptance.json, docs/nereid/HANDOFF.md and this handoff.
