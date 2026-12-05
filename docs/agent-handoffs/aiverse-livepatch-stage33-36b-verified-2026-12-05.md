# LivePatch Stages 33–37 — verified on Mac (job 51)

Branch feature/livepatch-dec05. Fix commit 5bdd31434; this handoff follows it.

## Fix (5bdd31434)
Jobs 47, 48 and 50 failed in two tests; all other tests in those jobs passed:
- livepatch_native: "save state with a config reload loads" failed with "corrupt module state".
  - Cause: the module section of the save compared the reloaded config with the setup config.
  - Fix: engine/game/Native.cpp now accepts a reloaded config on load for a module that supports live config. The reloads refolded from the command log and the state checksum (which includes the config) still verify it.
- livepatch_logic: "busy tick refused" failed.
  - Cause: the test injected its player-0 command at another simulation's tick.
  - Fix: tests/livepatch/logic_patch.cpp now injects it at the busy simulation's own tick.

## Evidence (real)
Mac arm64, job 51-livepatch-fix-tip, HEAD 5bdd314343, RESULT 0. These 11 tests passed (11/11):
- livepatch_session
- livepatch_asset
- livepatch_material
- livepatch_native
- livepatch_logic
- livepatch_hot
- livepatch_object
- livepatch_relaunch
- ecs_native_persistence_test
- ecs_native_rts_integration_test
- ecs_real_genre_replay_test

The Debug bridge client (aiverse_client with the bridge defines) also built.

Earlier at c21b6fac4 (job 50), livepatch_relaunch, livepatch_hot and livepatch_object had already passed.

`pytest tests/agent_bridge` in the container: 32 passed.

## Not verified
- Device run on the Galaxy A05s, and iOS.
- Stage 37: the Emscripten side-module probe.
  - Job 87/49 ran before emsdk was installed, so it measured nothing.
  - Job 88-livepatch-stage37-web-probe-emsdk is queued now that emsdk is on the Mac.
  - The Web decision in docs/livepatch.md Stage 37 (use the relaunch path, no side modules) stands until that measurement says otherwise.

## Next
1. A05s relaunch device job through the Android acceptance queue.
2. Read job 88 and update Stage 37.
3. MARKUP draws the parity report and patch state (livepatch_patch_state) in its UI.
