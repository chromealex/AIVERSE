"""Cross-run standard rule overrides with the original Lua and standalone hosts."""
import json

import fledge_project_hooks as hooks


# List sources in reverse execution order. Periods collide on ticks 0 and 30.
PERIODS = {"waves": 3, "victory": 5, "triggers": 2}


def definition(name, step):
    return f"""std.period.{name} = {step}
function std.{name}(tick)
  game.log("dispatch={name}:" .. tick)
end
"""


def prepare(folder, name, periods):
    first, *rest = reversed(periods)
    game = hooks.project(folder, f"scripts/std/{first}.lua", definition(first, periods[first]))
    paths = [f"scripts/std/{first}.lua"]
    for key in rest:
        paths.append(f"scripts/std/{key}.lua")
        (game / paths[-1]).write_text(definition(key, periods[key]))
    paths.extend(["scripts/start.lua", "scripts/std/commands.lua"])
    (game / paths[-2]).write_text("""on("start", function()
  game.command(1, {type="auto_build", param=41})
  game.command(1, {type="sell", units={game.units{player=1}[1]}})
end)
""")
    (game / paths[-1]).write_text("""function std.auto_build(t, p, a)
  game.log("dispatch=build:" .. t .. ":" .. p .. ":" .. a)
end
function std.sell(t, p, e)
  game.log("dispatch=sell:" .. t .. ":" .. p .. ":" .. e)
end
""")
    rules = game / "rules.json"
    rules.write_text(rules.read_text().replace(json.dumps(paths[:1]), json.dumps(paths)))
    return game


CASES = {"standard": PERIODS, "disabled": dict(PERIODS, victory=0, waves=0)}


def verify(text, name, start):
    expected = [f"[script t={tick}] dispatch={key}:{tick}"
                for tick in range(start, 60)
                for key, period in CASES[name].items() if period and tick % period == 0]
    if not start:
        offset = sum(bool(period) for period in CASES[name].values())
        expected[offset:offset] = ["[script t=0] dispatch=build:0:1:41", "[script t=0] dispatch=sell:0:1:2"]
    actual = [line for line in text.splitlines() if "dispatch=" in line]
    assert actual == expected, (name, start, actual[:10], expected[:10], len(actual), len(expected))


if __name__ == "__main__":
    hooks.main(CASES, verify, __doc__, prepare)
