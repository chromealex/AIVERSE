# Select the built-in deterministic script lab automatically
Apps, claude/project-thread-85kgdi.
Implementation 3d09e017f4.


The CMake test first failed on deterministic selection. Default.cmake
previously required a project binding even for the engine's exact lua_lab.
Use the existing built-in registration only for this project and mode.
Read the ordered list and SHA-256 alternatives directly from the two
JSON-compatible literals in game/headless_rules.fdg. If those literal
markers change the eligibility check fails closed. Keep explicit bindings
and native fallback. The build rechecks the digest set even on a timestamp tie.

tests/tools/fledge_headless_auto_lab.py passed deterministic ON, float OFF,
entry and library edits, changed sequence, LF and CRLF, and an extra script.
tests/tools/fledge_headless_binding.py --builtin passed with the rebuilt
generic deterministic binary against native C++ on the same architecture,
200 ticks, d26e09df573458e6. This exercised the existing built-in runtime
separately from AUTO configuration. The build with 80c6d560b9 also matched
all six income number errors and 20,000 IEEE operand pairs against native
and passed 5/5 CTests (composed_lab, mapped_lab, income, modules, cli).
No extension of this exception to arbitrary Lua or the bench project.
Progress 31.3% switched, 57.8% written.
