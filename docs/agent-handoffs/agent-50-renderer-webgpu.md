# agent-50-renderer-webgpu · 5.0.0 themes 7 and 8

Branch `agent-50-renderer-webgpu`, base origin/main 4f8862a3. Roadmap items `render/gpu-twins-webgpu` and
`render/renderer3d-split` (docs/release-5.0-plan.md). Owner rule of 2026-12-18: no push, no PR and no CI
from this branch. CI runs once on main after the integrator merges every branch. Everything below that needs
CI, Emscripten, a browser GPU or Metal is listed as not run.

## Stage 1 · WebGPU pack distribution · 2026-12-18

What "distribution is pending" meant: every WGSL pack so far was recorded by hand on a developer Mac and
kept outside the repository (handoffs webgpu-release-skirmish-50, webgpu-mesa-fix-965387,
verify-5-stages-dec16: "regenerate and verify the distribution pack before shipping"). No workflow built
Tint or recorded a pack, so the release sample and every CI web build were WebGL2 only. CI had no WebGPU
step at all.

Code 84756503bfe8cc707e4da250c56de83dacb5daaa:

- `tools/webgpu/build_tint.sh` builds only the Tint command line tool (target `tint_cmd_tint_cmd`) with the
  SPIR-V reader from the pinned Dawn tag `v20261023.194543`, without Dawn backends, samples or tests.
- `tools/webgpu/ship_pack.sh record` builds a copy of the project with `graphics.web = "webgpu"`, records it
  with `MOBILE=1 record_pack.sh` and writes `<project>/webgpu/shaders.wgslpack`. aiversebuild then ships it
  (WebGraphics.h auto mode). `verify` requires `settled: webgpu` for the player page (no `?gfx=`) on desktop
  and phone, menu and match, and down the quality ladder (seven runs), and `settled: webgl2` without the pack.
- `tools/webgpu/record_twins.sh` records the twin page's kernels from an empty pack until a run finds nothing
  new, then runs the strict `--check-twins` verdict for the requested families.
- `.github/workflows/release.yml` job `web`: Tint (cached), `aiverse_glsl_webgpu_spv`, record, package,
  `test -s dist/web/shaders.wgslpack`, verify, smoke.
- `.github/workflows/ci.yml` new job `web-webgpu`: the same path for the Skirmish template, then
  `compute-gpu-web.html` on SwiftShader for nine families that passed on a software adapter in W4
  (noise, grid-fields, bc, gen, vision, caves, terrain-brush, fx-evolution, video-color).
- CTest `webgpu_ship_pack` (`tests/web/webgpu_ship_pack_test.py`) runs both modes with stub aiversebuild,
  node and packer: copy with webgpu mode and desktop backends kept, caller args forwarded, project game.json
  untouched, pack placed, phone and ladder recorded, seven player runs, stale and missing packs rejected.
- docs/webgpu.md "Shipping the pack (5.0)", skill `aiverse-webgpu` release steps.

Evidence `docs/evidence/webgpu-ship-pack-linux.json` (+ log) on 84756503, Linux x64: script syntax,
webgpu_ship_pack, webgpu_record_pack_python, webgpu_pack_extend (5 tests), twin verdict and Chrome flag
tests, workflow YAML parse and skill catalog check all passed.

NOT RUN (no emsdk, Dawn checkout or GPU browser on this host; no CI by owner rule): the Tint build, any
Emscripten build, pack recording, shipped-page verification, the SwiftShader twin families and both
workflow jobs. Risks for the first main CI run: Dawn CMake option names at the pinned tag, the duration of
seven-run recording on SwiftShader, and which twin families still pass on SwiftShader after W6 changes
(trim `TWIN_FAMILIES` if one fails only on the software adapter; never loosen tolerances). The full 21-family
verdict and hardware parity still need Chrome on Metal; Android Chrome remains open.

Next: renderer3d-split stage on the same branch (below).

## Stage 2 · Renderer3D split: shadow map, translucent meshes, overlays · 2026-12-18

What remained after E7.4 (handoffs renderer3d-model-passes, renderer3d-motion-history): `Renderer3D::render()`
was one 1070-line function in Renderer3D.cpp that still encoded the sun shadow map pass, the translucent mesh
pass (blend pipeline choice, NEREID range batching, mobile lite route, sun VSM water receiver) and the overlays
(halos, custom sprites, immediate triangles/lines, selection outline, RT debug, final RT light refresh) inline,
next to the scheduling. Renderer3D.h (3925 lines) still holds all private state.

Code 367fb8d5468f5bb9a7aa58a53463a5e95c54a42c:

- `Renderer3D::renderSunShadowMap()` in Renderer3DShadows.cpp, `renderTransparentMeshes()` in the new
  Renderer3DTransparent.cpp, `renderOverlays()` in the new Renderer3DOverlays.cpp. The blocks moved verbatim;
  render() keeps every section label, the pass order and the scheduling (1103 -> 908 lines).
- The translucent pass draws non-water meshes with render()'s opaque mesh encoder lambda, which captures the
  frame's receiver pipelines and fallbacks. It is passed as `MeshDrawRef` (object pointer + call thunk, no
  copy, no allocation, valid for the call), so the moved body is unchanged.
- Both renderer consumers (aiverse_runtime and the recording-device aiverse_tests) get the new files through
  `AIVERSE_RENDERER3D_PASSES`. No shader, uniform layout, draw order, state, public API or data member change.
  GPU-TWIN and SIMD: no algorithm moved or added (command encoding only); no new exemption needed.

Evidence `docs/evidence/renderer3d-pass-split-linux.json` (+ log) on 367fb8d5, Linux x64 GCC 13.3 Release:
the three blocks are byte-identical to 18423543 and render() is otherwise unchanged except the three calls;
the four renderer units compile with -Wall -Wextra -Wpedantic (one -Warray-bounds note from
SunShadowReceiverFeedback.h also appears when compiling the unchanged base file); layers (0 engine tier
inversions), subsystem layers and the ECS check passed.

NOT RUN: Metal captures (selection_outline_metal, selection_window_metal, additive_blend_frame), Vulkan, GLES,
WebGPU frames, the Mac quick gate. The recording-device `aiverse_tests` (which calls render() with water,
overlays and selection) was building on this shared host when this entry was written; see the next entry for
its result. Earlier Metal evidence in renderer3d-selection-pass.json predates this stage and is stale for the
changed renderer files until rerun on the merged tree.

Remaining split (not done here): the main opaque pass (~500 lines: refraction capture choice, mesh receiver
routing, G-buffer/MRT, MACRO graph routes, Hi-Z, model draws) and the capture replay / opaque finalize block
still share render()'s locals; extracting them needs an explicit per-frame state struct and new frame
controls, not a verbatim move. The preparation block (VSM feedback borrowing) and VT feedback scheduling are
short and stay. Renderer3D.h state grouping and the per-camera GPU ownership stay with E7 (ECS owner).
Overlap with agent-50-ecs-zero (E7): none in its branch at the time of writing (it touched ECS tools only);
this stage changes only private Renderer3D methods.
