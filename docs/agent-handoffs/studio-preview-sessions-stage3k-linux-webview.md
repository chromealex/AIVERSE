# Studio independent preview — Stage 3k Linux dedicated package window

Base f9f52db0, feature/studio-preview-sessions.

- Added GTK/WebKitGTK dedicated window using a separate ephemeral WebContext, isolated user content manager, one in-memory URI, restrictive CSP, denied navigation after initial load, popup/permission/download denial, no shell asset scheme or broadcast registration. Reserve and authorize before script bridge admission; main-frame bootstrap closure carries a random transport key. Native grant, not JS metadata, remains authoritative. Dedicated direct reply route reuses the same host dispatcher as macOS.
- Disconnect signal/channel first on close, termination, project switch and shutdown; native owner retirement follows. Shared ownership keeps a Linux window object alive during a reentrant close from host dispatch. Mac and Linux share package document/CSP, immutable advisory grant data and manual fixture body. Main shell and regular dock windows unchanged.
- Launch with AIVERSE_STUDIO_PREVIEW_PACKAGE_FIXTURE_MAP pointing at an existing approved saved map. Actual native renderer supplies PNG; shell-denial button checks the restricted RPC route. External installed package loader not connected. Windows still has no dedicated package window.
- Native build, WebKitGTK runtime, actual Vulkan/Metal preview and isolation smoke NOT RUN. CSP and application routing are not an OS security sandbox. No package runtime certification, Hospital pin change or main merge. Next: Windows WebView2 adapter, compatible installed loader integration and acceptance.
