"""Verify game.after and named project callbacks in two fixed-point runners."""
import re

import fledge_project_hooks as hooks

SCRIPTS = {
    "scripts/timers.lua": """function delayed(arg)
  if arg == nil then
    game.log("dispatch=nil")
  elseif arg == false then
    game.log("dispatch=false")
  else
    game.log("dispatch=table", arg.n, arg.ratio)
    if arg.n == 1 then
      arg.n = 2
      game.after(1, "delayed", arg)
      arg.n = 99
    end
  end
end
on("start", function()
  local payload = {n=1, ratio=fx(3,4)}
  game.after(2, "delayed", false)
  game.after(1, "delayed", nil)
  game.after(1, "delayed", payload)
  game.after(0, "delayed")
  payload.n = 99
end)
every(1, function(tick)
  game.log("dispatch=every", tick)
end)
""",
    "scripts/named.lua": """function enabled(ctx)
  game.log("dispatch=condition", ctx.tick, ctx.args.tag)
  return ctx.args.tag == "yes"
end
function fired(ctx)
  game.log("dispatch=action", ctx.tick, ctx.trigger, ctx.args.tag)
end
""",
    "scripts/globals.lua": """function on_start()
  game.log("dispatch=global-start")
end
function on_tick(tick)
  if tick % 10 == 0 then game.log("dispatch=global-tick", tick) end
end
on("start", function()
  game.log("dispatch=start")
end)
on("tick", function(tick)
  if tick % 10 == 0 then game.log("dispatch=tick", tick) end
end)
every(fx(1,2), function(tick)
  game.log("dispatch=half", tick)
end)
""",
    "scripts/events.lua": """on("start", function()
  state.first = game.spawn("footman", 1, 31, 24)
end)
on("tick", function(tick)
  if tick == 23 then state.next = game.spawn("footman", 1, 33, 24) end
  if tick == 31 then game.damage(state.first, 10, state.next) end
  if tick == 38 then game.kill(state.first) end
end)
on("spawned", function(e)
  game.log("dispatch=spawn", e.event, e.tick, e.player, e.owner, e.unit_type, e.unit, e.x, e.z)
end)
on_area("ford", "enter", function(e)
  game.log("dispatch=area", e.event, e.area, e.unit, e.owner, e.x, e.z)
end)
on("damage", function(e)
  game.log("dispatch=hit", e.tick, e.unit, e.source, e.amount)
end)
on("unit_died", function(e)
  game.log("dispatch=died", e.tick, e.unit, e.owner, e.unit_type)
end)
""",
}


def project(folder, name, source):
    game = hooks.project(folder, name, source)
    if name == "scripts/named.lua":
        rules = game / "rules.json"
        text = rules.read_text()
        marker = '"triggers": ['
        assert text.count(marker) == 1
        rules.write_text(text.replace(marker, marker + """
    {"id":"denied","event":"start",
     "conditions":[{"type":"script","fn":"enabled","tag":"no"}],
     "actions":[{"type":"script","fn":"fired","tag":"unreachable"}]},
    {"id":"accepted","event":{"type":"time","seconds":2},
     "conditions":[{"type":"script","fn":"enabled","tag":"yes"}],
     "actions":[{"type":"script","fn":"fired","tag":"ok"}]},
"""))
    return game


# ScriptEngine.cpp stores the serialized argument on enqueue and orders by
# (tick, seq), including timers queued by a callback while draining the queue.
EXPECTED = {
    # Explicit registrations precede globals, even when declared later.
    "scripts/globals.lua": [
        "[script t=0] dispatch=start",
        "[script t=0] dispatch=global-start",
        "[script t=0] dispatch=tick 0",
        "[script t=0] dispatch=global-tick 0",
    ] + [f"[script t={t}] dispatch={handler} {t}" for t in range(10, 60, 10)
         for handler in ("half", "tick", "global-tick")],
    # The standard ford trigger hits the second unit before the area hook.
    # Restoring the first unit's membership must not fire another enter.
    "scripts/events.lua": [
        "[script t=0] dispatch=spawn spawned 0 1 1 footman 538 29.5 22.5",
        "[script t=0] dispatch=area enter_area ford 538 1 29.5 22.5",
        "[script t=23] dispatch=spawn spawned 23 1 1 footman 539 34.5 23.5",
        "[script t=25] dispatch=hit 25 539 nil 5",
        "[script t=25] dispatch=area enter_area ford 539 1 34.5 23.5",
        "[script t=31] dispatch=hit 31 538 539 8",
        "[script t=39] dispatch=died 39 538 1 footman",
    ],
    "scripts/timers.lua": [
        "[script t=1] dispatch=nil",
        "[script t=20] dispatch=nil",
        "[script t=20] dispatch=table 1 0.75",
        "[script t=20] dispatch=every 20",
        "[script t=40] dispatch=false",
        "[script t=40] dispatch=table 2 0.75",
        "[script t=40] dispatch=every 40",
    ],
    "scripts/named.lua": [
        "[script t=0] dispatch=condition 0 no",
        "[script t=40] dispatch=condition 40 yes",
        "[script t=40] dispatch=action 40 accepted ok",
    ],
}


def dispatch(text, name, start):
    expected = [line for line in EXPECTED[name] if int(re.match(r"\[script t=(\d+)]", line)[1]) >= start]
    actual = [line for line in text.splitlines() if line.startswith("[script ") or "dispatch=" in line]
    assert actual == expected, (name, start, actual)


if __name__ == "__main__":
    hooks.main(SCRIPTS, dispatch, __doc__, project)
