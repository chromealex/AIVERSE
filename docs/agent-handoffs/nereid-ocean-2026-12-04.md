# NEREID ocean visual acceptance • 2026-12-04

Head 5646c60b28d9b8e82d20d0404b6e980748385f52 updates docs/devlog/systems.json and docs/nereid/{HANDOFF,ocean-lod}.md. The preceding Studio and renderbench tests are unchanged. Replaced the manifest reference to stale evidence with docs/evidence/nereid-ocean-devices-20261204.{json,log.txt} in docs/features/nereid-ocean-acceptance.json.

A direct repeat on the committed tree passed mesh CTest, seven GPU checks and 520 rows in the real Studio viewport. The APKs had identical Java and native code. Both Android scenes ran to the 20-second display before capture. Rechecked the source map difference, executable hashes and four GLES windows per scene. Ocean drawing is verified but measured only 13.9–14.0 fps after warmup. No claim of acceptable mobile speed. Removed the temporary test app and confirmed the launch argument had been restored. No runtime or compatibility changes.

Next run the exact integrated Mac gate. Profile scene capture and water shading separately before changing either. Keep the roadmap in progress.

## 2026-12-04 • Registered acceptance evidence

Head c27f2414f2206fe455b589dac12f4e9b7b7bb31c. The initial readiness check required an explicit roadmap link and dependency entry. Updated docs/agents/feature-policy.json, docs/devlog/systems.json and docs/features/nereid-ocean-acceptance.json. The earlier evidence became stale on these changes. Repeated the APK and map comparison, mesh CTest, seven native GPU checks and paired Studio captures on this head. Passed, 520 rows with zero land delta. See docs/evidence/nereid-ocean-final-20261204.{json,log.txt}. No runtime or content change. Next run compliance and the merged-tree Mac suite. Mobile performance remains open.

## 2026-12-04 • Integrated visual checks and published measurements

Accepted head 018000ea8b0abf3ac7aeb33e9187388ad1cfb561, main 8714126bc62c3a16ed3b4c3b5c02e572b9255856, identical tree 988c2972ee5d5de55926c7917559b5996301d008. Scope as listed in docs/features/nereid-ocean-acceptance.json plus the evidence and this handoff. Ready and compliance checks passed with zero errors. Mac quick passed 634/640 with six skips and no failures. Explicitly enabled material_technique_frame, model_triplanar_frame, prisma_compositor_metal and lens_metal_frame and all four passed separately. museum_range_assets and quake3_bsp_frame remained skipped.

Pages commit 052a4b763, run 47371245188 succeeded. Live Russian and English roadmap counts 247/41/8. Confirmed the reported 56 to 14 fps change in both, brand guide only in the footer, engine ocean demo description, media and exact hashes for planet-swell, lift-cabin, ui-model-view and museum. The new tests and documentation have no runtime or save compatibility impact. Further GLES experiments remain separate. Next isolate water shading cost on low-end devices.
