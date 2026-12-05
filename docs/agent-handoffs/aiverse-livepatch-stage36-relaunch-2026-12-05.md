# LivePatch Stage 36 — Android/iOS hot relaunch with preview parity (implemented, Mac run pending)

Branch feature/livepatch-dec05, commit 6f5d1ffd2 (on top of origin/main 298f72736 merged in a426c816d and Stages 33–35).

## What changed
- Owner options on Logic proposals: `livepatch_propose(..., options=["preview","relaunch"])`.
  - The options are covered by the proposal MAC as a last line `options:preview,relaunch` (store.py and engine/agent_bridge/ProposalAuth.h). Without options the message is unchanged.
  - Options are Logic only and in canonical order.
- MARKUP (apps/client/MarkupDebugHost.h):
  - "Check now (preview)" uses the existing transaction; its receipt carries option `preview`.
  - "Rebuild and check from this tick" calls `Authority::relaunchBundle`, uploads the bundle through `DeviceClient::uploadRelaunch` (`/v1/relaunch`) and reports status `relaunch` with option `relaunch`.
- engine/livepatch/Relaunch.h (new):
  - The LPRLN1 bundle (encode and decode with strict checks).
  - `recordParityTrace`: a preview run over N ticks, then an exact `loadState` restore, so the preview is never persisted.
  - `compareParity`, the report JSON, `relaunchSnapshotPortable` (refuses an active `code:<id>` swap), `relaunchRestored` and `relaunchParity`.
- engine/livepatch/NativeParity.h (new): `native:<id>/<key>` probes over NativeState.
- engine/sim: `Simulation::stateChecksum()` (the checksum without live data marks).
- engine/game/Native.h: `NativeModules::ids()`.
- Client (apps/client/GameClient.{h,cpp}, main.cpp, MatchFiles.h):
  - `livePatchRelaunchBundle` writes the match save and the preview trace.
  - `livePatchRelaunchStep` consumes `<user data>/livepatch/relaunch.lprl` once (or `AIVERSE_LIVEPATCH_RELAUNCH`).
  - The restore goes through `openMatchFile`. A rules content change is allowed only for this restore.
  - The client pauses at the bundle tick and writes `livepatch/relaunch-parity.json` and the log line `LIVEPATCH RELAUNCH PARITY`.
- Bridge (tools/agent_bridge):
  - store.py: `options` and `choice` columns, upgraded in place on older stores; table `bridge_relaunch`; `submit_relaunch`, `get_relaunch` and `mark_relaunch` (uploaded → built → restored with the parity report); history and quotas.
  - server.py: MCP tools `livepatch_get_relaunch` and `livepatch_mark_relaunch`.
  - device_http.py: route `/v1/relaunch` and the optional `option` field on `/v1/receipt`.
  - relaunch.py (new): inspect, fetch, android-deploy (adb run-as into the app's files/livepatch) and report.
- Tests:
  - tests/livepatch/relaunch.cpp and relaunch_v2_module.cpp (CMake `livepatch_relaunch`): v1 build plus data preview against the rebuilt v2 build, same snapshot, MAC options.
  - tests/agent_bridge/test_relaunch.py and test_device_http.py.
- Docs: docs/livepatch.md Stage 36, docs/agent-bridge.md, the hot-reload skill and the feature manifest.

## Evidence (real)
- `python3 -m pytest tests/agent_bridge`: 30 passed.
- `g++ -std=c++20 -fsyntax-only` is clean for:
  - tests/livepatch/relaunch.cpp and relaunch_v2_module.cpp;
  - engine/sim/Simulation.cpp;
  - DeviceClient.h with the bridge defines;
  - apps/client/GameClient.cpp in Debug (with the bridge defines) and with NDEBUG;
  - apps/client/main.cpp in Debug.
- check_layers OK, skills catalog check OK (311), genre registry OK, check_feature 0 errors.
- No C++ test has run yet. Mac job `48-livepatch-stage36.sh` is queued. It builds and runs livepatch_relaunch together with the Stage 33–35 set, then builds the Debug bridge client. Job 47 (Stages 33–35) had no log yet when this was written.

## Limits / next
- Device run on the Galaxy A05s not done. It needs a Mac job that does these steps in order:
  1. Build and install the Android Debug client with bridge defines for a project with a native module.
  2. Write a bundle (desktop client or test) and run `relaunch.py android-deploy --package <pkg>`.
  3. Start the app.
  4. Read `files/livepatch/relaunch-parity.json` with `adb shell run-as <pkg> cat`.
- iOS: build-only; no device copy is automated.
- No gameplay-Lua preview owner exists. Previews are the Stage 33 data owners only.
- The parity report is not drawn in MARKUP; it is a file plus a log line.
- The parity trace runs without bot commands on both sides. Bots and other client-injected commands during those ticks are not modelled.
- Stage 37 (Web side modules): not started; see aiverse-livepatch-continue-stage36-2026-12-05.md.
