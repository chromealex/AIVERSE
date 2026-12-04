# Stage 5f — native touch adapters

Implementation ec4035e602b7c11e5511910f0e84c0335600dc3b; branch feature/studio-preview-sessions.

Windows WM_POINTER and GTK GDK_TOUCH contact adapters now route navigation-only contacts into the shared Scene touch InputFlow context. Synthetic touchscreen mouse promotion is blocked; native focus/capture cancellation clears contact state. AppKit trackpad magnification uses its own physical gesture action. Existing authored gestures retain priority. Composite and native use the same host touch gate. Added regression source for magnification sign and contact exclusivity.

Verification: source inspected; actual build container git ls-remote failed DNS. Native Windows/GTK/macOS compilation and device tests NOT RUN. Remaining: native preview pad fallback, full tests and GPU acceptance. No main merge.
