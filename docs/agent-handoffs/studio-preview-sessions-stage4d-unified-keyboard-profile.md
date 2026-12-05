# Stage 4d — unified Scene and Preview keyboard profile

Implementation 469f10745a1b6a71034ceccfba559d6dcaccbc55; branch feature/studio-preview-sessions.

The existing canonical local InputFlow profile now supplies the same seven navigation keys to Scene and independent native preview sessions, without changing file/schema or the SDK API. Scene binds its own context with stable IDs 101–107 and 108 (Shift+Focus), retaining RMB gating, arrow/Home behavior and independent state. Native macOS/Windows forward all A–Z letters. Trusted studio.sceneInput.get reports effective process bindings; HTML5 uses them for capture and hints. InputPanel now describes shared camera controls, restart Studio for Scene and reopen previews for changes. Focus has priority over overlapping unmodified tool shortcuts; no runtime rebind of active gestures. Hospital requires no source change, gameplay profiles unaffected.

Regression source covers remapped fly and Focus/FrameAll, context isolation, RMB gating, invalid duplicates and reset. Exact committed source inspected; git ls-remote in build container failed DNS (exit 128). Native C++/TS/WebView/GPU tests NOT RUN. Next: shared mouse/gamepad binding policy, native gamepad routing, main Scene touch/pad, authored tools and real acceptance. No main merge, engine pin or release claim.
