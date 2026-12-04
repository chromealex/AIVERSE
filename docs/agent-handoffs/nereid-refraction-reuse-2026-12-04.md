# NEREID transitional refraction depth reuse — 2026-12-04

Base 134255c637341cd20341dccb2b2accd911a29bf4, branch codex/nereid-refraction-reuse-dec04 (separate branch to preserve earlier native CI).

## Architecture
Extends only the existing opt-in GLES mobile optics LOD candidate. At partial distortion weight, a nearest single-level depth capture may reuse the undistorted sample if both normalized texture coordinates map into the same texel with a conservative 1/16-texel interior margin and texture extent <=8192. At nonzero distortion, always reconstruct the position at the displaced coordinate, not the shore position. Full-resolution color sample and shore coverage unchanged. The previous identical-coordinate reuse remains. No new uniforms, allocation, ECS dependency, or default promotion. No assertion of physical GPU performance; extra arithmetic may outweigh saved reads.

## Verification
Added --refraction-reuse to the production GLSL EGL fixture; old vs new same-optics compilation, real Depth24 nearest input with discontinuities, SDR/HDR shader variants, shadow variants, near/transition/far, flipped coordinates, exact RGBA comparison and diagnostic route coverage. The older optics fixture now uses nearest depth like the renderer. Fixture-only macros are not passed by the production renderer. Registered test in opt-in CMake and CI runner.

Actual verification: source inspection and connector write only; native build, shader compilation, GPU image parity and timings pending. Local checkout remains unavailable. Do not mark the optimization accepted until native tests and physical-device profiling pass. Auto optics approval remains empty; main untouched.

Run on Linux: bash tools/nereid/validate-gles-capture.sh

Changed: engine/render/Shaders.h, tests/render/nereid_gles_parity.cpp, CMakeLists.txt, .github/workflows/nereid-gles-capture.yml, tools/nereid/validate-gles-capture.sh, docs/nereid/ocean-lod.md, this handoff.
