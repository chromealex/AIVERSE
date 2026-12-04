# MARKUP Stage 2A — standalone Debug native client

Branch: feature/aiverse-markup. Previous stage HEAD 10b390ceae6cc9765d0579f2eca995a788901f42.
Implementation: a19aac1dc538c28da2029619f54b655cf32bbada, 6ee8255e525b0c120b2999ee20dc69caf81f8fc0, 5f4485d0405ca13933dd4409b5e821f418cf7362, 8d8ee863c8a288592c6b1cbcb2e95c05ccce7ef8, b4dea235201fbb06eca0205666db1cbd48880abc, 08eb9310c5d4bb563daaec05301028ee0f504780.
Manifest a7aee58933345176df3d2f15e7de558a8329fe4e; docs 1123bf891ebcd8cdad3d490b0fee816d41ca2eed.

User clarified that MARKUP must work in the packaged standalone Debug build, not only Studio. Prioritized regular standalone client instead of Studio bridge. Added apps/client/MarkupDebugHost.h and Debug callbacks in apps/client/main.cpp. Shared authority hooks delegate to GameClient host pause; F9 and a touch overlay activation, real tagged GPU frame readback, frozen screenshot texture, ImGui drawing controls and comment, portable text copy request. Capture timeout/failed result cancels; no game loop while drawing, previously paused game remains paused on exit. Texture retirement uses pre-render waitForResourceIdle, fail closed. No upload or agent dispatch. Debug compile guard is absence of NDEBUG, expected in existing packager --config Debug; packaging itself unmodified.

Tests: NOT RUN. Repository changes were made through GitHub contents API. Local checkout unavailable (network DNS blocked), no native compile, package, CTest, real screenshots or mobile/macOS verification. The existing session fixture remains unregistered in CTest. No PASS or release readiness asserted.

Known limits: regular standalone client only; actor, voxel, scene-only and Studio adapters not connected. Screen capture arbitration with other native capture owners is not generalized; screenshot harness env activation is excluded. Device backend orientation, actual tagged serial and resource retirement must be verified. No native image clipboard, PNG attachment or ECS/camera/scene provenance yet; actual external clipboard write not confirmed, especially process-local Linux fallback. Touch toolbar layout and keyboard focus need device acceptance. Release exclusion requires artifact inspection. No changed main, no publication.

Next: implement annotated image export and platform clipboard handoff, add thin adapters for other standalone hosts using same authority interface, register CTest, verify packaged Debug on desktop and Android and inspect Release. Read full relevant contracts and coordinate shared paths. Record real captures and evidence before marking roadmap done.
