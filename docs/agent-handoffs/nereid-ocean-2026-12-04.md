# NEREID ocean visual acceptance • 2026-12-04

Head 5646c60b28d9b8e82d20d0404b6e980748385f52 updates docs/devlog/systems.json and docs/nereid/{HANDOFF,ocean-lod}.md. The preceding Studio and renderbench tests are unchanged. Replaced the manifest reference to stale evidence with docs/evidence/nereid-ocean-devices-20261204.{json,log.txt} in docs/features/nereid-ocean-acceptance.json.

A direct repeat on the committed tree passed mesh CTest, seven GPU checks and 520 rows in the real Studio viewport. The APKs had identical Java and native code. Both Android scenes ran to the 20-second display before capture. Rechecked the source map difference, executable hashes and four GLES windows per scene. Ocean drawing is verified but measured only 13.9–14.0 fps after warmup. No claim of acceptable mobile speed. Removed the temporary test app and confirmed the launch argument had been restored. No runtime or compatibility changes.

Next run the exact integrated Mac gate. Profile scene capture and water shading separately before changing either. Keep the roadmap in progress.

## 2026-12-04 • Registered acceptance evidence

Head c27f2414f2206fe455b589dac12f4e9b7b7bb31c. The initial readiness check required an explicit roadmap link and dependency entry. Updated docs/agents/feature-policy.json, docs/devlog/systems.json and docs/features/nereid-ocean-acceptance.json. The earlier evidence became stale on these changes. Repeated the APK and map comparison, mesh CTest, seven native GPU checks and paired Studio captures on this head. Passed, 520 rows with zero land delta. See docs/evidence/nereid-ocean-final-20261204.{json,log.txt}. No runtime or content change. Next run compliance and the merged-tree Mac suite. Mobile performance remains open.

## 2026-12-04 • GLES experiments, not for integration

Head 27c61f315dd92f9b1c63bc86faf22ae8aa28d07a. Paths engine/render/{NereidFlowBinding.h,NereidWaveShaders.h,Renderer3D.cpp,Renderer3D.h,Shaders.h}, tests/ecs_nereid_renderer_contract_test.cpp, tests/render/sun_shadow_slope_glsl_test.cpp, docs/devlog/systems.json, docs/nereid/HANDOFF.md, docs/features/nereid-ocean-acceptance.json.

40 GLSL results OK. Syntax check of renderer contract and isolated CPU routing test passed. On SM-A057F GLES the last windows of the production sea were 13.9–14.0 fps. Omitting unreachable trace code measured 14.6 fps in the last window. A separate no-current/no-ripple program added only about 0.1 fps. Constant subscripts on all six waves gave 15.3–15.4 fps over four warm windows. Initial shader compilation and loading stalls are excluded from these window figures. No change to assets or simulation. Images were reviewed at different timestamps, not an exact pixel match. Next remove the extra pipeline, rerun the same device workload and keep this separate from the acceptance branch.

## 2026-12-04 • Retain one GLES program

Head 20c0bac0e82da194536bdfd983ceb305e98a371a. Removed experimental program, routing and contract assertions in engine/render/{NereidFlowBinding.h,Renderer3D.cpp,Renderer3D.h,Shaders.h}, tests/ecs_nereid_renderer_contract_test.cpp and tests/render/sun_shadow_slope_glsl_test.cpp. Updated docs/features/nereid-ocean-acceptance.json. Relative to the acceptance candidate only the shaders in engine/render/{Shaders.h,NereidWaveShaders.h} and shader check remain alongside documentation.

38 shader checks OK. Rebuilt ARM64 and ran six windows on the same ocean map, GLES at 1200 × 540. Three final windows measured 15.2/15.4/15.4 fps. First window included shader preparation and was 1.2 fps. Reviewed the captured frame, removed the test app. No asset or ABI change. No full Mac gate on this separate experiment. Next validate time-frozen pixel parity and investigate the remaining high fragment cost. Do not publish the experiment as accepted.

## 2026-12-04 • Fixed-time Adreno 610 parity

Head f55fe3c8f834ee4a40913e9ea8feea228148354b. Changed engine/render/NereidWaveShaders.h, tests/render/nereid_gles_parity.cpp, docs/features/nereid-ocean-acceptance.json and docs/nereid/HANDOFF.md. The mobile and general GLSL paths use the same six terms and evaluation order. No content or uniform layout change.

Built with NDK 27 arm64 API 26, C++20, static C++ runtime, EGL and GLESv3. Ran on a physical SM-A057F, comparing the mobile shader with the exported kLitFS from 8714126bc and independently with the full low-shadow shader in the current tree. Each set exercised 48 combinations of time, LDR or HDR encoding, hardware or manual shadow comparison, refraction, wakes and local flow. All 96 paired RGBA8 readbacks matched byte for byte. Time and mode variation and nonuniform output were required. This does not claim floating point target identity. 38 desktop shader checks passed. Next repeat the production APK timing and integrated gate.

## 2026-12-04 • Measured GLES candidate

Head 3e3225e3a611e05366bad291121e2cabb5fd1437. Paths docs/devlog/systems.json, docs/nereid/{ocean-lod,HANDOFF}.md and docs/features/nereid-ocean-acceptance.json. Report docs/evidence/nereid-mobile-wave-20261204.{json,log.txt}. CTest 3/3 (renderer contract, ocean mesh, flow map), 38 shader checks and the recorded physical device comparisons passed. The two final Android packages used identical content and Java as the original, matching shader sources were checked against the generated package source. Run two reached 14.9 fps after warmup. Do not claim 30 fps. No schema change. Next verify integrated build, site and Mac quick.

## 2026-12-04 • Integrated visual checks and published measurements

Accepted head 018000ea8b0abf3ac7aeb33e9187388ad1cfb561, main 8714126bc62c3a16ed3b4c3b5c02e572b9255856, identical tree 988c2972ee5d5de55926c7917559b5996301d008. Scope as listed in docs/features/nereid-ocean-acceptance.json plus the evidence and this handoff. Ready and compliance checks passed with zero errors. Mac quick passed 634/640 with six skips and no failures. Explicitly enabled material_technique_frame, model_triplanar_frame, prisma_compositor_metal and lens_metal_frame and all four passed separately. museum_range_assets and quake3_bsp_frame remained skipped.

Pages commit 052a4b763, run 47371245188 succeeded. Live Russian and English roadmap counts 247/41/8. Confirmed the reported 56 to 14 fps change in both, brand guide only in the footer, engine ocean demo description, media and exact hashes for planet-swell, lift-cabin, ui-model-view and museum. The new tests and documentation have no runtime or save compatibility impact. Further GLES experiments remain separate. Next isolate water shading cost on low-end devices.

## 2026-12-04 • GLES integration and live verification

Tested 5eda1b5e85318d79ed2ba45097df7f52790a8a0e. Main squash
28d2c65349432bebd1e2255d58c7cacf077d8899, identical tree
1899a880ba4868b0e2d9c1e05b79deb587106bfa. Paths: engine/render/{Shaders.h,
NereidWaveShaders.h}, tests/render/{nereid_gles_parity.cpp,sun_shadow_slope_glsl_test.cpp},
docs/{devlog/systems.json,nereid/ocean-lod.md,nereid/HANDOFF.md,
features/nereid-ocean-acceptance.json,evidence/nereid-mobile-wave-20261204.*}
and this record. Mac quick 3/3 stages, 634 passed, 6 skipped, 0 failed in
1079.44 s of CTest. Separate material_technique_frame, model_triplanar_frame,
prisma_compositor_metal and lens_metal_frame passed. museum_range_assets and
quake3_bsp_frame stayed skipped. No new packaging or project requirements.

Pages 32b1a39d3 run 47378768013 succeeded. Early request during deployment
still served the old page. Post-deployment RU/EN confirmed 247/41/8, updated
GLES figures, footer-only brandbook, live engine demo hashes and both captures
plus lift, UI model and museum files. Next: continue profiling mobile water
and keep ocean acceptance open. This branch-only note changes no runtime.
