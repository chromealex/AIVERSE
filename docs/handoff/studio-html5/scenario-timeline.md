# Simulation Profiler · Scenario timeline · 2026-12-03

ScenarioTimeline mounts in ClinicalWorkspace above TimeSeriesView, keyed by project.
studio.op routes scenario_timeline_preview through the simulation_profiler
allowlist. The native project check precedes the read-only Workspace operation.
No new bridge, document state, global styling or simulation clock was introduced.

Run example on a two-player project. Check three tracks, step, add a bookmark,
export, rewind, reopen, then click a journal row. The displayed checksum must
match the requested branch and tick. exerciseTimeline in apps/studio-web/tests/
scenarioTimeline.ts drives this sequence and verifies 24 controls at 240, 300,
360, 670, 671, 920 and 1400 px. Minimum measured gap in Chrome was 8 px.
The screenshots in docs/devlog/media/2026-12-03-physics-timeline use the real
component with a local MCP process. See docs/evidence/timeline-host.txt for
the separate macOS development host run and docs/scenario-timeline.md for limits.
JSON is copied explicitly. Closing the panel discards unsaved notes.
