# Stage 02 follow-up: ECHO in standalone Fledge matches

The [ECHO port record](../agent-handoffs/fledge-sim-process-echo.md)
tracks the branch, base revision, schema and tick comparison, rollback,
test results and remaining native checks. Use `game/process_map.prepare`
before `game/process_echo.install`. The match owns all five ECS pools.
Consumers read the hearing of the completed tick through the existing
runtime. Playback and Studio overlays have no new state.
