# Agent Bridge Stage 3 — all packaged platforms

User explicitly requires every platform, not Android-only. Branch feature/aiverse-agent-bridge. Base d158ecc76d589be1232682e8dd0ea0a84b2a1f3b. No main merge.

Transport: bc745b82edbe7a4d914fc6c582b381af318080b8 (libcurl), 2d26606e03beb6652421d8d2259969edd1fa5f93 (WinHTTP), 3d3cb88285767779962c803ab39d2b47e09e6e48 (Apple NSURLSession), dd7f12a8de797c79fea27bb3a384d7432d4bde37 (Web streaming Fetch), 0fbfec7b4adab02923a92f99d134cd7390b3688f (shared contract). Existing Android constrained transport retained.
Client/panel 2ea54b327a82911ad9efeaf763f3e44ce4d2d9e9, b2c43512a078d28dd79b52cabba84970c69ddc75; packaging a376aea5192fc3ba95cf03e18363c00e6e17936c, 7e7f869154d40b50cec664aa077c61c83fc755d8, f0ea7900f90af5ae52aa505f0d067cf771e3bdb8.
CORS 55407f6e72bf68ef27e8ed88fb9c2a7c9d06d88d; fixtures 5bb7ce16741bb8d2335b7e826ba404e4a6fa9bac, c8d6dd49bf3e549caae7a47b5635c24572468259; manifest a0b3d49ede282fac91364a4205d75fc963e57fbe, docs d04840f72e0fad391f4c847d730cd60ed829c8c0.

Changed: engine/pack/http/{HttpRequest.h,HttpCurl.cpp,HttpWin.cpp,HttpApple.mm,HttpWeb.cpp}, engine/agent_bridge/DeviceClient.h, apps/client/MarkupDebugHost.h, tools/aiversebuild/main.cpp, CMakeLists.txt, tools/agent_bridge/device_http.py, tests/agent_bridge/test_device_http.py, tests/remote_tests.cpp, docs/{agent-bridge.md,features/aiverse-agent-bridge.json}.

Implemented source: same opt-in Debug DeviceClient and MARKUP panel on macOS, iOS, Windows, Linux, Android, Web. Existing Android HttpURLConnection plus new constrained Apple, Windows, Linux and browser HTTPS request paths. No redirects, bounded reply body, native/browser owner callback semantics, Web exact HTTPS origin allowlist and preflight. Existing transport remains default when constraints not requested. No credentials in build flags. All packager targets forward configured build/project/origin and clear cached values when omitted. Windows source export honors selected build config. Native and browser pairing/feedback/poll/download remain same protocol. Download is quarantine only, not application or signed verifier. CORS is not authentication.

Limits: regular standalone game host only; actor/voxel/scene and Studio adapters pending. Actual capture capabilities and resource patch support are independent. Web requires browser streaming Fetch, secure origins and a configured TLS gateway forwarding OPTIONS. Linux requires available libcurl. No server deployed, no OAuth or chat wakeup. Release exclusions via compile guards are unverified in packaged binaries.

Tests NOT RUN. Attempted git ls-remote in isolated container on current branch: Could not resolve host github.com (128). Source changes committed through GitHub connector. Native HTTP test extended for redirect/response limit; Python loopback fixture extends CORS. No compiler, CTest, browser, native device, TLS, APK or Release inspection. No readiness claim.

Next: validate all six target builds and real end-to-end sessions, including Web gateway, then use common host adapter in remaining game hosts/Studio and connect actual reversible LivePatch resource owners, signed authentication, local accept/rollback, receipt. Keep all-platform requirement in each stage; never limit common semantics to Android.
