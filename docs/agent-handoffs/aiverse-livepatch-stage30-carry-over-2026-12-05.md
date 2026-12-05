# LivePatch Stage 30 — carry-over records, gameplay-Lua policy, live-edit design

Branch feature/livepatch-dec05, commit 44cf36281873dd0aecd723d2c84757b8e2d4e2df (after main merge 2f072cf14).

Implemented (Python, CPU-only): bridge_project_patches in the existing Agent Bridge store; record_project_patch (accepted patches only; repo-relative paths; no binaries; no Lua outside ui/), mark_project_patch (applied → carried_over with the same commit and a build id, or refused), history(feedback) thread; MCP tools livepatch_record_project_patch, livepatch_mark_project_patch, markup_history; tools/agent_bridge/lua_policy.py audit. Docs: docs/livepatch.md Stage 30 (design and platform matrix for object/asset/logic edits, C++ module carry-over, desktop module reload, mobile hot relaunch with the developer choosing a Lua preview and/or a relaunch from the same tick, parity check), docs/agent-bridge.md, hot-reload skill, both manifests.

Tests (real, Linux, Python 3.13): python3 -m pytest tests/agent_bridge → 12 passed (8 existing + 4 new carry-over/policy). Feature gate structural check 0 errors. No C++ in this stage.

Gameplay Lua in the repository flagged by the audit (not changed): examples/genres/rts/{idle,city-builder,tower-defense,colony,survival,survivors,moba,action-rpg}, demos/{order-upgrade,campaign-encounter,selection-targeting}, tests/checksums/games/lua_lab; docs/lua-coverage.md presents Lua as the rules extension path.

Not implemented (designed only): object edits, model/sound uploads, live data/graph logic reload, C++ module generation and automatic carry-over (branch apply, build, test), desktop shared-library reload, Web module investigation, Android/iOS hot relaunch, Lua-preview parity. MARKUP UI (feature/markup-dec05) should read markup_history for its thread view.

Next: Stage 31 object edits through the authoritative command path (see design in docs/livepatch.md).
