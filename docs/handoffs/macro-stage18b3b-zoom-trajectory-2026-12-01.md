# MACRO Stage 18B3b — matched zoom trajectory and capture review

Branch: `feature/macro-microgeometry-20261130`; observed parent: `d15273bade4b922f2ee57d6250a8a795bad30c29`.

## User-reported acceptance
User-reported targeted Stage 18B3a Mac run on requested d15273ba: macro_material, macro_renderer_materials_metal and macro_renderer_materials_pooled_metal PASS 3/3, total 2.63 s (CPU 0.89 s, Metal aggregate 1.71 s, pooled 0.42 s). Seven evidence-reader tests OK (0.014 s); catalog validated 310 skills and isolated library mappings. Supplied excerpt omits revision stamp, individual tier/zoom captures and raw JUnit; no Vulkan execution reported.

## Delivered
- Extend the existing real material/STRATA fixture (both Metal allocations,
  shared Vulkan source) with one immutable composite material and fixed
  96x96 viewport, 25 log-spaced positions across 80x zoom and six threshold
  bracket positions. No authored cap changes during the trajectory.
- At each of 31 positions compare native automatic vs full authored
  composite, require exactly one encoded logical material member and three
  ordered tier transitions. Require equal coverage and depth <=2 ULPs.
  HDR per-component error <=0.003 + 1% of larger absolute linear value;
  all samples finite, no averaging away outliers.
- Capture all 31 exact reverse poses and require identical HDR/depth and
  selected tier; no claim about reprojection or untested intermediate frames.
- Actual display PNGs (full/auto/retreat) and metrics.csv with pose, scale,
  selected tier, covered pixels and max HDR/depth/display errors. No fake
  color images, visual pass mark, or performance numbers. Test only relaxes
  full-coverage requirement for far views; all original capture oracles stay.
- Evidence parser requires new trajectory PASS marker. Regression checks
  missing marker; old tests retained.
- Update docs, skill, previous handoff and feature manifest.

## Targeted Mac run
```sh
cd /Volumes/KINGSTON/AIVERSE-macro-stage18
git pull --ff-only origin feature/macro-microgeometry-20261130
BUILD=/Volumes/KINGSTON/AIVERSE-builds/macro-stage18
cmake --build "$BUILD" --config Release --parallel 8 --target aiverse_macro_renderer_materials_metal
ctest --test-dir "$BUILD" -C Release -R '^macro_renderer_materials(_pooled)?_metal$' -V --output-on-failure --no-tests=error
python3 tools/macro/test_verify_ctest.py
python3 tools/skills/catalog.py check
```

## Visual evidence
```sh
tar -czf "$BUILD/macro-zoom-review.tar.gz" -C "$BUILD" \
  macro-renderer-materials-metal-captures/zoom-sweep \
  macro-renderer-materials-pooled-metal-captures/zoom-sweep
```
Review PNGs and metrics from a successful run. Upload archive for independent
inspection; do not confuse numeric tolerance with perceptual acceptance.

## Changed paths
- `tests/render/macro_renderer_materials_metal.cpp`
- `tools/macro/verify_ctest.py`
- `tools/macro/test_verify_ctest.py`
- `docs/macro.md`
- `skills/visuals/aiverse-macro/SKILL.md`
- `docs/features/macro-microgeometry.json`
- `docs/handoffs/macro-stage18b3a-projected-detail-2026-12-01.md`
- `docs/handoffs/macro-stage18b3b-zoom-trajectory-2026-12-01.md`

## Limitations
New source/test integration not compiled or executed here. Fixture threshold
tolerances are chosen diagnostic gates, not measured error or perceptual limits.
Discrete sampled captures with GPU waits, not continuous real-time playback or
timing. No new runtime mode or production rendering change. Full focused
current-revision Metal, physical Vulkan, visual and merge audit remain pending.
release_ready=false; no main merge.
