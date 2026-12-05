# LivePatch Stage 33 — live data and rules reload (implemented, Mac run pending)

Branch feature/livepatch-dec05, commit c278bc8d7 (after merging main d14835457 in a9e9affe0).

## What changed
- engine/sim/LiveData.h (new): generic live data owners (save, pure fold, install with a live/restore flag), chunked recording of the payload as player-0 kLiveEditCommand commands with op 4 (32,000 bytes per chunk, at most 1 MiB, content hash), reassembler.
- engine/sim/Simulation.{h,cpp}:
  - registerLiveData, checkLiveData, applyLiveData, liveDataState and liveDataChanged.
  - Replay reassembles the chunks of a tick and installs the reload.
  - SimSnapshot::liveData lets loadState restore the owner state.
  - deserialize refolds the reloads in the log and installs them without migration.
  - The checksum includes every target whose state differs from its base.
- engine/game/LiveRules.h (new) and LiveEdits.cpp: the GameCore `rules` tuning owner.
  - The payload is a set of type field values.
  - Each change re-runs loadRules on the setup rules JSON with the overlay and requires the same structure.
  - Tunable values are copied into the live Rules in place.
  - rulesTuningSchema is the read model.
  - GameCore keeps the setup rules JSON (liveRulesBase_).
- engine/game/Native.{h,cpp}: modules opt in to a `native:<id>` config reload with NativeModule::liveConfigSupported and liveConfig.
- engine/livepatch/LogicPatch.h (new): the Kind Logic adapter and logicPatchTargets. Kind Logic was added to LivePatchSession.h, ProposalAuth.h and store.py.
- apps/client/GameClient.{h,cpp}: the Logic adapter is built when hostCanDebug(). It feeds the expected checksum to the paused refresh and keeps the display rules tuning in step.
- tools/agent_bridge/pack_logic.py; tests/livepatch/logic_patch.cpp (CMake livepatch_logic); tests/agent_bridge/test_logic_patch.py.
- Docs: docs/livepatch.md Stage 33, docs/agent-bridge.md, docs/native-modules.md, the hot-reload skill and the feature manifest (traits.simulation is now true).

## Evidence (real)
- `python3 -m pytest tests/agent_bridge`: 19 passed.
- `g++ -std=c++20 -fsyntax-only` is clean for Simulation.cpp, LiveEdits.cpp, Native.cpp, GameClient.cpp and logic_patch.cpp.
- check_layers OK, genre registry OK, skills catalog check OK, check_feature 0 errors.
- No C++ test has run yet. The Mac job is queued as 47-livepatch-stage33.sh. It runs livepatch_logic/object/asset/session/material, ecs_real_genre_replay_test, ecs_native_persistence_test and ecs_native_rts_integration_test, and builds the net server and the Debug bridge client.

## Limits
- Rules tuning does not migrate object state, and values that other owners copied at setup keep their setup values.
- No Universal AI graph target exists, because that runtime has no running-simulation binding yet. Mechanics config targets have no owners yet.
- InputFlow and UI data stay with their presentation owners (Kinds Ui and PresentationSettings).
- No MARKUP UI for Logic exists yet; the MARKUP agent owns it and reads logicPatchTargets and rulesTuningSchema.

## Next
Stage 34: generate a C++ module from logic edits and carry approved edits into the next build.
