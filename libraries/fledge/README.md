# Game libraries in Fledge

Parts of `libraries/include` written anew in [Fledge](https://github.com/chromealex/fledge) for the engine's move to it.
Each folder is a package with tests; general algorithms are packages of Fledge itself and are not kept here.

| Package | From |
|---|---|
| `puzzles` | rules, solvers and hints of the puzzle mechanics |
| `behavior` | memory, moods, groups, senses, director and learning of characters |
| `gamerules` | cards, turns, runs, rhythm, factories, power grids |
| `controls` | touch sticks, buttons and gestures; colours, sizes and keys for more players |
| `gametime` | clock, shifts, errands, weather |
| `growth` | production while the player is away, prestige; uses Fledge's package `bignum` |
| `lipsync` | mouth shapes for speech |
| `beacons` | adverts of Bluetooth LE sensors, presence in rooms |

Their results were compared with the C++ headers on random input; nothing in the engine uses them yet.
