# gamerules

Rules of common kinds of games for [Fledge](https://github.com/chromealex/fledge). Integers only, no capabilities; the
same input gives the same result on every platform.

Cards, turns, runs, rhythm, factories, power grids and jobs are in the engine now: `engine/fledge/{card_stack,card_game,turn_order,room_run,rhythm,factory,power_grid,work_items}.fdg`.

| Module | What |
|---|---|
| `gamerules` | paying with several resources, goals that count events |

Run `fledge test gamerules.fdg` to check the package. MIT license.
