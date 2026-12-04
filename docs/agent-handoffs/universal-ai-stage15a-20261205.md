# Universal AI — Stage 15a: exact campaign persistence transport

Branch: feature/universal-ai-20261204
Parent: dfa1dd7623f3bc11fa845800b48f6672e514709c
Implementation commit: 7fe88e5f6e5a338ce83fc5b39616d216cbf6f765

## Delivered
- Campaign state/apply returns the exact native JSON serialization as saveText while preserving the existing state object for display.
- Token-fenced load accepts exactly one of file, def or text. Native parsing of text is bounded to 8 MiB and requires an object; non-load operations reject text.
- Studio exports native saveText and sends pasted JSON verbatim. JavaScript no longer parses/re-serializes canonical campaign saves.
- Campaign panel is keyed by project and document epoch, preventing a mounted panel from retaining stale campaign state across document switches.
- Existing native roundtrip fixture now includes a seed greater than the JavaScript safe integer limit.

## Changed paths
- apps/editor/core/StrategicOps.cpp
- apps/studio-web/src/panels/StrategicDiplomacyPanel.tsx
- apps/studio-web/src/panels/AiGraphPanel.tsx
- docs/features/universal-ai.json
- docs/game-format.md
- tests/strategic_ai_diplomacy_test.cpp

## Evidence and limits
Executed a standalone JavaScript precision reproduction: JSON.parse/stringify converted seed 9007199254740993 to 9007199254740992; sending the same original document as a string through JSON serialization preserved every character. This is a mechanism-level check, not a built Studio/native integration test. Parent CI run 47426962320 was queued when inspected; earlier branch runs were cancelled. Native build, CTest, actual bridge transport, TypeScript build, WebView, registry/catalog checks, and Mac acceptance NOT RUN. No merge or release readiness claim.

## Next
Let CI finish; then resolve actual compiler failures, run the focused campaign fixture and native Studio/MCP tests for text roundtrip, stale token, source exclusivity, project switches and failed load without mutation. Check bridge message limits for large saves and legacy strategic_save file safety. Continue full universal AI acceptance and mandatory merged-tree Mac gate before squash merge. No new gameplay capability or competing simulation introduced.
