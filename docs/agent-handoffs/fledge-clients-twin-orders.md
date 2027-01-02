# Player commands and match actions in imported hooks

Implementation adcf346493.

Follows `fec470bb5a`. Before landing the branch measured 31.3% switched
and 57.6% written. This stage leaves the C++ owners in place.

## Comparison

Compared `engine/game/ScriptApi.cpp` unitsArg, commandParam, gCommand,
gOrder, gCast, gPlayerAbility, gSetAbilityCooldown, gMessage, gVictory
through gEnableType, gAddScore, gClearData and gEnableTrigger against the
existing match operations. `game/twin_orders.fdg` uses script_command_names
for the external names, components, hero_input and progression for wire
parameters, and the original Fledge gameplay owners for validation and
application. `game/twin_syntax.fdg` and `game/twin_tick.fdg` admit these 14
calls in extended hooks.

A named parameter can still cause an error when a numeric param overrides
its value. Build lines keep the low 16 bits and replace both endpoints.
Trade with a sell field overrides even a given param. The queue flag needs
a Lua boolean. An integer with no z is an entity handle for order and cast.
A missing target suppresses an order. A valid cast still proceeds with a
zero point. The precheck before argument decoding preserves the native
short circuit on an unusable ability.

## Checks

* Pinned Fledge check passed first on the independent module and then on
  game/twin_hook.fdg. The new tests live in `twin_player_orders_test.fdg`.
  An initial test filename collided with the older `twin_orders_test.fdg`.
  Its tracked contents were restored before running the two suites.
  The interpreter passed 4/4 new fixed, 4/4 new float and 4/4 earlier fixed tests.
* Used the test map, rules plus the native income module and first Lua body
  at `native/income.twin.lua` in a temporary project. Existing C++ headless
  with `--lua-twin-parity --require-twins --seed 37 --twin-ticks 42` passed
  42 ticks with firstDivergence -1, no differences and no errors.
* For the second body added a completion log after victory. The C++ Lua
  script passed all assertions, including two owners, queue, cast and
  cooldown bypass, then reached that log. The world differed from the
  unmodified Income implementation on tick 1 as expected. This probe
  checks the assertions, without claiming matching world checksums.
* The packing test uses independent integer literals for the packed fields.
  It does not capture packets from a live network.

## Remaining work

Messages use safe display text for table and function values instead of
native pointer strings. The supported scalar, string and fx values match
the deterministic conversion path. Continue with script command and
player ability descriptors. No full integration gate or CMake rebuild here.
