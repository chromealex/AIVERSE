# Dynamic script inventory and AUTO

Base 5b962c0033. Registration 63c7bdb095, implementation a3b041a251,
tests 12c5a125b4. Depends on the project loader and syntax in d607f9a8be
and e43ac75280. Last coordinated progress.py reading was 31.4% switched
and 59.1% written.

game/headless_rules.fdg builds the inventory of a dynamic simulation from
its ordered roots. As in Script.cpp embedScripts and sbRequire, textual
references recurse through existing sources including comments. A missing
unexecuted import is optional. Only reachable allowed sources enter the
loader and receive SHA-256 pins. Loaded modules must be in that inventory
and pass lua_tokens.float_error. A replay's other chunks cannot authorize
an import that embedding would miss. The raw embedded sources are untouched.
Compiled bindings still use strict _verify, including missing dependencies
and altered hashes. Neither path accepts non-text source bodies.

AUTO already enumerates .lua files in headless_data.py. headless_lab._factory
passes the inventory and ordered map assignments to wizard_catalog.fdg and
retains a digest for rebuilds. The checker verifies the union of accepted
source keys across all sequences. No Python production code changed.

## Checks

The first staged check lacked syntax.project_constant. With the actual
shared project_hooks, twin_tick, twin_syntax and required_files sources
staged on the build volume, project_imports_test passed 4/4 in fixed and
4/4 in float, including a real match using a function that captures a
transitive scalar import. headless_rules_test passed 9/9 fixed and the
updated project_callbacks_test from d607f9a8be passed 10/10 fixed.
No temporary implementation was used.

Run python3 tests/tools/fledge_project_inventory.py "$FLEDGE" --work "$TMPDIR"
in the combined tree. The staged engine was supplied using --engine for
this check. Five real wizard_catalog interpreter admissions passed, covering
transitive imports, extra or missing files and executed versus commented
float dependencies. No complete CMake build ran in this stage.

Next compare end-to-end CLI checksums with native Lua for dynamic project
imports. Retain the restricted loader for unsupported module return types.
