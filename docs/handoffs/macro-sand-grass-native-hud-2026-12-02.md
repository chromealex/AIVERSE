# MACRO sand and grass native HUD verification

Tested integration commit `5ff040da10a88bfd974cd21cd3169d72aa90d1d8` combines demo head `ead262f2b65503643dda419952202a90bb17f856` with main `5d4240976f0546ab8ee77604c9492119b03c201e`. Geometry Clipmap joint integration stays outside this PR.

## Integration

- `engine/render/Model.cpp` carries both MACRO source generation and ray alpha coverage through upload, borrowing and cache promotion.
- `engine/render/Renderer3D.cpp` preserves temporal tracking, RT publication, the opaque triangle count before AO replay and MACRO outline blocking.
- `engine/render/Renderer3DModels.cpp` keeps the AO replay pipeline key and deformation uniform requirements, MACRO appearance/tile keys and receiver MRT layouts. AO replay skips MACRO appearance and submission statistics. Capture disables the indirect shortcut.
- `tools/skills/audit.py` retains whitespace-tolerant registration detection.

## Mac checks

Apple M3 Ultra, native arm64 Release, 1920 × 1080. Configured with `cmake -S . -B <build> -DCMAKE_BUILD_TYPE=Release -DCMAKE_OSX_ARCHITECTURES=arm64 -DAIVERSE_BUILD_RENDERBENCH=ON`, then built `aiverse_macro_frustum_estimate_tests` and `aiverse_renderbench`. Build completed with warnings in RtDeform.cpp and BenchStreaming.h.

- `ctest --test-dir <build> -R '^macro_frustum_estimate$' --output-on-failure` passed (1/1). `python3 -B tests/skills/audit_test.py` passed (2/2).
- Generated a fresh scene with `tools/renderbench/macro_sand_grass.py`. The branch's verifier confirmed 1,190,980 triangles, 39,413 blades, 3,043 overhangs and 15 maps. An older shared scene lacked the macroShadowMinRadius field.
- Ran `aiverse_renderbench --scene scene/scene.json --profile hdr --macro-review --warmup 60 --samples 30 --output review.json` in the background with the environment from the demo launcher and the platform frame/capture hooks. The default camera ran with AIVERSE_EXIT_AFTER_FRAMES=120. Camera 6 ran with a 100-frame limit. Both processes exited 0 with an empty error field. The review session terminates via the platform frame hook; the ordinary multi-camera benchmark completion flag is false.
- The [trail view](../evidence/macro-sand-grass-20261202/review-hud.jpg) displayed the HUD. Its [report](../evidence/macro-sand-grass-20261202/review.json) records 1,474,807,278 estimated grain sites, 34 MACRO 3 sand submissions and 14 completed whole-frame GPU timestamps (one rejected). The [close view](../evidence/macro-sand-grass-20261202/review-close.jpg) [report](../evidence/macro-sand-grass-20261202/review-close.json) records 147,833 estimated sites, five MACRO 3 sand submissions and eight GPU samples (one rejected). The count estimates chart sites before occlusion and LOD.
- The importer reported that fine quartz sand normal integration exceeded its budget and used the authored fallback. These captures verify the live HUD and timestamp delivery only. The demo disables SSR, reflection probes and local tile replay. Joint AO/MACRO MRT permutations, other backends, interactive F2 input and performance budgets were not exercised.

The Python 3.12 strict gate for docs/features/macro-microgeometry.json still reports all 18 dimensions not_run. The next integration step is to verify the shared renderer paths with their owner fixtures, complete MACRO feature evidence and run the merged-tree Mac quick gate before main.
