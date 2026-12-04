# Stage 4g — unified device profile consumers

Engine implementation a46b01d959a02158ab3bfadbc39a1791b7627f73; branch feature/studio-preview-sessions; profile b7aaa63c18f52fb7a73ed644fbc71e4691c928f7; settings e1a2d42780452a614a611be2260786965542684f. Hospital ba335a65a0b23258955070aa9dea411e8da28320, handoff 6d8f44ec92cf5d3e316152c7f9aeecde1d9f1c42.

Shared local canonical InputFlow profile supports right/middle mouse swap for main Scene and preview, compatible stick and trigger pairs plus distinct pad Up/Down/Focus buttons in preview. Both consumers display effective session metadata. Physical primary selection and Shift+RMB context menu remain fixed. Old keyboard-only profiles and saves remain compatible. Native macOS/Windows/Linux key masks reflect actual physical mouse buttons. No project edits or SDK compatibility pin.

Verification: Hospital inline JavaScript parsed without execution; actual git ls-remote failed DNS (exit 128). Native C++/TS/package staging/WebView/GPU tests NOT RUN. Main Scene gamepad/touch routing, native pad fallback, full authored input migration and real acceptance remain pending. No main merge or release.
