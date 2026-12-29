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

## After: quality defaults and governor (HostQuality)

Source 37e05407aa (`apps/client/HostQuality.h`). The same phone, method, touches and projects as in the table above; battery 35-38 C, thermal status 0.

| Game | Seconds | fps before | fps after | Median | p95 | p99 |
|---|---|---|---|---|---|---|
| fps_arena | 83 | 23.9 | 35.5 | 33.4 | 33.4 | 33.5 |
| racing, driving, two races | 76 | 10.3 | 21.8 | 50.1 | 50.2 | 50.2 |
| voxel_sandbox, walking and turning | 63 | 25.4 | 34.3 | 33.4 | 33.4 | 33.5 |
| voxel_sandbox, digging and placing | 63 | 18.6 | 37.3 | 33.4 | 33.4 | 33.6 |

Every run starts at `shadows 1 lights 1 materials 0 resolution 1.000`; only the resolution changes after that. Seconds are from the "start" line:

| Game | Steps | Rendered at |
|---|---|---|
| fps_arena | 0.800 after 11 s (window 40.7 ms), 0.667 after 98 s (30.8 ms); a cut-off run: 0.800 after 9 s | 960x432, then 800x360 |
| racing | 0.667 at once after 15 s (90.7 ms) and 12 s (86.8 ms) | 800x360 |
| voxel_sandbox, walking | 0.800 after 11 s (34.6 ms) | 960x432 |
| voxel_sandbox, digging | 0.800 after 10 s (46.3 ms), 0.667 after 16 s (34.8 ms) | 800x360 |

The two causes in racing (24-58 s after launch, two races each):

| Racing | fps | Mean frame |
|---|---|---|
| before | 10.3 | 97.5 ms |
| starting tiers only (`AIVERSE_ADAPTIVE=off`) | 10.7 | 93.7 ms |
| tiers and governor | 21.8 | 45.9 ms |

So nearly all of the gain is the lower resolution, the starting tiers give about 4 %. The GPU stays 99-100 % busy. Racing is at the lowest resolution
step and still at 22 fps: 94 ms for 0.65 Mpx, 46 ms for 0.29 Mpx, about 0.13 ms per thousand pixels even at the lowest material tier.

Picture and controls, looked at on screenshots at 960x432 and 800x360: no black or missing surfaces, text readable, edges softer. Pressed buttons
light up where the finger is, so touches follow the resolution. All three games go on in the same process after the background and take touches.
In fps_arena and voxel_sandbox the step to 0.667 came about 6 s after the return, at a window of only 24.8 ms, while the measured runs stayed at
0.800 with 26-30 ms for much longer. Whether the pause counts in the governor was not looked into.

## After: mobile shader defines (HostShaderDefines)

The hosts never set the GLSL defines that `GameClient` sets for phones, so the sun shadow was filtered by hand (four fetches and the arithmetic) in
every pixel. `apps/client/HostShaderDefines.h` now holds them for all three hosts. Source 2d3babfa6f, the same phone, touches and route,
1200x540 with `AIVERSE_ADAPTIVE=off`, about 43 s of driving per run:

| Racing | Runs, fps | Mean |
|---|---|---|
| A: as before | 10.6, 10.8 | 10.7 |
| B: without the static light grid | 11.1, 10.2 | 10.7 |
| C: B and hardware shadow filter | 21.1, 20.3, 20.3 | 20.6 |
| D: C and opaque meshes with a program without water code | 20.6, 19.8, 20.0 | 20.1 |
| E: D, shadows off | 25.9 | 25.9 |
| F: D, lights off | 19.9 | 19.9 |
| G: D, `AIVERSE_DEPTH_PREPASS=1` | 20.6 | 20.6 |

The hardware filter is the whole gain. The program without water code (D) gave identical pixels and no speed, so it was removed again; the light grid
define changes nothing here but stays, it shortens shader builds on other phones. Shadows still cost about 11 ms a frame. E, F and G ran once.

Normal game with the governor (source 2d3babfa6f, so with the program of row D, which C shows to be no slower without):

| Game | fps before | fps after | GPU busy | Rendered at |
|---|---|---|---|---|
| racing | 21.8 | 31 | 100 % | 960x432 after 12 s |
| fps_arena | 35.5 | 56 | 89 % | 960x432 after 55 s |
| voxel_sandbox, walking | 34.3 | 57 | 87 % | 960x432 after 11 s |
| voxel_sandbox, digging | 37.3 | 48 | 98 % | 960x432 after 11 s |

One step was enough everywhere; before, three of the four went down to 800x360. A and D look the same on the start line (shadows, road, car,
colours). No shader or GL errors in the log. Part of the fps_arena run is after the player died. In headless Chromium with a phone screen racing and
voxel_sandbox draw and take touches. The final source without the program of row D: compile checks only, not measured again.

## iPhone 15 Pro, 2026-12-29

| Check | cf56ba471e | b6deb0c164 |
|---|---|---|
| Racing, frame rate | 30 (waiting for the drawable at frame start, ~24 ms) | 60, the game asks the system for 60 |
| Racing, player's car on screen, straight road | jumps up to 90 px of 1179 vertically | 0 px |
| Racing, stick left / right | turned right / left | turns left / right |
| Racing, quality steps | two, for no reason | none |
| Racing, background and return | not run | works, touches and 60 fps stay |

The jump was measured on c804301f43, which already ran at 60 fps. Causes: the drawable was taken before the frame's work; cars were drawn at the
newest snapshot (20 a second) next to an interpolated camera; `vehicleInputFromAxes` and the arcade car took the wrong yaw sign. Touches (stick, buttons,
look, two fingers) work in all three games on cf56ba471e. Opponents look even on screenshots and to the owner
playing on the phone; their movement was not measured. No Metal errors on
c804301f43, not checked on b6deb0c164. Linux on the source of b6deb0c164: actor, actor_transport, vehicle and region tests pass (7 of 7), the game links.

All three games of b6deb0c164, about a minute each with touches, fps_arena and voxel_sandbox reached over Wi-Fi:

| | racing | fps_arena | voxel_sandbox |
|---|---|---|---|
| fps, was 30 | 59.9 | 59.6 | 59.8 |
| GPU busy | 69 % | 17 % | 29 % |
| Quality steps | none | none | none |
| Background and return | works | works | works |
| Metal validation errors | none | none | none |

fps_arena: bots kill the player quickly, so most of that minute is the lighter "You are dead" screen; a live fight is not measured. Metal tests on the
Mac: 8 of 8.

After a finished match the status panel of the shooter grew down to the Sprint button. On a touch screen the short notes (reloading, finished,
downed, dead) now share a line. Seen in Chromium with a phone screen, dead and after the
match: three lines, clear of Sprint. Not installed on the iPhone.

## Next step

Frame rate of a live fight in fps_arena on the iPhone; Mac quick on main.
