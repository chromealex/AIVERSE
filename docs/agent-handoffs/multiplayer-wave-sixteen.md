
# Multiplayer wave sixteen · 2026-12-20

Branch codex/aiv510-multiplayer-wave16 from f8eda93f01, including v5.0.0. e473704c2f6ead2379ed7aced3f9e877dde29ac7 - docs/devlog, docs/agents/feature-policy.json and docs/features/multiplayer-wave-sixteen.json. Site feed regenerated, staged checks passed. Next isolate worker control and expose process telemetry.

a5a8b9fdb2a6ee14fc8ce1b8429958a0fd515506 - apps/server/main.cpp, apps/editor/core/OnlineOps.cpp, apps/studio-web/src/panels/LobbySettings.tsx. New --control-loopback option and optional process fields on online_fleet_status. Staged checks passed. Next verify native worker and Studio packaging.

872d0656133c518d4303b1825d9a1466772a36b2 - tools/online/worker_agent.py and tools/online/server.py. Agent CLI, Studio web compilation and staged checks passed. Next test signed allocation, scaling and graceful idle retirement with two processes.

4701e2c3eeb271d2f12cc8309250c152243d9084 - tests/online/online_backend_test.py and tests/online_mcp.py. Python 3.12 agent_checks smoke with existing macOS game tools passed two signed workers, wrong key refusal, warm placement, capacity spillover, CPU/RSS and restart. Studio Chromium fixture showed both process metrics. Fresh post-merge CTest pending.
