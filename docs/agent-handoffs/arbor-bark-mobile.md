# iPhone bark specimen delivery

Base a48157fdc. Use authored local mesh chains, shared Renderer3D distance selection, independent shadow LOD and MACRO material tiers. Compare original and optimized scene on the same camera track with several specimens. Physical iPhone 15 Pro paired. Measurements pending.

Implementation stage b69321fa1c53b65e3793efc2cd9e04c69251a2cb. Renderer3DModels.cpp applies a shared rigid LOD0 triangle allowance, a section bounds distance band, native dither transitions and independent shadow cuts. The specimen cook and iOS host live under tools/renderbench. The early density-thinning variant measured 8.77/12.44 ms GPU median/P95 on a physical iPhone 15 Pro over 120 flight samples, but visibly lost moss coverage in both paired cameras. Superseded that variant with closed shoot axes and reduced folded blades at all original insertions. Final acceptance must use a fresh matched pair, captures and a passing verifier on the landed combination. The early timings do not certify the revised implementation.

Stage 25fd1dc31bdd3f850d32361cc2461521e2f9ef54 includes the published sample updates at 18fa566df. The LOD0 check compared all triangle attributes and winding for both plants and verified strictly decreasing triangle counts per section. The revised 2048-square gallery maps exceeded the granular height resource limit. Stage 71cf51453 binds matched, filtered 512-square normal and height maps to the two MACRO-enabled comparison variants. The untouched original remains a third tour control. Re-run the tier, geometry and route assertions on both devices.

## PR 276 device delivery

Implementation b69321fa1. The published botanical gallery and Vulkan portability changes are included through 18fa566df. The conifer integration at a8ae4b9a1 is also present. The tested tree is b409e0f3e163d58e010311798b5947cc5bdd831f. Both release binaries reported this revision.

Each specimen has twelve axial sections. The shared Renderer3D selects the ordinary mesh chain from the projected bounds. The optional 55 mm radius limits LOD0 by world-space distance to the closest part of a transformed section box. It uses the existing 15% screen-size dither band. Visible base meshes, including the outgoing side of a fade, draw against one 90,000-triangle allowance per view. A denied section falls back to LOD1. The independent sun-shadow pass uses at most LOD1. This allowance covers the finest tier of participating rigid draws. Lower tiers, shadow geometry and postprocessing have separate costs. Simultaneous competing draws consume the allowance in stable submission order. A budget denial can cut directly to LOD1.

All 1,949 moss axes and all 23,388 blade insertions survive the mobile cook. Each blade has twelve triangles in full detail, four in the folded intermediate surface and two at distance. The honeysuckle uses the shared meshoptimizer chain. The mobile residual bark material feeds the projected MACRO selector a matched 512-square normal and height pair. The original signed relief remains baked into the support. Near sections allow MACRO 3, later mesh levels cap it at 2 or 1, and subpixel detail retreats to base. The current native receiver guards still decide the physical shader permutation.

## Matched performance and controls

Two visible branches share one camera route. The route approaches a cushion, passes 5 mm from one end of the support while looking along it, visits the twiner, and returns to the starting pose. Each variant used identical sun, resolution, HDR profile, 30 warmup frames and 120 samples. The full-detail control uses the same residual MACRO profile as the optimized asset, with its LOD chain disabled. The original published PBR geometry without that profile was timed as a separate third control. Each device also ran four fixed poses for paired frame captures.

Physical iPhone 15 Pro, A17 Pro, iOS 27.2.1, 960 × 540 internal scene target and 2556 × 1179 landscape drawable. The Mac used Apple M3 Ultra, native Metal and a 960 × 540 drawable. CPU is renderbench CPU frame work. GPU is the Metal command-buffer duration. Device submission interval includes display scheduling and queue delays. It is measured between consecutive sampled submissions, with 119 intervals per 120-frame tour. The runs do not establish long-session thermal behavior, present-to-photon timing or performance at native internal resolution.

| Device and tour | CPU median / P95 ms | GPU median / P95 ms | Submission interval median / P95 ms | Camera triangles, median | Sun-shadow triangles, median |
|---|---:|---:|---:|---:|---:|
| iPhone original | 0.85 / 0.99 | 10.51 / 24.61 | 16.67 / 16.79 | 508,596.0 | 508,596 |
| iPhone before | 0.57 / 1.02 | 13.44 / 35.63 | 16.68 / 28.60 | 508,596.0 | 508,596 |
| iPhone after | 0.97 / 1.78 | 8.54 / 16.31 | 16.67 / 16.92 | 195,398.5 | 105,710 |
| Mac original | 0.36 / 0.41 | 3.52 / 6.76 | — | 508,596.0 | 508,596 |
| Mac before | 0.42 / 0.52 | 4.58 / 8.15 | — | 508,596.0 | 508,596 |
| Mac after | 0.55 / 0.79 | 2.77 / 6.12 | — | 195,398.5 | 105,710 |

The final iPhone route met the 16.7 ms GPU P95 target. Submission interval P95 exceeded 16.7 ms. Per-section draws increased CPU frame work. The fixed iPhone honeysuckle view moved from 13.80 to 13.87 ms GPU P95. The fixed Mac branch-end view regressed from 7.12 to 15.70 ms GPU P95 despite fewer triangles. The wider route improved on both devices. On the tip pose only three of 22 visible sections selected LOD0. The return pose matched the starting LOD counts, MACRO permutation counts and camera triangles. The full per-pose distributions and original sample arrays are adjacent to the contact sheets. See [measurements](../evidence/arbor-bark-mobile/summary.json), [iPhone frames](../evidence/arbor-bark-mobile/iphone-comparison.jpg) and [Mac frames](../evidence/arbor-bark-mobile/metal-comparison.jpg).

## Reproduction on KINGSTON

The accepted original source model and gallery maps are under `/Volumes/KINGSTON/AIVERSE-builds/pr276-publish-bark-specimens`. From the worktree run:

```sh
B=/Volumes/KINGSTON/AIVERSE-builds
PY=$B/macro-python/bin/python
SRC=$B/pr276-publish-bark-specimens
"$PY" tools/renderbench/bark_mobile.py "$SRC/specimens" "$SRC/gallery/textures/terra_apple_bark_height.png" "$B/material-showcase/renderbench-release/aiverse_lod_simplify" "$B/bark-mobile-scene"
python3 tools/renderbench/measure_bark_mobile.py "$B/bark-mobile-scene" "$B/bark-mobile-metal-pr276" --bench "$B/bark-mobile-mac/aiverse_renderbench"
python3 tools/renderbench/measure_bark_mobile.py "$B/bark-mobile-scene" "$B/bark-mobile-iphone-pr276" --device "$DEVICE_ID"
"$PY" tools/renderbench/verify_bark_mobile.py --scene "$B/bark-mobile-scene" "$B/bark-mobile-iphone-pr276" "$B/bark-mobile-metal-pr276"
```

For iOS, configure tools/renderbench/ios for CMAKE_SYSTEM_NAME=iOS, arm64, iphoneos, deployment target 17.0, Release. Build AiverseDeviceBench, sign with a development profile covering the phone and install it. Copy the three scene recipes, route, referenced glTF assets, batching sidecars, textures and binary buffers to Documents/bark in the app container. The host writes reports and direct drawable captures to Documents. The local raw PPMs are preserved in the two measurement directories above. The evidence check verifies full triangle winding and every LOD0 vertex attribute after repartition, monotonic authored chains, measured geometry reductions in both passes, tier admission, budget denials, round-trip stability and valid GPU timestamps.

The integration branch has the paired device checks. Main still requires its merged-tree Mac quick gate and the publishing evidence in the feature manifest.

## Five-millimetre bark review
Compare the production tip pose and timed two-specimen route with a hero bark plate material on Mac Metal.
