# UMBRA · 5.2.0

## Delivery · 2026-12-20

feature/aiv520_umbra at 644e3679465d29bf3e780cce99289d526ff75a00 from origin/5.2.0 (eef0da6d26a079655aa55a40acb3ca79723c0ee7). Changed docs/devlog/systems.json and docs/devlog/live/site.json for gameplay/umbra, docs/agents/feature-policy.json for API scope, docs/features/umbra.json and docs/agent-handoffs/umbra-initial.md for delivery.

Ran python3.12 -B tools/site/build.py feed (24 files), python3.12 -B tools/site/build.py check (320 entries, zero errors), python3.12 -B tests/site_web_demos.py (11 passed, 1 skipped) and python3.12 -B tools/agents/check_feature.py docs/features/umbra.json (partial, 0 errors). Only gameplay/umbra changed status. Runtime and merged-tree Mac quick NOT RUN. No public publication. Next implement the scalar policy and GPU parity fixtures.
