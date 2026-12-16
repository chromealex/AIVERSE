# Sun shadows no longer drop out at a page edge because of NVIDIA rounding

Branch `fix/vsm-zero-weight-tap`, base `main` at cec3f65ba5. Code commit 6f481ce37a.

## Problem

`sun_vsm_depth_atlas_vulkan` fails on every run on Windows with an NVIDIA GPU (RTX 4080 Laptop): probe 4 gets 32 instead
of 255. The probe sits on a texel centre next to a page that is not resident. GLSL division is not correctly rounded, so
the filter centre is slightly off, a tap that should have zero weight gets a tiny positive one and asks for the missing
page, and the filter returns -1 (no shadow data). CI does not run GPU-labelled tests, so it did not show there.

## Change

`vsmFilterLevel` skips taps with a weight of 1e-4 or less instead of exactly 0. The Metal path already works around the
same rounding with `metal::precise::divide`.

## Evidence

Windows, NVIDIA Vulkan: the test fails without the fix and passes 3 of 3 with it. The other sun VSM tests pass too.
`sun_vsm_renderer_casters_vulkan` passes with the fix in one build. In other builds, with and without the fix, its
renderer did not start (a stray byte in a fragment shader source); that problem is separate and not explained yet.
Linux clang with ASan and UBSan on lavapipe: `sun_vsm_depth_atlas_vulkan` passes.

## Not run

macOS and Metal, the Mac quick gate, Android, iOS, web, the full CTest. Frame time not measured.

## Next step

Review; squash into main.
