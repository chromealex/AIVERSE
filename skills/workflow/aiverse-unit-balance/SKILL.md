---
name: aiverse-unit-balance
description: Balance units and factions of an AIVERSE game through MCP - stat comparison, equal-cost duels and counter matrix, rules edits, bot batches; also keep rules small with abstract/extends and include.
---

# Unit balance

1. `rules_schema` (format) -> `rules_list` / `rules_get` for the units in question.
2. Numbers: `balance_stats` - DPS per armor class, value per cost, side by side. Spot outliers before fighting.
3. Fights: `balance_duel` (two types, equal cost) and `balance_matrix` (all pairs: who counters whom). A healthy roster has counters, no type that wins everything at equal cost.
4. Edit with `rules_set` / `rules_merge`; one change at a time, note before/after.
   - Shared values go to an `"abstract": true` base that entries `extends`; levels contain only what changes.
   - Big games split rules with `"include": ["rules/units.json", ...]`; rules ops write each entry back to its file.
   - Read `rules_lint` in every answer.
   - For acquisition fidelity, set `targeting.acquireOrder` to `nearest` or `rowMajor`. Compare two candidates inside sight with `scenario_run`; row-major scans armed targets first, then map row, column and stable entity ID. Manual attack orders keep their explicit target.
   - Set `types.<id>.selectable` to false for simulated scenery that should pass through pointer, hover and box selection. Studio exposes both settings in Rules.
5. Re-run the same duels/matrix, then `balance_batch` (many bot matches, `mirror` on) for win rate per faction, match length and never-built items.
6. Never-built items: too expensive, locked behind tech the bot never takes, or dominated by another unit - fix the data, then re-check.

## A measurement you can quote

The same rules apply to economy and session pacing (`match_run`, `scenario_run`), not only to units.

1. Through the real game: real maps, shipped bots, rules as loaded (`include` and `extends` applied). A duel on an empty map says nothing about a match with economy and fog.
2. Measure the composite: whole matches before believing a per-unit result.
3. Name seeds and sample ("A wins 54 % over 200 mirrored matches, seeds 1-200"). Two seed lists give the noise band; a smaller difference is not a difference.
4. Mirror the starts, or you measure the map.
5. List what the bots never do (never build an item, never use an ability) and get a human run for those; a bot blind spot makes things look useless or weak.
6. "Could" is not "did": "can afford it at 4:00" and "bought it at 4:00" are different measurements; read the match report.
7. One change at a time, before and after on the same seeds; a fix is verified by re-measuring, never by re-reading the rules.
8. Never retune around a checksum mismatch: that is `skills/verification/aiverse-determinism-triage`.

Targets ("matches last 4-6 minutes", "no faction above 55 %") belong to the owner; values that hit them are proposals until ruled. Put each collision between a ruling and a measurement to the owner as a table with a recommendation. Before a build exists, design numbers with `skills/workflow/aiverse-economy-model`.

Report changed keys with before/after numbers, sample sizes and seeds. Bot behaviour itself is `skills/ai/aiverse-bots-tune`.

Runtime library: none. Workflow over the engine MCP balance tools.
