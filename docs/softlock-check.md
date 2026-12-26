# Softlock check: the player cannot get stuck

The check answers one question about a map: is there anything the player can do after which the goal is out of reach?
It looks at every situation the player can bring about, not at a few played matches. The answer is a proof ("from
everywhere the player can get, the goal can still be reached") or a dead end with the exact steps into it, a picture,
the closed gates and what is missing there. Since 5.2.0.

Skill: `skills/verification/aiverse-softlock-check/SKILL.md`.

## Three ways to run it

| Where | Command |
|---|---|
| MCP / Studio | `map_softlock_check {}` on the open map; Studio panel **Playtest** |
| Agent playtest | `playtest_run` adds the section "Can a player get stuck?" to its report (`"softlock": false` leaves it out) |
| Terminal | `aiverse_headless --project <game> --map maps/x.json --softlock out/`: exit code 0 safe, 1 stuck or no way to win, 2 no verdict |

Nothing is simulated and game data is not changed. The report (`softlock.json`) and one frame per finding go to `out`
(default `playtest/softlock` in the project).

Parameters of `map_softlock_check`: `player` (slot; default: the first with a movable object), `unit` (type that
explores; default: the player's hero, else the first movable object), `destroyWalls` (an armed player breaks
destructible enemy structures, default true), `budget` (situations to visit at most, default 200000), `frames`, `out`.

## Reading the answer

| `status` | Meaning |
|---|---|
| `safe` | the goal can be reached from everywhere the player can get; on a map without a goal (`returnOnly`) the way back to the start |
| `stuck` | at least one dead end; `findings` lists the different ones, shortest first |
| `no-goal` | the goal cannot be reached at all, even without a mistake |
| `budget-exceeded` | too many situations: no verdict |
| `invalid` | the map cannot be checked; `summary` says why |

`proof` is true only when the map is `safe` and every rule that could matter was understood. `notModelled` names the
rules that were not (a trigger that calls a script, a count of enemy objects, a random spawn). `assumptions` names what
was taken for granted: fights are won, time can be waited out, the player's objects move together. `ok` is `safe` and no
unsolvable puzzle.

Each finding has `steps` (what the player does and where), `area` (where they are trapped), `have` (variables and
resources at that moment), `closedGates` and `missing` (which trigger would help and what it needs). `solution` is a
shortest way to win from the start. `neverUsed` lists triggers that can never fire: often a forgotten door.
`sealedCells` counts ground nobody can ever reach.

In a frame walls are grey, closed gates orange, the trapped area red and the way there white.

## What is read from the map

- Ground: terrain, cliffs, slopes and structures from the match's own movement grid, for the movement layer of the
  exploring object. Planets too (without frames).
- Triggers: `enterArea` fires the moment the player steps in, whether they want it or not; `variable` and `resource`
  events fire when the value is reached; `start`, `time` and `every` can happen at any moment; `unitDied` when the
  player is armed and can get near a victim.
- Doors: structures that `kill` or `remove` actions take away are closed gates; structures a `spawn` action builds are
  gates that fall shut.
- Keys and prices: variables, resources and enabled triggers, with their limits (`take` never goes below zero).
- Goals: `victory` and `endMission`; `defeat` counts as lost, not as stuck.

## Doors and keys that live in scripts: the map block `softlock`

The check cannot look into Lua or C++. Describe such logic next to the map; the game itself ignores the block.

```json
"softlock": {
  "comment": "doors and altars are in lua/temple.lua",
  "start": [2.5, 3.5],
  "goals": ["treasure"],
  "gates": [{"id": "vault", "area": "doorway"}, {"id": "bridge", "area": [8, 2, 3, 1], "open": true}],
  "links": [{"id": "chute", "from": "trap", "to": [13.5, 4.5]}, {"id": "portal", "from": "a", "to": "b", "twoWay": true, "needs": {"rune": 1}}],
  "actions": [
    {"id": "crystal", "area": "key", "gives": {"crystal": 1}, "puzzle": {"type": "sokoban", "rows": ["#####", "#@$.#", "#####"]}},
    {"id": "altar", "area": "vaultDoor", "takes": {"crystal": 1}, "opens": "vault"},
    {"id": "collapse", "area": [9, 3, 1, 1], "onEnter": true, "closes": "bridge"}
  ]
}
```

A place is an area name, `[x, z]` or `[x, z, width, height]`. An action happens when the player chooses it, `onEnter` ones as
soon as the player steps in. `needs` is asked for, `takes` is spent, `gives` is added, `sets` is assigned. An action happens
once unless `"once": false`; `goal` and `lose` mark the actions that end the match. A `puzzle` is given to the real solver (`sokoban`, `sudoku`, `nonogram`, `csp`, `flood`, `pipes`, `tiles`,
`blocks`, `packing`; level keys as in `docs/mechanics-packages.md`): a puzzle without a solution can never be passed and
is listed in `unsolvablePuzzles`. An unknown key or area is an error with its path.

## How it works

`engine/playtest/SoftlockCheck.h` knows nothing about games. A map is cells, gates over cells, one-way links and
actions with needs and effects. A situation is the connected region the player is in, the open gates, the used one-time
actions and the counters. The search visits every situation the start leads to, then walks backwards from the goals:
what it does not meet on the way back is a dead end. Free walking inside a region costs nothing, and harmless one-time
actions are taken at once (`reduce`), which keeps levels with dozens of keys small. If the budget runs out the answer is
"no verdict", never "safe".

`tests/softlock_check_test.cpp` compares the verdict with a separate cell-by-cell search without any of these shortcuts
on 20000 random maps per run. `tests/softlock_map_test.cpp` plays both answers in the running game: a hero walks the
reported steps and is really locked in, then walks the reported solution and wins.

## Limits

- One player. What other players, bots or enemies do to the map is not searched, except through triggers.
- Values that grow without end (a repeatable action that gives) are cut off where they stop mattering.
- Timing, jumps and skill are not judged: a gap the movement grid cannot cross is a wall unless a link says otherwise.
