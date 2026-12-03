# Roadmap integration, 2026-12-03

Owner construction and verification. Branch codex/roadmap-integration-dec03, code aeec7df415989febefc5713a963ca9daf20510cc based on main 41cf5f3b6961e56814f6cce23fdf9c6e32124e2a. Includes the construction work through d39fc52e2612e0f8339c2740674e94061415a63a. Changes relative to main

- apps/client/GameClient.cpp
- apps/client/GameClient.h
- apps/studio-native/tests/StudioSessionTests.cpp
- demos/construction-preview/README.md
- demos/construction-preview/game.json
- demos/construction-preview/garden.json
- demos/construction-preview/rules.json
- docs/agent-handoffs/construction-preview-2026-12-03.md
- docs/agent-handoffs/construction-shared-preview-initial.md
- docs/agent-handoffs/construction-web-2026-12-03.md
- docs/agents/feature-policy.json
- docs/devlog/entries/2026-12-03-gameplay-construction-preview.json
- docs/devlog/entries/2026-12-03-world-checkpoints.json
- docs/devlog/media/2026-12-03-gameplay-construction-preview/cold-water.jpg
- docs/devlog/media/2026-12-03-gameplay-construction-preview/placement.jpg
- docs/devlog/media/2026-12-03-gameplay-construction-preview/repeat-built.jpg
- docs/devlog/systems.json
- docs/evidence/construction-grid-20261203.json
- docs/evidence/construction-grid-20261203.log.txt
- docs/features/construction-shared-preview.json
- docs/features/studio-linked-asset-mcp.json
- docs/gameplay-packages.md
- engine/game/GameCore.cpp
- engine/game/MapGrid.cpp
- engine/gameplay/ConstructionGrid.h
- libraries/catalog.json
- libraries/include/aiverselib/gameplay/Construction.h
- site/manifest.json
- skills/gameplay/aiverse-construction/SKILL.md
- tests/tests.cpp

## Results

- Previous world branch 534a921c9f35170a6bb86bf655faac8d8c0a7d86 had tree identity with 41cf5f3b6. Mac quick passed 3 stages in the previous run, 587 CTests passed, six skipped (museum assets, material technique, model triplanar, Prisma, Quake3, LENS). CTest took 1558.96s. All four Release Studio tests passed. Earlier broad debug session timed out on the local CLI fixture. The isolated test and Release rerun passed.
- In native Studio created two generations and verified both. Forked generation one, inspected two entities, cancelled retention, inspected original, then removed only the old generation of the test world. Active generation two verified. No existing project changed. Web Studio had 319 passing tests.
- Metal room probe sample mean RGB 214/11/15 against 15/60/223 disabled. Mirror at 592,332 showed 200/14/11 against 12/12/14, with the object behind the wall clipped. Captured an animated glTF model in the RmlUi image at frames 6 and 26. Mirrors still need a different physical GPU and the animated widget still needs OpenGL review. Asset transfers and catalog tests passed including large GLB relocation, dependency edits, quota and protected undo. Model replacement with a simultaneous parent directory move remains limited.
- New shared history test in Studio checks the filesystem and confirmation, successful undo, stale redo refusal, refreshed redo and restore. Release studio_session passed twice, in 43.06s and 114.51s. The latter and 87 placement checks, gameplay CTest, registry, skills, library and site checks are recorded in docs/evidence/construction-integrated-20261203.json and its .log.txt. One optional gameplay tools test skipped.
- Demo details in construction-web-2026-12-03.md. Rebuilt the public site, 729 pages and 114 entries, verified all 272 rows in nine languages, 224 done, 37 in progress and 11 planned. Footer-only link on 720 pages, zero internal marker matches across 845 files. These are local counts until deployment.
- No format or API migration. Placement now follows authoritative rounding across even and odd footprints. History changes are test-only. MACRO unchanged. No Windows or Android acceptance for this stage.

Next run strict compliance and merged-tree Mac quick, then squash from the exact tested tree and verify Pages deployment.
