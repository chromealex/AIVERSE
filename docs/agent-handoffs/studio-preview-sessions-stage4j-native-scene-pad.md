# Stage 4j — native Scene gamepad ownership

Implementation f30f390f0e581439185160a13728ab0e4a64e690; branch feature/studio-preview-sessions; Stage 4h shared physical adapter 686588dca7ba28c8ef3fe7aa4fb2d445f33838c0; Stage 4i composite adapter 83aed5bf52a8a360c3eb1e550efabdd08400dbe8.

Non-composite Scene uses existing native Gamepad backend and the same InputFlow device mappings, guarded by native focus (macOS, Windows, GTK), visibility and authored capture. Game host existence retains exclusive native polling ownership; composite does not run this poll. Device/index/focus/project changes reset neutral acquisition. Native GamepadState normalization regression added. No SDK source changes needed.

Verification: actual git ls-remote in build container failed DNS (exit 128). Native compile, C++ regressions, TypeScript, actual devices/WebView/GPU NOT RUN. Native touchscreen adapters, preview native pad fallback, main Scene authored tool actions and acceptance remain. No main merge or release.
