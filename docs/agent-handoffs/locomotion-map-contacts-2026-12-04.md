# 2026-12-04 • Map contacts for character locomotion

Owner locomotion, branch codex/locomotion-map-contacts-dec04. Implementation 4c93fb123cb8acb43e3bcccf744fe0123f601e2e after plan 6afb14689 (docs/devlog/systems.json, docs/features/locomotion-map-contacts.json).

The server and prediction use the same immutable authored map contacts. NEREID parses fixed-point surface data once on setup. A nearer solid box blocks reaching a marked ledge. Studio exposes Allow ledge grab on Box Collider with its existing revision and history handling. MCP uses actor_get and actor_set.

## Changed files

- CMakeLists.txt
- apps/editor/EditorEntityAdapter.h
- apps/studio-native/StudioSession.cpp
- apps/studio-native/tests/StudioSessionTests.cpp
- docs/agents/feature-policy.json
- docs/features/locomotion-map-contacts.json
- docs/fps.md
- engine/actor/ActorComponents.h
- engine/actor/ActorModule.cpp
- engine/actor/ActorModule.h
- engine/actor/ActorMotor.cpp
- engine/net/authority/Session.cpp
- engine/net/authority/Session.h
- engine/world/LocomotionMap.h
- engine/world/NereidContactManifest.h
- engine/world/NereidWaterManifest.h
- skills/gameplay/aiverse-character-locomotion/SKILL.md
- tests/fps/locomotion.inc
- tests/fps/tests.cpp
- tests/fps/locomotion_mcp.py
- tools/mcp/audit_registry.py

## Verification

- Apple Clang syntax checks for movement, session, test and NEREID presentation headers passed. Debug build with address and undefined behavior sanitizers passed. aiverse_fps_tests --locomotion-only passed again after rebuilding ActorMotor. Covered manual and automatic grab, occlusion, release, climbing, translated and disabled water, submersion, exit, invalid tags, save/restore, COW replay and loopback prediction.
- Studio Web npm run typecheck, npm run build, npm run test:web passed (323 tests). Python unittest discovery in tools/studio passed 55 tests. Skills and libraries catalog checks passed (310 and 162). Manifest structural check passed.
- Native Studio inspector and MCP runtime, remaining CTest, visual acceptance and merged-tree gate pending. Keep roadmap in progress.

Compatibility. The opt-in locomotion rules enable map sampling. Existing ladders remain on the existing path. No save or wire fields added. Ledges require static axis-aligned boxes. Swimming samples authored depth, excluding live surface animation.

Next run the native inspector and MCP round trip with invalid edits and history, finish CTest and verify the integrated tree.
