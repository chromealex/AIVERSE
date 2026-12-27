# gametime

The time of a game world for [Fledge](https://github.com/chromealex/fledge): a clock with days and weeks, work, needs
and weather. Everything follows from the tick, so there is hardly anything to save. No capabilities.

```fdg
use gametime
use gametime/weather

fn main() {
	let c = gametime.Clock { day_ticks: 24000, start: 480, weekday: 0, work_days: 5 }
	let now = gametime.at(c, 100000)
	print($"day {now.day}, {now.minute/60}:{now.minute%60}")   // day 4, 12:0
	let night = gametime.Shift { from: 1320, to: 360 }
	print(gametime.until_shift(c, now.day, now.minute, night, 0, false))   // 600
	print(weather.at(weather.mild(7), 0.0).wet)   // 1.0: it has just rained
}
```

| Module | What |
|---|---|
| `gametime` | clock, weekdays, shifts also over midnight, sleep, needs |
| `gametime/errands` | a few people per day who have something to do at a random time |
| `gametime/weather` | rain, wind, wet ground and puddles, for the look only: it uses floating point |

Run `fledge test gametime.fdg`, and the same for the other files, to check the package. MIT license.
