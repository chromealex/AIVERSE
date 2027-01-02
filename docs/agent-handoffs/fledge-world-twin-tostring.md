# Native twin table conversion for headless

Base `bd7a3aecb6` merged as `1b25e3e7fd`. Registration `c80b92c8b8` also
resolved a duplicate plan line from the voxel merge. Implementation and
tests `9b76c79634`. The last overall measurement was 31.4% switched and
58.9% written. This change leaves Script.cpp and NativeLua.cpp open.

## Why this path

The thirteen translation units in `engine/game/disabled/` belong to
packaged clients. The top-level `nemi_game_module` refuses OFF for any
of them while building headless. Actor systems, voxel systems and user
scripts have equivalent checks. Regular headless therefore uses the full
host. Keep `game/headless_project.fdg` selecting both hosts.

Two CMake issues remain in the standalone-only entry point. With
`NEMI_HEADLESS_ONLY=ON`, the explicit built-in voxel native path and
the voxel_sandbox template, configuration exited 1 because Only.cmake
never supplies the full build's default NEMI_GAME_WITH_VOXEL_SYSTEMS.
With an empty native directory override and NEMI_GAME_WITH_RAID=OFF,
the same template configured successfully and warned that the variable
was unused. Follow up in Only.cmake by checking explicit module omissions
and the default voxel host. No packaging or CMake changes in this stage.

## Runtime

The original Fledge evaluator refused __tostring in setmetatable. Both
initial tests failed with unsupported metamethod diagnostics. Compared
`engine/game/Script.cpp` sbSetMetatable, safe_tostring and sbPrint,
`engine/game/NativeLua.cpp` and `third_party/lua/lauxlib.c` luaL_tolstring.

`game/twin_base.fdg` now allows the field and retains the __gc and __mode
guards. `game/twin_tick.fdg` checks the publicly visible metatable before
dispatching the actual raw method. It uses the existing hook call frame,
argument and result handling, error locations and budgets. The first
string or integer result is used. Direct print still reports the type.
A recursive hook remains bounded. A proxy claiming an absent raw method
keeps the safe type name instead of exposing an address. This change
covers the supported twin table subset, not arbitrary Lua or string.format.

## Checks

`tests/fledge/modules/twin_tostring_test.fdg` passed four tests in both
deterministic and float modes. An aggregate interpreter invocation initially
lacked the existing twin_loop_fixture import. Staging that helper alongside
the tests gave 20/20 per mode, including twin_base, twin_pairs,
twin_loop_close and twin_local_close.

Two older native runners reported prelude:42. Their embedded Lua had
the older fallback sort. Linked the current income registration and
`examples/native/income/Income.cpp` with the Release headless objects
and libraries containing the current Script.cpp prelude. The resulting
native error names prelude:20. Built the Fledge Release program with
`python3 -B tools/fledge/build_battle.py "$FDG" --app headless --release`.
Both runners were arm64 on macOS.

Use MAP and RULES from twin_loop_fixture, its game.json and a.json, and
each test body as native/income.twin.lua. Run both hosts with
`--project "$GAME" --lua-twin-parity --require-twins --quiet --seed 37 --twin-ticks 5`.
Exit status, parsed report and stderr matched on every run. Each pair
reported firstDivergence -1. The error cases each counted four failures.
The timings below are whole-process medians in milliseconds after one
warmup per runner and eleven measured launches each, alternating order.

| Case | Status | C++ | Fledge |
| --- | ---: | ---: | ---: |
| Public, hidden and replaced methods | 0 | 20.224 | 5.629 |
| Wrong results and a user error | 1 | 20.111 | 5.405 |
| Four non-callable types | 1 | 20.688 | 5.953 |
| Conversion every tick for 1,200 ticks | 0 | 227.331 | 13.679 |

The long run used the same project and seed, changing only the tick limit
and the source below. These are CLI timings, including both simulations.

```lua
function tick(s)
  if game.tick()%20==0 then
    for _,p in ipairs(game.players()) do game.give(p,twin.resource_name(s.v.resource),fx.raw(s.v.amount)) end
  end
  local function render(t) return t.stamp end
  local point=setmetatable({stamp=game.tick()},{__tostring=render})
  assert(tostring(point)==tostring(game.tick()))
end
```
