# Lockstep frame interpolation, #624

Owner network, base cec3f65ba501b99f70aa7642b6494677e40be8cb.
Follow-up to lockstep-module L4-L5, roadmap lockstep-render-alpha.

The session accumulates elapsed time and advances Simulation by explicit
ticks. GameClient currently samples the single-player accumulator online.
Plan to expose the session fraction for presentation only, bound it to the
last known tick and test intermediate frames, stalls, clock rate and late
confirmation with both snapshot strategies. Leave gameplay, authoritative
input, local play and replay timing unchanged. The reported project camera
script is outside this checkout. No tests run at planning time.

## 2026-12-16, session time for the network frame

Implementation cf28df0a740d44cb4b205f396edf310a1765e498. The planning
commit is 650a27e909335d3efac974778e4714072f80332c.

- engine/net/Rollback.h and Rollback.cpp expose renderAlpha() using the
  session accumulator after server pacing, speed scaling and explicit steps.
  Clamp to [0,1] during a stall or when multiple ticks are still queued.
  This reads one scalar for presentation and does not change simulation state.
- apps/client/GameClient.cpp takes that fraction on the network branch only.
  No change to Simulation::advance, the replay clock, input, events or Lua.
  See docs/lockstep.md. The project camera script named in the issue is absent.
- tests/ecs_cow_rollback_session_test.cpp checks two intermediate frames
  at 60 Hz with a 20 Hz simulation, unchanged checksums, a full prediction
  window, catch-up, stop and resume, half rate and the remainder after a late
  correction. It runs both deep and incremental snapshots.

Mac Debug, deterministic numeric mode, existing quick build in this checkout.
Before changing engine code the new intermediate frame check against
sim.alpha() failed at std::abs(alpha-expected)<1e-9. With the session fraction
the regression passed. The added full-window case passed as well.

```sh
cmake --build "$ROLLBACK_BUILD" --parallel 3 --target aiverse_ecs_cow_rollback_session_test aiverse_net_tests
ctest --test-dir "$ROLLBACK_BUILD" -R '^ecs_cow_rollback_session_test$' --output-on-failure
```

[Recorded commands and SHA](../evidence/lockstep-render-alpha-624.json)
and [log](../evidence/lockstep-render-alpha-624.log.txt). CTest passed 1/1.
All five focused network cases passed 69 checks, including spectator rollback,
reconnect, pause and rate changes. AppleClang syntax check passed for the
client. Site check passed 294 entries. No linked client frame capture,
project-specific camera run, full Mac quick on this revision or device
matrix yet. Earlier module reports remain historical. Next, check a live
match with the reported project, refresh the module evidence and verify
the final merged tree.

### Integration with main 25a0faacfc, 2026-12-16

Sync d9e3ccb711608d6b9bdae590757bd6770d220ce2 retains main GameClient
changes together with online render alpha and regenerates the devlog
feed. Site data passed for 298 entries. Partial audit passed. Strict
audit has 36 diagnostics including historical module reports, Studio,
platforms and publication. On 711e542015 Windows aiverse_net_tests
passed in 41.81 s. Four separate failures are tracked by #622. Recheck
the new CI, live match and combined Mac gate before squash.

### Mac Lockstep checks at ed9f4e53b077c71eb75d4ac84d9a784876862144

33295420b3260064b0e6a8adc10db0d45cf24871 records the following in
docs/features/lockstep-module.json and docs/evidence/lockstep-*-627.

- The protocol filter selected zero checks, so the first focused probe
  rejected it. The complete aiverse_net_tests run passed 1016 checks,
  including lockstep compatibility and the real transport scenarios.
  The rollback parity fixture passed as well as GameClient.cpp syntax.
- MCP verified a real replay over 1200 ticks, 60 checkpoints and 580
  sections at tick 400. All five Lockstep tools matched the registry.
  The invalid replay was rejected. Numeric, catalog and genre guards
  passed against their existing baselines.
- Studio Web type checking passed. Of 534 tests, 529 passed and five
  were skipped. Native Studio opened a disposable project without
  taking focus. editor_ui_state confirmed the Lockstep panel. The
  first screenshot request exceeded the local 90 s wrapper. Retrying
  with the MCP response budget returned the 1280x800 capture in
  docs/evidence/lockstep-studio-window-627.png. Inspection confirmed
  project mode, replay verification, desync reporting and comparison.
- A live two-browser match, all platforms, publication and the full
  Mac quick run are still pending. Recheck source-dependent reports
  after the upstream SIMD integration.

### Integration with main 67f600ec70, 2026-12-16

Handoff 59c77a5c7263c13b0ef7ee43936358723c275edd covers the Mac run
on ed9f4e53b0. Sync 05632e0803bd0a571dafc3e67c9e1ca3dbd4557c preserves
the SIMD changes and regenerates docs/devlog/live/site.json. Site
validation passed for 298 entries. Partial compliance passed. Strict
compliance reports 32 diagnostics including platform coverage, publishing,
and stale reports after the CMake and feed changes. The test records above
are evidence for ed9f4e53b0 only. Repeat on the final tree, including
the live match and Mac quick, before requesting integration.
