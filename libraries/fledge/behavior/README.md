# behavior

Who a character has seen, where and when, for [Fledge](https://github.com/chromealex/fledge). Integers only, no capabilities; the same
input gives the same result on every platform. The rest of what makes characters act like persons (memory, moods, groups, places,
director, difficulty and learning) is in `engine/fledge`, with more abilities than it had here; for plans to reach a goal there is
Fledge's package `planning`.

| Module | What |
|---|---|
| `behavior/senses` | who was seen, where and when |

Times are ticks of the game. Run `fledge test senses.fdg` to check the package. MIT license.
