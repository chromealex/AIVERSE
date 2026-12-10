# LivePatch Stage 32 — model and sound uploads (implemented, not yet compiled)

Branch feature/livepatch-dec05, commit 7765b0e2a. Merged with main e300f16be in 9bee50632.

## What changed
- engine/livepatch/AssetPatch.h (new): LPMDL1 and LPSND1 framing, addresses model:TYPE_ID[:INDEX] and sound:NAME, ModelPatchAdapter and SoundPatchAdapter with host callbacks and exact rollback.
- engine/view/game/GameView.h and GameLook.cpp:
  - setModelSourceOverride, modelSourceOverride and modelSourcesOf.
  - The override is consulted by the sync and async model readers (modelReader).
  - Publication goes through the existing reloadModelSources owner.
- engine/audio/Audio.h and AudioEngine.cpp: AudioEngine::replaceSoundClips.
- apps/client/GameClient.{h,cpp}: Kind::Model and Kind::Sound adapters. Model validation imports with render::loadModel restricted to the one path. Sound uses decodeClipAs with bounds.
- Kinds Model and Sound are in LivePatchSession.h, ProposalAuth.h and store.py.
- tools/agent_bridge/pack_asset.py.
- Tests: tests/livepatch/asset_patch.cpp (CMake livepatch_asset) and tests/agent_bridge/test_asset_patch.py.
- Docs: docs/livepatch.md Stage 32, docs/agent-bridge.md, the hot-reload skill and the feature manifest.

## Evidence
- Local: `pytest tests/agent_bridge` 17 passed.
- `g++ -fsyntax-only` clean for GameClient.cpp, GameLook.cpp, AudioEngine.cpp and asset_patch.cpp.
- check_layers, check_feature and the skills catalog checks are OK.
- No C++ test has run yet. Mac job queued: 44-livepatch-stage32.sh (livepatch_asset, aiverse_deferred_loading_tests, livepatch_object, livepatch_session, livepatch_material, ecs_real_genre_replay_test, net server, Debug bridge client).

## Open items
- On a device, check that a reloaded GLB's embedded textures are not served from a stale ModelTextureCache entry.
- Check GPU retirement on Metal, Vulkan and GLES.
- Skinned models: reloadModelSources detaches their animation players; playback continuity is not claimed.
- Sound changes become audible only after resume.
- Next: Stage 33, live data and graph logic reload.
