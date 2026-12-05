# a05s-30fps — initial handoff (stage 0: acceptance criteria and baseline, no engine change yet)

Owner: render (roadmap item `a05s-30fps` in docs/devlog/systems.json, added by MAIN).
Branch: feature/a05s-30fps-dec05 (worktree from origin/main, merged up to f723e550b, which contains the
#312 QualityGovernor absolute 30 fps bound and material step).

## Goal
Owner rule 2026-12-05: every game/scene holds at least 30 fps on the Galaxy A05s (SM-A057F, Adreno 610,
GLES 3.2 and Vulkan, 2400x1080; weak-GPU tier renders 1200x540).

## Acceptance definition ("fps30", applied by the private Mac acceptance scripts 03/04/05/08)
- Warm-up: PerfLog windows that start before the first map frame + 5 s are excluded (the first 5 s keep the
  separate ST-5 first-frame rule). Without a first-map-frame line the first window is excluded.
- The rest is cut into consecutive chunks of >= 5 s. PASS needs >= 10 s measured, mean >= 30 fps, EVERY 5 s
  chunk >= 30 fps (the sustained minimum) and worst-window p99 frame time <= 100 ms (1 % low).
- Gated: STRATA castle and skirmish rows on GLES and Vulkan (03), NEREID dry and wet maps on GLES and Vulkan
  (04), STRATA "on" GLES x3 and Vulkan (05), android-bench vsync_default GLES and Vulkan (08).
  Reported only: tracing runs, `AIVERSE_STRATA=off`, governor-off uncapped bench rows, LOD experiments.

## Device numbers measured so far (main 43fb670dd APK, GLES, 1200x540, 5 s windows)
- NEREID wet map (6 km ring ocean): windows 10.2, 18.5, 18.2, 18.1, 18.1, 18.0, 18.2, 18.1 fps
  (excluded warm-up launch of 04; steady 18.1 fps). Below 30: needs ~1.7x.
- NEREID dry map: 56.4, then 59.8-59.9 fps (vsync cap); fps30 PASS (mean 59.8, worst 5 s 59.8, p99 21.1 ms).
- Not yet measured on this APK: wet on Vulkan, the ocean bisect (09: render scale, NEREID LOD/capture
  switches, shadows/postfx/lights off, trace), STRATA (03/05), android-bench (08).
- The 06-nereid-gles-parity synthetic profile (Adreno 610, sync wall time, not FPS): the production water
  fragment path alone costs ~33 ms at full 1200x540 coverage (mode 0), ~38-43 ms with optics (mode 1),
  against ~5 ms for a constant-colour fill; i.e. the water shader alone is about one 30 fps frame budget.

## Plan (pending the 09 bisect numbers; nothing implemented yet)
Per the #312 owner: further headroom is added as steps of render::QualityGovernor (no second controller):
1. a water step on weak GLES GPUs: the existing NEREID mobile wave/optics LOD programs and the
   NereidWaterGovernor budget tiers, promoted for Adreno 610 only with the device A/B numbers;
2. a resolution step (window buffer scale below the weak-GPU 540 lines) if the bisect shows the frame is
   fill-bound;
3. then a cheaper near-water mobile shading path if 1-2 do not reach 30 fps.

Tests: NOT RUN (no code change). Next: read 09-ocean-bisect, implement the governor steps, build the branch
APK with the scripts' branch mode (ACCEPT_REF) and rerun 04/09.
