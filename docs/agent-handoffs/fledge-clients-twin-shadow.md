# Repeated names in NativeLua hooks

Implementation 6a98768230. Shared progress was 31.3% switched and 58.0%
written before landing.

## Dispatch and scope

NativeLua.cpp lines 255–277 pass the same tuple regardless of parameter
names. In third_party/lua/lparser.c, parlist adds each formal in order
and searchvar scans active locals backwards. The last occurrence wins,
even for an underscore. Earlier positions still consume arguments.

engine/fledge/game/twin_syntax.fdg now clears the earlier binding while
retaining its slot. A hidden definition ID uses the same private slot as
an omitted ID so it cannot hide a file local. Only visible extra parameters
need nil bindings. Helpers already resolve locals in reverse and now also
accept underscore parameters. The change runs at import time. The ordinary
hook invocation code is unchanged.

## Comparison

Two temporary C++ probes on the build volume called makeLuaTwin with
a bound meter and a declared filter. They used the seven one-line
sources from tests/fledge/modules/twin_shadow_test.fdg in order.
Each ran tick, command, filter and script_command for buy with param 3
and args [1]. Fixed and float agreed. Each row lists tick, direct,
filters, card, allow, accept and error count. Absent fields read as zero.

```
0 0 0 0 1 1 0
0 7 0 1 0 1 0
11 0 0 0 1 1 0
5 13 10 81 0 1 0
0 0 0 0 0 1 0
0 0 0 12 1 1 0
17 13 0 1 0 1 0
```

The pinned interpreter passed twin_shadow 2/2 in both modes. Fixed
regressions passed for twin_arity (2), twin_syntax (12), twin_varargs
(5) and twin_functions (7). Two valid duplicate signatures moved out
of the syntax rejection cases. Malformed comma lists remain rejected.
JSON and staged whitespace checks passed. No full build or landing here.

Keep NativeLua and Script.cpp open. File initializers and shadowing of
reserved API names still have restrictions. Next compare top-level
function and table bindings with the Lua sandbox.
