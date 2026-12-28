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

A real iPhone, universal links and the appsflyer plugin, x86_64 Mac, the extra suites of `run-tests.sh`.

## Follow-up: panels and on-screen controls

On an iPhone 17 the status panel of fps_arena covered part of weapon button 1, and the list of racers ran into the stick. The
panel text now fits before the first button of the top row, and the list ends above the stick (`TouchControls::topRowLeft`,
`stickTop`). Checked in headless Chromium at 874x402 with the insets of that phone set by hand, and with
`aiverse_hosted_view_tests`. Not looked at again on the simulator. A fix in the language of its files.

`nereid_sea_renderer` was fixed separately in 44a109f84d.

## Android phone: controls and frame times

Source 7d4716ccbf (the tree of main 5d7e130bd5). Release APKs, arm64, `aiversebuild --target android`: fps_arena 416 s, racing 310 s,
voxel_sandbox 402 s. Galaxy A05s (SM-A057F, Adreno 610, 4 GB), Android 15.

Controls:

- fps_arena: `project host: actor` in the log. Move, look, fire, reload and weapon buttons 1-4 work. The status panel ends before button 1.
  After the background the same process goes on and takes touches.
- racing: the list of racers ends above the stick.

Frame times, at least 60 s of play per game after 15 s, time around screenshots left out. Screen 2400x1080 at 60 Hz, rendered at 1200x540 (the
default for a weak GPU), GLES. Percentiles in ms:

| Game | Seconds | fps | Median | p95 | p99 |
|---|---|---|---|---|---|
| fps_arena | 64 | 23.9 | 50.0 | 50.2 | 50.2 |
| racing, driving, two races | 61 | 10.3 | 100.2 | 117.0 | 117.0 |
| voxel_sandbox, walking and turning | 65 | 25.4 | 33.4 | 50.1 | 50.2 |
| voxel_sandbox, digging and placing, ground close | 63 | 18.6 | 50.1 | 66.8 | 66.9 |

Thermal status 0 before and after every run, battery 36-37 C.

Method: present times of the game's layer from `dumpsys SurfaceFlinger --latency`, read about once a second. They are multiples of the 16.7 ms refresh,
so the average says more than the median. The engine's own `AIVERSE_PERF_LOG` windows (`debug.aiverse.env0`) agree: 23-25, 10.1-10.4, 24-28 and 18.5-18.7 fps.
Touches came from a virtual two-finger touch screen (the `uinput` shell command).

The fps_arena player dies within the first 5 to 45 seconds and the match has no respawn. The run in the table used the same project with all weapon
damage set to 1, and the player still died before second 45. After that the game goes on drawing and the bots go on, but the player cannot walk. The normal
APK gave 22-24 fps after the player's death.

Where the time goes: the GPU, and there the pixels. `kgsl` shows it 99-100 % busy in all three, the game thread uses 7-27 % of one core.
With `AIVERSE_RENDER_SCALE=0.25` (600x270, a quarter of the pixels):

| Game | fps at 1200x540 | fps at 600x270 |
|---|---|---|
| fps_arena | 23.9 | 60 (the display limit) |
| racing | 10.3 | 31-34 |
| voxel_sandbox | 18.6-25.4 | 56-60 |

There is no per-pass GPU time in these hosts, so the split between the main pass, shadows, effects and interface is not known. Both hosts set shadow
quality Low and do not use the adaptive quality of `apps/client` (`GameClient.cpp`).

## Next step

<<<<<<< HEAD
Play the games on a real iPhone and fps_arena on an Android phone, measure frame time.
=======
Play the games on a real iPhone. Find which shading makes a pixel this expensive on a weak GPU, racing first.
>>>>>>> origin/claude/mobile-web-hosts-mac
