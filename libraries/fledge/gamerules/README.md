# gamerules

Rules of common kinds of games for [Fledge](https://github.com/chromealex/fledge). Integers only, no capabilities; the
same input gives the same result on every platform.

```fdg
use gamerules/turns

fn main() {
	let hero = turns.Actor { owner: 0, initiative: 5, most: 2, points: 0, alive: true }
	let wolf = turns.Actor { owner: 1, initiative: 7, most: 1, points: 0, alive: true }
	if let t = turns.begin([hero, wolf]) {
		print(turns.active(t))   // 1: the wolf has more initiative
		if turns.queue(t, 1, turns.Action { actor: 1, target: 0, kind: 0, cost: 1, reaction: false }) {
			if let a = turns.resolve(t) { print("bites "+str(a.target)) }
		}
	}
}
```

| Module | What |
|---|---|
| `gamerules/cards` | card games with decks, hands, energy and a stack; what each player may see |
| `gamerules/turns` | initiative, action points, reactions |
| `gamerules/runs` | a run through a map of rooms with encounters and rewards |
| `gamerules/rhythm` | tempo changes, judging presses and held notes, combo |
| `gamerules/factory` | recipes, storage and links between nodes |
| `gamerules/power` | power, water or gas: what connected parts share, storage, who goes dark first |
| `gamerules` | paying with several resources, goals that count events, jobs for workers |

A function that is not allowed now gives `false` or `none` and changes nothing. `valid` checks a state that comes from a
file or the network; all others expect a valid one. Random ones take a generator of the standard module `random`.

Run `fledge test cards.fdg`, and the same for the other files, to check the package. MIT license.
