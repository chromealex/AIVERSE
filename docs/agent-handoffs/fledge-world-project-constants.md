# Immutable file declarations for Lua project callbacks

Base 5b962c0033. Implementation 39bdac24bb. Tests 407e034564.
Last coordinated progress.py reading 31.4% switched and 59.1% written.

game/twin_syntax.fdg project_constant(name,literal,line) builds one
constant declaration for the file node using the VM's initializers
format. Use a single decoded token from lua_tokens.located or a joined
integer and sign. Decimal integers must fit a signed long. Hex uses the
Lua lexer's wrapping decoder. The API accepts a leading plus for a
positive integer, but a Lua loader must still reject unary plus in
source. Strings retain embedded quotes, line breaks and NUL bytes.

Compared ScriptEngine.cpp load and the Lua compiler's lexical capture.
A native arm64 triggerlab copy (seed 1, workers 0, two seconds) used a
local function reading two constants and a caller with a same-name
parameter and local variable. The caller modified both, the reader kept
the original -7 and four-byte-plus-quote string, and the two calls
returned -3 and 3. The script checked booleans, nil and exact string
contents, logged dispatch=6 and ended with checksum e210222a6fadcd96.

Fledge 7e23e18aa9 ran twin_project_constant, twin_helper_syntax,
twin_parameters, twin_after_syntax and twin_project_syntax, 10/10 per
numeric mode. Both calls used one prepared VM and the same match.
Reassignments from ordinary, parallel and nested statements failed
preparation. Malformed tokens and reserved names failed admission.

The loader must reject duplicate file constants since the VM indexes
them by name. Mark constant entries false in the helper visibility map
so lexical shadows can be assigned and reject a scalar passed as a
handler. Mutable file upvalues remain outside this subset. No loader,
VM, generated files or Ready status changed in this stage.
