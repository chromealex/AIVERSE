# Arguments of NativeLua hooks

Implementation d8e6db24e9.

Started from bd3f5ece85. Shared progress was 31.3% switched and 57.8%
written before landing.

## Native comparison

engine/game/NativeLua.cpp lines 255–277 use Scope::run with one argument
for tick, two for command and filter_command and three for script_command.
The VM adjusts those arguments at function entry. A temporary C++ probe
on the build volume used NativeModule::bind, makeLuaTwin, a meter with a
declared filter, command parameter 3, args [1] and definition buy. It
called the four hooks in the order tick, command, filter, script with
the five sources from tests/fledge/modules/twin_arity_test.fdg. Fixed and
float returned identical rows. Absent state fields are shown as zero.

| Signature case | Tick | Direct | Filters | Card | Allow | Accept | Errors |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| Short | 0 | 10 | 0 | 42 | 0 | 1 | 0 |
| Extra fixed parameters | 7 | 3 | 0 | 1 | 0 | 1 | 0 |
| Mixed variadic | 1 | 4 | 5 | 3 | 1 | 1 | 0 |
| Forwarding to a file helper | 1 | 3 | 0 | 3 | 1 | 1 | 0 |
| Failed command then two more hooks | 0 | 1 | 0 | 3 | 0 | 1 | 1 |

## Changes and checks

game/twin_syntax.fdg adds a prologue only for parameters requiring nil
padding or an actual variadic tail. Short nonvariadic declarations ignore
unused arguments. game/twin_tick.fdg reuses the existing argument
expansion and private command copy, keeps an unnamed definition outside
the script's scope and clears the variadic frame after errors.
The single-tick parse entry stays strict. The syntax regression replaces
four formerly rejected valid signatures with malformed parameter lists.

The initial harness directly invoked a missing tick in case five. It now
uses has_tick, matching the dispatcher's compiled no-op fallback. The
pinned interpreter passed twin_arity 2/2 fixed and 2/2 float, including
the private command copy, local shadowing and missing-name checks.
Fixed syntax (12) and varargs (5) passed. Redefinition (4) and admission
(3) passed before the final guard against undeclared aliases. No broad
matrix or Release benchmark was run by this stage.

Keep NativeLua.cpp, NativeLua.h and Script.cpp open. The importer still
rejects duplicate parameter names and unsupported global shadowing,
limits file initialization and uses its own resource budgets. Compare
Lua placeholder names and duplicate bindings before extending this subset.
