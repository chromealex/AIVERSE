# NEREID ocean visual acceptance • 2026-12-04

Head 5646c60b28d9b8e82d20d0404b6e980748385f52 updates docs/devlog/systems.json and docs/nereid/{HANDOFF,ocean-lod}.md. The preceding Studio and renderbench tests are unchanged. Replaced the manifest reference to stale evidence with docs/evidence/nereid-ocean-devices-20261204.{json,log.txt} in docs/features/nereid-ocean-acceptance.json.

A direct repeat on the committed tree passed mesh CTest, seven GPU checks and 520 rows in the real Studio viewport. The APKs had identical Java and native code. Both Android scenes ran to the 20-second display before capture. Rechecked the source map difference, executable hashes and four GLES windows per scene. Ocean drawing is verified but measured only 13.9–14.0 fps after warmup. No claim of acceptable mobile speed. Removed the temporary test app and confirmed the launch argument had been restored. No runtime or compatibility changes.

Next run the exact integrated Mac gate. Profile scene capture and water shading separately before changing either. Keep the roadmap in progress.
