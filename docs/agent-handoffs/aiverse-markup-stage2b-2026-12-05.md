# MARKUP Stage 2B — image and local agent bundle

Branch: feature/aiverse-markup. Previous HEAD effb2c62a74c801ed8b6c082119635138464a4d9.
Implementation: 1dce75764c5961f3fd7677ca8a2d71f62534e589 (image raster), c0fb59c08dc3a76410dda1967b00b3e9a713d8b6, 40b3a70c0a7d6a18c9bf99bc2f34e0ae695826e4, bef56f68f544f96ddb6728591e4d2f8dc2ff7a38, c536cef0ac2eb0afd842d5e9a548899f4eb0aaba (clipboard), a6a3e971410fdce02be2ed7c83e5e7510d1e030b, eff53059b26b42f136ccd72184cd989436d77b1e, 998ff6bf22d467a99345741542bae256517efed1 (context and UI).
Fixture: 1eb1629f12ecb9532d81d8cb2582ea1ec9b2bdf8. Manifest e96893c2b53511528fa8675776c5423e408ee119; docs c85b672f5c6c697c486bb071225b7bc364202d48.

Changed files: engine/markup/MarkupImage.h, MarkupSession.h; apps/client/MarkupDebugHost.h, main.cpp; engine/platform/Platform.h, macos/PlatformMac.mm, ios/PlatformIOS.mm, windows/PlatformWin32.cpp; tests/markup/markup_session.cpp; docs/features/aiverse-markup.json; docs/markup.md.

Implemented copy-image action via portable bounded rasterization of the frozen RGBA image with marks and existing LENS PNG encoder. Original bytes are retained only during the session. Both exported PNGs are scaled to at most 1600 pixels on the longer side. Save bundle writes task.txt, original.png and marked.png into a staged directory under the app user-data markup folder, then renames. No uploads. Native PNG clipboard source on macOS, iOS and Windows; separate text and image pastes. Unsupported Android/Linux/Web image clipboard returns false; local bundle fallback is not necessarily externally accessible on mobile. Text includes local runtime map index; no guessed ECS identity or camera metadata. Existing authoritative pause is unchanged.

Tests NOT RUN. Added portable fixture cases for raster dimensions, pixel marks, immutability, invalid inputs, PNG signature, and map-index serialization. No checkout/build, CTest, packaged Debug/Release, OS clipboard, device or real visual acceptance. No main merge or publication. Platform adapters remain unverified. Clipboard text may contain developer-authored private content; review before sharing. 

Next: Android image sharing/clipboard with restricted URI and explicit user gesture, other local-host adapters, exact frame ECS/camera diagnostics and provenance, capture-slot arbitration, test registration and hardware acceptance. Keep Release exclusion and no automatic agent execution. Do not mark the roadmap done until these gates pass.
