# NEREID ocean visual acceptance • 2026-12-04

Head 5646c60b28d9b8e82d20d0404b6e980748385f52 updates docs/devlog/systems.json and docs/nereid/{HANDOFF,ocean-lod}.md. The preceding Studio and renderbench tests are unchanged. Replaced the manifest reference to stale evidence with docs/evidence/nereid-ocean-devices-20261204.{json,log.txt} in docs/features/nereid-ocean-acceptance.json.

A direct repeat on the committed tree passed mesh CTest, seven GPU checks and 520 rows in the real Studio viewport. The APKs had identical Java and native code. Both Android scenes ran to the 20-second display before capture. Rechecked the source map difference, executable hashes and four GLES windows per scene. Ocean drawing is verified but measured only 13.9–14.0 fps after warmup. No claim of acceptable mobile speed. Removed the temporary test app and confirmed the launch argument had been restored. No runtime or compatibility changes.

Next run the exact integrated Mac gate. Profile scene capture and water shading separately before changing either. Keep the roadmap in progress.

## 2026-12-04 • Registered acceptance evidence

Head c27f2414f2206fe455b589dac12f4e9b7b7bb31c. The initial readiness check required an explicit roadmap link and dependency entry. Updated docs/agents/feature-policy.json, docs/devlog/systems.json and docs/features/nereid-ocean-acceptance.json. The earlier evidence became stale on these changes. Repeated the APK and map comparison, mesh CTest, seven native GPU checks and paired Studio captures on this head. Passed, 520 rows with zero land delta. See docs/evidence/nereid-ocean-final-20261204.{json,log.txt}. No runtime or content change. Next run compliance and the merged-tree Mac suite. Mobile performance remains open.

## 2026-12-04 • GLES experiments, not for integration

Head 27c61f315dd92f9b1c63bc86faf22ae8aa28d07a. Paths engine/render/{NereidFlowBinding.h,NereidWaveShaders.h,Renderer3D.cpp,Renderer3D.h,Shaders.h}, tests/ecs_nereid_renderer_contract_test.cpp, tests/render/sun_shadow_slope_glsl_test.cpp, docs/devlog/systems.json, docs/nereid/HANDOFF.md, docs/features/nereid-ocean-acceptance.json.

40 GLSL results OK. Syntax check of renderer contract and isolated CPU routing test passed. On SM-A057F GLES the last windows of the production sea were 13.9–14.0 fps. Omitting unreachable trace code measured 14.6 fps in the last window. A separate no-current/no-ripple program added only about 0.1 fps. Constant subscripts on all six waves gave 15.3–15.4 fps over four warm windows. Initial shader compilation and loading stalls are excluded from these window figures. No change to assets or simulation. Images were reviewed at different timestamps, not an exact pixel match. Next remove the extra pipeline, rerun the same device workload and keep this separate from the acceptance branch.
