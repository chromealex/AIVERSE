# Native lift round trip, 2026-12-03

Owner building acceptance. codex/lift-traversal-dec03 at 3e085adb3320fdde4cac0d8525e0756edf690fff. Paths

- docs/agent-handoffs/building-lift-traversal-initial.md
- docs/agents/feature-policy.json
- docs/devlog/systems.json
- examples/world/runtime-building/main.cpp
- examples/world/runtime-building/README.md
- docs/agent-handoffs/lift-traversal-2026-12-03.md

Native example compiled using the Mac Debug target flags and cached engine libraries. Exercised both directions and both landing doors in the two-storey recipe. Only initial spawn is placed directly. Subsequent approach and threshold movement uses a bounded swept ECS body. Tested closed doors at both floors every travelling tick, refused replacement intent while attached and checked passenger versus platform within one centimetre. Both trips ended at the expected open destination without an attached passenger. Checkpoint/late input rollback and replica loopback passed. No game or save format change. Evidence in docs/evidence/lift-traversal-20261203.json and .log.txt. No GPU evidence for cabin visuals here. Next run the CMake target with the combined demo and complete Mac quick before integration.
