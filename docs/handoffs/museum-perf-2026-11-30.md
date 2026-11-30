# Museum walk performance and startup (branch museum/perf, 2026-11-30)

Owner: perf agent. Base: origin/museum/integration fd99be810 + origin/museum/shine, then origin/museum/splash
(loading screen) and origin/main aace64723 merged in. Mac build/run queue (KINGSTON), Apple M3 Ultra, Metal, 1920x1080.

## Stage 1 — instrumentation, Luma CPU/GPU serialisation, startup breakdown

### Code (all shared engine / renderbench host code, opt-in diagnostics)
- `gfx::Device::enableGpuPassTimeline / setGpuPassLabel / takeGpuPassTimeline` (engine/gfx/Gfx.h), Metal
  implementation in engine/gfx/metal/GfxMetal.mm: stage-boundary timestamps on every render / compute encoder,
  one pooled counter sample buffer per frame, labels from the frame section current at encoder start.
  Note: sampling serialises encoders noticeably (walk p50 30 ms with it vs 24 ms without) — diagnostic only.
- `Renderer3D::section(name)` (Renderer3D.h/.cpp): CPU ms per frame section + the GPU label; a frame over
  `AIVERSE_RENDER_SLOW_MS` (100) prints `[render] slow frame: ...` with the section breakdown.
- PRISMA (Prisma.cpp, PrismaScreenLighting.cpp) and Luma (LumaWeavePostProcess.h) set GPU labels per effect.
- renderbench: `AIVERSE_GPU_PASSES=1` (apps/renderbench/GpuPassStats.h: per-label GPU share, overlapping
  encoders share each interval), `AIVERSE_FRAME_TRACE=<file>` (JSON lines per frame: interval, body, scopes,
  camera pose, device serial + GPU lines), `scene.submit/*` sub-scopes, `[init] step ... wall` and
  `[startup] first interactive walk frame at +T s` (process start = static init), report keys
  `firstInteractiveSeconds`, `initSteps[].wallSeconds`, `pipelineBuild`, `vividPrepareMs`, `gpuPasses`.

### Fixes
- **Luma moving lights serialised CPU and GPU every frame**: `LumaHost::update` waited for the GPU
  (`waitForSubmittedGpuWork`) whenever the previous Luma dispatch was pending, i.e. every frame the corridor
  lights were published. `LumaWeaveScreenMetal::poll` now treats a dispatch of an earlier, submitted frame
  as confirmed on Metal (one queue, tracked hazards, retained resources: later commands run after it).
  `AIVERSE_LUMA_QUEUE_ORDERED=0` restores the wait. Vulkan keeps the fence path.
- VIVID: MetaHuman packages load in parallel workers; a walk no longer blocks its first frame on them
  (the loading screen waits via `vivid.ready()`); per-package timing lines.
- glTF: embedded images (MetaHuman .glb) decode in parallel (ModelGltf.cpp `decodeEmbeddedParallel`).
- Automatic light cache: `<scene>/.cache/lightgrid-<key>.avgic` (key: lightCacheKey + name/size/sampled
  content of the scene geometry files); a hit skips the static point-shadow / bounce bake.
- Metal runtime pipeline cache (MetalShaderAssets.h): per-device binary archive in ~/Library/Caches/AIVERSE/metal.
  **Serialization fails on the queue Mac** (`Failed to generate machO ... cannot write ... MTLCompilerService`),
  so it currently gives nothing; kept (harmless) while the package-time path below is verified.

### Evidence (Mac queue job perf-2, tested SHA 1208e3fd6, logs /Volumes/KINGSTON/aiverse-buildq/out/perf)
Walk autopilot, sweep 3, 5743 frames, no GPU timeline:

| run | p50 | p95 | p99 | max | scene.submit mean | movingLights mean |
|---|---|---|---|---|---|---|
| integ baseline (fd99be810, user log) | 18.4 | 34.1 | 44.8 | 118 | 5.8 | (inside) |
| perf, Luma wait restored (`AIVERSE_LUMA_QUEUE_ORDERED=0`) | 29.6 | 66.9 | 76.1 | 424 | 9.09 | 6.65 |
| perf (queue-ordered Luma) | 23.8 | 61.0 | 71.6 | 236 | 2.83 | 0.25 |

The A/B isolates the Luma wait (-6.4 ms CPU per frame, p50 -5.8 ms). The branch as a whole is slower than
the integ baseline because it includes museum/shine's shading (forward SSR replay + surface G-buffer,
probes); GPU share per pass is measured in stage 2.

Startup (loading screen, autopilot), perf-2 launch-1 / launch-2:
- step 0 scene 2.3 s, 1 exhibits 0.4 s, 2 shadows 3.6 s (0 with the light cache), 3 lighting 0.8 s,
  4 light grid 0.7 / 0.35 s, 5 halls 0.5 s, 6 textures 0.5 s, **7 shaders 26 s**; first interactive 35.3 s / 31.5 s.
- `[render] slow frame` lines show the cause: model programs compiled **synchronously** on first use in pass
  variants the warm-up never compiled (Luma material / surface receivers, surface G-buffer MRT, SSR capture
  replay, reflection-probe permutation after the probe bake): single frames of 8-37 s.
- Later runs on the same machine reached the first frame at 6.1 s (OS Metal compiler cache warm).

## Next
Stage 2 (in progress): warm-up of all pass variants (`Renderer3D::PipelineWarmVariants`, VIVID humans warmed
before publish), package-time Metal libraries (`tools/renderbench/museum_metal.py`), cold-launch measurement
with `AIVERSE_METAL_SOURCE_SALT`, GPU share per pass.
