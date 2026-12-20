# CHRONOS doubles · 5.2.0 · Q4

Gameplay, branch `feature/aiv520_chronos`. The roadmap under gameplay uses
`chronos-doubles`. Q4 stays partial. PALIMPSEST, PARALLAX and FOLD wait in this
order and require separate worktrees, plans and acceptance.

## Delivery record

1. Extend the existing portals-rewind package with a bounded data-only clip
   of accepted commands on an ECS entity. One source, one action or idle
   per tick. Rebind the issuer and self-target to a live double. Recheck
   entity generations and refuse control commands, time overflow and duplicate
   steps. Prove save, restore, deterministic hashes and malformed-data rejection.
2. Connect opt-in ECS capture, spawn and playback with declared accesses
   and authoritative permission checks. Handle changes in geometry,
   inaccessible targets and command rejection in the current world.
3. Exercise multiple simultaneous doubles, rolling windows, rollback,
   replication, saved games, two native hosts and combined interactions.
4. Add authored limits, Studio, graph and MCP workflows, examples, budgets,
   captures and a playable demo before claiming readiness.

Stage 1 has no new dependency on the debugger or snapshots. The command owner
retains admission and effects. The library produces proposals only. No raw device
input, gameplay mutation or global timeline rewind. No changes to existing saves.

## 2026-12-20 · scope

Base 0c0323c6cefabc7805e8ce271ebb2d856bb664c9 matches local 5.2.0. Planning commit 47cbc1636a788fb03a2aeaa6fb65016d8dfc5cbb added this delivery record,
`docs/features/chronos-doubles.json` and `docs/agents/feature-policy.json`.
Checked the unique in-progress gameplay roadmap target and ran
`python3.12 tools/agents/check_feature.py docs/features/chronos-doubles.json` and
`git diff --cached --check`. Both passed. Native, CI and Mac quick NOT RUN at
the planning stage. No runtime or format change. Next implement stage 1.
