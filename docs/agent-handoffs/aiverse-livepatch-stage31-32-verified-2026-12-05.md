# LivePatch Stages 31–32 — Mac verification

Mac arm64 Release job 45-livepatch-stage31-32 ran at HEAD e39fd11bc on feature/livepatch-dec05.
- 6/6 tests passed: livepatch_object, livepatch_asset, livepatch_session, livepatch_material, ecs_real_genre_replay_test, aiverse_deferred_loading_tests.
- Built: aiverse_net_server and the Debug client with Agent Bridge (aiverse_client), RESULT 0.

History:
- Jobs 42 (d2bd5bde7) and 44 (3bd72cb6d) each failed 2 livepatch_object checks.
  - A Remove edit could not be encoded. This was a real bug: the wire form required a component name.
  - A test flipped a bit that was already set.
- Both were fixed in e39fd11bc. In the earlier jobs every other test passed, including livepatch_asset in job 44.

Not covered: GPU/device acceptance (Metal/Vulkan/GLES model reload and retirement, audio on hardware), the MARKUP UI for these kinds, and the merged-tree Mac quick gate.
Next: Stage 33, live data/graph logic reload. The plan is in aiverse-livepatch-continue-stage33-2026-12-05.md.
