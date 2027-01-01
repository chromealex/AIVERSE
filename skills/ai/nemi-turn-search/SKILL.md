---
name: nemi-turn-search
description: Search for a good move in any turn-based game of two sides, with the package gametree of Fledge: alpha-beta and random games.
---

# Turn search

The code is the package `gametree` of [Fledge](https://github.com/chromealex/fledge/tree/main/packages/gametree). The engine
has no copy of its own. Capability area T4 in `docs/capability-status.json`.

## Use

1. `fledge add https://github.com/chromealex/fledge --path packages/gametree`, then `use gametree` in the Fledge code of the game.
2. Give the rules as named functions in a `gametree.Rules`: `moves`, `play` (makes a new state), `side`, `over` and `value`.
3. `gametree.best_move(rules, state, depth, nodes)` looks all moves up to `depth` ahead and stops after `nodes` states.
   `gametree.sampled_move(rules, state, random.pcg(seed, 0), limits)` plays random games; take it when `value` knows little.
4. The result has the move, its score, the score of every first move (`scores`) and how the game may go on (`line`), so a bot can
   explain its move.

The same rules, state and limits give the same move on every machine. Of equally good moves the first in the order of `moves`
wins, so give the moves in a fixed order.

## Limits

Two sides that see everything. For hidden cards the owner first guesses a full state (see `cards-turns-bots`).
