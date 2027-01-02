# Imported command hooks

Implementation eecdf9dba8.

Base a7b75ced20. Progress 31.3% switched, 56.0% written.
Compared engine/game/NativeLua.cpp pushCommand, truthy and the four
hook entry points, and Script.cpp argFx. Hook programs share one pair
of state maps. Validate the entire source and declared filter mask
before changing any system. Missing handlers keep the compiled ones.
A filter permits on error or nil, a script command refuses in both
cases. Lua treats zero as true. Packed entity bits survive the signed
conversion, list access is one-based, and coordinates use Q16.

Pinned checks passed for twin_tick and twin_hook. Interpreter tests in
tests/fledge/modules/twin_commands_test.fdg passed 3/3 in each number
mode covering the fields, error and nil policies, omitted hooks and
atomic rejection. The separate script purchase integration test found
a rollback gap in the cooldown rows, tracked with the simulation work.
Next add the lua:<id> live data owner and return to compiled hooks.
