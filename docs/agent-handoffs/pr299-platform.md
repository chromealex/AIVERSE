# PR 299 platform verification

On 83649fff4548046e2f7a4a77b0e36e3f60152c85 the fresh Emscripten Release build completed. docs/evidence/pr299-web.json and its log show an unrequested context loss and successful recovery before the first map frame. The cold-start assertion expected zero restores and timed out. Repeat both browser profiles against the same hashed files without changing the checks.

At b4d265329 the unchanged browser run again restored a context before first load and failed its exact counter assertion (docs/evidence/pr299-web-retry.json). A diagnostic relink with exception messages then forced another context loss after real terrain draws. It reproduced a GameView reload logic_error about a foreign presentation device. Keep that rejection while the view is live or shutdown has failed. Clear the completed binding and avoid deleting invalid GL objects after restore. Verify a second, distinct FakeDevice and rerun both Chrome profiles.

### View lifetime fix
81586c3c07436bb9039fd3e1a1fe6aaa4b7cdb6f changes engine/view/game/GameView.cpp, engine/platform/web/PlatformWeb.cpp and tests/deferred_loading.cpp. The diagnostic exception was GameView rejecting a new device after successful teardown. Keep both the live-owner and idle-failure refusal, then release the view lease and pointer at the end of shutdown. Storage completing during context loss now defers initialization. git diff --check passed. Next run the two-device native test and WebGL loss and restoration.

The 1210abb5b build again observed an unsolicited loss before the first map frame (docs/evidence/pr299-web-lifetime.json). Recording the initial generation separately showed successful recovery after a second, deliberate loss and a reload. The console still contained 228 invalid deletes, so this attempt is not accepted. Next require balanced loss and restore events, exactly one additional forced restoration and renewed terrain draws, with INVALID_OPERATION included as a hard failure.

### Recheck after construction sync
6a2268affebb15c95aac8d7d28eb6f5b07884f6f records docs/evidence/pr299-web-main.json. Chrome Release skirmish cold, restored and reloaded terrain draw counts were 24, 60, 20 in each profile. Each forced loss was followed by one restoration. See docs/evidence/pr299-views for scripts and captures. Touch is emulated.
6159ecfca64fc44d3fb8ec1f7fc70410cfabeaee records docs/evidence/pr299-platform-main.json. API 26 NDK syntax both ways, iOS 15 generated Xcode target, job limits, synthetic Windows SDK/serial selection, Release and browser probes passed. A host child-process fixture used the Android exit branches with simulated devices. Each of six combinations exited 0 twenty times. Failed waits retained the owners and skipped exit handlers. Timings include spawn, exclude driver cost. This is not a physical S7 exit test.
Gallery and closeups under docs/evidence/pr299-views are historical M3 Ultra readbacks from 5e0c8f102 before the binding-order repair. Oak is the isolated leaf from the original mesh. Browser museum is the pinned site version, not a new production publication. Next verify asset hashes and registration, then run strict checks after the full gate.

### Museum asset integrity
2469e8c59f37f344f6a9bc04e08d6fb8f44546f4 records docs/evidence/pr299-site-registration.json. Local and hosted CTest metadata matched. A direct comparison failed for index.html because tools/site/web_demos.py versions it. Verify both the raw hash via unversioned_index and exact reapplication of versioned_index, plus unchanged bytes for the other 79 files.

### Pinned site and physical renderer
b332278b5f48f3de65479a8abef8922e04b1e5e0 records docs/evidence/pr299-site-main.json. Site check passed 119 entries with zero errors. All 80 files matched the pinned browser build after confirming an exact index round trip. Persistent Chrome cold/repeat took 117010/62712 ms under load with 148638891/0 startup bytes. These are local measurements. Native Metal is a separate renderer. Five frames per M3 Ultra camera had median GPU times of 11.592 ms for Hall4 glass, 2.081 for DarkRoom, 21.965 and 14.778 for portraits and close-up, and 6.559 for Corridor lights. No Windows rendering or WebGL compute lighting parity claim.
8e113b4c523c381f4367610c4c5de6bde8e4ef5a records docs/evidence/pr299-metal-joined.json. docs/evidence/pr299-views/metal-native.txt extracts individual PASS messages from that run's CTest LastTest.log before the standard gate. Includes actual native jitter history, STRATA paired cluster history and residency, focus blur, pooled MDI and GPU ICB. Next combine the Mac quick and focused checks, then audit the full tree.

### Authoring and package recheck
e5c1c588740b9151a805522338dbc0d2e19fd607 records docs/evidence/pr299-authoring-main.json and its log. Ran strict Clang checks, graph and material schema tests, terrain/sky stdio persistence, mocked-host browser inspector with source comparison, material bake/assignment, site and catalog, VIVID bake, moss, coast and packaged museum verification. M3 Ultra capture timings reuse the explicitly identified earlier frames. Next run the owner CTest subset and strict audit.

### Route synchronization
af91779aa95c6ad23f514a20c7a045855f838cb1 incorporates 46aa2a080. Resolved docs/agents/feature-policy.json with both building-room-route and all integration registrations. JSON parse passed. Repeat platform, site, authoring, browser and Mac checks on the new base.

### Current source 28e1451832b00ef3505bd13eea66534b66416143
845fe5a10e5e6898aa5f3c649cf046303450be86 records docs/evidence/pr299-fixed-platform.json and log. Clang symbols, MinGW terrain objects, NDK variants, Xcode deployment, 120 host shutdown paths, release/standalone tests, mock devices, GL probes, CTest environment selection, 80 pinned files, 119 site entries, inspector and MCP, authoring, museum validation, and both Chrome profiles passed. After one forced loss each profile drew 64 terrain calls after recovery and 24 on repeat. See docs/evidence/pr299-views/fixed-*.png. This retains the previously documented physical-device and pinned-build limits.
21910a1fd0f7eebcfebabb0eb9c030e1eeeb5668 records docs/evidence/pr299-fixed-metal.json. All 9 physical tests passed in 356.86 seconds. See docs/evidence/pr299-views/fixed-metal-details.txt for individual fixture lines. Next check default quick, owner tests and hosted Linux on the same source.

### Lift and interface integration
05018b5a4bd9d6a3b4e9f42b60052ae6daa4d777 includes e9002c897. The only conflict was docs/agents/feature-policy.json. Compared all entries with both parents and preserved each value. Kept newer upstream registrations first to avoid repeated conflicts there. Recheck merged source, platform and site before squash.
