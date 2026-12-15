# A05s 30 FPS · stage 5 · 5.0 in progress

## 2026-12-16 · plan

Branch feature/a05s-30fps-dec05 at 554b6c6797b294ca211c837e7b433fb78a55e4bd.
Merge 93d765e97519799bcbf91e72ce12e367ab13b4e0 matched main 5e16bb0805.
Stage 4 already landed there. No change to the runtime behavior of the renderer. The arm64 GLES-only
strict syntax check exposed an unused Vulkan helper. Match its declaration
to the existing call-site guard and rerun both NDK configurations.
Recheck the installed test scenes on both APIs, retaining only numeric
PerfLog data after two warmup windows. No log clearing, capture, installation,
unlocking or changes to rendering defaults. Register a repeatable, test-only
device driver and distinguish installed APK measurements from the current
source revision. Existing checks and historical rule in a05s-30fps-initial.md.
Tests NOT RUN for this stage. See docs/features/a05s-30fps.json for paths.
