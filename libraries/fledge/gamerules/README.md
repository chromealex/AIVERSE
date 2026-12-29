# gamerules

Rules of common kinds of games for [Fledge](https://github.com/chromealex/fledge). Integers only, no capabilities; the
same input gives the same result on every platform.

Cards, turns, runs, rhythm and factories are in the engine now: `engine/fledge/{card_stack,card_game,turn_order,room_run,rhythm,factory}.fdg`.

| Module | What |
|---|---|
| `gamerules/power` | power, water or gas: what connected parts share, storage, who goes dark first |
| `gamerules` | paying with several resources, goals that count events, jobs for workers |

A function that is not allowed now gives `false` or `none` and changes nothing. `valid` checks a state that comes from a
file or the network; all others expect a valid one. 
Run `fledge test power.fdg`, and the same for the other files, to check the package. MIT license.
