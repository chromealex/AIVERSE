# Construction preview · 2026-12-03

codex/construction-preview-dec03. Scope e456e8fa3. Implementation c4b0ad1e91314e68c0bfc97f2ac7845f5364f657.

apps/client/GameClient.cpp
apps/client/GameClient.h
demos/construction-preview/README.md
demos/construction-preview/game.json
demos/construction-preview/garden.json
demos/construction-preview/rules.json
docs/agent-handoffs/construction-shared-preview-initial.md
docs/agents/feature-policy.json
docs/devlog/media/2026-12-03-gameplay-construction-preview/placement.jpg
docs/devlog/systems.json
docs/features/construction-shared-preview.json
docs/gameplay-packages.md
engine/game/GameCore.cpp
engine/game/MapGrid.cpp
engine/gameplay/ConstructionGrid.h
libraries/catalog.json
libraries/include/aiverselib/gameplay/Construction.h
skills/gameplay/aiverse-construction/SKILL.md
tests/tests.cpp

GameCore maps signed fixed coordinates to a shared cell. MapGrid checks the original level, slope, occupied and resource cells, including padded rectangles larger than 256. GameClient uses the same centre and decision for cursor, overlay, silhouette and click. A changed cell is checked again by the simulation. The public construction package keeps cost and refund helpers and includes the shared grid. No serialized or command schema changes. A click on an invalid preview can no longer queue a build.

Native macOS x86_64 compilation of client, GameCore, MapGrid and tests against cached Debug libraries passed after selecting the C++ compiler instead of the archive tool. The libraries also contain the independent world scheduling work. Focused run on this SHA recorded in docs/evidence/construction-grid-20261203.json. 87 checks passed across four cases, including the example map with two completed buildings, water rejection, changed cells after preview and signed boundaries. Gameplay tools ran three tests and skipped one. Generation, library catalog, skills and public site checks passed. A separate temporary capture driver selected a farm and a legal pointer location before the standard overlay loop on the Valley map. Native Metal rendered the real preview at (6,21) on frame 120. No synthetic image. No Windows or Android run.

Next check external consumers, finish the Emscripten demo and verify first and repeat loads, then rerun the combined integration gate. Keep the roadmap open until then. Release note for 3.3.0: preview and click use the same building anchor.
