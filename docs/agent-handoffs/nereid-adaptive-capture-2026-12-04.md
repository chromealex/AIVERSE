# NEREID full-resolution adaptive scene capture — 2026-12-04

Continued from a19e577234fcf95f1b7f467e126534d7d6fa0f88 on codex/nereid-fragment-profile-dec04. Roadmap/manifest plan e9e3db3a76bfd4ed3f3f894d6cb6fb2ed403ca8b; implementation 04dea4a91de512d16e87e13b01883d7bacd0324e; transfer A/B and unknown-bound guard 979bdb7ad40de3c06a6909ee7e483d41d9b63050; actual sample metadata and demand A/B 2ca6f2d2726081740d79d29eaaab536a38bc4c8a; skill and architecture documentation a0b197dac26fe7d34728a5ba38c7238de61de78f.

## Architecture / API

Inspection showed that sceneColor_/sceneDepth_ are both the opaque optical inputs and the source of the fullscreen restoration of the primary opaque scene. Reducing either attachment resolution directly would change ordinary opaque pixels and depth testing, not just distant water optics. This stage intentionally preserves the full current view dimensions; no reduced-resolution copy, extra attachment, shader/uniform or ECS change.

Optional generic RHI Device::copyColorDepth defaults to false. GLES implementation uses glBlitFramebuffer with COLOR_BUFFER_BIT | DEPTH_BUFFER_BIT and NEAREST. Only distinct 2D offscreen, same-size, single-level, single-sample, non-storage, non-compare attachments with matching RGBA8/RGBA16F color and Depth formats qualify. No default framebuffer, MSAA, renderbuffer, alias, conversion, flip or active render/compute pass. Check FBO completeness and GL errors; invalidate cached GL state. False means destination is unspecified and the caller restores both attachments by the existing full fullscreen path (depth clear, full color overwrite). GL TextureInfo now reports actual sample count and renderbuffer readability, not misleading default metadata.

NereidCapturePolicy.h reuses the established GPU tier and mode parser with an independent, currently empty acceptance list. AIVERSE_NEREID_CAPTURE_OPT unset/auto = automatic; 1/on and 0/off diagnostic overrides. The experiment is restricted to GLES Low, no other initial SSR/MACRO capture demand, clear color/depth, matching full-size offscreen targets, and no editor/debug selection path. It is independent of the shadow sampler selector. Transfer success opens main with color and depth load; failure or disabled transfer uses the existing shader restoration. Source scene attachments remain available for optics. Native copy success avoids one fullscreen shader draw but still transfers the color/depth data; tile-memory/bandwidth gains are unmeasured.

Separately, water-only capture demand may be rejected using exactly the conservative per-view range visibility policy. Unknown bounds, disabled culling, capture-only and other capture consumers retain the original behavior. A visible range still requests capture. Geometry submissions, LENS replay and reflection selection remain unchanged. The optimization does not downsample or suppress any visible water.

Renderer stats: eligible/attempted/nativeCopied/shaderRestored, capture width/height, rejectedDemandRanges, and policy reason/mode. Rejected count describes demand scan rejections before it finds a retained request. Renderbench --nereid-no-native-capture-transfer and --nereid-no-capture-demand-culling independently disable the two candidates. Existing capture-only control and A/B remain valid. New --capture-transfer-ab compares native and shader restoration at three frozen camera views with demand culling disabled, requiring actual copied/restored telemetry and same visible geometry. --capture-demand-ab points the camera steeply upward, retains all ocean source ranges, disables native transfer, requires all ranges culled and no capture only on the enabled path. Both require exact final PPM comparison; this is a pending gate, not a passed native result. Other LOD experiments are forced off in these verification launches.

## Actual verification

- Isolated surfaceless EGL context using Mesa OpenGL ES 3.2 llvmpipe. Python ctypes harness allocated separate RGBA8/RGBA16F and Depth24 texture FBO pairs, cleared varied scissored rectangles with nonuniform color/depth, performed the exact native same-size color+depth blit and compared color bytes (RGBA8 or float readback) and depth sample float bits encoded into a separate RGBA8 probe target. All six pairs PASS: 17x13, 127x65, 1200x540, both color formats. Nonuniform depth verified. This exercises the native GLES operation, not the actual engine RHI wrapper, fullscreen shader equivalence, complete scene, physical GPU, or performance.
- Standalone C++20 harness with copied capture demand, device selector and existing shared classifier/decision bodies: c++ -std=c++20 -Wall -Wextra -Werror -O1 -fsanitize=undefined. PASS: 64 device decisions, 16 range policies, 256 aggregate visibility masks. This is copied pure policy code, not repository CTest or live renderer integration.
- Copied both new Python validator functions and their synthetic self-tests, ran Python 3. PASS capture-transfer counter validation (12 assertions) and capture-demand counter validation (11 assertions).
- Full repository build, CTest, actual RHI compile/link, native renderbench A/B, LENS/PRISMA scene integration, physical Adreno FPS, skill catalog check, feature compliance and exact merged-tree Mac quick NOT RUN. No FPS claim; earlier 14.9–15.3 FPS remains historical. Current capture approval table is empty, so Auto keeps old path. No main merge.

## Reproduce / next

Run the actual repository native renderer/RHI regression and CPU renderer contract; then on eligible GLES renderbench:

```sh
python3 tests/render/verify_nereid_ocean_lod.py --self-test
python3 tests/render/verify_nereid_ocean_lod.py "$BUILD_ROOT/aiverse_renderbench" "$OUTPUT_ROOT/ocean-capture" 3 --capture-transfer-ab --capture-demand-ab
```

The binary must be the actual GLES build; other backends or failed native transfer correctly fail the transfer-specific gate rather than masquerading as success. Verify full image and depth-dependent overlays, shore/underwater, odd dimensions, resize, LENS multiple cameras, native failure fallback, and physical-device timing against the ordinary fullscreen restore. Only promote an accepted GPU with evidence. A subsequent separate optical-color proxy may be investigated only if measured capture/sample bandwidth justifies the extra pass: retain authoritative full-size color and depth, compare optical sampling near shore, and measure added allocations and traffic. No blanket half-resolution depth or primary capture. Full integrated Mac and feature gates mandatory before squash.

Changed paths: engine/gfx/{Gfx.h,gl/GfxGL.cpp}, engine/render/{NereidCapturePolicy.h,Renderer3D.h,Renderer3D.cpp,Renderer3DTrace.cpp}, apps/renderbench/Bench.h, tests/ecs_nereid_renderer_contract_test.cpp, tests/render/verify_nereid_ocean_lod.py, skills/gameplay/aiverse-nereid-water/SKILL.md, docs/nereid/{ocean-lod,HANDOFF}.md, docs/devlog/systems.json, docs/features/nereid-ocean-acceptance.json and this handoff. Roadmap remains in-progress.
