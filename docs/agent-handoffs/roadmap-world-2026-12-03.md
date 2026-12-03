# World decision cadence and maintenance · 2026-12-03

Branch codex/roadmap-completion-dec03. Tested head 4282a4f276294f7c352487025bd18c7043b982ec. Implementation paths

apps/studio-native/StudioSession.cpp
apps/studio-native/tests/StudioSessionTests.cpp
docs/agent-handoffs/world-authoritative-simulation-lod-initial.md
docs/agent-handoffs/world-persistence-tools-initial.md
docs/agents/feature-policy.json
docs/devlog/systems.json
docs/features/recurring-work-budget.json
docs/features/world-authoritative-simulation-lod.json
docs/features/world-persistence-tools.json
docs/handoff/studio-html5/world-maintenance-2026-12-03.md
docs/region-entity-ledger.md
engine/actor/ActorBots.cpp
engine/world/SimulationLod.h
skills/world/aiverse-persistent-world/SKILL.md
skills/world/aiverse-region-lifecycle/SKILL.md
tests/libraries/runtime_tests.cpp
tests/world/actor_region_lifecycle_test.cpp
tests/world/world_persistence_mcp_test.py
tools/studio/test_world_persistence_panel.py

The decision reduction uses a single nearest distance for each query. Empty queries fail hot. The scheduling cursor, tick, saved rules format and checkpoint storage are unchanged. Studio job requests require expectedProject on every dispatch. Direct workspace MCP is unchanged. No new UI, Metal packaging or real-time simulation owner.

On macOS the focused Debug suite ran eight CTest cases, both traffic regressions, the registry audit, seven Studio contracts, catalog and site checks and an isolated native StudioSession world project. See docs/evidence/w1-integrated-20261203.json. Recovered generation 1 under a distinct UUID, rejected stale retention, removed the confirmed generation, then reopened both saves. The standalone session linked against the same Debug libraries. The initial standalone compile needed an explicit SDK. The broader Debug session timed out in an unrelated local CLI fixture before the world test. Full Release Studio suite pending. The web build passed and all 319 web tests passed after restoring the engine assets and shared editor schema to the isolated layout. No clicked panel or screen capture yet.

The recurring scheduler ran 1,024 count, cap and interval combinations on macOS x86_64 and iOS 18.3 Simulator arm64. Android NDK API 26 arm64 linked after including Fixed.cpp, no device run. Windows, Linux and physical phones untested. Next run the full Studio suite, inspect the panel and complete Mac quick on the integration tree before publishing.
