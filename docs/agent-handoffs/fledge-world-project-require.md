# Project Lua imports inside expressions

Base 676382e5c4. Implementation 23590b509d. Tests d272b504f1.
Last coordinated progress.py reading 31.4% switched and 59.1% written.

In game/twin_syntax.fdg, project callbacks accept require with one
decoded literal token, with or without parentheses. The project_require
node carries its original line, the unquoted path and zero operands.
A statement may discard the result. Indexing and calling a field keep
the same expression as their base. Reserving require in project locals
also covers parameters, numeric and generic loops and nested functions.
The same spelling remains valid as a record key and a native twin local.

Compared Script.cpp sbRequire and requiredFiles. The native arm64 host
ran a temporary triggerlab start handler with the actual lua_lab grid
and util modules. It required lib.grid and scripts/lib/grid.lua in both
syntaxes and asserted cached identity. The key and unkey calls through
a field and an index round-tripped (3,5). count_units matched game.count.
Seed 1, workers 0, two seconds, dispatch=12293, checksum e210222a6fadcd96.

Fledge 7e23e18aa9 ran twin_project_require, twin_parameters,
twin_after_syntax and twin_project_syntax, 8/8 per numeric mode.
The tests cover decoded tokens, statement calls, chained fields,
malformed invocations and shadowing. Dynamic module names and aliases
are deliberately unsupported for static project admission. Path mapping,
module cache and VM execution belong to the separate loader integration.
No Ready or generated changes.
