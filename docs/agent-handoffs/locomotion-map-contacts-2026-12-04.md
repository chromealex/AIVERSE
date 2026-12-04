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

## 2026-12-04 • Runtime and authoring acceptance

Roadmap update f82b75b4735942141728f52372c230ff10113bf1 in docs/devlog/systems.json on codex/locomotion-map-contacts-dec04. Runtime and editor files unchanged since 4c93fb123cb8acb43e3bcccf744fe0123f601e2e. No save, map default or protocol changes in this stage.

- Debug ASan and UBSan CTest 7/7 passed: fps, authority_world_persistence, library_genre, ecs_nereid_river_grade_test, ecs_nereid_water_test, ecs_cross_genre_locomotion_test and locomotion_map_mcp. An initial direct library test invocation missed its required root argument. Reran with the correct CTest command successfully.
- Real tools/list and mcp_registry audit matched all 502 tools in 20 required families. actor_get and actor_set tested with rollback on invalid input, Undo/Redo, save and reopen. Native aiverse_studio_session_tests --scene-contacts passed. Both tests/libraries/run.py and tests/libraries/native_consumer.py passed.
- Built aiverse_studio. In the real macOS WebView and Metal scene (1440 × 900), Hierarchy selection showed Allow ledge grab off for the ground and on for the marked box. Unchecked it, observed unsaved state, pressed Cmd-Z, reselected, verified checked, Cmd-S saved with zero errors. Verified true on disk. Narrow dock and other operating systems not exercised.

Next run the merged-tree quick gate, regenerate portable evidence and publish only on success.
