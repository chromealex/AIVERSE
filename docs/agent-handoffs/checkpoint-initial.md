# 2.1 Simulation checkpoints

Physics / Simulation, feature/medical_sdk from 7ee417958. Owner-thread Simulation snapshots, Replay and detached project scenarios. Requirements in https://github.com/chromealex/AIVERSE-SDK-Medical/blob/main/docs/medical-sdk-plan.md. Checks deferred until 2.1–2.3 are implemented.

## Stage 2 · 2026-12-03

Physics / Simulation · feature/medical_sdk · registration 3584046e4.
Implementation and tested SHA 9a42c4462c5a8191b49f25bddee7e64bf4f7df6f.
Full and delta groups, retained byte budget, pending inputs, RNG, asynchronous sink and transactional ATB1 restore.
Exact paths in docs/features/checkpoint.json changed_paths. Shared API in engine/sim/ScenarioTimeline.h,
Workspace in apps/editor/core/TimelinePreview.inc, Studio in apps/studio-web/src/panels/ScenarioTimeline.tsx. See docs/scenario-timeline.md.

Checks started after development of 2.1–2.3. The initial test assumed a delta
on a resized command frame. It now checks a stable-size tick and tests
restoration across both kinds. Cold Vite startup needed a longer wait.
Reused the build volume medical-sdk/debug. Built aiverse_scenario_timeline_test,
aiverse_ecs_native_persistence_test, aiverse_inspector_tests, aiversemcp,
aiverse_modeling_cli, aiverse_modeling_tests, aiverse_studio_session_tests
and aiverse_studio. Commands and results in docs/evidence/timeline-mac.json and docs/evidence/timeline-mac.log.txt.
11 focused CTests and 320 web tests passed. Studio Python suite ran 55 with one skip.
Typecheck, build, catalogs, MCP registry, site and three foundation UBSan checks passed.
Native timeline fixture measured 0.05 s wall and 2,998,272 bytes maximum RSS.
Chrome and native WKWebView exercised export, rewind, verified reopen,
playback and event navigation. 24 controls at seven widths, min gap 8 px.
See docs/evidence/timeline-host.txt and docs/handoff/studio-html5/scenario-timeline.md.

Editor limits are four branches and 600 ticks on a copy of the open map.
ATB1 requires identical setup. Export the report before closing Studio.
No Windows, Linux or merged-tree Mac quick run. No main integration.
Next planned item is 3.1 VOLUME. Run the merged-tree quick gate before main.
