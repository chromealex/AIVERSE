# Imported gameplay modifiers and city traffic

Implementation 6957aff503.

Base `1946ac4a30`. Before landing the branch measured 31.3% switched and
57.6% written. This stage leaves the C++ owners in place.

## Comparison

Compared `engine/game/ScriptApi.cpp` gSetDeformation through
gSetUpgradeModifier and gTrafficLight through gTrafficKind. The extended
parser and dispatcher in twin_syntax and twin_tick admit the fourteen
names and retain nested point tables without changing integer NativeState
storage. The new game/twin_modifiers module delegates to rule_api and
object_deformation. A stale handle usually returns false. Deformation
requires a live unit, distinguishes missing and explicit nil, and validates
a replacement before touching the current shape.

In C++, DeformationCollision.h skips contacts on disabled recipes and
ground sprites while ScriptApi.cpp still reads the type defaults for
gSetDeformation. The shared match_setup._bent now keeps those defaults
without enabling collision. Malformed sprite recipes are still discarded
during setup, so a later Lua update cannot reproduce a deferred C++ parse
error for such a recipe. The test covers valid defaults and invalid edits.

The new game/twin_traffic module delegates signal phase and road axis,
incident creation and merging, population and citizen lookup to traffic,
traffic_city and traffic_population. A missing traffic store returns just
nil for traffic_gang. An active city returns the statistics as a second
result even without an active gang. Incidents, place shifts, gang members
and vehicle kinds are snapshots.

## Checks

* Pinned Fledge check passed on each independent module, then on
  game/twin_hook.fdg. Tests use the crossroads from traffic_headless_test.
  Passed 5/5 fixed, 5/5 float and the 6/6 existing fixed ipairs regressions.
* For native comparison, used the first Lua hook, map and rules in
  tests/fledge/modules/twin_modifiers_test.fdg and enabled the income
  module in a temporary project. The project loader initially rejected
  the direct match fixture because it requires a tileset. Added a
  temporary roads.json with atlas a.png, tileSize [16,16] and road R
  and land . terrains both mapped to ground and tile 0. No image was
  loaded in headless mode. Existing C++ headless with
  `--lua-twin-parity --require-twins --seed 37 --twin-ticks 42` passed
  all 42 ticks with firstDivergence -1 and no errors.
* For the second hook added a completion log after the incident checks.
  Native Lua reached it without errors. Its mutations differ from Income
  at tick 1 as expected. The interpreter asserts component values, invalid
  patch rollback, clearing, linked commute and gang snapshots separately.
  These probes check Lua behavior without asserting binary checksum parity
  between the headless implementations.

## Next

Check host diagnostics and deferred malformed sprite recipes. No full
integration gate, CMake rebuild or whole-file Ready claim in this stage.
