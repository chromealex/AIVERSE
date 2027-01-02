# Project module table exports in the VM

Base f249d691a9, registration 4c501b33e5, implementation 96a9b3b56b,
tests 8fcb38da38. Latest coordinated progress.py reading was 31.4%
switched and 59.1% written.

Script.cpp sbRequire caches a module's result by its normalized path.
The VM keeps that identity in its existing loaded map. For export_table
the checker and evaluator bind the local before visiting its key/value
pairs. Anonymous functions capture that same record and can read fields
initialized later. The existing apply evaluator already resolves an
indexed expression as the callee and preserves multiple return values.

The supported project subset requires immutable exports. A frozen bit on
the actual record follows aliases. Assignment, forwarded __newindex and
table library writes go through _put. setmetatable checks the same guard.
Ordinary records remain writable. The original Lua VM can represent mutable
modules, so the loader must continue to decline unsupported scripts at
admission. The runtime guard alone does not provide persistent module state.

## Verification

Fledge check passed. The direct AST test project_exports_test.fdg passed
3/3 fixed and 3/3 float. It checks repeated imports, recursive binding,
indexed multi-result calls, nil and fx values, eight mutation routes,
cleanup, malformed fields and unknown references. project_callbacks_test
passed 10/10 fixed. The first twin_sequence_test invocation lacked the
twin_loop_fixture module in staging. With that fixture present it passed
4/4 fixed. C++ source comparison only at this VM layer.

Next validate the combined Lua parser and loader against a native project
and confirm unsupported mutable exports stay out of automatic selection.
