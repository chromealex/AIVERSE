# Named project input hooks

Base a62d917969, registration b66c51bc02, implementation b139ac11f7,
tests 8eff317f5f. Latest coordinated progress.py reading was 31.4% switched
and 59.1% written.

game/project_inputs.fdg prepares arguments only. It follows ScriptEngine.cpp
beforeDamage, allowCommand, allowBuild, allowTrain, allowCast, allowNamed and
runCommand. It uses script_command_names for the public command vocabulary,
effects.ability_for for level-specific skills, and the existing VM handles and
table converter. Old generation handles remain visible where C++ only tests
validity. Damage sources and cast targets must still be alive.

ScriptCommands.cpp chooses on_command as the default d.fn. Both paths use
the same three arguments, player, id and the decoded table. rule_scripts.give
validates and filters the selection before order_of decodes the slots. The
new projection adds units to the private callback argument. The earlier
before_command hook receives the original ordered selection, duplicates
included. No command validation, cost, cooldown or Lua registration changed.

## Verification

- Linked tests/fledge/compare/old_sums/project_inputs.cpp using the native
  nemi_livepatch_object_tests libraries in place of its test main. C++ Lua
  checked the damage result, positional build, train and cast arguments,
  the embedded zero in allowNamed and duplicate raw command handles. Both
  real script commands ran. The only two log entries were custom and plain.
- Fledge check passed. The first test draft used a statement block in an
  expression lambda. Moving its body to a typed helper fixed compilation.
  tests/fledge/modules/project_inputs_test.fdg passed 3/3 fixed and 3/3 float.
  Native comparison used fixed only.
- Five batches of 1,000 checked before_command calls varied considerably
  under concurrent builds. Initial median for C++ Lua was 8.509 ms. The
  repeat median was 3.058 ms against 0.200 ms for Fledge run preparing
  the argument and checking fields in typed code. The latter excludes Lua
  function execution. This does not measure overall match performance.

Next connect the projection to project hook invocation and verify refusal,
reentrant calls, error budgets and payment with an actual project.
