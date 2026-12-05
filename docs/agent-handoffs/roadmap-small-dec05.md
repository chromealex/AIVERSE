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
