# NEREID capture telemetry and flow binding — 2026-12-04

Continuation of eeae15bfc95b0c883a43f71a6d81c9d72bf38c76 on codex/nereid-fragment-profile-dec04. Device-independent stage requested; do not merge without the normal integrated gate.

## Changes

- c6f280be2c02d7518aaac2da9be9ac9cb29f4465 planned CPU attribution; 1b98daaad66f2bbd302d7ce9b628712772e90aac implemented it; df3bb89a6801354b7e954acc2ca49040dcbf0a91 preserved legacy GPU encoder labels and added the aggregation self-test.
- Renderer3D.cpp/.h: subdivide existing CPU timing sections for capture preparation, full-screen capture replay, state restore, optional SSR model replay, opaque and transparent mesh submission. Existing GPU labels, draw ordering and render targets unchanged. These times include CPU encoding and driver stalls; never GPU-only timings. Capture replay includes opening the target and viewport setup. Transparent meshes can include ghosts as well as water. No exact GPU attribution.
- apps/renderbench/Bench.h: report the per-sample capture-success flag and six CPU section timing fields; null for an absent section. tests/render/verify_nereid_ocean_lod.py: report per-run median and dry/wet CPU attribution; tolerate historical reports as missing, not zero. --self-test checks aggregation on synthetic data. Original visual verdict unchanged.
- aa34bb8906edc5e0432befee69b4e7d734313906 planned flow sampling optimization; abd0c7dcf959b427ed68fae927a75ca66efd077e implemented it. engine/render/NereidFlowBinding.h adds lazy hydraulicsOrSample. engine/world/NereidWaterScene.h avoids repeated fixed-point current/vortex/grade evaluation and resolved transfer callbacks per tile when a resident matching flow binding is available. Both production lit shaders override hydraulic XYZ from the local texture; W (noise scale) is retained. The field-less fallback and unresolved-transfer path retain the prior sampler. Revoked bindings are rejected by the renderer as before. No GPU uniform layout, asset, public scene authoring, ECS or save format change. CPU-only regression cases added in tests/ecs_nereid_renderer_contract_test.cpp.
- Inspection found that ocean ranges are disjoint index partitions with world X/Z bounds; camera geometry packets can be reused by secondary cameras. Do not cull at the scene submission stage before the shared camera tap. Per-view conservative bounds and replay coverage are needed for a future culling stage; not implemented here.

## Actual verification and limits

- Executed the copied aggregation function and self-test body with Python 3 on synthetic data: PASS, including absent/null, negative, nonfinite, bool, text, mixed capture flags and legitimate zero. This was the extracted function, not a full checkout invocation.
- Compiled the copied NereidFlowBinding header and isolated four-case policy harness with C++20, -Wall -Wextra -Werror, stub Gfx texture handle and float4 types: PASS. Missing texture, valid texture (no extra sample), invalid rectangle and revoked lease. This was not a full engine build or the repository CTest.
- Source readback confirmed both lit shaders replace hydraulic XYZ when local flow is available. Source review only; fixed-frame GPU parity NOT RUN. The first telemetry edit attempt aborted before any write because Bench.h did not contain the expected include; corrected using its existing cstring include and committed.
- Full C++ engine build, CTest, actual renderbench workload, physical GPU timings, compliance and Mac merged-tree quick gate NOT RUN in this environment. No FPS improvement claimed. Previous 14.9–15.3 FPS result remains historical. Keep the roadmap open.

## Next

Run python3 tests/render/verify_nereid_ocean_lod.py --self-test, then build renderbench and the renderer contract test. Run the existing dry/wet and fixed-time parity fixtures. Verify the flow binding path using real GPU capture, including missing texture and transfer callbacks. Compare CPU sections and the existing --profile shader harness. The actual capture GPU cost still requires native timer support or controlled GPU experiments. Keep the branch out of main until feature compliance and the exact merged-tree Mac quick gate pass.

Changed paths: engine/render/Renderer3D.cpp, engine/render/Renderer3D.h, apps/renderbench/Bench.h, tests/render/verify_nereid_ocean_lod.py, engine/render/NereidFlowBinding.h, engine/world/NereidWaterScene.h, tests/ecs_nereid_renderer_contract_test.cpp, docs/features/nereid-ocean-acceptance.json, docs/nereid/HANDOFF.md, and this handoff.
