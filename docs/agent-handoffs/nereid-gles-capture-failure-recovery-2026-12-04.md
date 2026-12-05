# NEREID GLES capture failure recovery — 2026-12-04

Base: 5775b20dc291d9ff5ac4a3c49f1013ea406beb80 on codex/nereid-fragment-profile-dec04.

## Runtime
GLDevice::copyColorDepth discards cached framebuffer entries for both source and destination pairs on setup/completeness/blit failure, after unbinding them. It does not destroy attachments, change success semantics or alter the early descriptor/encoder rejection path. This prevents a failed cached framebuffer (including a zero-name allocation) from poisoning the next ordinary render pass. Context loss remains unhealthy, not recoverable by a shader fallback.

## Regression
Extended the existing opt-in gles_capture_transfer target at 17x13 with explicit two-level and array resources, sRGB, color/depth multisample attachments with RHI metadata, advertised HDR storage images, and actual active compute encoder rejection followed by a checked compute dispatch. Optional compute/storage cases are individually reported when unavailable. Both source and destination checks are exercised where applicable. A deliberate incomplete cached source FBO forces the actual RHI failure path, followed by source load/rebuild, a separate fullscreen color/depth shader restore into the destination, sampled-bit color comparison and depth comparison within two Depth24 steps. Native transfer is still required to be bit exact and is exercised after the failure. This raw GLSL fallback fixture is not the Renderer3D production shader or LENS/PRISMA scene acceptance.

## Validation / limits
The repository is accessible through the GitHub connector, but local git ls-remote failed with "Could not resolve host: github.com". Source inspection and commit only; native build, execution, CTest, full renderbench A/B, LENS multi-view, PRISMA overlay, physical FPS and Mac gates remain NOT RUN. No change to Auto approval or main. Re-run the preceding handoff's CMake target / CTest, then renderer A/B and actual-device profiling. Changed files: engine/gfx/gl/GfxGL.cpp, tests/render/gles_capture_transfer.cpp, this handoff.
