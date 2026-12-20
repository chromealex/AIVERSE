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
