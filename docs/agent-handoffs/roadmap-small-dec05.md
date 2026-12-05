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
