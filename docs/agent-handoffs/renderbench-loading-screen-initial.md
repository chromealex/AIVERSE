# renderbench-loading-screen — initial handoff

Owner: splash (renderbench --walk consumer of the shared engine splash::Boot)
Branch/SHA: museum/splash, see docs/handoffs/museum-splash-2026-11-30.md for each stage SHA
Architecture/API: splash::Boot Hooks stepUntil / stepProgress / overlayFades (engine, opt-in); Bench::initStep
Changed paths: docs/features/renderbench-loading-screen.json changed_paths
Tests: see the stage handoff (Mac queue splash-N, Windows CI museum/windows-splash)
Risks: STRATA hall publish is one long owner-thread call inside the warm-up
Next: see the stage handoff
