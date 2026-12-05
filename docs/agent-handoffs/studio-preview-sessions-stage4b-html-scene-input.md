# Stage 4b — main Scene HTML5 camera routing

Implementation 322b280a9bc10944188033ca7a171e4252586941; branch feature/studio-preview-sessions.

HTML5 ViewportPlaceholder forwards physical pointer/modifier, wheel and keyboard snapshots via studio.viewportInput kind=cameraPhysical. StudioSceneNavigationInput resolves Pan/Orbit/Look/Zoom, Fly, Focus/FrameAll/Reset and fly speed. Native camera math remains unchanged. DOM still arbitrates authored handles, selection, area/road picks and tool shortcuts; existing programmatic camera calls remain compatible. Pure legacy sceneCamera.ts helpers retained for tests, not active navigation.

Regression source covers speed and wheel arbitration. Native/TypeScript/GPU checks NOT RUN; git ls-remote in build container failed DNS (exit 128). Next harden focus/capture cancellation and validate native/HTML parity, then extend profiles and migrate remaining authored input. No main merge or release.
