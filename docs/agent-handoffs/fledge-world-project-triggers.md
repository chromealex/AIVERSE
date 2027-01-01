# Direct standard trigger calls in project callbacks

Base d60f76851d. Registration and implementation 262bd7f5ba, tests
79880108d6. Last shared progress.py reading was 31.4% switched and
59.1% written. This stage does not mark the Lua host Ready.

game/twin_syntax.project_body accepts the tokens and lines returned by
lua_tokens.located, the first body token and an optional tick parameter.
It consumes one closing end and returns the position after it. The
parameter is local and reads game.tick() at invocation. game/twin_tick
prepares this tree with prepare_project and invokes it as the tick body.
Ordinary native modules do not opt in. The project parser has no implicit
state or command parameter, and no twin lookup namespace.

Compared ScriptStd.cpp rTrigStarted with script_triggers.started. Omitting
the argument reads the existing flag. Supplying nil or false clears it,
zero and the empty string set it. ScriptEngine.cpp lStandardTriggers uses
Script.cpp argInt, including fixed floor, and returns zero results. Direct
calls use triggers.run_at with the supplied schedule. World time stays
unchanged. Only direct calls are supported, without project replacement
of the std table or function aliases. File loading, scheduling and log
routing belong to the separate integration stages.

## Checks

* With Fledge 7e23e18aa9, twin_project_test passed 3/3 in both modes.
  Covered nested body boundaries, clock binding, timed actions, result
  arity, integer errors and rejection of the other environment's globals.
* On the Darwin arm64 native trigger-dispatch build, added a temporary
  on-start script to triggerlab. With seed 1, workers 0 and two seconds
  both the direct call at 600 and the flag assertions followed by
  std.triggers(fx.raw(600*65536+1)) logged dispatch=600 and produced
  149403f3b5ebdf9b. The latter also checked zero return values with
  select. Passing false instead reported std.triggers: integer expected.
  Median launch plus match over five samples after warmup was 86.840
  and 86.839 ms respectively.
* Separately measured a prepared Fledge body that clears the started flag,
  calls std.triggers(tick) and returns core.trig_started() on a small
  world without definitions. Fledge run, five samples of 2,000 invocations
  after warmup, median fixed 1.820 ms, float 1.798 ms. This is a callback
  timing, not comparable to the native whole-process measurement.

Next verify the project loader and scheduled callbacks against triggerlab
in the standalone executable. No generated sources changed.
