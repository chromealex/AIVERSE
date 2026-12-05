# Stage 3p — shared Web preview input migration

Implementation 00c8a747f27cf449b9406cb76ca99ea24d1026e5; branch feature/studio-preview-sessions.

NativePreviewViewport.tsx now captures physical button/key snapshots, relative pointer/wheel samples and bounded held-key ticks; native InputFlow resolves actions. Drains bounded batches after prior GPU frame retirement and before next submission. Programmatic camera update retained; local picking gesture and focus bounds remain separate. Focus/capture loss discards unsent samples and queues cancellation; session cleanup drops input. No alternative movement math called from the component. Legacy math helpers retained temporarily for existing unit contracts; audit other callers before removing. Native compile, TypeScript build and real WebView/GPU tests NOT RUN (connector-only). Next migrate Hospital preview and verify combined acceptance; no release or main merge.
