"""Check callback-local Lua imports in two fixed-point headless runners."""
import fledge_project_hooks as hooks
import fledge_project_library as library
import fledge_project_require as modules

SCRIPTS = {
    "scripts/nested_import.lua": """function before_damage(info)
  local inner = require("scripts/lib/add.lua")
  if inner == state.outer then game.log("dispatch=nested", inner(5)) end
  return 1
end
on("start", function()
  local u = game.spawn("footman", 1, 12, 12)
  state.outer = require("lib.add")
  game.damage(u, 5)
  state.outer = nil
end)
""",
    "scripts/call.lua": """on("start", function()
  local f = require("lib.add")
  local other = require("scripts/lib/add.lua")
  state.total = f(3)
  if f == other then game.log("dispatch=start", state.total) end
end)
every(1, function(tick)
  local f = require("scripts/lib/add.lua")
  local other = require("lib.add")
  state.total = f(state.total)
  if f == other then game.log("dispatch=every", tick, state.total) end
end)
""",
    "scripts/cells.lua": """on("tick", function(tick)
  local grid = require 'lib.grid'
  if tick % 20 == 0 then
    local alias = require("scripts/lib/grid.lua")
    local cx, cz = grid.unkey(grid.key(tick, 4))
    local x, z = alias.center(cx, cz)
    if grid == alias then game.log("dispatch=grid", tick, x, z) end
  end
end)
""",
    "scripts/registered.lua": """local first = require("lib.disabled")
on("start", function()
  local again = require("scripts/lib/disabled.lua")
  if first == false and again == false then game.log("dispatch=start") end
end)
every(1, function(tick)
  local answer = require("lib.disabled")
  if answer == false then game.log("dispatch=cached", tick) end
end)
""",
}


def project(folder, name, source):
    if name == "scripts/nested_import.lua":
        game = hooks.project(folder, name, source)
        lib = game / "scripts/lib"
        lib.mkdir()
        (lib / "add.lua").write_bytes(modules.LIBRARIES["scripts/call.lua"]["add"].encode())
        return game
    if name == "scripts/call.lua":
        return modules.project(folder, name, source)
    if name == "scripts/cells.lua":
        return library.project(folder, name, source)
    game = hooks.project(folder, name, source)
    lib = game / "scripts/lib"
    lib.mkdir()
    (lib / "disabled.lua").write_bytes(modules.LIBRARIES["scripts/values.lua"]["disabled"].encode())
    return game


# Script.cpp sbRequire resolves both names to the same entry in game.loaded,
# including false. A second load of disabled.lua would register after startup.
EXPECTED = {
    "scripts/nested_import.lua": [(0, "nested 9")],
    "scripts/call.lua": [(0, "start 7"), (20, "every 20 11"), (40, "every 40 15")],
    "scripts/cells.lua": [(0, "grid 0 0.5 4.5"), (20, "grid 20 20.5 4.5"), (40, "grid 40 40.5 4.5")],
    "scripts/registered.lua": [(0, "disabled"), (0, "start"), (20, "cached 20"), (40, "cached 40")],
}


def dispatch(text, name, start):
    expected = [f"[script t={t}] dispatch={entry}" for t, entry in EXPECTED[name] if t >= start]
    actual = [line for line in text.splitlines() if line.startswith("[script ") or "dispatch=" in line]
    assert actual == expected, (name, start, actual)


if __name__ == "__main__":
    hooks.main(SCRIPTS, dispatch, __doc__, project)
