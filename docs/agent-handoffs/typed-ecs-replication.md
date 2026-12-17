# Typed ECS replication 5.1.0

Base b6d3c04823. Extend Replica and Place for arbitrary bound ECS entities, typed fields, native transform members, inspector, MCP, access control, lifecycle and regression evidence.

3419d3f93d2e933c4a61a79d6048e92b96467ed2 — docs/devlog/systems.json, docs/features/typed-ecs-replication.json. Feed generation and staged privacy check passed. Next implement type and binding checks.

d4bec25b2da20031be0056d9c12f1debc799fdff — engine/net/replica/EcsFields.h and EcsEntities.h, apps/place, tests/place/place_tests.cpp. Initial filter selected no tests. Full test name exposed an invalid vector assembled by chaining Json::push. After fixing this, 37 checks passed for real native storage, type guards, owner transfer, removal and reuse. Next connect the inspector and verify the combined suite.
