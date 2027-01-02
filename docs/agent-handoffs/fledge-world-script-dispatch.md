# Own commands in project rules

Base 7c25bff45f merged in 486f7b811a. Implementation 592fc3561b.
Latest progress.py reading 31.4% switched and 59.1% written.

## Contract

ScriptEngine::runCommand validates the issuer, arguments, selected units,
cooldown and stock before choosing a handler. Native.cpp dispatches by
module id. Native.h gives scriptCommand a default false result. A module
without a handler therefore cannot run even a matching Lua global. Normal
script lookup calls enter before checking whether the function exists.
The missing-function warning fires once per engine. Only acceptance charges
the player and starts the cooldown.

game/rule_scripts.fdg now separates these paths in give and checks the
economy slot. The existing on_order remains the script interface.
on_native_order adapts a native handler taking Order via order_of, retaining
the native_orders registry for raw commands and modTwin replacement.
game/project_modules.fdg installs selection, courtyard and wave handlers
there. The wizard, template and project guards use script functions.
No changes to match scheduling, generated bindings or serialization.

## Checks

Built tests/fledge/compare/old_sums/script_dispatch.cpp against the local
x86_64 nemi_livepatch_object_tests libraries. The C++ process exited 0.
The passive module, scripted call and two missing calls returned cooldown
flags 0, 1, 0, 0. Only the scripted call logged its id. One diagnostic
read "script command 'missing': no function selection_range".

Both new script_dispatch tests failed on the previous Fledge dispatcher.
One accepted a passive module via Lua. The other lost a script callback
when selection_range was installed. After the fix the pinned Fledge JIT
passed 18/18 deterministic and 18/18 float checks across script_dispatch,
script_cooldowns, project_inputs, twin_orders, courtyard_rules and wave_rules.
The second case injects three commands through a real match step and checks
single payment, cooldown and callback identity in one tick.

Next check the project adapter's per-player instruction budget with these
registries together. The probe exercised C++ deterministic only.
