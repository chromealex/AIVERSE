# Web map readiness

Base d3674b359f. Reuse existing map loading, shader readiness and progress smoothing. Avoid repeated view footprint calculations and stop waiting for progress easing after web resources finish. Verify map progress timing on CPU and compile the client.

c98a1cc85551b1baa041b60734763f0a02fd5423 — docs/features/web-map-ready.json and docs/devlog/systems.json. Feed generation and staged privacy check passed. Next remove the progress tail and test under frame budgets.

f9001a74b15a94565873498ad3c0dca69583fb86 — apps/client/ClientLoading.cpp, engine/splash/SplashScreen.h, tests/splash/boot_steps.cpp. Staged checks passed. Next run splash tests and build client, verify release timings separately.
