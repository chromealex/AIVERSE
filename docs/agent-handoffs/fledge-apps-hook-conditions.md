# Conditions in live twin hooks

Implementation b461ed4e7b.

Base ffad550f9a. python3 tools/fledge/progress.py reports 31.3% switched
and 56.0% written.

NativeLua.cpp twinTypeName reads a signed index against the current
rules before narrowing and returns nil outside the array. Implement
the query in the hook importer. Preserve Lua precedence, short circuit
and the actual operand returned by and/or. Conditional chains and unary
expressions share the existing depth limits. The tick-only entry keeps
its prior strict grammar.

The new income integration case first failed with Refused. It now
passes including zero as a truthy value, skipped errors, negative and
large indices. Added malformed and deep conditional cases. Pinned
interpreter passed 44 checks in each numeric mode across twin_live,
twin_syntax, twin_tick, twin_commands, mod_tick, headless_twins,
headless_rules and twin_orders. No native build. More of the Lua
library and project-specific hooks remain outside this subset.
