# W1 · 2026-12-03 · elapsed clocks

Implementation 4e941508e05ae900101a907484e152a36828c06b on de66735f35b5f923481a53b4b987128b7216b676. Branch codex/roadmap-completion-dec03.
Paths: engine/world/RegionColdStore.h, tests/world/region_cold_store_test.cpp, tests/world/region_gamecore_integration_test.cpp, docs/region-entity-ledger.md, skills/world/aiverse-region-lifecycle/SKILL.md, docs/devlog/systems.json, docs/agents/feature-policy.json, docs/features/world-cold-component-advancement.json and docs/agent-handoffs/world-cold-component-advancement-initial.md.

Native addElapsed reuses the existing complete plan and staged codec. One callback per changed component, independent of elapsed interval, no new allocation per skipped tick. Owners must bound their callback. No archive or existing data changes outside test components. Vehicle motion stays paused and identity remains live. No automatic parking of arbitrary physics bodies.

Mac Debug x86_64: built aiverse_region_cold_store_test, aiverse_region_gamecore_integration_test and aiverse_headless with cmake --build --parallel 5. Focused CTest 3/3 passed twice including vehicle_region_group_test. Second run on exact SHA logged in docs/evidence/w1-cold-20261203.json. GameCore mixed group suite took 0.29 s including 100 region crossings, five fresh reloads and reference guards. No GPU involved. Linux and Windows not run. Site check 112 entries, no errors. Next: strict readiness and combined Mac quick before integration. Continue W1 scheduling independently.

Strict feature validation passed. The first compliance run found the policy mapping missing from changed_paths. Listed the mapping and documentation paths for the same implementation before rerunning.
