# LivePatch Stage 31 — authoritative object edits (implemented)

Branch feature/livepatch-dec05, commit 079521678 (after merging main 601497adf). Owner decision: option A.

## What changed
- engine/sim/LiveEdit.h (new), engine/sim/Command.h (kLiveEditCommand 0x7ffe), engine/sim/Simulation.{h,cpp}: generic registry of typed field writers, spawn and remove; `applyLiveEdit` applies at the paused boundary and records a player-0 command at the current tick; `step()` replays it at the start of that tick. Events are dropped on both paths, and the command never reaches the GameModule. It is refused with a command sink, when another player-0 command is pending for that tick, before setup, for malformed input, for an unknown field, for a stale generation, or when the owner refuses.
- engine/game/LiveEdits.cpp (new), registered from GameCore::setup (grid path) before native modules: Transform.pos (structures refused), Transform.yaw, Unit.hp, Unit.energy, Unit.facing, spawn by rules type id, silent remove (handled by the death owner at the next tick).
- engine/game/Native.{h,cpp}: optional NativeModule::liveEditFields/liveEditWrite registered at load.
- engine/livepatch/ObjectPatch.h (new): parser, adapter, snapshot publication/rollback, expected checksum, objectPatchSchema. Kind::Object is in LivePatchSession.h, engine/agent_bridge/ProposalAuth.h and tools/agent_bridge/store.py.
- apps/client/GameClient.{h,cpp}: Object adapter (hostCanDebug only); checksum check of the expected post-edit or restored state before the paused refresh; one-shot sceneFromSim re-extraction.
- engine/net/server/ServerMatch.cpp: a client-sent kLiveEditCommand is dropped, and the command cannot be used as systemInputType.
- tools/agent_bridge/pack_object.py, tests/livepatch/object_patch.cpp, tests/agent_bridge/test_object_patch.py, CMake target livepatch_object.
- Docs: docs/livepatch.md Stage 31, docs/native-modules.md, docs/agent-bridge.md, skills/core/aiverse-hot-reload/SKILL.md, docs/features/aiverse-livepatch.json.

## Evidence
- Local: `python3 -m pytest tests/agent_bridge` 14 passed. `g++ -fsyntax-only` clean for Simulation.cpp, LiveEdits.cpp, Native.cpp, ServerMatch.cpp, GameClient.cpp, ProposalAuth.h and object_patch.cpp. check_layers OK, genre registry OK, skills catalog OK, check_feature 0 errors.
- No C++ test has run yet. Mac job queued: macjobs queue 42-livepatch-stage31.sh (livepatch_object, livepatch_session, livepatch_material, ecs_real_genre_replay_test, net server, Debug bridge client).

## Limits and next steps
- HostSystems (actor/FPS, voxel) register no writers yet. Owner.player and Unit.type are read-only.
- After a remove, the paused frame still shows the object until the next tick.
- The MARKUP UI for field picking and payload composition belongs to the MARKUP agent.
- Carry-over of a map/config diff is agent-side through livepatch_record_project_patch.
- Next: Stage 32, model and sound uploads.
