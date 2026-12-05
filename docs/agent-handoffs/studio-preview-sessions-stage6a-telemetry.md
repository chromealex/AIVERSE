# Stage 6a — client-observed Preview telemetry

2026-12-05; branch feature/studio-preview-sessions; parent 09530998bae9f13bd193a43011bdd565c953c857.

## Changes
- apps/studio-web/src/nativePreviewTelemetry.ts: bounded per-session counters and trailing 5-second rate/latency window, estimated PNG bytes without image decode.
- apps/studio-web/src/components/NativePreviewViewport.tsx and CSS: collect from actual submit/poll lifecycle and show collapsible statistics; no extra RPC or owner/scheduler changes.
- apps/studio-web/tests/nativePreviewTelemetry.test.mjs and package.json: regression tests included in test:scene.
- Architecture and feature manifest updated.

## Actual verification
- Container node v22.16.0; TypeScript 5.8.3. Direct git ls-remote exit 128 (DNS).
- Executed node --experimental-strip-types --test tests/nativePreviewTelemetry.test.mjs on local candidate: 5/5 PASS.
- Executed tsc --strict --noUnusedLocals --noUnusedParameters --target ES2022 --module ESNext --noEmit src/nativePreviewTelemetry.ts: PASS.
- Local candidate git hash-object: helper 1fa16a0b0f5338a4336ae8d4ec1440706fe6241c; fixture c991c9701d93570065208352aace74161a819188. Commit blob verification follows.
- Full React/Vite, native Studio, actual frame telemetry, Hospital HTML consumer and GPU performance NOT RUN. The Studio workflow was previously confirmed manually disabled.

## Limitations and next
Delivery latency includes RPC, poll cadence and renderer wait; not GPU-only or presentation timing. PNG bytes exclude base64 and JSON overhead, and local pending flag is not total queue depth. Fixed window bounded at 256 samples; zero idle rates are expected. Current session only, no disk persistence. Next extend telemetry to Hospital or add camera bookmarks; hardware acceptance remains pending. No main merge or SDK pin.
