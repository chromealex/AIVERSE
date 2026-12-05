# LivePatch — Stages 36b and 37 handoff and continuation (Mac runs pending)

Branch feature/livepatch-dec05. This continues the Stage 36 handoff (aiverse-livepatch-stage36-relaunch-2026-12-05.md, implementation 6f5d1ffd2).

## Commits
- 78ec7e024: Stage 37, Web on the relaunch path.
  - The client also keeps the bundle in its own user data (Web uses IDBFS; Android/iOS use app data that survives a reinstall of the same package).
  - A bundle written by the same build SHA is left for the rebuilt build.
  - The decision is in docs/livepatch.md Stage 37.
- 2088041b4: merge of origin/main, which brings lua-to-cpp. Native.h/.cpp merged without conflict.
- c21b6fac4: Stage 36b, the MARKUP read model (see docs/livepatch.md Stage 36b). It contains:
  - `LiveEditField::read`, the GameCore readers and `NativeModule::liveEditRead`;
  - `livepatch::objectFieldValues`;
  - `/v1/local-patch` (origin local);
  - `livepatch_patch_state` and `/v1/patch-state` (carry-over state and Logic apply state, with options and parity).
  - The MARKUP coordinator has been told c21b6fac4.

## Evidence (real)
- `pytest tests/agent_bridge`: 32 passed.
- `g++ -fsyntax-only` is clean for:
  - object_patch.cpp, LiveEdits.cpp, Native.cpp and relaunch.cpp after the merge;
  - GameClient.cpp and main.cpp with the bridge defines;
  - GameClient.cpp with NDEBUG (before 36b).
- check_layers, the skills catalog (311), the genre registry and check_feature are OK.
- No C++ test ran in this session. The Mac jobs below were launched but had no logs after about 80 minutes of polling.

## Mac jobs (logs go to done/<name>.log)
- 47-livepatch-stage33-35: Stages 33–35.
  - If it fails, look first at livepatch_hot symbol resolution on macOS (`nm -gU` on the test binary).
- 48-livepatch-stage36: livepatch_relaunch, the Stage 33–35 set and the Debug bridge client.
- 49-livepatch-stage37-web-probe: Emscripten side-module size and dlopen probe.
  - Reports "EMSDK: not found" when the Mac has no emsdk.
- 50-livepatch-stage36b: the same as 48 plus livepatch_object, at the branch tip.

## Next
1. Read the logs, fix failures, and write a verified handoff with the SHAs and the results.
2. Only then send main "ready to squash".
3. Device run on the A05s: reuse the Mac Android acceptance queue (aiverse-buildq scripts behind jobs 06/07-a05s-android-accept).
   - Build the Debug APK with the bridge defines.
   - Write a bundle and run `relaunch.py android-deploy`.
   - Start the app and read files/livepatch/relaunch-parity.json through `adb shell run-as`.
4. Stage 37: decide from job 49. Side modules stay off unless the Debug-only overhead is acceptable.
