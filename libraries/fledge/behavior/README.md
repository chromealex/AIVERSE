# behavior

What makes characters of a game act like persons, for [Fledge](https://github.com/chromealex/fledge). Integers only, no
capabilities; the same input gives the same result on every platform. For plans to reach a goal there is the package
`planning`.

```fdg
use behavior/memory
use behavior/mood

fn main() {
	let m = memory.empty(16, 100, 1)
	let brave = mood.Person { traits: [900], feelings: [0], recovery: 1, time: 0 }
	let fight = mood.Goal { base: 0, traits: [500], feelings: [-900], topic: 0, subject: 0, memory: 0, possible: true }
	let flee = mood.Goal { base: 200, traits: [0], feelings: [900], topic: 0, subject: 0, memory: 0, possible: true }
	print(mood.choose(brave, m, [fight, flee], 0))    // 0
	mood.feel(brave, [700], 1000, 0)                  // afraid
	print(mood.choose(brave, m, [fight, flee], 0))    // 1
	print(mood.choose(brave, m, [fight, flee], 600))  // 0: it calmed down
}
```

| Module | What |
|---|---|
| `behavior` | a board of facts that a group knows, some only for a time |
| `behavior/memory` | episodes that fade; what to expect from somebody |
| `behavior/mood` | traits, feelings, and which goal wins |
| `behavior/group` | a leader, and a member for each job |
| `behavior/places` | the best places to go; the influence of friends and threats |
| `behavior/senses` | who was seen, where and when |
| `behavior/director` | keeps the game between too easy and too hard |
| `behavior/difficulty` | how hard the next match should be |
| `behavior/learning` | choosing by weights, learning from examples and from own results |

Times are ticks of the game. Ties go to the lower index.

Run `fledge test mood.fdg`, and the same for the other files, to check the package. MIT license.
