# Actor and voxel projects on iOS, Android and the Mac gate

Follows `mobile-web-project-hosts-initial.md`. Branch `claude/mobile-web-hosts-mac`.

## Found and fixed

Every exported iOS game ended at launch on iOS 27.3 (`UIApplicationEvaluateRuntimeIssueForNoSceneLifecycleAdoption`): UIKit of the iOS 27 SDK
requires the scene life cycle. This is older than the project hosts and not limited to them. dff1a1ac06:

- `platform/ios/Info.plist.in`: `UIApplicationSceneManifest`, one scene.
- `engine/platform/ios/PlatformIOS.mm`: `AiverseSceneDelegate` owns pause and resume. The window stays with the application delegate, so a scene
  connected again does not start the game twice. Links are passed on to the application delegate, where plugins add their methods.
- Test `ios_scene_lifecycle` (text only, runs on every host).

Objective-C++ stays here: a fix in the language of its file.

## Results

| Check | Source | Result |
|---|---|---|
| `aiversebuild --target ios`: racing, voxel_sandbox | 8c322a1887 | builds, 219 s and 247 s; racing ended at launch as above |
| `aiversebuild --target ios`: fps_arena | 8c322a1887 with the fix | builds, 278 s |
| The three games, iPhone 17 simulator, iOS 27.3 | the same exports, the two fixed files brought in and rebuilt | own host in the log, controls visible, touches work, same process goes on after the background |
| Links, project with `deeplinks`, simulator | dff1a1ac06 | one cold and two warm links, each arrives once |
| `aiversebuild --target android`: racing, voxel_sandbox | dff1a1ac06 | builds, 498 s and 430 s, arm64 |
| Both APKs, Galaxy A05s, Android 15 | the same | own host in the log, touches work, same process goes on after the background |
| Mac quick, Debug, arm64, `--debug-info none` | ceeffb0f97 | 1128 tests: 1120 pass, 7 skipped, 1 failed |

The failure is `nereid_sea_renderer` ("the bed is learnt a little at a time and then left in peace"), 4 of 4 runs. It fails 3 of 3 on the parent
f41d688234 with the same numbers (bay 0.20, pond 0.17, 304 questions), so it is not from these changes. It passed at c8f3f881a2.

## Not run

A real iPhone, universal links and the appsflyer plugin, fps_arena on Android, frame time on phones, x86_64 Mac, the extra suites of `run-tests.sh`.

## Follow-up: panels and on-screen controls

On an iPhone 17 the status panel of fps_arena covered part of weapon button 1, and the list of racers ran into the stick. The
panel text now fits before the first button of the top row, and the list ends above the stick (`TouchControls::topRowLeft`,
`stickTop`). Checked in headless Chromium at 874x402 with the insets of that phone set by hand, and with
`aiverse_hosted_view_tests`. Not looked at again on the simulator. A fix in the language of its files.

`nereid_sea_renderer` was fixed separately in 44a109f84d.

## Next step

Play the games on a real iPhone and fps_arena on an Android phone, measure frame time.
