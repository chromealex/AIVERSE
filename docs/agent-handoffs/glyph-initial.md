# GLYPH · 2026-12-20 · A4

feature/aiv520_glyph from origin/5.2.0 eef0da6d26a079655aa55a40acb3ca79723c0ee7.
Gameplay area A4 follows the FORENSICS hand-back 31f05c9c4b.
See docs/handoffs/glyph-delivery.md and docs/features/glyph.json.
Next implement contextual learning and bounded command resolution.

Stage 0 e61f078625eade01979f24195e51c52b617ea9c8. Updated docs/devlog/systems.json,
docs/devlog/live/site.json, docs/agents/feature-policy.json and records above.
python3.12 -B tools/site/build.py feed regenerated the roadmap. Site check
passed and python3.12 -B tools/agents/check_feature.py docs/features/glyph.json
passed. No API or save changes. Runtime and CI NOT RUN.

## Native observations · 2026-12-20 · A4

Code bd0375a8e40dd196689ba854dfbaf2004a7ffba4 on feature/aiv520_glyph.
libraries/include/aiverselib/systems/Glyph.h extends object-interactions
0.2.0 with a private immutable GlyphVocabulary and scoped GlyphBook.
One learner may retain up to 32 signs. Only trusted world observations
and authorized shares update hypotheses. glyphCommand returns an existing
interactionCommand after validating an ordered verb and object. Verify the
selected actor, permissions and inventory or lock state at execution.
The API only constructs a command. No built-in gate or game save changed.
Validate schema 1 book archives against the vocabulary revision and owner.

Read docs/gameplay-systems.md for usage, libraries/catalog.json for the
package, skills/gameplay/aiverse-object-interactions/SKILL.md for the recipe,
tools/skills/catalog.py and skills/catalog.json for routing. CMakeLists.txt
and tests/libraries/CMakeLists.txt register tests/libraries/glyph_tests.cpp.

[Commands and revision](../evidence/glyph-native.json) and
[results](../evidence/glyph-native.log.txt). Built aiverse_glyph_tests with
tests/libraries Debug. ./run-tests.sh --no-build --build-dir "$B/standalone"
--filter '^library_glyph$' passed 1/1 on Mac x86_64. The arm64 ASan/UBSan
fixture passed. Two observers distinguish gestures, share one discovery,
deny unknown, reversed and unauthorized phrases and construct a gate
command. The fixture verifies COW, ordinary snapshots, archive replay,
corruption, stale entities and English/Russian localization changes.
Catalog checks, routing, strict skill audit, python3.12 -B tools/ecs/check_ecs.py .
and python3.12 -B tools/layers/check_layers.py passed.

Hand back A4 for future integration. The host still needs to connect
visible resident actions, register saves, submit commands and recheck
permissions. Next validate gate execution in two hosts and verify client
privacy across reconnect. Mac quick, full host saves, network replay,
MCP/Studio, graphics and other platforms NOT RUN. CI unknown. Keep in progress.
