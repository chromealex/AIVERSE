# Rules of a game in Fledge

What a game did in `scripts/*.lua` it does in a Fledge file. The rules call the match directly, there is no border and no other world.

## A file of rules

```
use game/rule_scripts as rules
use game/rule_api as api

fn register(s: rules.Scripts) {
	rules.on(s, "start", (g, e) => begin(g))
	rules.every(s, num.of(2), wear)
	rules.on_enter(s, "bridge", (g, e) => api.damage(g, e.unit, num.of(5), pools.nobody(), ""))
	rules.action(s, "chain_heal", chain_heal)
}
```

`match_setup.begin` takes them: `Wish { ..., script: s }`. It reads the commands of the rules (`"commands"`) and runs `start` on the first step.
A whole example is `tests/fledge/rules/lab_rules.fdg`, six scripts of Lua and their twins in Fledge.

Handlers run in the order in which they were registered. A checksum depends on this order, so keep that of the Lua files (by name of the file).

| Lua | Fledge |
|---|---|
| `on(name, f)` | `rules.on(s, name, f)`; `"start"`, `"tick"` or the name of an event |
| `every(seconds, f)` | `rules.every` |
| `on_enter`, `on_leave`, `on_field_threshold` | `rules.on_enter`, `rules.on_leave`, `rules.on_field_threshold` |
| `after(seconds, name, arg)` | `rules.after`; the name is that of an action |
| a global function of an effect, a trigger or a cell | `rules.action`; of a condition `rules.condition` |
| `on_command`, a command's `fn` | `rules.on_order`; false refuses it |
| `modify_damage`, `filter_command`, `can_build`, `can_train`, `can_cast` | `rules.before_damage`, `before_command`, `can_build`, `can_train`, `can_cast` |
| an own `scripts/std/victory.lua` and the like | `rules.instead` |
| `state` | `rules.state(g)`, a `tables.Table`: saved and part of the checksum |
| `game.data(unit)`, `has_data`, `clear_data` | `rules.data`, `rules.has_data`, `rules.clear_data` |
| `game.log`, `log` | `rules.say` |
| `game.units{...}`, `count`, `nearest` | `api.units(g, filter)`, `len(...)`, `api.nearest` |
| `game.field_get`, `field_set`, `field_add`, `field_sum`, `field_find` | `rule_fields`: `at`, `write` with `Way`, `sum`, `find` |
| `fx(4, 5)` | `num.of(4)/num.of(5)`: it cuts, `num.ratio` rounds |
| all else of `game.*` | the function of the same name in `rule_api`; what is one read is read: `g.tick`, `pools.get(g.unit, e).hp` |

Values that live from step to step belong into `rules.state` or `rules.data`. A `let` outside of them is lost by a save.

Not in `rule_api` yet: raids, progression, bosses, premises and accounts, traffic, ways over a grid (`grid_path`, `grid_sample_segment`). Rules may call the
modules of `engine/fledge/game/` for these themselves.

## Compare a match with an older engine

`python3 tools/fledge/run.py tests/fledge/rules/rule_lab.fdg RULES MAP SEED SECONDS lab` runs a match with computer players and without any C++ and writes the
checksum of every 20th step, as `nemi_headless --checksum-log` does. With `TICK SAVE` after it, it stops at that step, reads the save
of the other engine (`--save FILE --save-at SECONDS`) and names the parts of the state that differ.
