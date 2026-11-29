---
name: aiverse-economy-model
description: Design progression and economy numbers before a build exists - a small seeded model of the proposed rules plays real players' days from analytics for several profiles, with sweeps, targets with misses visible and owner rulings; then hand over to measurement in the built game.
---

# Economy model (design time)

A typed curve is a guess; a curve a seeded run printed can be re-run, swept and reviewed. Write the
proposed rules once as a small model and let only its output into the design document. Once the game is
built, measurement through the game's own verbs (`skills/workflow/aiverse-unit-balance`, `match_run`,
`scenario_run`) supersedes every number the model produced. Runtime economy itself is
`skills/meta/meta-economy`.

## 1. Whose numbers

Targets are the owner's ("content lasts 14-16 days", "5-7 rewarded ads a day feel comfortable"); numbers
that hit them are proposals. Ask in one batched round, each question with a recommendation and its measured
consequence. Record rulings verbatim. When a ruling and a measurement collide, put the table to the owner.

## 2. Diagnose first

Per tier (chapter, world, crop), compare price growth with income growth. Below 1 every tier is faster
than the last and the content collapses; above 1 each tier takes a little longer (a shower, then a descent).
For a rebalance, re-run the old build's own pacing bot and quote it beside the human number.

## 3. The model

Harness: `tools/balance/economy_model.py`. Example: `examples/balance/tier_ladder_model.py`.
A model module defines `PARAMS` (every number the document quotes, nowhere else), `PROFILES`, optional
`DAY`, and `make(profile, params, rng)` returning a player with `play(seconds)`, `away(seconds)` and
`report()` (numeric metrics; `None` for never).

- **The day comes from analytics**: sessions per day and minutes per session by day since install, from a
  cohort matrix of returning players with each cohort's still-running newest day dropped. Days past the
  cohorts' age are an assumption, written as an open item. The harness rounds each day's mean at random,
  places sessions at random waking hours with a minimum gap, starts day 0 at the install and gives every
  profile the same seeded plan.
- **The buyer**: the screen's pointer first (only once the player wants it), then the best payback, then the
  cheapest when nothing pays, so "the shop is empty" is measurable. Define the content's end exactly.
- **Rewards in minutes of the player's income**, each cap explicit.
- **Profiles**: the target player (an ad habit capped per session and per day, not every timer), no ads
  (most real players - measure real watching from impressions per active day), the heavy viewer (ceiling).

## 4. Run, sweep, check

```sh
python3 tools/balance/economy_model.py run MODEL --days 40 --seed 1
python3 tools/balance/economy_model.py sweep MODEL --param tier_jump --values 9,10,11 --seeds 1,2
python3 tools/balance/economy_model.py check MODEL --targets targets.json
```

`targets.json` is `[{"profile", "metric", "min", "max"}]`; `check` prints hit or miss per target and exits
1 on any miss. Open the design document with that table, misses left in. Sweep one lever at a time on at
least two seeds; a difference smaller than the seed spread is noise. Quote gaps between profiles in time
(days behind), never in coins. Write the calibration history: what was tried, what it did, why it lost.

## 5. Document and review

Tables, charts and quoted facts come from one run and regenerate with it; render every chart and look at
it. An independent reviewer re-runs the model and checks every number in the document. List what the model
leaves out and never call the list complete. The model cannot say what is fun and is not the game.

Code: `tools/balance/economy_model.py` (tests `tools/balance/test_economy_model.py`, stdlib only).
No library target.
