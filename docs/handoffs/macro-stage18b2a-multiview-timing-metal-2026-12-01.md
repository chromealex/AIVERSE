# MACRO Stage 18B2a — Metal multi-view motion and scoped timing

Branch: `feature/macro-microgeometry-20261130`; observed parent: `82804c9c000b12cfee2bdbd5af48ffd37115f382`.
Stage 18B1a user-reported production scene PASS remains historical evidence.

## Delivered
- Separate macro_renderer_multiview_metal test links the actual runtime.
  Extract the passing metric PBR scene construction to a test-only header;
  original 18B1 pixel/depth assertions remain unchanged.
- Three stable PRISMA views share one Renderer3D and eight-slot scratch
  pool, separate output targets, fixed host render order. Three phases:
  MACRO material off, native analytical, automatic local replay.
- Identical 192x192 continuous approach/pan/retreat, 10x zoom.
  Each phase: 24 warmup + 60 measured submissions, three views each
  (252 submissions / 756 requested scoped queries total, 540 measured).
- Actual Metal scoped GPU timing around each rendered view + PRISMA,
  no diagnostic texture/buffer readback or explicit GPU idle wait inside
  the measured sequence. Collect unique completed tags and feed latest
  valid local timing per view into PRISMA's existing governor API.
- Verify bounded complete eligible replay, at most two encoded tiles
  per submission, rotating three-camera roster and at most one job per
  view after discovery. Every view must encode work and observe fresh
  timing; at least 54/60 measured timestamps must be valid for each
  phase/view. Report invalid/missing counts and measured p50/p95/mean/max,
  grant gaps, tiers, scratch reuse and known owner memory peaks.
- Add independent build/CTest stage in Metal focused acceptance.

## Changed paths
- `CMakeLists.txt`
- `tests/render/macro_renderer_metal.cpp`
- `tools/macro/acceptance.py`
- `docs/macro.md`
- `skills/visuals/aiverse-macro/SKILL.md`
- `docs/features/macro-microgeometry.json`
- `tests/render/MacroRendererTestScene.h`
- `tests/render/macro_renderer_multiview_metal.cpp`
- `docs/handoffs/macro-stage18b2a-multiview-timing-metal-2026-12-01.md`

## Targeted Mac run
```sh
cd /Volumes/KINGSTON/AIVERSE-macro-stage18
git pull --ff-only origin feature/macro-microgeometry-20261130
cmake -S . -B /Volumes/KINGSTON/AIVERSE-builds/macro-stage18 -DAIVERSE_MACRO_GPU_TESTS=ON
cmake --build /Volumes/KINGSTON/AIVERSE-builds/macro-stage18 --config Release --parallel 8 --target aiverse_macro_renderer_metal aiverse_macro_renderer_multiview_metal
ctest --test-dir /Volumes/KINGSTON/AIVERSE-builds/macro-stage18 -C Release -R '^macro_renderer_(multiview_)?metal$' -V --output-on-failure --no-tests=error
```

## Verification and limitations
New source and build integration authored; native compilation, execution,
visual inspection and catalog check NOT RUN in this continuation.
Thresholds and dimensions are initial fixture design choices, not
calibrated performance targets. Actual timing scopes must be supported
and valid; no fake CPU/FPS or whole-frame measurements. This test
does not measure isolated MACRO GPU time, exact physical VRAM, or
guarantee equal GPU time. Measured phases run sequentially after
warmup; compare like trajectories, account for thermal/cache effects.
Only direct rigid LOD0 granular material, no new tier transitions,
normal-derived relief, STRATA, ICB, Vulkan, camera-cut/resize or visual
quality claim. Stage 18B2b adds remaining material/LOD coverage;
release_ready=false, no main merge or terrain changes.
