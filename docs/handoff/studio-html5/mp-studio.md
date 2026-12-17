# Place multiplayer in Studio Game, 5.1.0

Implementation 719eb75fb85b9267f0cb76c2376aad41ab562e3f.

- `apps/studio-web/src/panels/GamePanel.tsx` and `PlaceGroup.tsx` expose the bundled Place sample through standard Studio widgets. Start a dedicated server and two client windows, wait for both, reconnect client 2 or stop only this group. No physical input mappings were added.
- `apps/studio-web/src/types.ts` and `mock.ts` define the typed bridge and desktop-only restriction. Actor listen and connect stay independent.
- `apps/studio-native/StudioHost.cpp`, `StudioHost.h`, `StudioPlaceGroup.h`, `mac/Main.mm`, `win/Main.cpp` and `linux/StudioSurfacePlatform.h` manage one coordinator and private control directory per launch. GPU-TWIN: exempt — native child process lifecycle and file I/O.
- The coordinator receives `studio --scene SCENE --control CONTROL`. It must publish ready with the UDP port after both players arrive, remove ready before consuming reconnect, restore ready on success, observe stop, and clean its children and private files on parent loss. Start and reconnect time out after 60 seconds. Stop is cooperative. A hung coordinator needs a separate watchdog.
- `apps/studio-native/tests/StudioSessionTests.cpp` adds testPlaceGroup. An isolated AppleClang C++20 harness extracted this test and its fixture helpers. The initial strict compile rejected deprecated u8path. After conversion to UTF-8 paths, compilation with -Wall -Wextra -Werror and the lifecycle assertions passed. Checked duplicate launch, malformed port, readiness, reconnect ordering, stale stop, timeout, failure redaction and cleanup. Staged whitespace and private path scans passed.
- Next, the wave integrator builds the packaged player, native Studio and frontend, then verifies a real three-process session, reconnect, shutdown and screenshots. Those checks and other platforms were not run in this branch.
