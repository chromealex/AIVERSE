
## Actor spawn preview • 2026-12-04

Head 64017eefb9b64c5fc95c2422b01cbe751fb14860

- apps/editor/core/StudioPlayTools.cpp
- apps/fps/HostedActorClient.h
- apps/fps/client.cpp
- apps/studio-native/StudioGameSurface.cpp
- apps/studio-native/StudioHost.cpp
- apps/studio-native/StudioSession.cpp
- apps/studio-web/src/panels/GamePanel.tsx
- apps/studio-web/src/types.ts
- docs/devlog/systems.json
- docs/editor-native-ecs-inspector.md
- docs/features/studio-play-mode-review.json
- docs/handoff/studio-html5/actor-spawn-review-2026-12-04.md

Local world-space actor maps only. Existing map entity categories stay unchanged. Spawn capture is separate and opt-in. One full XYZ position from the paused local authority, no remote actors or simulation writes. Reuse map revision, epoch, preview comparison, Undo and MCP. Next verify current-map launch, rejection of invalid stance and stale tokens, apply, undo/redo and restart with the edited map on both hosts. See docs/handoff/studio-html5/actor-spawn-review-2026-12-04.md.

Tests not run. Combined verification follows the implementation batch at the user's request.
