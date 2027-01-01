# Parsing project Lua helper declarations

Base a0d7b8ef23. Implementation 679b9d6066. Test 670a16853a.
Last coordinated progress.py reading 31.4% switched and 59.1% written.

In game/twin_syntax.fdg, project_helper consumes one function starting
at its function token. The loader skips any preceding local keyword.
The function node contains formal bindings, an optional rest marker
and the body. ProjectBody.next points after end. The existing function
parser and tree depth checks apply. Project functions accept at most
200 fixed parameters. project_parameter shares callback validation.

ScriptEngine.cpp load runs chunks in order and freezes globals after
loading. A temporary arm64 triggerlab copy declared local recursive
add(u,n) and global answer(u,...), then called answer from a start
handler with a live handle and 4. Both return values, state.sum and
game.data(u).total were 10. The native runner logged dispatch=10 and
finished seed 1, workers 0, two seconds with checksum 67380cde246d0c43.

Fledge 7e23e18aa9 ran twin_helper_syntax, twin_parameters,
twin_after_syntax and twin_project_syntax, 8/8 per numeric mode.
The new test inserts both declarations into a project callback, runs it
against a small match and verifies both scalar results and both tables.
It also rejects malformed declarations, reserved names, invalid control
flow, native twin access and too many parameters.

This stage covers parsing and lexical execution. File scope, order,
visibility across scripts and callback assembly belong to project_hooks.
No generated changes or Ready advancement.
