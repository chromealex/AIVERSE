# AIVERSE ENGINE startup • build

Implementation f17ea0f21f3cfbf5797c7609d224ebad9c499ca3 on feature/aiv20261203_engine_splash. Planning ca0868b9ed71a0203f08fa19199806ca6da3d7ae. Shared engine/splash, engine/assets/branding/splash_engine.png, tools/branding, platform/web/shell.html, tests/splash and demos/engine-splash. One texture, animated UV quads, no changes to authored data. Horizontal reveals replace the film's diagonal wipe. The DOM shell hands elapsed time to WebAssembly.

Mac Metal: six actual frames (0.12, 0.85, 1.68, 2.24, 3.00 and 4.15 s). First capture attempt retained only the last frame, then waited for each readback. See docs/devlog/media/2026-12-03-build-engine-splash. Focused CTest passed 3/3 (splash_choice, splash_boot_steps, branding_loader). Emscripten compiled SplashScreen and ran choice under Node. Chrome 960×540 and 390×844 cold/repeat, replay and seek passed with nonempty canvases. Tested browser shell separately. No native Windows, Android, Linux or iOS run. No installed release changes.

Docs in docs/{ru/,}game-format.md and docs/devlog. Site validation initially rejected the missing roadmap date for engine-release-320. Added its main commit date, 2026-12-03. Site check now passes 111 entries. Next record clean-tree evidence, validate pins and run macOS quick on the squash tree.
