
## Movement poses and camera • 2026-12-04

Head f6fd306d6d08da5d87651bbd883a2f44830cb40c

- apps/fps/client.cpp
- docs/agent-handoffs/traversal-presentation-initial.md
- docs/agents/feature-policy.json
- docs/devlog/systems.json
- docs/features/traversal-presentation.json
- docs/motionweave.md
- engine/animation/TraversalPresentation.h
- engine/net/authority/Session.cpp
- engine/net/authority/Session.h

| Subsystem | State | Remaining |
| --- | --- | --- |
| Predicted camera, remote pose and graph parameters | implemented in source | verify motion, blend and life reset |
| Remote snapshot extension | implemented in source | full and delta round trips, visibility, release |

No motor/save changes. Projects with a locomotion block get a versioned content ID and require matching clients. Only active, visible remote poses get sparse records, with no anchor or private input. Auto graphs and baked crowds see a procedural body transform. Authored graphs can layer limb poses. Next capture both movements, including the handoff to ordinary locomotion.

Tests not run. Combined verification follows the implementation batch at the user's request.
