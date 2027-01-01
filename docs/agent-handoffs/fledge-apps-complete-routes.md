# Unmodified waypoint example in standalone headless

Implementation 148b1dd6bf.

Built after 2813e52876 with both analysis changes. The test
tests/tools/fledge_headless_director.py now accepts --waypoints collective
and --waypoints complete. The latter runs the supplied project without
rewriting its rules. Neither requests the additional authorizeCapture
runtime, which is not yet available.

Compared both against nemi_headless linked with the original
examples/native/universal_ai/native/WaypointModule.cpp. The two logs
matched through tick 600. Collective ended at 007feb50e9d13f32, the
complete project at 5048b4202d044f5a. The two save files and bot
sidecars matched, each replay verified across hosts with 30 checkpoints,
and both ordinary and shared rollback passed. The CLI smoke test passed.

Remaining project work includes the optional capture channel,
universal_ai_gather, world_processes and project_mechanics. Native
extensions outside this registry and arbitrary Lua still require the
compatibility build. Preserve apps/headless/main.cpp until its remaining
consumers have moved. The external build volume has a quiet window from
00:55 to 05:15 Moscow time on December 30.
