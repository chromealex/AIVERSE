# Virtual sun shadows for a host's own shaders, WebGL2 included — for 5.1.0

Branch claude/virtual-shadows-webgl2, on top of PR #662 (e35a54f1). Tested code: 565af05ff5.

- engine/render/SunVirtualShadows.h (new): the class, its regions, copy and merge passes, `glsl()`, `msl()`
- engine/render/SunShadowReceiverFeedback.h, SunShadowFeedbackShaders.h: own size, depth-to-point snippet, age limit
- engine/gfx/VirtualTextureFeedback.h: `packed` is a reserved word of GLSL ES, renamed; .github/workflows/web-terrain-shader-storage.yml carries this one rename into its old tree (270 variants equal again)
- engine/gfx/gl/GfxGL.cpp, Gfx.h, VirtualTexturePageTable.h: persistent depth atlas, checked draws, `depthAlwaysWrite`,
  WebGL2 asynchronous readback, kept framebuffers without a completeness query per pass, page uploads without getError
- engine/render/Renderer3D.cpp, Renderer3DShadows.cpp: Renderer3D's own VSM stays off on GL
- tests/render/sun_virtual_shadows_fixture.h, sun_virtual_shadows_gpu.cpp, CMakeLists.txt
- docs/virtual-sun-shadows.md, docs/agents/lighting.md, skill aiverse-lighting, roadmap, manifest

Results, all in software rasterisers on Linux:

| Check | Result |
|---|---|
| sun_virtual_shadows_gles (llvmpipe) | PASS, pools of 1024, 256 and 96 pages |
| sun_virtual_shadows_vulkan (lavapipe) | PASS |
| the same source as WebAssembly, WebGL2 in Chromium (SwiftShader) | PASS |
| sun_vsm_clipmap, receiver_feedback, caster_roster, sampling, depth_atlas, depth_atlas_vulkan | PASS |
| sun_vsm_renderer_casters_vulkan | PASS in 228 s run directly; CTest stops it at 180 s on lavapipe |
| a planet scene with ground, forest, grass, stones in WebGL2, 960 x 540 | works; 200-320 pages asked for, 145 MB |

NOT RUN: Windows and phones by hand, time of an idle GPU.

Next: Mac quick, GPU time in the browser on a real card, then the MAIN integration gate after the owner's yes.

Dec 23: `5.1.0` 89c1eb64 (#661, #662, #663, #664) merged in without conflicts; sun_virtual_shadows_gles, _vulkan, receiver_feedback and sampling PASS
again. Five files with fixes that `main` 41ca957b already has are taken over unchanged (glyph_tests.cpp, mechanics520_bench.cpp, battle_tests.cpp, Palimpsest.h,
RulesActions.h), so that CI of this PR can build; library_palimpsest, mechanics520_project and the battle tests PASS.

Dec 23, Metal on an M3 Ultra, b724fee2, Debug arm64, load average 41-95 from other builds: sun_vsm_clipmap, receiver_feedback, caster_roster, sampling,
depth_atlas, depth_atlas_metal PASS; sun_vsm_renderer_casters_metal PASS in 176 s. sun_virtual_shadows_metal hit CTest's limit of 300 s twice and PASSED in
374 s run directly (251 s of CPU). The time went into the reference, 49 ways to the sun a pixel past every box; it now asks only the boxes the bundle can meet.
The counts of the still pictures are the same, the GLES check takes 17 s. The renderer casters check gets 300 s instead of 180. Both on Metal again: PASS.

Dec 23: `5.1.0` d8f2725f (#668, #669) merged in without conflicts; sun_virtual_shadows_gles, _vulkan, receiver_feedback, sampling and terraweave_grown_plants
PASS on Linux. Next: Mac quick of this tree.

Dec 23, on the Mac: sun_virtual_shadows_metal PASS through CTest in 69 s (2ce45742). Frame times of the planet scene: docs/virtual-sun-shadows.md. The same run
showed shadows 8 levels too coarse with a view to the horizon: pages of the coarsest level counted for the pool, though coarser reading cannot make them fewer.
The new view from a hill in the check gave 8.0 levels before (pool of 256) and 0.0 now; GLES and Vulkan PASS on Linux. Metal with this change (c8949879): sun_virtual_shadows_metal PASS, 94 s.

Mac quick (`./run-tests.sh --quick`) on 5db30934: 1079 of 1086 passed, 0 failed, 7 skipped, the same seven as for #669: museum_range_assets, video_clip_ops,
material_technique_frame, model_triplanar_frame, prisma_compositor_metal, quake3_bsp_frame, lens_metal_frame. The later code commit changes only
SunVirtualShadows.h and its own check. Next step: the owner said yes on Dec 23, so squash into 5.1.0; #665 then moves onto 5.1.0.
