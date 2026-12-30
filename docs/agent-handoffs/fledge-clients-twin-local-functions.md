# Local function scopes in imported NativeLua hooks

Implementation 637d736dd7. Started from affb4675cf with shared progress
31.3% switched and 58.0% written.

## Native comparison

In third_party/lua/lparser.c localfunc enters the name before compiling
the body. localstat enters names after compiling their initializers.
A local function literal can therefore capture a previous binding under
the same spelling. Lua assigns multiple destinations from right to left.
NativeLua.cpp loads the globals left by the completed chunk.

Two temporary C++ probes on the build volume ran makeLuaTwin for a
bound Meter with a declared filter. They used the nine one-line sources
from tests/fledge/modules/twin_local_functions_test.fdg and called tick,
command, filter and script_command with param 3, args [1] and definition
buy. Fixed and float returned the same tick, direct, filter count, card,
allow, accept and error values. Missing fields are shown as zero.

```
11 3 3 1 0 1 0
4 4 0 0 0 1 0
13 7 0 0 1 0 0
30 10 0 0 0 0 0
0 0 0 5 1 1 0
2 0 0 0 1 0 0
5 18 0 0 1 1 0
8 9 0 0 1 0 0
23 0 0 0 1 0 0
```

## Implementation and checks

game/twin_syntax.fdg distinguishes local function literals from recursive
named functions. It resolves file aliases to the same declaration slot
and binds equal-length lists of helper names to hooks. game/twin_tick.fdg
captures the surrounding scope before adding the new local. It adjusts
the slots once when compacting overwritten globals. Aliases reuse the
original function identity and captured cells.

The eighth case initially failed with "filter table expected" when
nested functions accepted the state and command under different names.
Routing their accesses through the existing checked proxies fixed it.
The pinned interpreter passed twin_local_functions 3/3 in each numeric
mode including all nine probe vectors. The fixed regression filters
passed assignment (3), syntax (12), file (5), constants (6), groups (5),
functions (7), varargs (5), redefinition (4) and admission (3) before
the nested proxy correction. Functions, file and assignment passed
again after the fix (15/15). JSON and staged whitespace checks passed.

No full build or landing here. Keep NativeLua.cpp open. The importer
still rejects unresolved globals, including implicit self-references
with no prior local, and does not implement function factories or mixed
function and scalar assignment lists. Compare those separately before
expanding the import boundary.
