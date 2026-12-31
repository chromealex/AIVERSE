"""Verify game.after and named project callbacks in two fixed-point runners."""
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
    expected = [line for line in EXPECTED[name] if not start or not line.startswith(("[script t=0]", "[script t=1]"))]
    actual = [line for line in text.splitlines() if "dispatch=" in line]
    assert actual == expected, (name, start, actual)


if __name__ == "__main__":
    hooks.main(SCRIPTS, dispatch, __doc__, project)
