# OATH · 2026-12-20 · A4

feature/aiv520_oath from origin/5.2.0 eef0da6d26a079655aa55a40acb3ca79723c0ee7.
Gameplay area A4 follows the written hand-back of NEXUS Q3 in 6b387b7f77.
See docs/handoffs/oath-delivery.md and docs/features/oath.json.
The existing tag-conditions package owns matching. No runtime changes yet.
Next add the authoritative oath lifecycle and a focused native test.

Stage 0 39b955848fbb6b95cab83af97d1b847eb4bcef23. Updated docs/devlog/systems.json,
docs/devlog/live/site.json, docs/agents/feature-policy.json and the records above.
python3.12 -B tools/site/build.py feed regenerated 24 files. Only the site
index changed. Site check passed 320 entries with no errors and
python3.12 -B tools/agents/check_feature.py docs/features/oath.json passed.
Runtime tests, CI and publication NOT RUN. No API or save changes.

## Native lifecycle · 2026-12-20 · A4

Code 2123fe098e1800f935266be8e01bf5f38e147c24 on feature/aiv520_oath.
libraries/include/aiverselib/systems/Oath.h provides the bounded OathState
component and acceptOath, settleOaths and oathRewardTags. The host resolves
entry tags and authoritative equipment facts. Up to four commitments
freeze their terms. Process one complete inventory event batch per tick.
Only committed equip or use actions count. Expiration takes priority over
breach, then cancellation. The transition returns a single consequence
per broken commitment for the host to dispatch. Removing a grant preserves
all independent sources. A versioned schema 1 io archive supports native
serialization and checksums. No existing game save schema changed.

The implementation extends tag-conditions 0.2.0. See libraries/catalog.json,
skills/core/aiverse-tag-conditions/SKILL.md, tools/skills/catalog.py and
skills/catalog.json. The public example is in docs/ecs-mechanic-composition.md.
CMakeLists.txt and tests/libraries/CMakeLists.txt register
tests/libraries/oath_tests.cpp. It tests a native arrow ward using the
existing HP helper. Actual built-in games do not adopt the ward automatically.

[Mac commands and tested SHA](../evidence/oath-lifecycle.json) and
[results](../evidence/oath-lifecycle.log.txt). Configured tests/libraries
Debug and built aiverse_oath_tests. ./run-tests.sh --no-build --build-dir
"$B/standalone" --filter '^library_oath$' passed 1/1. ASan and UBSan passed.
Covered conflicting entry rules, invalid attempts, forced actions, breach
and cancellation on one tick, exact expiry, bounded slots, use events,
overlapping effects, archive corruption, save/load and COW rollback.
Catalog checks, routing, strict skill audit, python3.12 -B tools/ecs/check_ecs.py .
and python3.12 -B tools/layers/check_layers.py passed.

Mac quick, native host adoption, master save integration, end-to-end inventory,
network replay, MCP/Studio, graphics and other platforms NOT RUN. CI unknown.
No release integration. Next use two hosts to wire confirmed item events
and effect dispatch, register OathState in the host archive, and verify
the action barrier on a real inventory. Preserve the active roadmap status.

Hand back A4 OATH for host integration. The remaining event and effect
adapters require a concrete host inventory and cross-module acceptance.
This frees a work slot for FORENSICS without marking OATH complete.
