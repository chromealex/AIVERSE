# Stage 5h — native device integration

Implementation f7414e2f67f1279bf60f75c3a55d333e590539b2; branch feature/studio-preview-sessions; touch adapters ec4035e602b7c11e5511910f0e84c0335600dc3b; preview fallback 1c903863d8d0551f42b51ae146f4bd75b835a1f3. Hospital implementation 1c3eb81128c4db894d5e6e3f18aca9f735c68f66; handoff 6d14d35404092431b0fc1ebd3baf0d1b8d45f763.

Native Windows/GTK contact and macOS trackpad magnification adapters, focused native pad fallback for both independent preview consumers, native acquisition reset at source/controller transitions, full batch validation before polling. Device sampling is throttled and disabled while a Game host owns polling. No SDK raw device data or authority change.

Verification: Hospital inline JavaScript parsed without execution. Actual container git ls-remote failed DNS (exit 128). Native C++/TS/package staging, real touch/gamepad/Undo/WebView and GPU acceptance NOT RUN. No main merge or SDK pin. Next: focused native test targets, native Studio and web UI builds, hardware capture, then merged-tree Mac quick gate.
