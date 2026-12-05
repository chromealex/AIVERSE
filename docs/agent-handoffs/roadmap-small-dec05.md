# Roadmap S batch (ROADMAP agent, 2026-12-05)

Branch feature/roadmap-small-dec05, cut from main f723e550b (after the squash of site/roadmap-sync-dec05).
Work list: the open roadmap items were classified against manifests, handoffs and Mac logs. Batches B1–B3
(W1, device acceptance, C-class features) were dispatched by MAIN to dedicated agents and are not done here.

## Stage 1: Mac verification of S items (no code change)
Mac job `51-roadmap-small-verify` on f723e550b, targets built with -j 4:
- lens-shoulder: `camera_behavior`
- planar-mirrors: `planar_mirror_unit` and two runs of the real Metal wall pair (`aiverse_planar_mirror <prefix>`)
- museum-shine: `interior_volumes`, `walk_controls`, `ssr_shader_compile`, `light_shaders_glsl`, `museum_range_content`
- museum-vivid-shading (CPU side only, not a Metal claim): `subsurface`, `vivid_human_appearance`
- idle-numbers-prestige performance: `prestige_layers` (2000-tick run) with five timed repeats

Status: the job is in a launched batch on the Mac; there is no log yet. Every result above is **NOT RUN** until the log
`51-roadmap-small-verify` is back.

Next: when the log is in, record the results in docs/features/{lens-shoulder,planar-mirrors,museum-shine,
museum-vivid-shading,idle-numbers-prestige}.json. Mark pass only for what ran, with a scrubbed log under docs/evidence/
(no private paths). Set a roadmap item to done only if its manifest has no pending checks: none of the five would be
done by this job alone (planar-mirrors still needs the Adreno half; lens-shoulder still needs the Studio round trip).

## Stage 1 result: Mac job 51 failed at build (RESULT 4)
Tested cd738d7e6 (main f723e550b plus this handoff). Configure passed. The build of the combined target list made
aiverse_planar_mirror and its 33 dependency targets (aiverse_runtime, aiverse_game, STRATA and others), then stopped:
`No rule to make target aiverse_interior_volumes_test`. Cause: aiverse_interior_volumes_test and
aiverse_walk_controls_test are defined only when AIVERSE_BUILD_RENDERBENCH=ON (default OFF), and job 51 did not set it.
**No test ran**: camera_behavior, planar_mirror_unit, the Metal wall pair, the museum-shine tests, subsurface,
vivid_human_appearance and prestige_layers timing are all still NOT RUN. Only result: aiverse_planar_mirror
compiles and links on macOS arm64 at cd738d7e6. No manifest changed.

## Stage 2: corrected job 52-roadmap-small-verify-v2 (queued)
Same tests. Configure adds -DAIVERSE_BUILD_TESTS=ON -DAIVERSE_BUILD_RENDERBENCH=ON. Each target is built on its own
(-j 4), so one failure is reported without hiding the others. Same build tree, so the 33 targets built by job 51 are
reused. Next: when its log is back, record the results in the five manifests as described above.

## Stage 2 result: Mac job 52 (RESULT 4: three targets do not exist on the Metal tree)
Tested 5fae97c92 (main f723e550b plus handoffs only), macOS arm64, Metal, Release. Scrubbed extract:
[docs/evidence/roadmap-small-dec05-mac.log.txt](../evidence/roadmap-small-dec05-mac.log.txt).
- Built: camera_behavior, planar_mirror, interior_volumes, walk_controls, vivid_human_appearance, prestige_layers,
  museum_range_content. CTest 7/7 passed: museum_range_content, camera_behavior, prestige_layers, interior_volumes,
  vivid_human_appearance, walk_controls, planar_mirror_unit.
- Real Metal wall pair, run twice: mirror on, the reflected red reads 0.78/0.05/0.04 and the green box behind
  the wall is not visible; mirror off, both samples read 0.05/0.05/0.05; "planar_mirror gpu: ok" both times.
- prestige_layers binary (includes the 2000-tick run), five timed runs: 0.03–0.06 s wall, 0.02–0.03 s user.
- Not built, "No rule to make target": aiverse_ssr_shader_compile_test, aiverse_light_shaders_glsl_test and
  aiverse_subsurface_tests. They link the vendored glslang, which exists only with AIVERSE_VULKAN=ON (default
  OFF on macOS). They are NOT RUN.

Manifests updated with these results (status pass only where it applies without an evidence.py report):
- lens-shoulder: native_api pass; tests and platforms notes record camera_behavior.
- planar-mirrors: implementation pass (Metal wall pair); the Adreno rerun is still pending.
- museum-shine: tests note.
- museum-vivid-shading: tests note.
- idle-numbers-prestige: performance pass with the measured workload; tests note.
No roadmap item becomes done: every one of the five still has pending checks (Adreno, Studio round trip,
GLSL tests, Metal hair stills, Studio panel run). The test checks stay not_run because no evidence.py report exists.

## Stage 3: queued
- Job 53-roadmap-small-glsl (MAIN already launched it): separate tree with -DAIVERSE_VULKAN=ON for ssr_shader_compile,
  light_shaders_glsl and subsurface.
- Job 54-roadmap-small-hair-fringe: vivid_human_hair_fringe on the Metal tree. Job 52 missed it; the target is
  aiverse_vivid_human_hair_fringe_tests in engine/character/vivid/CMakeLists.txt.
Next: record the results of jobs 53 and 54 in museum-shine and museum-vivid-shading.

## Stage 3 result: Mac jobs 53 and 54 (both RESULT 0)
- Job 53 (5fae97c92, separate tree with -DAIVERSE_VULKAN=ON so the vendored glslang exists): all three targets built.
  light_shaders_glsl, ssr_shader_compile and subsurface passed (3/3).
- Job 54 (34131978c, Metal tree of job 52): vivid_human_hair_fringe passed (1/1).
- Recorded in museum-shine (tests and platforms notes) and museum-vivid-shading (tests note); log extract appended to
  docs/evidence/roadmap-small-dec05-mac.log.txt. Test checks stay not_run: there is no evidence.py report.
- Roadmap unchanged: museum-shine still needs GL/Vulkan/Windows renders and performance; museum-vivid-shading still
  needs Metal stills of the hair and eyes. Those are B2 device work, not S items.
The S batch is complete. What is left of the work list in /home/claude/ops/roadmap-work.md is M/L or device work,
dispatched by MAIN.
