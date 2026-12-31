"""Check project Lua require aliases and cached results in two fixed-point runners."""
import fledge_project_hooks as hooks

SCRIPTS = {
    "scripts/scope.lua": """local k = 42
local first = require 'lib.offset'
local second = require('scripts/lib/offset.lua')
local function combine(x) return first(x) + k end
local k = 8
on('start', function()
  if first == second then game.log('dispatch=shared', combine(1), k) end
end)
""",
    "scripts/nested.lua": """local a = require("lib.outer")
local b = require("scripts/lib/outer.lua")
on("start", function()
  game.log("dispatch=main", state.count)
end)
""",
    "scripts/values.lua": """local a = require("lib.empty")
local b = require("lib.disabled")
local c = require("scripts/lib/empty.lua")
local d = require("scripts/lib/disabled.lua")
on("start", function()
  if a == true and b == false then game.log("dispatch=values") end
end)
every(1, function(tick)
  if c == true and d == false then game.log("dispatch=cached", tick) end
end)
""",
    "scripts/call.lua": """local f = require("lib.add")
local g = require("scripts/lib/add.lua")
on("start", function()
  state.total = f(3)
  game.log("dispatch=first", state.total)
end)
every(1, function(tick)
  state.total = g(state.total)
  game.log("dispatch=next", tick, state.total)
end)
""",
}

# Only the entry point is in rules.scripts. The loader must discover the
# other files from require calls, including the one in the outer module.
LIBRARIES = {
    "scripts/scope.lua": {
        "offset": """local k = require('lib.base')
local function add(x) return x + k end
return add
""",
        "base": "return 3",
    },
    "scripts/nested.lua": {
        "outer": """local a = require("lib.leaf")
local b = require("scripts/lib/leaf.lua")
on("start", function()
  state.count = state.count + 1
  game.log("dispatch=outer", state.count)
end)
""",
        "leaf": """on("start", function()
  state.count = 1
  game.log("dispatch=leaf", state.count)
end)
every(1, function(tick)
  state.count = state.count + 1
  game.log("dispatch=leaf", tick, state.count)
end)
""",
    },
    "scripts/values.lua": {
        "empty": """on("start", function() game.log("dispatch=empty") end)
return nil
""",
        "disabled": """on("start", function() game.log("dispatch=disabled") end)
return false
""",
    },
    "scripts/call.lua": {
        "add": """local function add(n)
  return n + 4
end
return add
""",
    },
}


def project(folder, name, source):
    game = hooks.project(folder, name, source)
    lib = game / "scripts/lib"
    lib.mkdir()
    for module, text in LIBRARIES[name].items():
        (lib / (module + ".lua")).write_bytes(text.encode())
    return game


# Script.cpp sbRequire normalizes the path before lookup. A false result
# occupies the cache too, so neither spelling registers another handler.
EXPECTED = {
    "scripts/scope.lua": [(0, "shared 46 8")],
    "scripts/nested.lua": [
        (0, "leaf 1"),
        (0, "outer 2"),
        (0, "main 2"),
        (20, "leaf 20 3"),
        (40, "leaf 40 4"),
    ],
    "scripts/values.lua": [
        (0, "empty"),
        (0, "disabled"),
        (0, "values"),
        (20, "cached 20"),
        (40, "cached 40"),
    ],
    "scripts/call.lua": [
        (0, "first 7"),
        (20, "next 20 11"),
        (40, "next 40 15"),
    ],
}


def dispatch(text, name, start):
    expected = [f"[script t={t}] dispatch={entry}" for t, entry in EXPECTED[name] if t >= start]
    actual = [line for line in text.splitlines() if line.startswith("[script ") or "dispatch=" in line]
    assert actual == expected, (name, start, actual)


if __name__ == "__main__":
    hooks.main(SCRIPTS, dispatch, __doc__, project)
