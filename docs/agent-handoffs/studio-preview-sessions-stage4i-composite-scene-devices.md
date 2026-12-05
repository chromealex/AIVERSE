# Stage 4i — composite Scene device routing

Implementation 83aed5bf52a8a360c3eb1e550efabdd08400dbe8; branch feature/studio-preview-sessions.

HTML5 Scene forwards up to two touch contacts and one focused standard browser controller via cameraDevice RPC. Touch is navigation-only, native InputFlow determines gestures, and authored capture suppresses navigation. Controller index changes and focus loss cancel acquisition. Input panel now describes shared Scene/preview pad settings. Fixed forward declaration of shared physical sample parser. No direct browser gesture math.

Verification: git ls-remote in build container failed DNS (exit 128). Native C++/TS/WebView/GPU tests NOT RUN. Native non-composite pad backend and native touchscreen routing remain outstanding; browser Gamepad API availability unverified. No main merge.
