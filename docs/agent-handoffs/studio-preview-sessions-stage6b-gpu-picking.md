# Stage 6b — studio_preview_gpu picking fix (first hardware run)

2026-12-05; branch fix/studio-preview-gpu-dec05 from main 601497adf; fix commit c44e6180f; tested head 2ab9d5fbc (fix + main package-scope fix, identical to main 6b64e663f).

## Root cause
`studio_preview_gpu` failed on Metal (Apple M3 Ultra) with "Camera A picking mismatch". It was not a Metal coordinate, retina, depth or readback issue: rendering was correct (the red/green colour checks passed). `StudioScene::builtinPrimitive()` uploaded the `builtin:cube`/`builtin:sphere` Models with the default `render::uploadModel` arguments, which release CPU vertices/indices after the GPU upload. Strict preview draws authored primitives as these Model instances and `studioPickSceneSurfaces` excludes the document proxy they replace, so `pickModelSurface` found no triangles and the centre ray hit nothing. The bug is backend-independent and also affected the authored Studio viewport for strict primitives. The fixture's expectation is correct (camera targets the cube/sphere centre); it was not changed.

## Changes
- apps/studio-native/StudioScene.cpp: upload builtin primitives with `keepPickingGeometry=true` (keeps rigid CPU triangles only, like the picking contract already used for file models that keep CPU data).
- apps/studio-native/tests/StudioPreviewSessionsGpuTests.cpp: mismatch messages now include the pick result JSON.

## Actual verification (Mac Studio, Metal, Release, job 21-studio-preview-gpu, head 2ab9d5fbc)
- Built the 14 preview/InputFlow targets with the PR #314 contract options.
- `ctest -R` preview contract set: 16/16 PASS, including studio_preview_gpu (10.71 s, label GPU/Metal) and studio_preview_package_scopes.
- `python3 tools/studio/preview_acceptance.py`: "Studio Preview required CTest results: 16/16 PASS (manual acceptance still required)"; RESULT 0.
- Container: check_layers, check_registry, catalog check, check_feature, test_preview_acceptance PASS.
- NOT RUN: Linux Vulkan studio_preview_gpu, full merged-tree Mac quick gate, manual Studio acceptance, MCP GPU acceptance.

## Next
Merged with main f723e550b (no conflicts). Ready to squash; the merged-tree Mac quick gate remains the integrator's gate.
