"""Cross-check project Lua state and live entity tables with two fixed-point runners."""
import fledge_project_hooks as hooks

SCRIPTS = {
    "scripts/alias.lua": """on("start", function()
  local t = {n=2}
  local list = {4,9}
  state.left, state.right = t, t
  state.first, state.second = list, list
end)
on("tick", function(tick)
  if tick == 0 then
    state.left.n = state.left.n + 1
    state.first[1] = 7
    game.log("dispatch=", state.right.n, state.second[1])
  end
end)
""",
    "scripts/state.lua": """on("start", function()
  state.row = {n=-3, label="alpha", active=true, ratio=fx(3,4), list={2,4}}
end)
on("tick", function(tick)
  local row = state.row
  row.n = row.n + 1
  row.list[2] = row.list[2] + 2
  if tick % 20 == 0 then
    game.log("dispatch=", tick, state.row.label, state.row.n, state.row.list[2], row.ratio)
  end
end)
every(1, function(tick)
  local row = state.row
  if row.active then game.log("dispatch=active", tick, row.n)
  else game.log("dispatch=inactive", tick, row.n) end
  row.active = not row.active
end)
""",
    "scripts/entity.lua": """on("start", function()
  local p = game.player(1)
  local h = game.units({owner=p.slot,kind="unit"})[1]
  state.handle = h
  local d = game.data(h)
  d.stash = {n=1}
  if game.count({has="stash"}) == 1 then game.log("dispatch=created", p.slot) end
end)
on("tick", function(tick)
  local h = state.handle
  local d = game.data(h)
  local alias = d.stash
  alias.n = alias.n + 1
  if tick % 20 == 0 and game.has_data(h, "stash") then
    game.log("dispatch=unit", tick, game.data(h).stash.n)
  end
end)
every(1, function(tick)
  local d = game.data(state.handle)
  d.stash.n = d.stash.n + 100
  game.log("dispatch=timer", tick, game.data(state.handle).stash.n)
end)
""",
}

# Native ScriptEngine dispatches due timers before tick handlers. A save at
# tick 20 already contains the nested writes through tick 19, but no timer.
EXPECTED = {
    "scripts/alias.lua": ["[script t=0] dispatch= 3 7"],
    "scripts/state.lua": [
        "[script t=0] dispatch= 0 alpha -2 6 0.75",
        "[script t=20] dispatch=active 20 17",
        "[script t=20] dispatch= 20 alpha 18 46 0.75",
        "[script t=40] dispatch=inactive 40 37",
        "[script t=40] dispatch= 40 alpha 38 86 0.75",
    ],
    "scripts/entity.lua": [
        "[script t=0] dispatch=created 1",
        "[script t=0] dispatch=unit 0 2",
        "[script t=20] dispatch=timer 20 121",
        "[script t=20] dispatch=unit 20 122",
        "[script t=40] dispatch=timer 40 241",
        "[script t=40] dispatch=unit 40 242",
    ],
}


def dispatch(text, name, start):
    expected = [line for line in EXPECTED[name] if not start or not line.startswith("[script t=0]")]
    actual = [line for line in text.splitlines() if "dispatch=" in line]
    assert actual == expected, (name, start, actual)


if __name__ == "__main__":
    hooks.main(SCRIPTS, dispatch, __doc__)
