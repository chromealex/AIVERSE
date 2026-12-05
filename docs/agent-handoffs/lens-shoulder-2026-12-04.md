
## Shoulder rig and local character view • 2026-12-04

Head 002e67c0245b4a5817ef4d31c0cee7579205b491

- apps/fps/client.cpp
- apps/studio-web/src/panels/LensCameraPanel.tsx
- docs/agent-handoffs/lens-shoulder-initial.md
- docs/agents/feature-policy.json
- docs/camera-behaviors.md
- docs/devlog/systems.json
- docs/features/lens-shoulder.json
- docs/handoff/studio-html5/lens-shoulder-2026-12-04.md
- engine/render/CameraRig.h
- engine/render/CameraShoulder.h
- engine/sim/CameraRigComponents.h
- engine/sim/CameraSceneAsset.h
- skills/gameplay/aiverse-follow-camera/SKILL.md

| Subsystem | Status | Remaining |
| --- | --- | --- |
| Shoulder rig and local avatar | implemented in source | rig and saved-map round trip, wall occlusion, respawn, capture |
| Dynamic obstacles | partial | depends on the obstacle query provided by the host |

Appended rig mode preserves numeric IDs 0–6. Existing views opt in explicitly. Uses the existing view-relative collider set and presentation ECS. No gameplay or input changes. Next verify obstacle clearance on both sides, switching views and loss of the rig target.

Tests not run. Combined verification follows the implementation batch at the user's request.
