"""Cross-check table exports and unchanged Lua Lab libraries in two headless runners."""
import fledge_project_hooks as hooks

from fledge_legacy_lab import legacy_bytes

PAIR = """local function add(a, b) return a + b end
local function split(n) return n // 10, n % 10 end
return {key=add, split=split, offset=7}
"""

SCRIPTS = {
    "scripts/export.lua": """local a = require("lib.pair")
local b = require("scripts/lib/pair.lua")
on("start", function()
  if a == b and a.key == b.key then game.log("dispatch=shared", a.offset) end
  state.n = a.key(18, b.offset)
end)
every(1, function(tick)
  local left, right = b.split(state.n)
  game.log("dispatch=pair", tick, left, right)
  state.n = a.key(state.n, b.offset)
end)
""",
    "scripts/cells.lua": """local grid = require("lib.grid")
local other = require("scripts/lib/grid.lua")
on("start", function()
  local cx, cz = grid.cell(fx(7,2), fx(9,4))
  state.key = other.key(cx, cz)
  if grid == other then game.log("dispatch=grid", cx, cz, state.key, grid.HALF) end
end)
every(1, function(tick)
  local x, z = grid.unkey(state.key)
  local px, pz = grid.center(x, z)
  if grid.inside(x, z) and not grid.inside(-1, z) then
    game.log("dispatch=cell", tick, px, pz, grid.dist2(px, pz, fx(1), fx(2)))
  end
  state.key = grid.key(x+1, z+1)
end)
""",
    "scripts/health.lua": """local util = require("lib.util")
on("start", function()
  local list = game.units({owner=1,kind="unit"})
  game.log("dispatch=units", util.count_units(1), util.count_units(2))
  game.damage(list[1], 10)
  game.damage(list[2], 30)
end)
every(1, function(tick)
  local list = game.units({owner=1,kind="unit"})
  local skip = {}
  local first = util.most_damaged(list, skip)
  if first then skip[first] = true end
  local second = util.most_damaged(list, skip)
  game.log("dispatch=injured", tick, first, second)
end)
""",
}


def project(folder, name, source):
    game = hooks.project(folder, name, source)
    lib = game / "scripts/lib"
    lib.mkdir()
    if name == "scripts/export.lua":
        (lib / "pair.lua").write_bytes(PAIR.encode())
    else:
        module = "grid.lua" if name == "scripts/cells.lua" else "util.lua"
        (lib / module).write_bytes(legacy_bytes("scripts/lib/" + module))
    return game


EXPECTED = {
    "scripts/export.lua": [
        (0, "shared 7"),
        (20, "pair 20 2 5"),
        (40, "pair 40 3 2"),
    ],
    "scripts/cells.lua": [
        (0, "grid 3 2 12290 0.5"),
        (20, "cell 20 3.5 2.5 6.5"),
        (40, "cell 40 4.5 3.5 14.5"),
    ],
    "scripts/health.lua": [
        (0, "units 5 5"),
        (20, "injured 20 5 4"),
        (40, "injured 40 5 4"),
    ],
}


def dispatch(text, name, start):
    expected = [f"[script t={t}] dispatch={entry}" for t, entry in EXPECTED[name] if t >= start]
    actual = [line for line in text.splitlines() if line.startswith("[script ") or "dispatch=" in line]
    assert actual == expected, (name, start, actual)


if __name__ == "__main__":
    hooks.main(SCRIPTS, dispatch, __doc__, project)
