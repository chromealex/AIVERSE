# WebGL terrain, recovery and loading, issue 298

In progress on c6b187f8945b6bdb2fe73ca20b5375c8bbc068aa. Restore the shared boot lifecycle on GPU recreation, validate terrain links during tier selection, use the existing mobile GPU list and move model warmup into map loading. Preserve CSS input coordinates, explicit quality controls, checked buffer creation and native defaults. Verify boot replay, mobile resolution, shader fallback, actual context loss and first map frame on Chrome and physical mobile browsers. No new device support promise.

## Integration d70783cd2a4a73ac791dcd72ba66f34d063084b6

Included in #299. engine/splash/SplashBoot.cpp and SplashScreen.cpp reset prior progress, image cursor, skip and phase on reinitialization. tests/splash/boot_steps.cpp exercises two consecutive device lifecycles. engine/gfx/Gfx.h and gl/GfxGL.cpp allow callers to require a completed link and re-enable anisotropy and parallel compilation per context. engine/view/game/GameTerrainRender.cpp uses that contract in both terrain paths. engine/platform/web/PlatformWeb.cpp keeps CSS coordinates and uses 720 or 540 physical pixels on the short side for coarse touch, with AIVERSE_RENDER_SCALE from 0.25 to 1 and AIVERSE_WEB_MAX_PIXELS as a ceiling. apps/client/ClientLoading.cpp submits model work during map loading even without radius streaming. Outstanding GPU work may still block on draw. No change to saves, simulation or the device support baseline.

git diff --check passed for the stage. Started aiversebuild --target web --config Release --jobs 14 against the installed skirmish template, pack and CMake configuration succeeded. Next check live context loss in Chrome, repeat startup and the Mac suite. Physical phone timing, Safari session exhaustion and the intermittent emulator exit are unverified.

## Follow-up after Chrome recovery on 5b7677bdc69fcbc6384f6dbea9c343d2e4161ae7

Compiled skirmish Web Release, 22 MB. Chrome desktop and emulated touch both rendered tier 1 terrain after forced loss, restoration and reload with a user gesture. Before any interaction Web Audio rejected the pending resume when the first device was closed. Gameplay continued. Handle that lifecycle rejection in the Web Audio backend and repeat without a gesture. No native audio change.

## Audio teardown 7eae27166b428db18c75f5355afc91056f58632b

third_party/miniaudio/miniaudio.h observes the original context when its pending resume rejects. third_party/miniaudio/README.md records the local adjustment. Only closed contexts ignore cancellation. Release CMake configuration stopped in platform/cmake/GenerateNotices.cmake because the source digest and embedded notice offset changed. Re-extract the original license, compare the exact bytes and regenerate notices before retrying.

## Notice audit 573558a72ba243521801f898a6b1adeeb34094fb

Recomputed third_party/notices.json for the edited miniaudio source. The exact 2603-byte license moved from byte offset 4105564 to 4105858, SHA-256 2ca19125fe0d68a91a1fe137c3125e954c541709da15506aad859e23f2b2f43f. Verified old source digest, unique byte match and unchanged remainder. platform/cmake/GenerateNotices.cmake passed. The generated 207119-byte engine notice exactly matches the original Web package prefix. Comparing the entire files also found the expected additional game/SDK notices in the packaged game. Next verify Release, browser replay without a user gesture, and Mac quick.

## Browser acceptance 4d9d144beb1c2ede04f780605aaff7dee1bef961

The superseded 5b7677bdc quick build was stopped before CTest to include updated audio. Built skirmish via aiversebuild --target web --engine "$PWD" --project "$HOME/.aiverse/packages/templates/skirmish" --config Release --jobs 14, recompiled MiniaudioImpl.c and relinked existing objects with the updated archive using the same Emscripten options. The resource pack matched. Real Chrome on macOS played valley map 0 with spectate. Emulated coarse touch without interaction reached the map in 3070.2 ms, restored with WEBGL_lose_context and rendered terrain again, then reloaded in 1066.9 ms. Desktop with a click reached 3499.8 and 1087.2 ms. Both used terrain tier 1. No page errors or INVALID_ENUM. See docs/evidence/aiv298-skirmish-4d9d144be.json, aiv298-skirmish-restore.png and aiv298-*.txt browser harnesses. Map startup logs measure initialization to first frame on this host, not a controlled shader-cache benchmark. No claim about Safari reload pressure or minimum device. Upstream fdceeaedd changes the splash and needs new acceptance.

## Upstream sync ef18e040002b84f95f46fdce4e93457ea8a3ea81

Merged fdceeaedde49dc5f5924f5992df7f5b552893a0e into the integration branch. Kept every policy entry in docs/agents/feature-policy.json. Both lifecycle reset and the new one-time handover of the shell animation clock remain in engine/splash/SplashScreen.cpp. The superseded 4d9d144be quick build was stopped before CTest, and the combined suite was restarted with 10 build jobs and four CTest workers. The pre-sync platform run docs/evidence/aiv298-platform-4d9d144be.json passed Android NDK syntax with and without Vulkan, 7 focused checks, iOS Xcode deployment target 15, Gradle job limits, registry checks, 5 Release cases including boot replay, 3 standalone examples, 4 simulated adb cases and 4 Chrome device profiles. Next rerun on the new intro and verify the branded game under context loss.
