# Direct trigger argument diagnostics

Base 36e10fd8aa merged at 5c2c3a9e18. Test and registration 717320bcde.
Latest progress.py reading 31.4% switched and 59.1% written.

The failing assertion at twin_project_test.fdg:55 still expected the
native twin prefix tick after 6e2bb834d3 separated project errors.
A diagnostic run in an isolated stage showed one error with the text
"std.triggers: integer expected". ScriptEngine.cpp lStandardTriggers
delegates to Script.cpp argInt. A registered project handler additionally
reports the call location, the event and the registration location.
The anonymous unit fixture has no filename. No runtime changes needed.

A temporary C++ library probe returned 1 without usable log output.
Used the existing deterministic C++ trigger-dispatch headless executable
instead, with seed 7, workers 0, two halls and one second of game time.
Four tick handlers invoked std.triggers with no argument, nil, false
and the string '1'. A fifth updated a variable. The process exited 0,
checksum 2ddbf56b6be1796a. All four errors were logged once at tick 0.
The first complete message was
`scripts/probe.lua:2: std.triggers: integer expected [tick handler scripts/probe.lua:1 disabled]`.
The remaining call and registration line pairs were 5/4, 8/7 and 11/10.

The new integration case checks the full error messages, flags, ticks,
counts and that the fifth handler still updates the variable at tick 2.
The pinned JIT passed 13/13 deterministic and 13/13 float in twin_project,
project_hooks, project_arity and project_limits. Recheck the combined
module suite on integration. Native float and the full suite were not run.
