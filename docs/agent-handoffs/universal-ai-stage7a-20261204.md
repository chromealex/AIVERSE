# Universal AI — stage 7a handoff (2026-12-04)

Branch: `feature/universal-ai-20261204`; prior stage HEAD: `3e6cdee7dfd6834870884c05388b07fb79b82bbe`. Native owner through `4d426ee79bbaf274e6e7921a9b15e693956da1e2`; Workspace and Studio registry wiring through `b55024903fd493addb75c958f81a91956e111b67`; shared graph adapter and panel through `eeb055a61f3238dee9cbd1773c365cc76749a89c`; projection regression through `b8e00a65b43ae39aeb62ba8a8ed876d67da6adf9`; built-server regression and CTest through `462f89d6afcaf328abe4e56e723ea1ad892b4b57`.

## Delivered

Native `ai_graph_list/get/catalog/validate/set` operations registered in Workspace and MCP baseline. Use existing BehaviorData parser/canonical writer and GraphAssetTransaction locking/CAS. Planning assets are project-relative `ai/<name>.json`; list reports projectLifetime, create requires explicit null expected and current lifetime, update requires original document and lifetime. Studio uses typed `studio.op` with expectedProject and document epoch; full document JSON text is parsed natively. No live graph replacement, no browser disk writes, no second runtime. Native owner has a 256 KiB asset limit; graph names are restricted and symlink directory/leaf rejected.

Studio panel `ai_graph` uses existing UI kit, GraphCanvas and bounded DraftHistory. GOAP displays fact/action dependency links (not a solved plan), HTN task/method links (not execution trace), BT hierarchy with reparent and condition/intent leaf insertion/deletion. Selected entries and full document can be edited. Structured edits validate before acceptance; save is explicit and read back. Graph positions are transient. Canvas refuses beyond 256 nodes/2048 edges instead of claiming complete display; full JSON remains available. Draft Undo/Redo only: saved-asset history integration remains required, as does generic graph facade registration, complete visual editing (GOAP/HTN links derived, add/remove arbitrary nodes via full JSON), model/budget settings UI and live debug.

## Changed paths

- apps/editor/core/AiGraphOps.h, apps/editor/core/Workspace.cpp
- apps/studio-native/StudioTools.h, apps/studio-native/StudioSession.cpp
- apps/studio-web/src/graphs/aiGraphProjection.ts, apps/studio-web/src/panels/AiGraphPanel.tsx, apps/studio-web/src/nestedDock.ts, apps/studio-web/src/panels/StudioPanelRenderer.tsx
- apps/studio-web/tests/aiGraphProjection.test.mjs, apps/studio-web/package.json
- tools/mcp/audit_registry.py, tests/ai_graph_mcp_test.py, CMakeLists.txt
- docs/agent-handoffs/universal-ai-stage7a-20261204.md, docs/handoff/studio-html5/universal-ai-stage7a-20261204.md, docs/evidence/universal-ai-stage7-graph-20261204.md, skills/ai/aiverse-behavior/SKILL.md, docs/genre-mechanics-roadmap.md, docs/ecs-mechanic-composition.md, docs/features/universal-ai.json

## Verification

PASS: strict isolated TypeScript 5.8.3 check and Node v22.16.0 test suite 5/5, three exact Git blob hashes matched. [Evidence](../evidence/universal-ai-stage7-graph-20261204.md). NOT RUN: native Workspace and MCP server compilation, actual MCP stdio test, native registry audit, full Studio typecheck/build/WebView and UI screenshots, real gameplay host integration, full catalog generation/check, performance and merged-tree Mac gate. Local checkout DNS failure confirmed. PR #309 stays draft, no merge.

## Next step

Stage 7b: authored shared-budget/recording settings, saved graph history and generic graph facade integration; native project asset load/install, actual gameplay owner wiring and training capture hooks, demo scenes. Extend Studio authoring and live diagnostics, run native/Studio/MCP and all prior tests and complete Mac merged-tree gate before squash. No production-completion claim.
