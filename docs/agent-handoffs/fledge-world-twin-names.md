# Rule names from native twins

Base `ab3f93cae2` merged as `c82e247c28`. Plan `b2d659f7f1`.
Code and tests `01324bde41`. Last project measurement was 31.4% switched
and 58.9% written. Neither NativeLua.cpp nor Script.cpp is newly Ready.

## Comparison

Reviewed twinResourceName and twinTypeName in engine/game/NativeLua.cpp,
argInt in engine/game/Script.cpp and the existing twin_api lookup functions.
The simulation VM exposes both functions before the project chunk runs,
but resolves names only inside a hook. It validates argument one first.
Integer and floored fx indices are accepted. Missing entries yield one nil.

The extended parser in game/twin_syntax.fdg accepts lookup references and
variable argument lists. The small standalone tick grammar retains its
original restrictions. In game/twin_tick.fdg, direct calls and local or
file-level function references share the same conversion and rule lookup.
The single-argument path evaluates the expression without building a new
list. Other arguments still execute in source order before validation.
The change is limited to these two functions. It does not expose a mutable
global library table.

## Tests

All three new tests failed before the change. Aliasing a lookup reported
an unsupported field, an omitted argument prevented loading the chunk,
and top-level calls gave a generic scalar error. The new tests passed
3/3 in both numeric modes. A combined interpreter invocation passed 39/39
in each mode for twin_names, twin_api, twin_constants, twin_live,
twin_tostring, twin_syntax and twin_economy, using the existing
twin_loop_fixture helper.

Compared arm64 Release headless binaries on macOS. Reused the C++ income
runner from [the previous comparison](fledge-world-twin-tostring.md).
Its NativeLua, Script and Income sources are unchanged. Built Fledge with
`python3 -B tools/fledge/build_battle.py "$FDG" --app headless --release`.
Use the fixture's game.json, rules.json and a.json, writing the tested
source as native/income.twin.lua. The initial benchmark extractor missed
the file-level aliases. Reading the entire source literal fixed the harness.

For both binaries run `--project "$GAME" --lua-twin-parity --require-twins
--quiet --seed 37 --twin-ticks 5`. Exit codes, parsed JSON and stderr
matched in all 11 scenarios. GOOD completed 5 ticks, BAD reported four
errors and recovered on tick five. Eight load-time checks combined direct
and aliased calls, the two names and valid or invalid arguments. All were
refused before tick zero with matching locations. The remaining case used
1,200 ticks and the source below. No case diverged.

Whole-process median milliseconds from two series, one warmup and 11
launches per executable per series, alternating order. First-series latency
was variable during the later checks. These numbers include process startup
and both matches.

| Source | C++ first | Fledge first | C++ repeat | Fledge repeat |
| --- | ---: | ---: | ---: | ---: |
| GOOD | 21.774 | 6.742 | 21.429 | 6.444 |
| BAD | 20.908 | 6.163 | 21.185 | 6.214 |
| 1,200 ticks | 274.940 | 53.184 | 232.594 | 13.402 |

```lua
local resource=twin.resource_name
local kind=twin.type_name
function tick(s)
  if game.tick()%20==0 then
    for _,p in ipairs(game.players()) do game.give(p,resource(s.v.resource),fx.raw(s.v.amount)) end
  end
  assert(kind(0,false)=='pawn' and twin.resource_name(0,7)=='gold')
end
```

Next run the merged-tree gates. Full release comparison here was fixed
point. Float used the interpreter tests.
