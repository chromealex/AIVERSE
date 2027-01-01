# Check simulation number literals before hook import
Apps, claude/project-thread-85kgdi.
Implementation 80c6d560b9.


Compared Script.cpp findFloatLiteral and NativeLua.cpp loadChunk. Before the
change, a hexadecimal exponent in an income replacement reported an integer
parser error instead of the source file, line, literal and fx suggestion.
Check twin text before parsing and verified simulation entries before
registration. Do not scan view code or potential imports discovered only by
string matching, including require calls in comments. Dynamically imported
arbitrary Lua still needs the old runtime.

The first test run caught an unsupported increment expression and a wrong
line in the escaped-newline fixture. After correction, lua_tokens passed
9/9 and headless_rules 5/5 in fixed and float. A temporary C++ harness using
the original scanner matched 20,000 generated inputs (seed 855), including
malformed numbers, comments and quoted escapes. The native income executable
confirmed all six decimal and hexadecimal rejection strings.
Shared progress 31.3% switched, 57.8% written.
