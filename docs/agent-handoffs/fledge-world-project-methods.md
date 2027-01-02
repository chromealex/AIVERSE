# Lua project table functions and indexed calls

Base f249d691a9. Implementation 5a9cda4ead. Test c1db7595ca.
Last coordinated progress.py reading 31.4% switched and 59.1% written.

In game/twin_syntax.fdg, project_table_function consumes function
through end and returns an anonymous declaration whose text holds the
field key. The loader owns the target table. project_value parses one
expression and returns the first unconsumed token. Admission of export
values is the loader's responsibility. The project parser preserves the
indexed callee as the first apply operand in statements and expressions.
No implicit receiver is passed. The game.count filter accepts the same
single table literal form as game.units. No VM changes.

Compared ScriptEngine.cpp chunk loading and ScriptApi.cpp count filters.
An arm64 native triggerlab copy required lib.grid and lib.util from
tests/checksums/games/lua_lab/scripts/lib. Its start callback called
grid.key as a statement and by a computed key through a nested table,
then expanded both grid.unkey results. It verified a single key evaluation
and checked util.count_units against the ordinary parenthesized query.
Seed 1, workers 0, two seconds, dispatch=12293, checksum e210222a6fadcd96.

Fledge 7e23e18aa9 ran twin_project_methods, twin_project_constant,
twin_helper_syntax, twin_parameters, twin_after_syntax and
twin_project_syntax plus a staged preparation check using all dotted
functions from the two actual Lua modules. 13/13 in each numeric mode.
The checked-in test assembles the three relevant methods in a small
match and verifies one owner's unit count and key 12293. The additional
staged check covered parsing and closure binding only. Full file loading
and the grid.HALF export policy are a separate step. No Ready change.
