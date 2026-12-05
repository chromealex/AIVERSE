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
