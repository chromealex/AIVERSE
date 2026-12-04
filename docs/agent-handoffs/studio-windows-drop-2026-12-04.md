
## WebView2 and native Scene • 2026-12-04

Head 92826a4d29c455301a1a66613f59761d22e2dea5

- apps/studio-native/win/Main.cpp
- apps/studio-native/win/SceneDropTarget.h
- docs/agent-handoffs/studio-windows-drop-initial.md
- docs/agents/feature-policy.json
- docs/devlog/systems.json
- docs/features/studio-windows-drop.json
- docs/handoff/studio-html5/windows-drop-2026-12-04.md

Uses the existing Assets DOM attributes and WebView2 File objects, up to 64. Model and rules payloads route to the same StudioHost handlers as on Mac. Other GPU windows do not register as drop targets. Next compile on MSVC/MinGW, then verify main/floating panel imports, file navigation cancellation, DPI scaling and Scene placement with undo on Windows.

Tests not run. Combined verification follows the implementation batch at the user's request.
