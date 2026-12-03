# Cabin frame, 2026-12-03

Owner building presentation. codex/lift-cabin-dec03 at 79e60057e8325a7c0f20e0190418b53b3beb8afc. Paths

- docs/agent-handoffs/lift-cabin-initial.md
- docs/agents/feature-policy.json
- docs/devlog/systems.json
- engine/buildings/BuildingLiftPlatformModel.h
- engine/buildings/BuildingLiftPresentation.h
- examples/world/runtime-building/main.cpp
- docs/building-runtime-circulation.md
- skills/world/aiverse-building-gen/SKILL.md
- site/manifest.json
- docs/agent-handoffs/lift-cabin-2026-12-03.md
- docs/devlog/entries/2026-12-03-world-lift-cabin.json
- docs/devlog/media/2026-12-03-world-lift-cabin/frame-0.jpg
- docs/devlog/media/2026-12-03-world-lift-cabin/frame-62.jpg
- docs/devlog/media/2026-12-03-world-lift-cabin/frame-135.jpg
- demos/lift-cabin/README.md
- demos/lift-cabin/build.sh
- demos/lift-cabin/check.cjs
- demos/lift-cabin/index.html
- demos/lift-cabin/main.cpp

Earlier five draws included a bare slab. The shared presentation now builds one open-front cabin per feature with the existing material and transform. The standalone deck API is unchanged. No path, save or wire change. Trim adds no collision. Insufficient service clearance keeps the bare deck.

Captured native Metal frames 0, 7, 62 and 135 on Apple M3 Ultra, 17 pipelines, zero pipeline failures. Reviewed lower open, moving with both closed and upper open. External native example using Debug libraries passed geometry and motion checks, lockstep, rollback and replica. Chrome SwiftShader cold and repeat visits passed floor changes, pause and exact picture restoration after return. 309 skills, 4 site packaging tests and 116 entries passed. Checked all 272 roadmap rows across 9 locales, 227 done, 34 in progress, 11 planned. No physical mobile or Windows run. Next combine with native traversal and UI view demo, rebuild the CMake targets and run the merged-tree Mac suite before publishing.
