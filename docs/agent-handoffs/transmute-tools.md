# TRANSMUTE · 5.1.0 authoring and native consumer

Branch `feature/aiv510_transmute_tools`, base `1a4e6ef295`, gameplay A2. Existing [plan](../gameplay/transmute.md) and [implementation log](transmute.md). The gameplay/transmute item is already in progress. This delivery slice adds a single typed body document, Inspector editing with revision guards, workspace MCP operations, a catalog entry and a native consumer. The owner of exchange and duration remains the ECS policy. Acceptance requires invalid edits to leave history untouched, stable save/reopen and independent command checks. Work pending, no runtime or platform claim.

## Authoring · 27a1640f315c9e82bcb032dc37ed2e8d940ed02b

- Added `engine/mechanics/TransmuteDocument.h`, `apps/editor/core/TransmuteOps.h`, `apps/studio-native/StudioSession.cpp`, the Studio history policy, catalog entries and `skills/gameplay/aiverse-transmute/SKILL.md`. Regression sources in `tests/libraries/transmute_document_test.cpp`, `tools/mcp/test_transmute_stdio.py` and `apps/studio-native/tests/StudioSessionTests.cpp`.
- On Mac arm64 the standalone document test passed in both numeric modes. Syntax checks of LightOps, StudioSession and StudioSessionTests passed with target flags. Library and skill catalog, layer and genre checks passed. The full MCP and Studio builds are still in progress. No process or UI acceptance yet.
- Next integrate the runtime owner, connect map placement and test the command boundary. Verify with a fresh project via stdio and native session undo/redo.
