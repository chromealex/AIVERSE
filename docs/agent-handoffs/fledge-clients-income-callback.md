# Compiled Income twin

Implementation c3ad40b86e.

The example in examples/native/income/income.twin.lua uses the script
grant, which enforces capacity. Income.cpp credits stock directly.
Keep both behaviors independent. The callback runs on the initial tick
and each second for living players in roster order with raw fixed amounts.
The existing live owner selects the callback only for the authored Income
source, accepting LF or CRLF. Edited versions continue to the Lua importer.
The callback itself takes only game state and the module fields.

The first check caught a map literal in a conditional expression. After
using an explicitly typed body map, fledge check passed. The focused
income_twin_cap tests passed 2/2 fixed and 2/2 float. Direct invocation
without a file raised capped stock from 0 to 5 then 7. A live installation
with no syntax tree agreed at each of 42 ticks with an imported comment
edit. The native Income and rebuilt x86_64 Fledge executables agreed on
the original, edited, capped, reset and duplicate-file cases. The native
and twin behaviors still diverge at tick 21 when storage is capped at 7.
The prior measurement was 31.3% switched and 57.5% written.
