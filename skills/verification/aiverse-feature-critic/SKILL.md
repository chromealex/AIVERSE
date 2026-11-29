---
name: aiverse-feature-critic
description: Adversarial review of a landed AIVERSE game feature by a separate agent - reached in the running game, rulings fully built, keys the engine never reads, checks that cannot fail, determinism, persistence, wrong ladder step - verifying every claim and distrusting comments and reports.
---

# Feature critic

A green run is not a review: the author agrees with its own work. After a substantial feature, or any
change to rules, economy, saves or simulation, spawn a reviewer that did not write it. Brief it with the
diff range, the design section and rulings it implements, and one instruction: **verify every claim against
the project; distrust comments, commit messages and reports.**

## What to check, in priority order

1. **Built, not reached.** For every new type, tech, ability, trigger, Lua function, screen or native verb,
   find where the running game reaches it: a `builds` / `trains` / tech list, a map placement, a trigger
   that can actually fire, a screen routed from the main menu. A unit nothing produces is not delivered.
2. **Ruled, not built.** Every half of each implemented ruling reached the data; no condition that is never
   true; no value identical to the old one.
3. **Keys the engine never reads.** A misspelled key loads silently and does nothing. Check against
   `rules_schema {part: "keys"}` and `docs/game-format.md`; flag a report without `rules_lint` output.
4. **Checks that cannot fail.** Would each new scenario or test pass with the feature removed? Does it assert
   magnitude and direction, on a state the game can produce? Prove one: break the rule on purpose, see it
   go red, restore it.
5. **Determinism.** Exponent notation in data; floats, wall clock or non-engine randomness in simulation Lua
   or native ticks; presentation feeding the simulation (`skills/verification/aiverse-determinism-triage`).
6. **Wrong step of the ladder.** Data -> triggers -> Lua -> native module: code doing what data expresses;
   game code in the engine checkout; an engine mechanic forked instead of configured; a genre or module
   split (AGENTS.md, NO GENRE SPLIT).
7. **Written, not saved.** New persistent state not registered for save and restore; a renamed key with no
   migration (`skills/verification/aiverse-state-diff`).
8. **Silently partial.** Balance on one seed, one map or without mirrored starts reported as a result;
   skipped maps or scenarios not named.
9. **Contradictions** with recorded decisions or measured numbers made stale without saying so.

Report only what affects correctness or stated requirements; no style or hypothetical refactors. An empty
list is a valid result.

```
[high | med | low] <one-line claim>
Evidence: file:line - what it actually says
Why it matters: what the player or the next session gets wrong
Confidence: confirmed | plausible
Fix: one line, or "needs a ruling"
```

End with **Verified sound** (claims that held) and **Could not verify** (what needs a live run). The
author's final report carries a `Reviewed by:` line naming the critic run or saying none ran.

Runtime library: none. Workflow over repository reads and the engine MCP lint, schema and scenario tools.
