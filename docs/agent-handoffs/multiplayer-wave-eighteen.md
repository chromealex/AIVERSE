
# Multiplayer wave eighteen · 2026-12-20

Branch codex/aiv510-multiplayer-wave18 from 6ba1a2e3de. 4f1987163218267a19262c8a88acd961bb5cf156 registered docs/features/multiplayer-wave-eighteen.json, docs/agents/feature-policy.json and docs/devlog/systems.json. Site feed regenerated and staged diff passed. Next extend BattleControl and Online lockstep recovery to remote nodes.

b13c451c76023353c26f7dc73cb6e6d2bcbeff11 adds expiring hosted matches in engine/net/server/{BattleControl.cpp,BattleControl.h,Server.h,ServerHosted.cpp}, apps/server/main.cpp and the recovery field in apps/editor/core/OnlineOps.cpp. Privacy and staged diff passed. Build started. Next wire Online renewal, Studio and failure tests.
