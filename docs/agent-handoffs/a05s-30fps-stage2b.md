# a05s-30fps — stage 2b handoff: lite NEREID program made opt-in

Commit: 0fd47fd51f (branch feature/a05s-30fps-dec05).

## Device evidence (09-a05s-branch-lite job, branch 503b384e4d APK and NDK fixture, Galaxy A05s)
- 06 fixture on the Adreno 610: every mode PASS, including `--mobile-lite` (exact on 1728 images on the real GPU).
- `--variant-profile` (ms per full-coverage 1200x540 draw, p50, run1|run2), scale 1:
  still water: fill 1.33, basecolor 1.05, mobile 30.2|32.0, lite 50.8|50.8, mobile+combined LOD 36.5|34.7;
  optics: mobile 35.8|37.7, lite 66.9|66.8; ripples: mobile 41.9|41.7, lite 54.8|54.9. Lite+LOD variants up to 137 ms.
  => the Adreno 610 compiler makes the reduced program slower; the LOD programs are slower too.
- Wet map, GLES (04/09 on the branch APK): lite route never taken (`lite draws 0, mobile draws 3`): wet 17.7,
  wet_nolite 17.6 fps (no difference); scale 0.333 38.7 PASS; basecolor 59.9; LOD rows 15.7-16.7. Vulkan wet 4.4, dry 21.7.
- 04 on the branch: same as main (dry 59.9 PASS, wet ~18 FAIL, Vulkan FAIL).

## Change
`nereidMobileLiteRequested`: only `ForceOn` (=1). Policy test and docs/nereid/ocean-lod.md updated.
Tests: container g++ `nereid_mobile_lite` PASS; Renderer3D.cpp syntax check clean. Mac CTest not run.

## Next
Stage 2 (governor resolution rung, edc2b7dafd) is the GLES ocean fix: job 09-a05s-stage2 (01/04/09/08 on the branch).
Vulkan: 10-vulkan-bisect results.
