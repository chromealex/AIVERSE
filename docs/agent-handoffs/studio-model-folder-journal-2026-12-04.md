# Studio asset history, 2026-12-04

Branch codex/studio-model-folder-dec04, 2a879ddb2cdc947ef0e899ecde1bc218224b537c.
Mixed planning tracks version payloads in the physical tree and journal format 6
records whole-directory identities before, during and after the swap. Legacy
journals 1 through 5 remain readable. Ordinary nested relocations and grouped
directory deletion with a nested exchange still fail closed. No UI change yet.

Release build of aiversemcp and Studio session tests passed. Registry audit passed.
Release studio_asset_transfers CTest passed twice (17.23 s and 23.15 s), including
two round trips, five interrupted phases and a conflicting sibling texture edit.
No user interface, live linked session or full quick result claimed at this stage.
Next expose explicit paired navigation without changing single-step semantics.

apps/studio-native/StudioAssetTransfers.cpp
apps/studio-native/StudioAssetTransfers.h
apps/studio-native/tests/StudioAssetTransferTests.cpp
docs/agent-handoffs/studio-model-folder-initial-2026-12-04.md
docs/agents/feature-policy.json
docs/devlog/systems.json
docs/features/studio-model-folder-history.json
