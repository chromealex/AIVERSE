# 2026-12-04 • Combined roadmap acceptance

Integration owner on codex/roadmap-combined-dec04. Combined source c7fd14957167aa2c735c0406c71958b459bbf370, main 7d38473403614e68989853fe14a8f26d0cdcee25. Includes STRATA b15ed386b5bd5d26d912550a0e649a932d5fa11d, portable web e650231d15c4f197d18cf6cfc5b5e45ff49195fa, map contacts eb840b0e81f5ce8d7e00910f31a126dd3818623a. Exact source paths in docs/features/{strata-unlit-render,web-demo-portable,locomotion-map-contacts}.json. This acceptance stage updates those manifests and docs/evidence/roadmap-combined-20261204.{json,log.txt}.

Prior standalone Mac quick gates for STRATA 9147a4b5f96577a12caa5be02c05d5b6e344f177 and b15ed386b5bd5d26d912550a0e649a932d5fa11d passed with 623 passed, six opt-in skips, zero failures each. Separately enabled material_technique_frame, model_triplanar_frame, prisma_compositor_metal and lens_metal_frame on the first candidate, all four passed. External asset tests museum_range_assets and quake3_bsp_frame remained skipped. These runs predate the combined movement and web edits.

Reused focused binaries from their matching source worktrees. Verified the integrated site, plugin catalog in nine languages, demo packaging and private path scan. Rechecked Android records and model checks, actual MCP registry, Studio scene contacts, seven sanitizer CTests, skill and library catalogs. Native browser checks and caveats are recorded in the owner handoffs. No change to the device results or minimum frame-rate acceptance. Rendering source models and save versions are unchanged.

Next run the exact merged-tree quick gate, compare tree identities before pushing and verify the Pages deployment. Do not mark mobile performance complete.

## 2026-12-04 • Concurrent GPU LOD integration

Combined commit 01b5fb90df1f270297eaeda8c9ad12d8645d0e39 after main 211700c46472e46d05490609c39d9052c7059e8d. engine/render/ModelShaders.h keeps the Vulkan LODFADE coverage branch inside the varying path. The GLES single-draw path reads its original uniforms. No changes to device timings, content or ABI. Evidence refreshed in docs/evidence/roadmap-metal-combined-20261204.{json,log.txt} and the three manifests above.

The 32 model GLSL/GLES LOD variants linked. Compiled both grouped and single Vulkan LOD test shader sets with the current VkShaderCompiler (compile only). Metal validation passed grouped and single fade on Apple M3 Ultra. Initial manual Hi-Z invocation omitted ARC on GfxMetal.mm and exited unsuccessfully. Restored the CMake ARC flags and reran both Metal tests successfully, including frame-fenced storage, replay and paired Hi-Z. Integrated site build, scan, MCP and seven focused CTests passed again. Next run the final quick gate on this tree.

## 2026-12-04 • Main gate and device repeat

Combined head 24e02a4e070d23ed043c791b5e4ab9b1d10d6fdc and main 64f73028aa7d216999c13d27bb86d6d294db8970 matched tree e90153f60365c065e8a16d5ccc311fc551fa9da3. Paths covered by docs/features/{strata-unlit-render,web-demo-portable,locomotion-map-contacts}.json including engine/render, engine/world, Studio, tools/site, demos and tests. This post-gate note only updates docs/agent-handoffs/roadmap-combined-2026-12-04.md.

Mac run-tests.sh --quick --jobs 10 --ctest-jobs 6 passed with 624 passes, 6 skips, zero failures. The four opt-in material_technique_frame, model_triplanar_frame, prisma_compositor_metal and lens_metal_frame checks passed separately. museum_range_assets and quake3_bsp_frame remained skipped. Site generation passed for 738 pages, nine languages, 123 entries and 269 media. Pages a8e54b5e43bad37bfc2ed2c79ee1c9e7bfa68971, build succeeded, deploy pending in run 47360782403 at this checkpoint.

Repeated the prior clean GLES release on SM-A057F with original Loarre at 1200 × 540. Three 1200-frame summaries gave 33.7 / 34.4 / 34.0 fps, p95 33.84 / 32.30 / 32.75 ms, 73 / 43 / 51 frames over budget. Initial five-second windows after 30 omitted frames were 30.5 / 30.2 / 28.5 fps. PerfLog excludes these windows from the summaries. Twelve STRATA records with zero failures and zero fallbacks. The device APK predates the combined desktop integration. No asset or save changes. Next verify live hashes after deployment, investigate first-window stalls before any sustained 30 fps claim.
