# XR 5.0 • X10b/X10c and X8f follow-up

Roadmap inputflow/xr-ar remains in progress for 5.0.0. The remaining platform checks are listed in docs/agents/xr.md.
Continued claude/project-thread-0lvhp4 at a70561082c15bcee3486534f02c4948453f058b5 after checking 197 linked worktrees and four open PRs.
The previous commit was in main as #606. Merged main 5e16bb08056b090641b4e183bd44704665a82990 into the branch at 5148d86626af6dd86bac43850ab6bc7db184388a.

Verify the registered tools in a built standalone MCP and native StudioSession using synthetic recordings. Check the five readers on live ECS pools through StudioRuntimeInspect, the InputFlow simulator and the ARKit translation unit after the unified images() change. No camera, microphone, mobile device, or XR runtime is needed for these checks.

Pre-fix regression on the existing Mac aiversemcp binary using a reversed three-frame recording returned trackedSeconds = -3 instead of 2. Use the ordered ArRecordedBackend frames in the summary to align recording playback and tool output. Two XR read operations also lack the Studio read-only flag.

## Stage X10d

Plan d04391f7bbe17c71f19843681077aceb63df57d4. Code 95d10fa988d1592f6132790c22b228f913de2518.
The native runs in docs/evidence/xr-5-native.json were repeated from the clean code commit.
B is the compatible Mac build of the base. M holds isolated test binaries built using those same libraries.

- engine/xr/ArSession.h exposes the stable sequence of recorded frames to engine/xr/XrTools.h. No second parse or sort. Reversed timestamps now give 2 tracked seconds in the same 3-second test recording. tests/xr/xr_tools_tests.cpp passed in fixed and float modes.
- tests/xr/mcp_recording.py and CMakeLists.txt add xr_mcp_recording. The relinked standalone aiversemcp passed the three XR calls, hit before/after detection, invalid recording and zero direction refusal and project containment. CTest 1/1. Registry 718 tools, 35 required families including xr, no mismatch.
- apps/studio-native/StudioTools.h now marks all three reads. apps/studio-native/tests/StudioSessionTests.cpp and StudioXrContract.h check studio.ops and studio.op, no revision or undo change and actual component readers for XrRig, XrGrabbable, XrHeld, XrTeleporter and XrWorldPanel, including removal. Fixed a test constructor error before the run. The native --xr session passed. No WebView or headset UI capture.
- InputFlow XR simulator, rig, grab, teleport, world UI, panel view, fake haptics, AR session, native mapping, recorded AR probe, WebXR protocol and fixture packing all passed. Compute twin and numeric mode checks passed.
- ArKitBackend.mm compiled to an arm64 object with ARC and iPhoneOS SDK 26.2 after the images() change. No device launch. Earlier iPhone tracking, camera and LiDAR findings on other commits remain in docs/agents/xr.md. They do not prove on-screen occlusion on this commit.
- No camera, microphone, phone or headset access. Still open are Android OpenXR hosting, hardware focus/hand/controller checks, ARCore device validation, on-device occlusion and timing, Windows and headset browsers. The Studio tools expose recorded-data queries. No separate AR timeline or ArAttached fields were verified at this stage. No main integration or publication.

## X10e plan

Review of b9b831daef4a3e0b3589244f3e7166017f917d24 found two manifests with runtime disabled despite engine paths. Correct the traits for xr-inspectors and xr-tools. Complete the missing read-only ArAttached fields through the same component inspector. Preserve unsigned anchor IDs as strings for WebView clients, expose metres and turns, and verify removal.

## X10e verification

Plan e43383ad5ad3d2a5f80efc606cebc1b816924f39. Implementation d1efd2fb6333557c0ab403b4e6597d342b7f2f73.
The recorded rerun from this clean commit is docs/evidence/xr-5-attached.json. The earlier X10d report stays in history.

- engine/xr/XrTools.h and apps/editor/core/XrOps.cpp expose the read-only ArAttached client component in the existing inspector. Its opaque anchor ID is text, its offset is in metres and yaw is in turns. No changes to ECS ownership, saves or AR tracking.
- tests/xr/xr_tools_tests.cpp checked all field kinds and an ID above the JavaScript safe integer range in both numeric modes. apps/studio-native/tests/StudioXrContract.h exercised six real component readers, exact anchor ID, position and rotation values, removal, and read-only Studio operations. Rebuilt native StudioSession and aiversemcp with XrOps before repeating the recorded checks. CTest xr_mcp_recording passed.
- A clean partial audit covers four XR manifests after correcting the runtime traits. Hardware, WebView capture, standalone AR timeline and performance checks remain pending at this stage. No physical device or AV input was used.
