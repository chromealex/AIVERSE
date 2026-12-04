# Stage 3v — effective preview bindings

Engine implementation 018151e5dacb3f886cce9279c0189f0a10c6ad64; branch feature/studio-preview-sessions; profile stage d6afdb989f000880abc7e361543f4c93d4f58ca4. Hospital implementation 74123cad6c37e4fd53b28cc493d2369b6b557f53 and handoff b5c41293cf632ecd00cc0f48c147d5c1900dbfb1.

Native WebView open response exposes its effective seven binding labels/keys; Studio React and Hospital display the session's actual settings, including Focus. Programmatic camera APIs and restricted permissions unchanged; no SDK profile mutation RPC. Existing sessions keep old bindings until reopen. No project data or dependency changes.

Verification: Hospital inline JS syntax parsed without execution. Native/TS/package staging/WebView/GPU tests NOT RUN; git ls-remote in container failed DNS. Next: touch/pinch and gamepad physical adapters, profile expansion, then main Scene InputFlow migration and full native acceptance. No main merge or release.
