# Stage 5x — independent native preview quality controls

2026-12-05; branch `feature/studio-preview-sessions`; parent `5fd15cd051fe48c4f8c79a6722c1b5084e5d7a7f`. User requested feature development rather than additional QA-only stages.

## Changes
- `apps/studio-web/src/nativePreviewQuality.ts`: three bounded quality policies, aspect-preserving render extent, periodic idle refresh decision.
- `apps/studio-web/src/components/NativePreviewViewport.tsx` and CSS: independent quality selector, Live refresh checkbox, actual delivered frame resolution, raw ResizeObserver dimensions, unchanged native session retirement/pick flow.
- `apps/studio-web/tests/nativePreviewQuality.test.mjs`, `apps/studio-web/package.json`: policy regression included in test:scene/test:web.
- Architecture and feature manifest updated.

## Verification
- Actual isolated Node 22.16.0 `node --experimental-strip-types --test tests/nativePreviewQuality.test.mjs`: 3/3 PASS.
- Actual `tsc --strict --noEmit --target ES2022 --module ESNext src/nativePreviewQuality.ts`: PASS.
- Actual candidate git hash-object: quality helper 63f57d634b10f34baf71180eaa1f27d62677af76; tests e7a1c42ee017ea05fb20a796d0309a9d42543a5d. Commit blob verification follows.
- Full React/Vite, native Studio, real GPU, package consumer and latency/performance acceptance NOT RUN. Studio-specific workflow was previously confirmed manually disabled.

## Limitations and next features
This changes the shared trusted React viewport only. No Hospital package HTML change, no persistence, no guaranteed FPS improvement. Quality limits chosen for predictable bounded workload; even Live refresh off still polls for native invalidation and processes input. Next extend the same per-view policy to the separate installed SDK consumer and add session-scoped delivery telemetry or camera bookmarks, then integrated hardware acceptance. No main merge.
