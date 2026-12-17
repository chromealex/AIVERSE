# ECS replica fields 5.1.0

Base 79a32327e2. Reuse Replica, Place and Studio game file operations. Deliver bounded integer field policies, server-only defaults, owner requests, private and public state, inspector, tests and example.

b5cb6c2a6893f4746375d61c91f593b3b143467c — docs/features/replica-fields.json and docs/devlog/systems.json. Site feed regenerated and privacy check passed. Next implement field access and native tests.

1ae8887f941dd9082d58f06450ea3bc1a74e2a38 — engine/net/replica/EcsFields.h, apps/place, tests/place/place_tests.cpp, examples/place/arena.json. Fixed const World lookup after initial compilation error. Place tests built. Next run Fast Debug tests and connect the inspector.
