# Exercise native hook admission through headless
Apps, claude/project-thread-85kgdi.
Implementation 54f3daddc9.


Reference implementation 46856dea26 follows NativeLua.cpp's initialization
and admission order. tests/tools/fledge_headless_income.py now runs the same
two successful fallback files and five rejected declarations against each
executable, comparing full reports when both runners are supplied. Includes
the case where an initialization error beats a retired hook. A refusal must
have zero ticks, the precise module prefix, and no registered replacement.

The native executable passed all seven, the numeric diagnostics, the
20,000-operand sweep and existing income cases. Direct Fledge tests in
fledge-clients-twin-admission passed both numeric modes. A fresh executable
comparison is separate from those module checks.

The CMake demo matrix from 03fbd39d26 reached the subsequent custom-project
cases after all four demos selected ON in both modes, passed the build-time
check and selected OFF with a custom native directory. The scope remains
the four known view scripts. After server registration progress.py reports
31.3% switched, 57.8% written, 260031 ready.
