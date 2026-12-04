# STRATA mobile vertex bandwidth • 2026-12-04

Base 8714126bc62c3a16ed3b4c3b5c02e572b9255856. Compare immutable vertex attribute storage on an unchanged full Loarre scene in GLES, with a runtime switch in a generated test app only. Keep 60 bytes per vertex, every value, draw order, materials, shadow geometry, camera and resolution. Reject any format change to source assets. Only consider production changes with measured gains, guarded buffer eligibility and parity evidence.

## 2026-12-04 • Android GLES vertex fetch

Code 939f29a5767114fef7e56902d032365d83aaf9fc on 28d2c65349432bebd1e2255d58c7cacf077d8899.
Paths: engine/gfx/{Gfx.h,VertexPlanes.h,gl/GfxGL.cpp},
engine/render/{GeometryScene.cpp,Model.cpp,Model.h,ModelVertexPlanes.h},
tests/render/{strata_cooked.cpp,strata_vertex_planes_gles.cpp},
docs/{strata.md,devlog/systems.json,features/strata-unlit-render.json},
this handoff and docs/evidence/strata-planes*20261204*.

Opt-in for static, dedicated, vertex-only large portable sources. Interleaved CPU
records, cooked keys, indices and GPU byte size preserved. No extra full CPU
copy in production. Mapping failure falls back to the original upload.
Other backends ignore the hint. Rebuild native clients for changed C++ headers.
No project, gameplay, save or authoring changes.

Mac: isolated parity fixture under ASan/UBSan passed. Fresh strata_cooked test
object linked with cached Mac libraries passed, including child keys. Android
NDK GLDevice on physical Adreno 610 read back identical pixels at four bases
and verified actual strides 60 and 12. Same-APK prototype A/B/A 38.2, 33.9,
38.0 fps. All seven fields of 673482 vertices round-tripped in both A runs.
New Android project repack differed, so retained the original Loarre resource
pack across APKs (hash in device report). The first three 59.9 fps runs
landed in the menu and were discarded. Explicit map 0 spectator, seed 3,
900-frame flight, 1200x540, 732376 triangles, 8192 texture, 1200 measured
frames after first window. Before wave shader sync 37.9/38.0/37.8 fps.
Packaging after sync exhausted Gradle heap. Retry with 3 GiB and one worker
passed. Integrated runs both 39.6 fps, first 32.9/31.8 fps, p95 31.13/30.82 ms,
28/35 frames over 33.33 ms. No fallback. Sampled loading RSS varied from
947 to 1344 MiB, not a peak guarantee. QA package removed.
Site preview built 738 pages across 9 languages, portability scan passed for
1408 files including archive entries. Next: merged Mac quick, live site checks.
Keep default enablement open for frame outliers, other assets and backends.

2026-12-04: b480029ff6a9103be5df83c0757e7eca9a8a12db failed readiness because the performance field was still pending. Link the eight measured flights in docs/features/strata-unlit-render.json and rerun both checks. Evidence only, compatibility unchanged.

2026-12-04: 4e0c712736889d0a642eb09677c9ed93d7cd0565 passed the feature gate but
strict compliance identified six references to two shared headers. Updated
docs/features/{cpu-renderer,direct3d-renderer,model-additive-blending,rt-accel,quake3-bsp}.json
and docs/evidence/strata-shared-render-20261204.*. The eight rebuilt Mac checks
passed with Metal validation. No asset-based BSP or Windows result claimed.
No code change. Next rerun compliance and merged-tree quick.
