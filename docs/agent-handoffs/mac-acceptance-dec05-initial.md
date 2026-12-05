# Mac acceptance (batch B2), 2026-12-05 — stage 0

Branch feature/mac-acceptance-dec05 from origin/main f723e550b. Device acceptance on the owner's Mac Studio
(Apple Silicon, Metal) of features already in main: RT denoise / shading MSL, subsurface on Metal (G1/G2),
reflection probes, SpectraFX parity, PHYSIS fire frame, PRISMA AO, VIVID stills, NEREID strict dual
reflection, and Metal frame tests the quick gate skips.

Stage 0 adds only test tooling: tools/renderbench/rt_subsurface_check.py (back-lit subsurface sheet over the
RT energy layout; raster face vs ray-traced reflection, G1 band 0.85..1.15). It imports
rt_reflections_scene.py and rt_reflection_energy.py without changing them. Manifest
docs/features/mac-acceptance-dec05.json, policy entry in docs/agents/feature-policy.json.

Tests: local scene generation and the measure path on an empty capture folder (exit 0, nothing measured).
Nothing native was compiled here (container rule). Next: Mac jobs 61 (render) and 62 (fx / water / VIVID);
results go into the owning manifests with evidence reports.

## Stage 1 — Mac jobs queued, no results yet (2026-12-05 19:50)

Tested branch head for both jobs: b9628c1bc (tooling of stage 0 plus the manifest dependency note).
Job 65-mac-acceptance-render: one arm64 Release tree on the build volume (renderbench, game client, probe,
PRISMA, Metal frame, SpectraFX, PHYSIS and VIVID test executables) and two tools/agents/evidence.py reports:
mac-accept-rt-metal (RT sweeps denoise / bounces / glass / quality / governor / cost, G1 energy ratio, back-lit
subsurface sheet none / paper / foliage, Metal kernel error scan) and mac-accept-gpu-metal (PRISMA and probe
CTest, env-enabled Metal frame tests the quick gate skips, reflection probes on Metal, PRISMA AO cost off / on).
Job 66-mac-acceptance-fx-water-vivid: mac-accept-fx-metal (SpectraFX Metal / parity / functional volume and
PHYSIS CTest, PHYSIS wildfire frames from the game client), mac-accept-nereid-metal
(nereid_governor_metal_dual), mac-accept-vivid-metal (VIVID Metal CTest and renderbench stills).
The first run of 65 was cut off at about 15:58 (server restart); both were relaunched at 16:21 and had not
returned a log by 19:50. 65r / 66r in the queue are the same jobs with stale-lock recovery, for the case that
the cut-off run left its lock directory.

No result is claimed. Every check in the owning manifests stays as it was. Next: when the logs arrive, decode
the evidence tar at the end of each log into docs/evidence, set the checks the reports cover, fix engine
failures on this branch and rerun.
