"""Check project-local Lua functions against a native fixed-point headless runner."""
import fledge_project_hooks as hooks

SCRIPTS = {
    "scripts/closures.lua": """local function decoy(v) return 99 end
function before_damage(info)
  local f = state.callback
  if not f then return info.amount end
  state.seen = f(3)
  local n = 5
  local function answer(k) return n + k end
  game.data(info.unit).reply = answer
  return 1
end
on("start", function()
  local u = game.spawn("footman", 1, 12, 12)
  local n = 10
  local function add(k) n = n + k return n end
  state.callback = add
  game.damage(u, 5)
  local f = game.data(u).reply
  local result = f(n)
  state.callback = nil
  game.data(u).reply = nil
  game.log("dispatch=closures", state.seen, n, result)
end)
""",
    "scripts/registered.lua": """function on_start()
  game.log("dispatch=start")
end
on("start", on_start)
on("start", on_start)
function on_tick(t)
  if t % 20 == 0 then game.log("dispatch=explicit", t) end
end
on("tick", on_tick)
function on_tick(t)
  if t % 20 == 0 then game.log("dispatch=implicit", t) end
end
""",
    "scripts/reference.lua": """local function init(...)
  game.log("dispatch=argc", select("#", ...))
end
on("start", init)
local function report(t)
  game.log("dispatch=first", t)
end
every(1, report)
local function report(t)
  game.log("dispatch=second", t)
end
every(1, report)
""",
    "scripts/recursive.lua": """local function sum(n)
  if n <= 0 then return 0, 0 end
  local total, depth = sum(n - 1)
  return total + n, depth + 1
end
local function values(n)
  return sum(n)
end
on("start", function()
  state.total, state.depth = values(5)
  game.log("dispatch=start", state.total, state.depth)
end)
every(1, function(tick)
  local total, depth = values(state.depth % 8 + 1)
  state.depth = depth
  state.total = state.total + total
  game.log("dispatch=next", tick, total, depth, state.total)
end)
""",
    "scripts/data.lua": """local function change(row, n)
  row.count = row.count + n
  return row.count
end
local function advance(h, n)
  local d = game.data(h)
  local count = change(d.row, n)
  local total = change(state.row, count)
  return count, total
end
on("start", function()
  state.unit = game.units({owner=1,kind="unit"})[1]
  state.row = {count=10}
  game.data(state.unit).row = {count=1}
end)
on("tick", function(tick)
  if tick % 20 == 0 then
    local d = game.data(state.unit)
    local count, total = advance(state.unit, 2)
    game.log("dispatch=data", tick, count, total, d.row.count, state.row.count)
  end
end)
""",
    "scripts/shadow.lua": """local function mark(n)
  return n + 10
end
function delayed(arg)
  game.log("dispatch=delayed", mark(arg))
end
on("start", function()
  game.after(1, "delayed", 7)
end)
every(1, function(tick)
  game.log("dispatch=early", mark(tick))
end)
local function mark(n)
  return n + 100
end
every(1, function(tick)
  game.log("dispatch=late", mark(tick))
end)
""",
}


# ScriptEngine.cpp calls delayed by global name. The function itself and the
# first handler retain the earlier lexical binding even after save and load.
EXPECTED = {
    "scripts/closures.lua": [(0, "closures 13 13 18")],
    "scripts/registered.lua": [
        (0, "start"), (0, "start"),
        (0, "explicit 0"), (0, "implicit 0"),
        (20, "explicit 20"), (20, "implicit 20"),
        (40, "explicit 40"), (40, "implicit 40"),
    ],
    "scripts/reference.lua": [
        (0, "argc 0"),
        (20, "first 20"),
        (20, "second 20"),
        (40, "first 40"),
        (40, "second 40"),
    ],
    "scripts/recursive.lua": [
        (0, "start 15 5"),
        (20, "next 20 21 6 36"),
        (40, "next 40 28 7 64"),
    ],
    "scripts/data.lua": [
        (0, "data 0 3 13 3 13"),
        (20, "data 20 5 18 5 18"),
        (40, "data 40 7 25 7 25"),
    ],
    "scripts/shadow.lua": [
        (20, "delayed 17"),
        (20, "early 30"),
        (20, "late 120"),
        (40, "early 50"),
        (40, "late 140"),
    ],
}


def dispatch(text, name, start):
    expected = [f"[script t={t}] dispatch={entry}" for t, entry in EXPECTED[name] if t >= start]
    actual = [line for line in text.splitlines() if line.startswith("[script ") or "dispatch=" in line]
    assert actual == expected, (name, start, actual)


if __name__ == "__main__":
    hooks.main(SCRIPTS, dispatch, __doc__)
