# Game libraries in Fledge

Parts of `libraries/include` written anew in [Fledge](https://github.com/chromealex/fledge) for the engine's move to it.
Each folder is a package with tests; general algorithms are packages of Fledge itself and are not kept here.

| Package | From |
|---|---|
| `behavior` | memory, moods, groups, senses, director and learning of characters |
| `gamerules` | power grids, paying with several resources, goals, jobs |
| `controls` | touch sticks, buttons and gestures; colours, sizes and keys for more players |
| `gametime` | clock, shifts, errands, weather |
| `growth` | production while the player is away, prestige; uses Fledge's package `bignum` |
| `beacons` | adverts of Bluetooth LE sensors, presence in rooms |

Their results were compared with the C++ headers on random input; nothing in the engine uses them yet. A package that is used moves to `engine/fledge`, as the puzzles did.
